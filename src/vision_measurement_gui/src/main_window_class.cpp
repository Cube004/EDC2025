#include "vision_measurement_gui/main_window_class.hpp"
#include "vision_measurement_gui/main_window_ui.hpp"
#include "vision_measurement_gui/input_keyboard_ui.hpp"
#include <QDebug>
#include <QApplication>
#include <yaml-cpp/yaml.h>
#include <ament_index_cpp/get_package_share_directory.hpp>
#include <string>
#include <iostream>

// 自身维护的处理逻辑
#define RUN_MODE "run_mode"
#define TARGET_INDEX "target_index"
#define SELF_NODE_NAME "vision_measurement_gui_node"
namespace vision_measurement_gui {

MainWindow::MainWindow(const rclcpp::NodeOptions & options)
    : QMainWindow(nullptr),
      Node(SELF_NODE_NAME, options),
      ui_(std::make_unique<Ui::MainWindow>()),
      image_subs_(NUM_CAMERAS),
      current_editing_param_index_(-1)
{
    ui_->setupUi(this);
    
    // 初始化视频标签数组
    video_labels_ = {ui_->video1Label, ui_->video2Label, ui_->video3Label, ui_->video4Label};
    
    // 初始化参数相关的UI元素数组
    param_labels_ = {ui_->param1Label, ui_->param2Label, ui_->param3Label, ui_->param4Label, ui_->param5Label};
    param_values_ = {ui_->param1Value, ui_->param2Value, ui_->param3Value, ui_->param4Value, ui_->param5Value};
    param_edit_buttons_ = {ui_->param1EditBtn, ui_->param2EditBtn, ui_->param3EditBtn, ui_->param4EditBtn, ui_->param5EditBtn};
    
    // 初始化输入键盘窗口
    input_keyboard_widget_ = new QWidget(this);
    keyboard_ui_ = std::make_unique<Ui::InputKeyboard>();
    keyboard_ui_->setupUi(input_keyboard_widget_);
    input_keyboard_widget_->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    input_keyboard_widget_->hide();
    
    initializeUI();
    setupConnections();
    initializeROS();
    
    // 初始化显示定时器 - 30Hz更新率
    display_timer_ = new QTimer(this);
    connect(display_timer_, &QTimer::timeout, this, &MainWindow::updateDisplay);
    display_timer_->start(33); // 约30 FPS
    
    // 初始化FPS计算定时器
    fps_timer_ = new QTimer(this);
    connect(fps_timer_, &QTimer::timeout, this, &MainWindow::calculateFPS);
    fps_timer_->start(1000); // 每秒更新一次FPS
    
    // 初始化参数更新定时器
    param_update_timer_ = new QTimer(this);
    connect(param_update_timer_, &QTimer::timeout, this, &MainWindow::updateParameters);
    param_update_timer_->start(500); // 每500ms更新一次参数显示
    
    fps_last_time_ = std::chrono::steady_clock::now();
    
    RCLCPP_INFO(this->get_logger(), "视觉测量GUI节点已启动");
}

MainWindow::~MainWindow() 
{
    if (display_timer_) {
        display_timer_->stop();
        delete display_timer_;
    }
    if (fps_timer_) {
        fps_timer_->stop();
        delete fps_timer_;
    }
    if (param_update_timer_) {
        param_update_timer_->stop();
        delete param_update_timer_;
    }
    if (input_keyboard_widget_) {
        delete input_keyboard_widget_;
    }
}

void MainWindow::initializeUI()
{
    // 设置窗口标题和图标（如果需要）
    setWindowTitle("单目视觉测量装置");
    
    // 强制全屏显示
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    showFullScreen();
    
    // 初始化视频标签显示
    ui_->video1Label->setText("实时画面");
    ui_->video2Label->setText("边缘检测");
    ui_->video3Label->setText("透射结果");
    ui_->video4Label->setText("测量结果");
    
    // 设置标签缩放
    ui_->video1Label->setScaledContents(true);
    ui_->video2Label->setScaledContents(true);
    ui_->video3Label->setScaledContents(true);
    ui_->video4Label->setScaledContents(true);
    
    // 设置初始状态
    ui_->statusValue->setText("就绪");
    ui_->fpsValue->setText("0 FPS");
    ui_->processTimeValue->setText("0ms");
    
    // 设置测量数据初始值
    ui_->distanceValue->setText("0.0 mm");
    ui_->sizeValue->setText("0.0 mm");
    
    // 设置电气参数初始值
    ui_->realtimeCurrentValue->setText("0.00A");
    ui_->maxCurrentValue->setText("0.00A");

    ui_->voltageValue->setText("0.0V");

    ui_->realtimePowerValue->setText("0.0W");
    ui_->maxPowerValue->setText("0.0W");
}

void MainWindow::setupConnections()
{
    // 连接按钮点击信号

    // 识别 最小边长 按钮
    connect(ui_->minSizeBtn, &QPushButton::clicked, [this]() {
        this->updateSelfParameterValue(RUN_MODE, 0);
        RCLCPP_INFO(this->get_logger(), "识别 最小边长 按钮被点击");
        // ui_->statusValue->setText("运行中");
        // ui_->statusValue->setStyleSheet("color: #00ff88;");
    });
    
    // 快捷选择 编号 0
    connect(ui_->zeroBtn, &QPushButton::clicked, [this]() {
        this->updateSelfParameterValue(RUN_MODE, 1); // 切换识别模式
        this->updateSelfParameterValue(TARGET_INDEX, 0); // 切换目标编号
        RCLCPP_INFO(this->get_logger(), "快捷选择 编号 0 按钮被点击");
    });
    // 快捷选择 编号 1
    connect(ui_->oneBtn, &QPushButton::clicked, [this]() {
        this->updateSelfParameterValue(RUN_MODE, 1); // 切换识别模式
        this->updateSelfParameterValue(TARGET_INDEX, 1); // 切换目标编号
        RCLCPP_INFO(this->get_logger(), "快捷选择 编号 1 按钮被点击");
    });
    // 快捷选择 编号 2
    connect(ui_->twoBtn, &QPushButton::clicked, [this]() {
        this->updateSelfParameterValue(RUN_MODE, 1); // 切换识别模式
        this->updateSelfParameterValue(TARGET_INDEX, 2); // 切换目标编号
        RCLCPP_INFO(this->get_logger(), "快捷选择 编号 2 按钮被点击");
    });
    // 快捷选择 编号 3
    connect(ui_->threeBtn, &QPushButton::clicked, [this]() {
        this->updateSelfParameterValue(RUN_MODE, 1); // 切换识别模式
        this->updateSelfParameterValue(TARGET_INDEX, 3); // 切换目标编号
        RCLCPP_INFO(this->get_logger(), "快捷选择 编号 3 按钮被点击");
    });
    // 快捷选择 编号 4
    connect(ui_->fourBtn, &QPushButton::clicked, [this]() {
        this->updateSelfParameterValue(RUN_MODE, 1); // 切换识别模式
        this->updateSelfParameterValue(TARGET_INDEX, 4); // 切换目标编号
        RCLCPP_INFO(this->get_logger(), "快捷选择 编号 4 按钮被点击");
    });

    // 连接参数编辑按钮
    connect(ui_->param1EditBtn, &QPushButton::clicked, this, &MainWindow::onParam1EditClicked);
    connect(ui_->param2EditBtn, &QPushButton::clicked, this, &MainWindow::onParam2EditClicked);
    connect(ui_->param3EditBtn, &QPushButton::clicked, this, &MainWindow::onParam3EditClicked);
    connect(ui_->param4EditBtn, &QPushButton::clicked, this, &MainWindow::onParam4EditClicked);
    connect(ui_->param5EditBtn, &QPushButton::clicked, this, &MainWindow::onParam5EditClicked);
    
    // 连接键盘按钮
    connect(keyboard_ui_->btn0, &QPushButton::clicked, [this]() { current_input_value_ += "0"; keyboard_ui_->displayLabel->setText(QString::fromStdString(current_input_value_)); });
    connect(keyboard_ui_->btn1, &QPushButton::clicked, [this]() { current_input_value_ += "1"; keyboard_ui_->displayLabel->setText(QString::fromStdString(current_input_value_)); });
    connect(keyboard_ui_->btn2, &QPushButton::clicked, [this]() { current_input_value_ += "2"; keyboard_ui_->displayLabel->setText(QString::fromStdString(current_input_value_)); });
    connect(keyboard_ui_->btn3, &QPushButton::clicked, [this]() { current_input_value_ += "3"; keyboard_ui_->displayLabel->setText(QString::fromStdString(current_input_value_)); });
    connect(keyboard_ui_->btn4, &QPushButton::clicked, [this]() { current_input_value_ += "4"; keyboard_ui_->displayLabel->setText(QString::fromStdString(current_input_value_)); });
    connect(keyboard_ui_->btn5, &QPushButton::clicked, [this]() { current_input_value_ += "5"; keyboard_ui_->displayLabel->setText(QString::fromStdString(current_input_value_)); });
    connect(keyboard_ui_->btn6, &QPushButton::clicked, [this]() { current_input_value_ += "6"; keyboard_ui_->displayLabel->setText(QString::fromStdString(current_input_value_)); });
    connect(keyboard_ui_->btn7, &QPushButton::clicked, [this]() { current_input_value_ += "7"; keyboard_ui_->displayLabel->setText(QString::fromStdString(current_input_value_)); });
    connect(keyboard_ui_->btn8, &QPushButton::clicked, [this]() { current_input_value_ += "8"; keyboard_ui_->displayLabel->setText(QString::fromStdString(current_input_value_)); });
    connect(keyboard_ui_->btn9, &QPushButton::clicked, [this]() { current_input_value_ += "9"; keyboard_ui_->displayLabel->setText(QString::fromStdString(current_input_value_)); });
    
    connect(keyboard_ui_->btnBackspace, &QPushButton::clicked, [this]() {
        if (!current_input_value_.empty()) {
            current_input_value_.pop_back();
            keyboard_ui_->displayLabel->setText(QString::fromStdString(current_input_value_));
        }
    });
    
    connect(keyboard_ui_->btnClear, &QPushButton::clicked, [this]() {
        current_input_value_.clear();
        keyboard_ui_->displayLabel->setText("");
    });
    
    connect(keyboard_ui_->btnConfirm, &QPushButton::clicked, this, &MainWindow::onKeyboardConfirm);
    connect(keyboard_ui_->btnReturn, &QPushButton::clicked, this, &MainWindow::onKeyboardReturn);
}

void MainWindow::initializeROS()
{
    // 声明参数
    this->declare_parameter("images_topic1", "/camera1/image_raw");
    this->declare_parameter("images_topic2", "/camera2/image_raw");
    this->declare_parameter("images_topic3", "/camera3/image_raw");
    this->declare_parameter("images_topic4", "/camera4/image_raw");

    this->declare_parameter("power_data_topic", "/power_data");
    this->declare_parameter("results_topic", "/results");
    
    // 长度获取逻辑变量
    this->declare_parameter(RUN_MODE, 0);
    this->declare_parameter(TARGET_INDEX, 0);

    // 获取话题名称
    std::array<std::string, NUM_CAMERAS> topic_names = {
        this->get_parameter("images_topic1").as_string(),
        this->get_parameter("images_topic2").as_string(),
        this->get_parameter("images_topic3").as_string(),
        this->get_parameter("images_topic4").as_string()
    };
    
    // 创建QoS配置 - 针对传感器数据优化
    rclcpp::QoS qos(10);
    qos.reliability(rclcpp::ReliabilityPolicy::BestEffort);
    qos.durability(rclcpp::DurabilityPolicy::Volatile);
    qos.history(rclcpp::HistoryPolicy::KeepLast);
    qos.keep_last(1);
    
    // 创建订阅器 - 使用进程内通信优化
    auto callback_group = this->create_callback_group(
        rclcpp::CallbackGroupType::MutuallyExclusive);
    
    rclcpp::SubscriptionOptions sub_options;
    sub_options.callback_group = callback_group;
    
    // 为每个相机创建订阅器
    std::array<std::function<void(sensor_msgs::msg::Image::UniquePtr)>, NUM_CAMERAS> callbacks = {
        [this](sensor_msgs::msg::Image::UniquePtr msg) { this->imageCallback1(std::move(msg)); },
        [this](sensor_msgs::msg::Image::UniquePtr msg) { this->imageCallback2(std::move(msg)); },
        [this](sensor_msgs::msg::Image::UniquePtr msg) { this->imageCallback3(std::move(msg)); },
        [this](sensor_msgs::msg::Image::UniquePtr msg) { this->imageCallback4(std::move(msg)); }
    };
    
    for (int i = 0; i < NUM_CAMERAS; ++i) {
        image_subs_[i] = this->create_subscription<sensor_msgs::msg::Image>(
            topic_names[i], 
            qos,
            callbacks[i],
            sub_options
        );
        
        RCLCPP_INFO(this->get_logger(), "已订阅话题[相机%d]: %s", i+1, topic_names[i].c_str());
    }
    
    // 创建电力数据订阅器
    power_data_sub_ = this->create_subscription<edc_interfaces::msg::PowerDate>(
        this->get_parameter("power_data_topic").as_string(),
        10,
        std::bind(&MainWindow::powerDataCallback, this, std::placeholders::_1)
    );
    
    // 创建识别结果订阅器
    results_sub_ = this->create_subscription<edc_interfaces::msg::Results>(
        this->get_parameter("results_topic").as_string(),
        10,
        std::bind(&MainWindow::resultsCallback, this, std::placeholders::_1)
    );

    RCLCPP_INFO(this->get_logger(), "已订阅话题: /power_data");
    
    // 声明和初始化相机节点名称参数
    this->declare_parameter("camera_node_name", "hik_camera_ros2_driver");
    camera_node_name_ = this->get_parameter("camera_node_name").as_string();
    
    // 创建参数客户端
    camera_param_client_ = std::make_shared<rclcpp::AsyncParametersClient>(
        this->get_node_base_interface(),
        this->get_node_topics_interface(),
        this->get_node_graph_interface(),
        this->get_node_services_interface(),
        camera_node_name_
    );
    
    // 等待参数服务可用
    if (camera_param_client_->wait_for_service(std::chrono::seconds(2))) {
        RCLCPP_INFO(this->get_logger(), "已连接到相机参数服务: %s", camera_node_name_.c_str());
    } else {
        RCLCPP_WARN(this->get_logger(), "无法连接到相机参数服务: %s", camera_node_name_.c_str());
    }
}

void MainWindow::imageCallback1(sensor_msgs::msg::Image::UniquePtr msg){processImageCallback(std::move(msg), 0);}
void MainWindow::imageCallback2(sensor_msgs::msg::Image::UniquePtr msg){processImageCallback(std::move(msg), 1);}
void MainWindow::imageCallback3(sensor_msgs::msg::Image::UniquePtr msg){processImageCallback(std::move(msg), 2);}
void MainWindow::imageCallback4(sensor_msgs::msg::Image::UniquePtr msg){processImageCallback(std::move(msg), 3);}
void MainWindow::onParam1EditClicked(){ showInputKeyboard(0);}
void MainWindow::onParam2EditClicked(){ showInputKeyboard(1);}
void MainWindow::onParam3EditClicked(){ showInputKeyboard(2);}
void MainWindow::onParam4EditClicked(){ showInputKeyboard(3);}
void MainWindow::onParam5EditClicked(){ showInputKeyboard(4);}

void MainWindow::processImageCallback(sensor_msgs::msg::Image::UniquePtr msg, int camera_index)
{
    if (camera_index < 0 || camera_index >= NUM_CAMERAS) {
        return;
    }
    
    auto start_time = std::chrono::steady_clock::now();
    
    // 检查时间戳，抛弃旧数据
    if ((rclcpp::Time(msg->header.stamp) - this->now()).seconds() > 0.1) {
        return;
    }
    
    try {
        cv_bridge::CvImagePtr cv_ptr;
        cv::Mat color_image;
        
        // 检查图像编码格式
        if (msg->encoding == "bayer_rggb8" || msg->encoding == "BayerRG8") {
            // 先转换为单通道8位图像
            cv_ptr = cv_bridge::toCvCopy(*msg, sensor_msgs::image_encodings::MONO8);
            
            // 使用OpenCV进行Bayer去马赛克处理
            cv::cvtColor(cv_ptr->image, color_image, cv::COLOR_BayerRG2BGR);
        }
        else if (msg->encoding == "bayer_bggr8" || msg->encoding == "BayerBG8") {
            cv_ptr = cv_bridge::toCvCopy(*msg, sensor_msgs::image_encodings::MONO8);
            cv::cvtColor(cv_ptr->image, color_image, cv::COLOR_BayerBG2BGR);
        }
        else if (msg->encoding == "bayer_grbg8" || msg->encoding == "BayerGR8") {
            cv_ptr = cv_bridge::toCvCopy(*msg, sensor_msgs::image_encodings::MONO8);
            cv::cvtColor(cv_ptr->image, color_image, cv::COLOR_BayerGR2BGR);
        }
        else if (msg->encoding == "bayer_gbrg8" || msg->encoding == "BayerGB8") {
            cv_ptr = cv_bridge::toCvCopy(*msg, sensor_msgs::image_encodings::MONO8);
            cv::cvtColor(cv_ptr->image, color_image, cv::COLOR_BayerGB2BGR);
        }
        else {
            // 其他格式直接转换为BGR8
            cv_ptr = cv_bridge::toCvCopy(*msg, "bgr8");
            color_image = cv_ptr->image;
        }
        
        // 使用对应相机的互斥锁保护帧缓存
        {
            std::lock_guard<std::mutex> lock(camera_data_[camera_index].mutex);
            // 移动语义，避免深拷贝
            camera_data_[camera_index].frame = std::move(color_image);
            camera_data_[camera_index].new_frame_available = true;
            camera_data_[camera_index].last_frame_time = start_time;
        }
        
        // 更新帧计数
        camera_data_[camera_index].frame_count++;
        
        // 计算处理时间
        auto end_time = std::chrono::steady_clock::now();
        auto process_time = std::chrono::duration_cast<std::chrono::microseconds>(
            end_time - start_time).count() / 1000.0;
        
        // 仅为第一个相机更新处理时间显示
        if (camera_index == 0) {
            QMetaObject::invokeMethod(this, [this, process_time]() {
                ui_->processTimeValue->setText(QString::number(process_time, 'f', 1) + "ms");
            }, Qt::QueuedConnection);
        }
        
    } catch (const cv_bridge::Exception& e) {
        RCLCPP_ERROR(this->get_logger(), "相机%d cv_bridge异常: %s", camera_index + 1, e.what());
    } catch (const std::exception& e) {
        RCLCPP_ERROR(this->get_logger(), "相机%d 图像回调异常: %s", camera_index + 1, e.what());
    }
}

void MainWindow::updateDisplay()
{
    // 更新每个相机的显示
    for (int i = 0; i < NUM_CAMERAS; ++i) {
        std::lock_guard<std::mutex> lock(camera_data_[i].mutex);
        
        if (!camera_data_[i].new_frame_available || camera_data_[i].frame.empty()) {
            continue;
        }
        
        // 显示图像到对应的标签
        displayImage(camera_data_[i].frame, video_labels_[i]);
        
        // 对不同相机应用不同的处理（示例）
        switch(i) {
            case 0:
                // 相机1：显示原始图像（已经在上面完成）
                break;
            case 1:
                // 相机2：可以添加处理画面逻辑
                // 例如：应用滤波器、调整对比度等
                break;
            case 2:
                // 相机3：可以添加边缘检测
                // cv::Mat edges;
                // cv::Canny(camera_data_[i].frame, edges, ui_->thresholdSlider->value(), 
                //           ui_->thresholdSlider->value() * 2);
                // cv::cvtColor(edges, edges, cv::COLOR_GRAY2BGR);
                // displayImage(edges, video_labels_[i]);
                break;
            case 3:
                // 相机4：可以添加测量结果可视化
                break;
        }
        
        camera_data_[i].new_frame_available = false;
    }
}

void MainWindow::displayImage(const cv::Mat& image, QLabel* label)
{
    if (image.empty() || !label) {
        return;
    }
    
    try {
        // 获取标签大小
        QSize label_size = label->size();
        
        // 计算缩放比例以适应标签
        double scale_x = static_cast<double>(label_size.width()) / image.cols;
        double scale_y = static_cast<double>(label_size.height()) / image.rows;
        double scale = std::min(scale_x, scale_y);
        
        // 缩放图像
        cv::Mat scaled_image;
        if (scale < 1.0) {
            cv::resize(image, scaled_image, cv::Size(), scale, scale, cv::INTER_AREA);
        } else {
            scaled_image = image;
        }
        
        // 转换为QImage并显示
        QImage qimg(scaled_image.data, scaled_image.cols, scaled_image.rows,
                    scaled_image.step, QImage::Format_BGR888);
        label->setPixmap(QPixmap::fromImage(qimg.rgbSwapped()));
        
    } catch (const std::exception& e) {
        RCLCPP_ERROR(this->get_logger(), "显示图像异常: %s", e.what());
    }
}

void MainWindow::calculateFPS()
{
    auto current_time = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(
        current_time - fps_last_time_).count();
    
    if (duration > 0) {
        // 计算每个相机的FPS
        for (int i = 0; i < NUM_CAMERAS; ++i) {
            std::lock_guard<std::mutex> lock(camera_data_[i].mutex);
            camera_data_[i].fps = static_cast<double>(camera_data_[i].frame_count) / duration;
            camera_data_[i].frame_count = 0;
        }
        
        // 显示第一个相机的FPS作为主FPS
        ui_->fpsValue->setText(QString::number(camera_data_[0].fps, 'f', 1) + " FPS");
        
        // 可选：在状态栏或其他地方显示所有相机的FPS
        // QString fps_text = QString("FPS: ");
        // for (int i = 0; i < NUM_CAMERAS; ++i) {
        //     fps_text += QString("C%1: %2 ").arg(i+1).arg(camera_data_[i].fps, 0, 'f', 1);
        // }
        // ui_->statusBar->showMessage(fps_text);
        
        fps_last_time_ = current_time;
    }
}

void MainWindow::powerDataCallback(const edc_interfaces::msg::PowerDate::SharedPtr msg)
{
    // 在Qt线程中更新UI
    QMetaObject::invokeMethod(this, [this, msg]() {
        // 更新电流显示
        ui_->realtimeCurrentValue->setText(QString::number(msg->realtime_current_value, 'f', 2) + "A");
        ui_->maxCurrentValue->setText(QString::number(msg->max_current_value, 'f', 2) + "A");
        // 更新电压显示
        ui_->voltageValue->setText(QString::number(msg->voltage_value, 'f', 1) + "V");
        // 更新功率显示
        ui_->realtimePowerValue->setText(QString::number(msg->realtime_power_value, 'f', 1) + "W");
        ui_->maxPowerValue->setText(QString::number(msg->max_power_value, 'f', 1) + "W");
    }, Qt::QueuedConnection);
    
    RCLCPP_DEBUG(this->get_logger(), 
            "电力数据: 实时电流=%.2fA,，最大电流=%.2fA，电压=%.1fV，实时功率=%.1fW，最大功率=%.1fW",
                msg->realtime_current_value, 
                msg->max_current_value, 
                msg->voltage_value,
                msg->realtime_power_value,
                msg->max_power_value
            );
}


void MainWindow::resultsCallback(const edc_interfaces::msg::Results::SharedPtr msg)
{
    try
    {
        edc_interfaces::msg::Results results = *msg;
        int run_mode = this->get_parameter(RUN_MODE).as_int();
        float length_d,length_x;
        if (run_mode == 0){
            // 模式为 0 时 选择 x 最小的 目标
            // first 为 d ; second 为x 
            // 升序排序
            std::sort(results.info.begin(), results.info.begin() + results.size, 
            [](edc_interfaces::msg::Pair a, edc_interfaces::msg::Pair b) {
                return a.second < b.second;
            });
            length_d = results.info[0].first;
            length_x = results.info[0].second;
    
        }else{
            // 模式不为 0 时 选择指定序号的目标 TARGET_INDEX
            int index_ = this->get_parameter(TARGET_INDEX).as_int();
            if (index_ > results.size - 1){
                length_d = -1;
                length_x = -1;
            }else{
                length_d = results.info[index_].first;
                length_x = results.info[index_].second;
            }
        }
    
        QMetaObject::invokeMethod(this, [this, length_d,length_x]() {
            // 更新距离显示
            ui_->distanceValue->setText(QString::number(length_d, 'f', 2) + "mm");
            // 更新边长显示
            ui_->sizeValue->setText(QString::number(length_x, 'f', 1) + "mm");
        }, Qt::QueuedConnection);
    }
    catch(const std::exception& e)
    {
        RCLCPP_ERROR(this->get_logger(),"解析 识别结果消息错误: %s",e.what());
    }
}

void MainWindow::loadParameterConfig()
{
    try {
        // 声明参数 - 使用integer_array类型，并添加init参数
        this->declare_parameter("parameters.parameter1.display_name", "");
        this->declare_parameter("parameters.parameter1.param_path", "");
        this->declare_parameter("parameters.parameter1.range", std::vector<int64_t>{});
        this->declare_parameter("parameters.parameter1.init", 0);
        
        this->declare_parameter("parameters.parameter2.display_name", "");
        this->declare_parameter("parameters.parameter2.param_path", "");
        this->declare_parameter("parameters.parameter2.range", std::vector<int64_t>{});
        this->declare_parameter("parameters.parameter2.init", 0);
        
        this->declare_parameter("parameters.parameter3.display_name", "");
        this->declare_parameter("parameters.parameter3.param_path", "");
        this->declare_parameter("parameters.parameter3.range", std::vector<int64_t>{});
        this->declare_parameter("parameters.parameter3.init", 0);
        
        this->declare_parameter("parameters.parameter4.display_name", "");
        this->declare_parameter("parameters.parameter4.param_path", "");
        this->declare_parameter("parameters.parameter4.range", std::vector<int64_t>{});
        this->declare_parameter("parameters.parameter4.init", 0);
        
        this->declare_parameter("parameters.parameter5.display_name", "");
        this->declare_parameter("parameters.parameter5.param_path", "");
        this->declare_parameter("parameters.parameter5.range", std::vector<int64_t>{});
        this->declare_parameter("parameters.parameter5.init", 0);
        
        // 从ROS2参数服务器读取参数配置
        for (int i = 1; i <= 5; ++i) {
            std::string param_prefix = "parameters.parameter" + std::to_string(i);
            
            std::string display_name = this->get_parameter(param_prefix + ".display_name").as_string();
            std::string param_path = this->get_parameter(param_prefix + ".param_path").as_string();
            
            // 读取integer_array并转换为double vector
            std::vector<double> range;
            auto int_range = this->get_parameter(param_prefix + ".range").as_integer_array();
            for (auto val : int_range) {
                range.push_back(static_cast<double>(val));
            }
            
            if (!display_name.empty() && !param_path.empty()) {
                ParameterConfig pc;
                pc.key = "parameter" + std::to_string(i);
                pc.display_name = display_name;
                pc.param_path = param_path;
                pc.range = range;
                
                parameter_configs_.push_back(pc);
            }
        }
        
        // 更新UI显示参数名称
        for (size_t i = 0; i < parameter_configs_.size() && i < 5; ++i) {
            param_labels_[i]->setText(QString::fromStdString(parameter_configs_[i].display_name));
        }
        
        // 创建参数客户端
        std::set<std::string> node_names;
        for (const auto& pc : parameter_configs_) {
            // 解析节点名称
            std::string node_name;
            std::string param_name = pc.param_path;

            size_t pos = pc.param_path.find('/');
            if (pos != std::string::npos) {
                node_name = pc.param_path.substr(0, pos);
                param_name = pc.param_path.substr(pos + 1);
            }else{
                node_name = SELF_NODE_NAME ;
                this->declare_parameter(param_name, 0); // 由自身声明并管理变量
            }

            if (!node_name.empty()) {
                node_names.insert(node_name);
            }
        }
        
        // 为每个唯一的节点创建参数客户端
        for (const auto& node_name : node_names) {
            if (param_clients_.find(node_name) == param_clients_.end()) {
                auto client = std::make_shared<rclcpp::AsyncParametersClient>(
                    this->get_node_base_interface(),
                    this->get_node_topics_interface(),
                    this->get_node_graph_interface(),
                    this->get_node_services_interface(),
                    node_name
                );
                param_clients_[node_name] = client;
            }
        }
        
    } catch (const std::exception& e) {
        RCLCPP_ERROR(this->get_logger(), "加载参数配置失败: %s", e.what());
    }
}

void MainWindow::updateParameters()
{
    for (size_t i = 0; i < parameter_configs_.size() && i < 5; ++i) {
        const auto& pc = parameter_configs_[i];
        
        // 解析节点名称和参数名称
        std::string node_name;
        std::string param_name = pc.param_path;

        size_t pos = pc.param_path.find('/');
        if (pos != std::string::npos) {
            node_name = pc.param_path.substr(0, pos);
            param_name = pc.param_path.substr(pos + 1);
        }else{
            node_name = SELF_NODE_NAME ;
        }
        
        
        auto client_it = param_clients_.find(node_name);
        if (client_it != param_clients_.end() && client_it->second) {
            // 异步获取参数
            auto future = client_it->second->get_parameters({param_name});
            
            // 使用非阻塞方式检查结果
            if (future.wait_for(std::chrono::milliseconds(10)) == std::future_status::ready) {
                auto results = future.get();
                if (!results.empty()) {
                    // 根据参数类型显示
                    if (results[0].get_type() == rclcpp::ParameterType::PARAMETER_DOUBLE) {
                        param_values_[i]->setText(QString::number(results[0].as_double(), 'f', 1));
                    } else if (results[0].get_type() == rclcpp::ParameterType::PARAMETER_INTEGER) {
                        param_values_[i]->setText(QString::number(results[0].as_int()));
                    }
                }
            }
        }
    }
    // 获取运行模式 和 目标序号
    int run_mode = -1;
    run_mode = this->get_parameter(RUN_MODE).as_int();
    if (run_mode == 0){ // 默认选择最短边长 模式
        ui_->statusValue->setText("最小边长模式");
        ui_->statusValue->setStyleSheet("color: #00ff88;");
    }

    if (run_mode != 0){ // 如果不是默认选择最短边模式，则为编号选择模式
        int index_ = this->get_parameter(TARGET_INDEX).as_int();
        ui_->statusValue->setText("选择编号: " + QString::number(index_));
        ui_->statusValue->setStyleSheet("color: #00ff88;");
    }
}

void MainWindow::showInputKeyboard(int paramIndex)
{
    RCLCPP_INFO(this->get_logger(), "showInputKeyboard called with index: %d", paramIndex);
    
    if (paramIndex < 0 || paramIndex >= static_cast<int>(parameter_configs_.size())) {
        RCLCPP_WARN(this->get_logger(), "参数索引 %d 超出范围，参数配置数量: %zu", 
                    paramIndex, parameter_configs_.size());
        return;
    }
    
    current_editing_param_index_ = paramIndex;
    current_input_value_.clear();
    
    // 显示参数名称和范围
    const auto& pc = parameter_configs_[paramIndex];
    
    // 设置窗口标题显示参数信息
    QString title = QString::fromStdString(pc.display_name);
    if (pc.range.size() >= 2) {
        title += QString(" (范围: %1 - %2)")
            .arg(pc.range[0])
            .arg(pc.range[1]);
    }
    input_keyboard_widget_->setWindowTitle(title);
    
    keyboard_ui_->displayLabel->setText("");
    
    // 居中显示键盘窗口
    int x = (this->width() - input_keyboard_widget_->width()) / 2;
    int y = (this->height() - input_keyboard_widget_->height()) / 2;
    input_keyboard_widget_->move(x, y);
    input_keyboard_widget_->show();
    input_keyboard_widget_->raise();
    input_keyboard_widget_->activateWindow();
    
    RCLCPP_INFO(this->get_logger(), "输入键盘窗口已显示，位置: (%d, %d)", x, y);
}

void MainWindow::onKeyboardConfirm()
{
    if (current_editing_param_index_ < 0 || 
        current_editing_param_index_ >= static_cast<int>(parameter_configs_.size())) {
        return;
    }
    
    try {
        int value = std::stoi(current_input_value_);
        updateParameterValue(current_editing_param_index_, value);
        input_keyboard_widget_->hide();
        current_editing_param_index_ = -1;
    } catch (const std::exception& e) {
        RCLCPP_ERROR(this->get_logger(), "输入值无效: %s", e.what());
    }
}

void MainWindow::onKeyboardReturn()
{
    input_keyboard_widget_->hide();
    current_editing_param_index_ = -1;
}

void MainWindow::updateParameterValue(int paramIndex, int value)
{
    if (paramIndex < 0 || paramIndex >= static_cast<int>(parameter_configs_.size())) {
        return;
    }
    
    const auto& pc = parameter_configs_[paramIndex];
    
    // 检查范围
    if (pc.range.size() >= 2) {
        if (value < pc.range[0] || value > pc.range[1]) {
            RCLCPP_WARN(this->get_logger(), "参数值超出范围: %d [%f, %f]", 
                        value, pc.range[0], pc.range[1]);
            return;
        }
    }
    
    // 解析节点名称和参数名称
    std::string node_name;
    std::string param_name = pc.param_path;

    size_t pos = pc.param_path.find('/');
    if (pos != std::string::npos) {
        node_name = pc.param_path.substr(0, pos);
        param_name = pc.param_path.substr(pos + 1);
    }else{
        node_name = SELF_NODE_NAME ;
    }

    
    auto client_it = param_clients_.find(node_name);
    if (client_it != param_clients_.end() && client_it->second) {
        // 创建参数
        rclcpp::Parameter param;
        if (param_name == "exposure_time"){
            param = rclcpp::Parameter(param_name, value);
        }
        else
        param = rclcpp::Parameter(param_name, double(value));
        
        
        // 异步设置参数
        auto future = client_it->second->set_parameters({param});
        
        // 等待结果
        if (future.wait_for(std::chrono::seconds(1)) == std::future_status::ready) {
            auto results = future.get();
            if (!results.empty() && results[0].successful) {
                RCLCPP_INFO(this->get_logger(), "成功设置参数 %s = %d", 
                            pc.param_path.c_str(), value);
                // 立即更新显示
                param_values_[paramIndex]->setText(QString::number(value));
            } else {
                RCLCPP_ERROR(this->get_logger(), "设置参数失败: %s, %s results: %d %d", 
                pc.param_path.c_str(), param_name.c_str(),
                !results.empty() , results[0].successful
                );
            }
        } else {
            RCLCPP_ERROR(this->get_logger(), "设置参数超时: %s", pc.param_path.c_str());
        }
    }
}


void MainWindow::updateSelfParameterValue(std::string param, int value){
    try {
        // 直接设置参数
        auto result = this->set_parameter(rclcpp::Parameter(param, value));
        if (result.successful) {
            RCLCPP_INFO(this->get_logger(), "成功设置参数 %s = %d", 
                        param.c_str(), value);
        } else {
            RCLCPP_ERROR(this->get_logger(), "设置参数失败: %s, 原因: %s", 
                         param.c_str(), result.reason.c_str());
        }
    } catch (const std::exception& e) {
        RCLCPP_ERROR(this->get_logger(), "设置参数异常: %s", e.what());
    }
}

} // namespace vision_measurement_gui
