#include <QApplication>
#include <QMetaObject>
#include <thread>
#include <memory>
#include <atomic>
#include <mutex>
#include <condition_variable>
#include "rclcpp_components/register_node_macro.hpp"
#include "vision_measurement_gui/main_window_class.hpp"

namespace vision_measurement_gui {

// 组件包装类
class VisionMeasurementGuiComponent : public rclcpp::Node {
public:
    explicit VisionMeasurementGuiComponent(const rclcpp::NodeOptions & options)
        : Node("vision_measurement_gui_node", options),
          app_initialized_(false)
    {
        // 创建一个线程来运行Qt应用和主窗口
        gui_thread_ = std::thread([this, options]() {
            // 在GUI线程中创建QApplication
            int argc = 1;
            char app_name[] = "vision_measurement_gui";
            char* argv[] = {app_name, nullptr};
            
            QApplication app(argc, argv);
            
            // 创建主窗口
            try {
                auto main_window = std::make_shared<MainWindow>(options);
                main_window->show();
                
                // 通知主线程Qt已初始化
                {
                    std::lock_guard<std::mutex> lock(mutex_);
                    main_window_ = main_window;
                    app_initialized_ = true;
                }
                cv_.notify_one();
                
                RCLCPP_INFO(this->get_logger(), "Vision Measurement GUI started successfully");
                
                // 运行Qt事件循环（这会阻塞直到应用程序退出）
                app.exec();
                
            } catch (const std::exception& e) {
                RCLCPP_ERROR(this->get_logger(), "Failed to create main window: %s", e.what());
                app_initialized_ = true;
                cv_.notify_one();
            }
        });
        
        // 等待Qt初始化完成
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this] { return app_initialized_.load(); });
        
        // 如果主窗口创建成功，启动ROS执行器
        if (main_window_) {
            // 创建一个单独的执行器来处理主窗口的ROS回调
            executor_ = std::make_shared<rclcpp::executors::SingleThreadedExecutor>();
            executor_->add_node(main_window_);
            
            main_window_->loadParameterConfig();
            // 在单独的线程中运行ROS执行器
            ros_thread_ = std::thread([this]() {
                executor_->spin();
            });
        }
    }
    
    ~VisionMeasurementGuiComponent() {
        // 停止ROS执行器
        if (executor_) {
            executor_->cancel();
        }
        if (ros_thread_.joinable()) {
            ros_thread_.join();
        }
        
        // 退出Qt应用
        if (main_window_) {
            QMetaObject::invokeMethod(qApp, "quit", Qt::QueuedConnection);
        }
        
        // 等待GUI线程结束
        if (gui_thread_.joinable()) {
            gui_thread_.join();
        }
    }

private:
    std::shared_ptr<MainWindow> main_window_;
    std::shared_ptr<rclcpp::executors::SingleThreadedExecutor> executor_;
    std::thread gui_thread_;
    std::thread ros_thread_;
    std::atomic<bool> app_initialized_;
    std::mutex mutex_;
    std::condition_variable cv_;
};

} // namespace vision_measurement_gui

// 注册组件
RCLCPP_COMPONENTS_REGISTER_NODE(vision_measurement_gui::VisionMeasurementGuiComponent)
