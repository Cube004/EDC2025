#include "detect_cpp_node.hpp"
#include <edc_interfaces/msg/detail/pair__struct.hpp>
#include <image_transport/image_transport.hpp>
#include <memory>
#include <opencv2/core/types.hpp>


namespace detect_cpp
{

DetectNode::DetectNode(const rclcpp::NodeOptions & options) : Node("detect_cpp_node", options)
{
    RCLCPP_INFO(this->get_logger(), "Starting DetectNode!");

    // 初始化图像订阅方
    img_sub_ = this->create_subscription<sensor_msgs::msg::Image>(
      "image_raw", rclcpp::SensorDataQoS(),
      std::bind(&DetectNode::imageCallback, this,
                std::placeholders::_1));


    //获得相机内参
    cam_info_sub_ = this->create_subscription<sensor_msgs::msg::CameraInfo>(
        "camera_info", rclcpp::SensorDataQoS(),
        [this](sensor_msgs::msg::CameraInfo::SharedPtr camera_info) {
            
            cv::Mat camera_matrix_;
            cv::Mat distortion_coefficients_;
            int camera_width,camera_height;


            camera_matrix_ = cv::Mat(3, 3, CV_64F, const_cast<double *>(camera_info->k.data())).clone();
            distortion_coefficients_ = cv::Mat(1, 5, CV_64F, const_cast<double *>(camera_info->d.data())).clone();
            
            // 获取相机的长宽（分辨率）
            camera_width = camera_info->width;   // 图像宽度（像素）
            camera_height = camera_info->height;  // 图像高度（像素）
           
            // 构造识别类
            RCLCPP_INFO(this->get_logger(),"start init Detect!");
            detect = std::make_shared<Detect>(camera_matrix_, distortion_coefficients_, camera_width, camera_height);
            init_parameter();
            RCLCPP_INFO(this->get_logger(),"init Detect sucessful!");


            // 销毁订阅话题
            cam_info_sub_.reset();
    });

    image_pub_ = image_transport::create_publisher(this, "debug_img");
    debug_canny_pub_ = image_transport::create_publisher(this, "debug_img_canny");
    debug_warp_pub_ = image_transport::create_publisher(this, "debug_img_warp");
    date_pub_  = create_publisher<edc_interfaces::msg::Results>("results", 10);

    params_callback_handle_ = this->add_on_set_parameters_callback(
        std::bind(&DetectNode::dynamicParametersCallback, this, std::placeholders::_1));
}


void DetectNode::imageCallback(const sensor_msgs::msg::Image::ConstSharedPtr img_msg){
    if(detect == nullptr)   return;
    else {
        update_parameter();
    }


    auto img = cv_bridge::toCvShare(img_msg, "bgr8")->image;

    auto result = detect->detect(img);
    
    if(result.size() > 0){
        edc_interfaces::msg::Results date;
        date.size = result.size();
        std::vector<edc_interfaces::msg::Pair> pairs(result.size());
        for(int i = 0; i < result.size(); ++i){
            pairs[i].first = result[i].first;
            pairs[i].second = result[i].second;
        }

        date.info = pairs;
        date_pub_->publish(date);
    }

  


    image_pub_.publish(cv_bridge::CvImage(img_msg->header, "bgr8", img).toImageMsg());
    debug_canny_pub_.publish(cv_bridge::CvImage(img_msg->header, "mono8", detect->canny_img).toImageMsg());

    if(detect->hasImg){
        debug_warp_pub_.publish(cv_bridge::CvImage(img_msg->header, "bgr8", detect->warp_img).toImageMsg());
    }
    
    



    double latency = (this->now() - img_msg->header.stamp).seconds();
    RCLCPP_INFO(this->get_logger(),"latency: %f ms", latency*1000);
}


void DetectNode::init_parameter(){

    // 初始化参数
    detect->parameter->Canny_threshold1 = declare_parameter("Canny_threshold1", 25.);
    detect->parameter->Canny_threshold2 = declare_parameter("Canny_threshold2", 75.);
    detect->parameter->errors = declare_parameter("errors", 2.);
    detect->parameter->brightness_threshold = declare_parameter("brightness_threshold", 130);
    detect->parameter->edge_width = declare_parameter("edge_width", 5);
    detect->parameter->parallelThreshold = declare_parameter("parallelThreshold", 0.1);
    detect->parameter->aspectRatioThreshold = declare_parameter("aspectRatioThreshold", 2.);
    detect->parameter->LONG = declare_parameter("paper_LONG", 250.);
    detect->parameter->SHORT = declare_parameter("paper_SHORT", 161.);
    detect->parameter->border_canny = declare_parameter("border_canny", false);
    detect->parameter->imgWarp = declare_parameter("imgWarp", false);
    detect->parameter->isExert = declare_parameter("isExert", false);
    detect->parameter->dx = declare_parameter("dx", 15);
    detect->parameter->isNumber = declare_parameter("isNumber", false);

}

void DetectNode::update_parameter(){
  
    detect->parameter->Canny_threshold1 = detect->parameter_buff->Canny_threshold1;
    detect->parameter->Canny_threshold2 = detect->parameter_buff->Canny_threshold2;
    detect->parameter->errors = detect->parameter_buff->errors;
    detect->parameter->brightness_threshold = detect->parameter_buff->brightness_threshold;
    detect->parameter->edge_width = detect->parameter_buff->edge_width;
    detect->parameter->parallelThreshold = detect->parameter_buff->parallelThreshold;
    detect->parameter->aspectRatioThreshold = detect->parameter_buff->aspectRatioThreshold;
    detect->parameter->LONG = detect->parameter_buff->LONG;
    detect->parameter->SHORT = detect->parameter_buff->SHORT;
    detect->parameter->border_canny = detect->parameter_buff->border_canny;
    detect->parameter->imgWarp = detect->parameter_buff->imgWarp;
    detect->parameter->isExert = detect->parameter_buff->isExert;
    detect->parameter->isNumber = detect->parameter_buff->isNumber;
    detect->parameter->dx = detect->parameter_buff->dx;
}

rcl_interfaces::msg::SetParametersResult DetectNode::dynamicParametersCallback(
    const std::vector<rclcpp::Parameter> & parameters)
{
    rcl_interfaces::msg::SetParametersResult result;
    result.successful = true;

    for (const auto & param : parameters) {
      const auto & type = param.get_type();
      const auto & name = param.get_name();

      if (type == rclcpp::ParameterType::PARAMETER_DOUBLE) {
        if (name == "Canny_threshold1") {
          detect->parameter_buff->Canny_threshold1 = param.as_double();
        } 
        else if(name == "Canny_threshold2") {
          detect->parameter_buff->Canny_threshold2 = param.as_double();
        }
        else if(name == "errors") {
          detect->parameter_buff->errors = param.as_double();
        }
        else if(name == "parallelThreshold") {
          detect->parameter_buff->parallelThreshold = param.as_double();
        }
        else if(name == "aspectRatioThreshold") {
          detect->parameter_buff->aspectRatioThreshold = param.as_double();
        }
        else if(name == "paper_LONG") {
          detect->parameter_buff->LONG = param.as_double();
        }
        else if(name == "paper_SHORT") {
          detect->parameter_buff->SHORT = param.as_double();
        }
        else {
          result.successful = false;
          result.reason = "Unknown double parameter: " + name;
          continue;
        }
      } 
      else if (type == rclcpp::ParameterType::PARAMETER_INTEGER) {
        if (name == "brightness_threshold") {
          detect->parameter_buff->brightness_threshold = param.as_int();
        } 
        else if(name == "edge_width") {
          detect->parameter_buff->edge_width = param.as_int();
        }
        else if(name == "dx") {
          detect->parameter_buff->dx = param.as_int();
        }
        else {
          result.successful = false;
          result.reason = "Unknown integer parameter: " + name;
          continue;
        }
      } 
      else if (type == rclcpp::ParameterType::PARAMETER_BOOL) {
        if (name == "border_canny") {
          detect->parameter_buff->border_canny = param.as_bool();
        } 
        else if(name == "imgWarp") {
          detect->parameter_buff->imgWarp = param.as_bool();
        }
        else if(name == "isExert") {
          detect->parameter_buff->isExert = param.as_bool();
        }
        else if(name == "isNumber") {
          detect->parameter_buff->isNumber = param.as_bool();
        }
        else {
          result.successful = false;
          result.reason = "Unknown boolean parameter: " + name;
          continue;
        }
      }
      else {
        result.successful = false;
        result.reason = "Unsupported parameter type for: " + name;
        continue;
      }
    }

    return result;
}

}
#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(detect_cpp::DetectNode);
