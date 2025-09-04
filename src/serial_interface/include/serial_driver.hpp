#include <boost/asio.hpp>
#include <boost/asio/serial_port.hpp>
#include <boost/thread.hpp>
#include <numeric>
#include <atomic>
#include <functional>
#include <memory>
#include <iostream>
/*
    通信协议：双帧头 + 帧长度 + 帧号(状态码) + 数据段 + 校验和
            0xAA 0x55 0x0B 0x01 (传输的数据段，高八位低八位，长度自由变化) 0xF5（实际是多少就是多少）   
        双帧头：抗数据干扰性更强  0-1
        帧长度：传输一帧数据的长度 2
        帧号：功能识别代号，状态机 3
        数据：高位在前，地位在后，长度可变，(8位，16位，数据自由组合) 4-*
        校验和： 前面数据累加和的低八位 */

/* @brief 帧头一*/
#define FRAME_HEADER_ONE 0xAA
/* @brief 帧头二*/
#define FRAME_HEADER_TWO 0x55
/* @brief 调试模式*/
// #define DEBUG_MODE
class SerialDriver
{
    public:
        SerialDriver();
        bool openSerial(const char* devPath, int baud_rate, bool _checksum = false);
        void bindCallBack(std::function<void(const uint8_t*)> func);
        void sendDatePacket(uint8_t *pbuf, uint8_t len, uint8_t frame_id = 0);
        ~SerialDriver();
        
    private:
        void serialReadThread();
        /*
            @param io 异步 I/O 操作的核心
            @param port 串口指针对象
            @param serial_thread 串口读取线程
            @param error_ 错误码
            @param runReadthread 是否运行读取线程 (作为关闭信号)
            @param RecvDataPacketHandle 数据包回调函数
        */
        std::shared_ptr<boost::asio::io_context> io;
        std::shared_ptr<boost::asio::serial_port> port;
        std::shared_ptr<boost::thread> serial_thread;
        boost::system::error_code error_;
        std::atomic<bool> runReadthread;
        std::function<void(const uint8_t*)> RecvDataPacketHandle;
        bool enable_checksum;

        /* @brief 接收计数器*/
        uint8_t rx_con_ = 0;
        /* @brief 帧头部分校验和*/
        uint8_t rx_checksum_;
        /* @brief 接收缓冲块*/
        uint8_t rx_buf_[512];
};


/*
    @brief 构造函数初始化变量
*/
SerialDriver::SerialDriver(){
    io = std::make_shared<boost::asio::io_context>();
    port = std::make_shared<boost::asio::serial_port>(*io);
    RecvDataPacketHandle = nullptr;
    this->serial_thread = nullptr;
}

/*
    @brief 析构函数 合理中断读取线程，关闭串口占用
*/
SerialDriver::~SerialDriver(){
    this->runReadthread = false;
    
    if(this->serial_thread != nullptr) {
        this->serial_thread->join();
    }
    if (port->is_open()){
        port->cancel();
        port->close();
        port.reset();
    }
    io->stop();
    io->reset();
}


/*
    @brief 开启串口通信
    @param devPath 串口路径 ("/dev/ttyUSB0")
    @param baud_rate 波特率设置 (115200)
    @param enable_ 启用校验
*/
bool SerialDriver::openSerial(const char* devPath, int baud_rate, bool _checksum){
    try {
        if (port->is_open()){ return true; }
        
        // 尝试打开串口
        this->port->open(devPath, error_);
        this->enable_checksum = _checksum;
        if (error_) { 
            return false; 
        }
        
        // 设置串口参数
        try {
            this->port->set_option(boost::asio::serial_port_base::baud_rate(baud_rate));
            this->port->set_option(boost::asio::serial_port_base::character_size(8));
            this->port->set_option(boost::asio::serial_port_base::stop_bits(
                        boost::asio::serial_port_base::stop_bits::one));
            this->port->set_option(boost::asio::serial_port_base::parity(
                        boost::asio::serial_port_base::parity::none));
            this->port->set_option(boost::asio::serial_port_base::flow_control(
                        boost::asio::serial_port_base::flow_control::none));
        } catch (const boost::system::system_error& e) {
            std::cout << "参数 devPath :" << devPath << " 参数 baud_rate :" << baud_rate << std::endl;
            std::cout << "串口错误: " << e.what() << std::endl;
            std::cout << "错误代码: " << e.code() << std::endl;
            std::cout << "错误消息: " << e.code().message() << std::endl;
            std::cout << "错误类别: " << e.code().category().name() << std::endl;
            // 如果设置参数失败，关闭串口并返回false
            if (port->is_open()) {
                port->close();
            }
            return false;
        }

        // 启动读取线程
        if (this->serial_thread == nullptr){
            this->serial_thread = std::make_shared<boost::thread>(boost::bind(&SerialDriver::serialReadThread, this));
        }else{
            this->runReadthread = false;
            this->serial_thread->join();
            this->serial_thread = std::make_shared<boost::thread>(boost::bind(&SerialDriver::serialReadThread, this));
        }
        return true;
    } catch (const std::exception& e) {
        std::cout << "串口错误: " << e.what() << std::endl;
        // 捕获所有异常，确保程序不会崩溃
        if (port->is_open()) {
            port->close();
        }
        return false;
    }
}

