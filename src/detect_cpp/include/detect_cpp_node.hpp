// ros2
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <image_transport/image_transport.hpp>
#include <image_transport/publisher.hpp>
#include <image_transport/subscriber_filter.hpp>
#include <memory>
#include <rcl_interfaces/msg/set_parameters_result.hpp>
#include <rclcpp/publisher.hpp>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/camera_info.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>
//project
#include "detect.hpp"
//interfaces - ensure these are included properly
#include <edc_interfaces/msg/results.hpp>
#include <edc_interfaces/msg/pair.hpp>

namespace detect_cpp
{

class DetectNode : public rclcpp::Node {

public:

    explicit DetectNode(const rclcpp::NodeOptions & options);

private:
    void imageCallback(const sensor_msgs::msg::Image::ConstSharedPtr img_msg);
  
    void init_parameter();
    void update_parameter();

    image_transport::Publisher image_pub_;
    image_transport::Publisher debug_canny_pub_;
    image_transport::Publisher debug_warp_pub_;

    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr img_sub_;
    rclcpp::Subscription<sensor_msgs::msg::CameraInfo>::SharedPtr cam_info_sub_;

    rclcpp::Publisher<edc_interfaces::msg::Results>::SharedPtr date_pub_;

    rclcpp::node_interfaces::OnSetParametersCallbackHandle::SharedPtr params_callback_handle_;
    rcl_interfaces::msg::SetParametersResult dynamicParametersCallback(const std::vector<rclcpp::Parameter> & parameters);

    std::shared_ptr<Detect> detect;
    
};

}
