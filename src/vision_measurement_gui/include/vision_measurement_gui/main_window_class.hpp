#ifndef VISION_MEASUREMENT_GUI__MAIN_WINDOW_CLASS_HPP_
#define VISION_MEASUREMENT_GUI__MAIN_WINDOW_CLASS_HPP_

#include <QMainWindow>
#include <QImage>
#include <QPixmap>
#include <QTimer>
#include <QLabel>
#include <QPushButton>
#include <memory>
#include <chrono>
#include <mutex>

// ROS2
#include <rclcpp/rclcpp.hpp>
#include <rclcpp/parameter_client.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>

#include "edc_interfaces/msg/power_date.hpp"
#include "edc_interfaces/msg/results.hpp"
#include "edc_interfaces/msg/pair.hpp"

// OpenCV
#include <opencv2/opencv.hpp>

// 前向声明
namespace Ui {
    class MainWindow;
    class InputKeyboard;
}

class QWidget;

namespace vision_measurement_gui {

class MainWindow : public QMainWindow, public rclcpp::Node
{
    Q_OBJECT

public:
    explicit MainWindow(const rclcpp::NodeOptions & options = rclcpp::NodeOptions());
    ~MainWindow();
    void loadParameterConfig();  // 加载参数配置

private slots:
    void updateDisplay();
    void calculateFPS();
    void updateParameters();  // 新增：定期更新参数显示
    
    // 参数编辑按钮点击槽函数
    void onParam1EditClicked();
    void onParam2EditClicked();
    void onParam3EditClicked();
    void onParam4EditClicked();
    void onParam5EditClicked();
    
    // 键盘输入处理
    void onKeyboardConfirm();
    void onKeyboardReturn();

private:
    void setupConnections();
    void initializeUI();
    void initializeROS();
    void showInputKeyboard(int paramIndex);  // 显示输入键盘
    void updateParameterValue(int paramIndex, int value);  // 更新参数值
    void updateSelfParameterValue(std::string param, int value); // 更新自身的参数值
    
    // ROS2 回调函数 - 使用进程内零拷贝优化
    void imageCallback1(sensor_msgs::msg::Image::UniquePtr msg);
    void imageCallback2(sensor_msgs::msg::Image::UniquePtr msg);
    void imageCallback3(sensor_msgs::msg::Image::UniquePtr msg);
    void imageCallback4(sensor_msgs::msg::Image::UniquePtr msg);
    
    // 通用图像回调处理
    void processImageCallback(sensor_msgs::msg::Image::UniquePtr msg, int camera_index);
    
    // 电力数据回调
    void powerDataCallback(const edc_interfaces::msg::PowerDate::SharedPtr msg);

    // 识别结果回调
    void resultsCallback(const edc_interfaces::msg::Results::SharedPtr msg);
    
    // 图像显示函数
    void displayImage(const cv::Mat& image, QLabel* label);
    
private:
    std::unique_ptr<Ui::MainWindow> ui_;
    
    // ROS2 订阅器 - 使用进程内通信（四个相机）
    std::vector<rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr> image_subs_;
    
    // 订阅器
    rclcpp::Subscription<edc_interfaces::msg::PowerDate>::SharedPtr power_data_sub_;
    rclcpp::Subscription<edc_interfaces::msg::Results>::SharedPtr results_sub_;
    
    // 图像缓存结构
    struct CameraData {
        cv::Mat frame;
        std::mutex mutex;
        bool new_frame_available;
        int frame_count;
        double fps;
        std::chrono::steady_clock::time_point last_frame_time;
        
        CameraData() : new_frame_available(false), frame_count(0), fps(0.0) {}
    };
    
    // 四个相机的数据
    static constexpr int NUM_CAMERAS = 4;
    std::array<CameraData, NUM_CAMERAS> camera_data_;
    
    // 对应的QLabel指针数组
    std::array<QLabel*, NUM_CAMERAS> video_labels_;
    
    // 性能监控
    std::chrono::steady_clock::time_point fps_last_time_;
    
    // Qt定时器
    QTimer* display_timer_;
    QTimer* fps_timer_;
    
    // ROS2 参数客户端
    std::shared_ptr<rclcpp::AsyncParametersClient> camera_param_client_;
    std::string camera_node_name_;
    
    // 参数更新定时器
    QTimer* param_update_timer_;
    
    // 参数配置结构
    struct ParameterConfig {
        std::string key;
        std::string display_name;
        std::string param_path;
        std::vector<double> range;
    };
    
    // 参数配置列表
    std::vector<ParameterConfig> parameter_configs_;
    
    // 参数标签和按钮数组
    std::array<QLabel*, 5> param_labels_;
    std::array<QLabel*, 5> param_values_;
    std::array<QPushButton*, 5> param_edit_buttons_;
    
    // 输入键盘相关
    QWidget* input_keyboard_widget_;
    std::unique_ptr<Ui::InputKeyboard> keyboard_ui_;
    int current_editing_param_index_;
    std::string current_input_value_;
    
    // 通用参数客户端（用于读取其他节点的参数）
    std::map<std::string, std::shared_ptr<rclcpp::AsyncParametersClient>> param_clients_;
    std::shared_ptr<rclcpp::AsyncParametersClient> self_node_clients_;
    // 识别结果
    edc_interfaces::msg::Results results;
};

} // namespace vision_measurement_gui

#endif // VISION_MEASUREMENT_GUI__MAIN_WINDOW_CLASS_HPP_
