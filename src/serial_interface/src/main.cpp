#include "serial_driver.hpp"
#include <rclcpp/rclcpp.hpp>
#include "edc_interfaces/msg/power_date.hpp"
#include <memory>
#include <chrono>

#define  SERIAL_PORT "/dev/ttyUSB0"
#define BAND_RATE 115200

class SerialInterfaceNode : public rclcpp::Node
{
public:
    SerialInterfaceNode() : Node("serial_interface_node")
    {
        this->declare_parameter<std::string>("serial_port", SERIAL_PORT);
        this->declare_parameter<int>("baud_rate", BAND_RATE);
        
        serial_driver_ = std::make_unique<SerialDriver>();
        
        power_data_pub_ = this->create_publisher<edc_interfaces::msg::PowerDate>("/power_data", 10);
    }
    bool openSerial(){
        std::string serial_port = this->get_parameter("serial_port").as_string();
        int baud_rate = this->get_parameter("baud_rate").as_int();
        
        RCLCPP_INFO(this->get_logger(),"正在打开串口: %s 波特率: %d",serial_port.c_str(),baud_rate);

        if (serial_driver_->openSerial(serial_port.c_str(), baud_rate))
        {
            RCLCPP_INFO(this->get_logger(), "串口 %s 打开成功，波特率: %d", 
            serial_port.c_str(), baud_rate);
            serial_driver_->bindCallBack(
                std::bind(&SerialInterfaceNode::serialDataCallback, this, std::placeholders::_1)
            );
            return true;
        }
        else{
            RCLCPP_ERROR(this->get_logger(), "串口 %s 打开失败！", serial_port.c_str());
            return false;
        }
    }
    
private:
    void serialDataCallback(const uint8_t* data)
    {
        // 验证帧格式
        // 帧头: 0xAA 0x55（索引0-1）
        // 帧长度: 索引2（应该是11）
        // 帧号: 索引3（应该是0x00）
        // 数据段: 索引4-9（6字节）
        // 校验和: 索引10
        if (data[3] != 0x00){
            RCLCPP_WARN(this->get_logger(), "无效的帧号: 0x%02X", data[3]);
            return;
        }
        
        // 提取数据段
        // 电流（索引4-5）
        uint16_t current_raw = (static_cast<uint16_t>(data[4]) << 8) | data[5];
        // 电压（索引6-7）
        uint16_t voltage_raw = (static_cast<uint16_t>(data[6]) << 8) | data[7];
        // 功率（索引8-9）
        // uint16_t power_raw = (static_cast<uint16_t>(data[8]) << 8) | data[9];

        // 转换为浮点数并除以1000
        float current = static_cast<float>(current_raw) / 1000.0f;
        float voltage = static_cast<float>(voltage_raw) / 1000.0f;

        // 不解析消息 直接计算得出
        // float power = static_cast<float>(power_raw) / 1000.0f;
        float power = current * voltage;

        
        // 最大值
        static float max_current_value = 0;
        static float max_power_value   = 0;
        
        if (current > max_current_value) max_current_value = current;
        if (power > max_power_value) max_power_value = power;
        
        // 创建并发布消息
        auto msg = edc_interfaces::msg::PowerDate();
        msg.realtime_current_value = current;
        msg.max_current_value = max_current_value;
        msg.voltage_value = voltage;
        msg.realtime_power_value = power;
        msg.max_power_value = max_power_value;
        
        power_data_pub_->publish(msg);
        
        // 日志输出
        RCLCPP_INFO(this->get_logger(), 
        "电流: %.3f A, 电压: %.3f V, 功率: %.3f W, 最大电流: %.3f A,最大功率: %.3f W", 
        current, voltage, power, max_current_value, max_power_value
        );
    }
    
    std::unique_ptr<SerialDriver> serial_driver_;
    rclcpp::Publisher<edc_interfaces::msg::PowerDate>::SharedPtr power_data_pub_;
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    
    auto node = std::make_shared<SerialInterfaceNode>();
    
    if(node->openSerial()){
        RCLCPP_INFO(node->get_logger(), "串口接口节点已启动");
        rclcpp::spin(node);
    }else{
        RCLCPP_ERROR(node->get_logger(), "串口接口节点启动失败");
    }
    rclcpp::shutdown();
    return 0;
}