/*
    @brief 绑定处理串口消息的回调函数
*/
void SerialDriver::bindCallBack(std::function<void(const uint8_t*)> func){
    this->RecvDataPacketHandle = func;
}

/*
    @brief 循环逐字节读取数据，校验并提取数据传递给回调函数
*/
void SerialDriver::serialReadThread(){
    runReadthread = true;
    uint8_t rec;
    while ( true && runReadthread){
        boost::asio::read(*(port.get()), boost::asio::buffer(&rec, 1), error_);
        if (error_) {break;}
        if (rx_con_ < 3) // 接收帧头 + 长度的数量
        {
            // 开始接收第一个帧头
            if (rx_con_ == 0) {
                if(rec == FRAME_HEADER_ONE){
                    rx_buf_[0] = rec; // 识别到第一个帧头便放入缓存数组内
                    rx_con_ = 1;      // 计数器指向下一位数据
                }
                
                #ifdef DEBUG_MODE
                std::cout << "rx_con_0 : 0x" << std::hex << std::setfill('0') << std::setw(2) 
                << static_cast<unsigned int>(static_cast<unsigned char>(rec)) << std::dec << std::endl;
                #endif
            }
            // 接收第二个帧头
            else if (rx_con_ == 1) {
                if (rec == FRAME_HEADER_TWO){
                    rx_buf_[1] = rec; // 识别到第二个帧头
                    rx_con_ = 2;      // 计数器指向下一位数据
                }else rx_con_ = 0; //第二帧头匹配失败，计数置零
                
                #ifdef DEBUG_MODE
                std::cout << "rx_con_1 : 0x" << std::hex << std::setfill('0') << std::setw(2) 
                << static_cast<unsigned int>(static_cast<unsigned char>(rec)) << std::dec << std::endl;
                #endif
            }
            // 接收数据包长度
            else if(rx_con_ == 2) {
                rx_buf_[2] = rec; // 数据长度位
                rx_con_ = 3;      // 指向下一位数据
                rx_checksum_ = rx_buf_[0] + rx_buf_[1] + rx_buf_[2]; // 开始接收数据，校验和初始化
            }
        }
        else // 此时rx_con_接收计数器=3，表示已完成帧头1，2，数据长度三位的检阅
        {
            if (rx_con_ < (rx_buf_[2] - 1)) // 当前是 帧号 + 数据 的读取范围
            {   
                rx_buf_[rx_con_] = rec;
                rx_con_++;
                rx_checksum_ += rec; // 累加前面所有数据，取该值低八位做校验和
            }
            else // 到达最后一位，其实最后一位是电控发来的数据校验和(八位)
            {
                // 本次接收数据包完成，恢复默认值0等待接收下一次数据包
                rx_con_ = 0;
                if (rec == rx_checksum_ || !this->enable_checksum ) {
                    // 校验正确,对本次数据包进行处理
                    if (RecvDataPacketHandle != nullptr)
                    this->RecvDataPacketHandle(rx_buf_);
                }
                #ifdef DEBUG_MODE
                else
                std::cout << "校验失败 : 0x" << std::hex << std::setfill('0') << std::setw(2) 
                << static_cast<unsigned int>(static_cast<unsigned char>(rec)) << std::dec << std::endl;
                #endif
            }
        }
    }
}

/*
    @brief 发送串口数据包
    @param pbuf 数组头
    @param len 数组长度
    @param frame_id 帧号(状态码)
*/
void SerialDriver::sendDatePacket(uint8_t *pbuf, uint8_t len, uint8_t frame_id){
    const uint8_t buf_length_ = 64;
    uint8_t tx_buf[buf_length_]; // 发送缓冲
    if(len < buf_length_) {
        //取出数据
        tx_buf[0] = FRAME_HEADER_ONE; //帧头1
        tx_buf[1] = FRAME_HEADER_TWO; //帧头2
        tx_buf[2] = len + 5; //根据输出的长度计算帧长度, 双帧头（2）+ 帧长度（1）+ 帧识别码（1）+ len + 校验和（1）
        tx_buf[3] = frame_id; // 帧号(状态码)

        std::copy(pbuf, pbuf + len, tx_buf + 4); // 拷贝写入数据
        tx_buf[len + 4] = std::accumulate(tx_buf, tx_buf + len + 4, 0); // 赋值校验和结果到末位
        boost::asio::write(*port, boost::asio::buffer(tx_buf, len + 5), error_);
    }
}
