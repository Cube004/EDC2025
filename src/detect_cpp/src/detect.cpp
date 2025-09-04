#include "detect.hpp"
#include <complex>
#include <cstdio>
#include <iostream>
#include <memory>
#include <opencv2/calib3d.hpp>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/operations.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <string>
#include <utility>
#include <vector>

/**
    @brief 识别并返回题目要求的目标物
    @param image [IN] 原图
    @return 返回 pair 数组，firest 为 D （到 A4 纸 中心的 z ），second 为目标物的 x，数组排序为  0  2 
                                                                                        1  3
*/
vector<std::pair<double, double>> Detect::detect(Mat& image){

    hasImg = false;

    de_warp(image);

    // 识别边框
    vector<Point>border = get_border(image);
    if(border.size() != 4) return vector<std::pair<double, double>>();
    border_ =border;

    // pnp 解算
    update_objectPoints(border_);
    // 数据类型转换
    std::vector<cv::Point2f> imagePoints;
    for (const auto& pt : border_) {
        imagePoints.emplace_back(static_cast<float>(pt.x), static_cast<float>(pt.y));
    }
    cv::Mat distCoeffs = cv::Mat::zeros(5, 1, CV_64F);  // 5x1 的 double 类型零矩阵
    solvePnP(objectPoints, imagePoints, camera_matrix_, distCoeffs, rvec, tvec, false, SOLVEPNP_IPPE);
    Point3f tevc_point(tvec.at<double>(0), tvec.at<double>(1), tvec.at<double>(2));
    cout << "tvec   "   <<tvec<<endl;
    cout << "   tevc_point:"<< norm(tevc_point)<<endl;
    
    // 透视变换
    Mat imgWarp;
    perspective_transformation(image, imgWarp);

    // 获得计算 x
    vector<std::pair<double, double>> results;
    auto target_contours = detect_contour_all_in_one(imgWarp);
    auto x_all = Calculate_x_all_in_one(target_contours, imgWarp);
    
    double D = tvec.at<double>(2) + parameter->errors;
    for(auto& x : x_all){
        results.emplace_back(std::pair{D, x});
    }

    // 可视化
    drawContours(imgWarp, target_contours, -1, Scalar_(255,255,0), 1);
    drawContours(image, vector<vector<Point>>{border_}, -1, Scalar_(0,255,0), 1);// 边框
    for(int i = 0; i < border_.size(); ++i){
	    putText(image, to_string(i), border_[i], FONT_HERSHEY_DUPLEX, 0.75, Scalar(0, 69, 255),2);

    }

    if(parameter->imgWarp){
        imshow("imgWarp",imgWarp);
        waitKey(1);
    }
    warp_img = imgWarp;

    hasImg =true;

    return results;

  
}


/** ？
 * @brief 检查矩形内边缘是否为白色
 * @param img [IN] 原始图像
 * @param contour [IN] 矩形轮廓
 * @param edge_width [IN] 内边缘宽度（像素）
 * @param brightness_threshold [IN] 亮度阈值，高于此值视为白色
 * @return 如果内边缘平均亮度高于阈值，返回true
 */
bool Detect::isInnerEdgeWhite(const Mat& img, const vector<Point>& contour, int edge_width, int brightness_threshold) {
    // 创建掩膜用于提取内边缘区域
    Mat mask = Mat::zeros(img.size(), CV_8UC1);
    
    // 先画原始轮廓（白色）
    vector<vector<Point>> contours = {contour};
    drawContours(mask, contours, 0, Scalar(255), -1);
    
    // 创建侵蚀后的轮廓掩膜
    Mat inner_mask = Mat::zeros(img.size(), CV_8UC1);
    Mat kernel = getStructuringElement(MORPH_RECT, Size(2*edge_width+1, 2*edge_width+1));
    erode(mask, inner_mask, kernel);
    
    // 提取内边缘区域（原始轮廓 - 侵蚀后的轮廓）
    Mat edge_mask;
    subtract(mask, inner_mask, edge_mask);
    
    // 转换原图为灰度图
    Mat gray;
    cvtColor(img, gray, COLOR_BGR2GRAY);
    
    // 提取边缘区域的灰度值
    Mat edge_region;
    gray.copyTo(edge_region, edge_mask);
    
    // 计算非零区域的平均亮度
    Scalar mean_val = mean(edge_region, edge_mask);
    double avg_brightness = mean_val[0];
    
    // 调试输出
    cout << "矩形内边缘平均亮度: " << avg_brightness << endl;
    
    // 创建可视化图像（可选）
    if (false) { // 设置为true启用可视化
        Mat debug_img;
        img.copyTo(debug_img);
        
        // 在原始图像上绘制内边缘区域
        vector<vector<Point>> edge_contours;
        findContours(edge_mask, edge_contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
        drawContours(debug_img, edge_contours, -1, Scalar(0, 255, 0), 1);
        
        // 显示图像
        imshow("Inner Edge", debug_img);
        imshow("Edge Mask", edge_mask);
        waitKey(1);
    }
    
    // 如果平均亮度高于阈值，认为是白色边缘
    return avg_brightness > brightness_threshold;
}

/**
    @brief 寻找 A4 纸四边印有线宽 2cm 的黑色边框线
    @param img [IN] 原始图像
    @return 识别到的边框线的四个顶点,左上为第一点，顺时针排序
*/
vector<Point> Detect::get_border(Mat& img){
    // 1. 预处理图像
    Mat imgGray, imgBlur, imgCanny, imgDilate, imgErode;
    
    // 转灰度图
    cvtColor(img, imgGray, COLOR_BGR2GRAY);
    
    // 高斯滤波
    GaussianBlur(imgGray, imgBlur, Size(5, 5), 1, 1);
    
    // Canny边缘检测
    Canny(imgBlur, imgCanny, parameter->Canny_threshold1, parameter->Canny_threshold2);
    
    // 膨胀操作，使边缘更明显
    Mat kernel = getStructuringElement(MORPH_RECT, Size(5, 5));
    dilate(imgCanny, imgDilate, kernel);  // 膨胀
	erode(imgDilate, imgDilate, kernel);	// 腐蚀

    
    // 轮廓检测
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(imgDilate, contours, hierarchy, RETR_TREE, CHAIN_APPROX_SIMPLE);
    
    // 轮廓筛选
    vector<vector<Point>> rectangle_contours; // 矩形轮廓
    vector<double> areas;
    for(size_t i = 0; i < contours.size(); i++){
        // 计算轮廓面积
        double area = contourArea(contours[i]);
        if(area < 1000){
            continue;;
        } 

        // 获取轮廓的周长
        double peri = arcLength(contours[i], true);
        
        // 多边形近似
        vector<Point> approx;
        approxPolyDP(contours[i], approx, 0.02 * peri, true);
        
        // 我们寻找大的、接近矩形的轮廓
        if(approx.size() == 4 ){

            // 检查它是否是矩形（通过检查各边夹角）
            if(isRectangle(approx)){
                rectangle_contours.emplace_back(approx);
                // drawContours(img, vector<vector<Point>>{approx}, -1, Scalar(0,0,255),5);
            }
        }
    }
    
    // 查找最大面积矩形大小
    int max_area = 0;
    for(auto& contour : rectangle_contours){
        double area = contourArea(contour);
        if(area > max_area){
            max_area = area;
        }
    }

    // 找到最大的几个矩形
    vector<vector<cv::Point>> resemblance_border;
    for(auto& contour : rectangle_contours){
        if(contourArea(contour) > max_area * 0.5){
            resemblance_border.emplace_back(contour);
            // drawContours(img, vector<vector<Point>>{contour}, -1, Scalar(255,0,0), 1);

        }
    }
    
    // 根据内边缘是否为白色筛选矩形
    vector<vector<cv::Point>> filtered_borders;
    for(auto& contour : resemblance_border){
        if(isInnerEdgeWhite(img, contour, parameter->edge_width, parameter->brightness_threshold)){
            filtered_borders.emplace_back(contour);
            // 可视化筛选结果（绿色为满足条件的矩形）
            // drawContours(img, vector<vector<Point>>{contour}, -1, Scalar(255,0,0), 1);
        }
    }
    
    // 选择筛选后最大的一个矩形作为边框
    vector<Point> border;
    if(!filtered_borders.empty()){
        // 找出面积最大的矩形
        auto max_it = std::max_element(filtered_borders.begin(), filtered_borders.end(), 
            [](const vector<Point>& a, const vector<Point>& b){
                return contourArea(a) < contourArea(b);
            });
        border = *max_it;
    }
    

    // 可视化检测结果（调试用）
    // drawContours(img,resemblance_border, -1, Scalar(0, 0, 255), 5);
    
    if(parameter->border_canny){
        imshow("imgCanny", imgDilate);
        waitKey(1);
    }
    canny_img = imgDilate;
    
    return border;
}

/**
    @brief 构造函数
    @param camera_matrix [IN] 相机内参
    @param distortion_coefficients [IN] 相机畸变系数
    @param camera_width [IN] 相机宽度
    @param camera_height [IN] 相机高度
*/
Detect::Detect(Mat camera_matrix, Mat distortion_coefficients, int camera_width, int camera_height){

    // 相机参数
    camera_matrix_ = camera_matrix;
    distortion_coefficients_ = distortion_coefficients;
    camera_width_ = camera_width;
    camera_height_ = camera_height;

    // 计算畸变矩阵
    Calculate_distortion_mapping();

    parameter = new Params;
    parameter_buff = new Params;

    // cv::namedWindow("imgCanny", cv::WINDOW_GUI_EXPANDED); // 创建可调整大小的窗口
    // cv::namedWindow("imgWarp", cv::WINDOW_GUI_EXPANDED); // 创建可调整大小的窗口
    // cv::resizeWindow("WindowName", 2560, 1440);
   
}

/**
    @brief 计算去畸变矩阵
*/
void Detect::Calculate_distortion_mapping(){
    // 图像尺寸
    Size imageSize(camera_width_, camera_height_) ;

    // 计算去畸变映射
    initUndistortRectifyMap(
        camera_matrix_,          // 输入相机内参矩阵
        distortion_coefficients_, // 输入畸变系数
        Mat(),               // 可选 rectification transformation
        Mat(),               // 可选 new camera matrix
        imageSize,               // 去畸变后的图像尺寸
        CV_16SC2,               // map1的类型
        map1,                   // 第一个输出映射
        map2                    // 第二个输出映射
    );
}

/**
    @brief 去图像畸变
    @param distortedImage [IN] 有畸变的图像
*/
void Detect::de_warp(Mat& distortedImage){
  
    Mat undistortedImage;

    // 应用去畸变
    remap(
        distortedImage,        // 输入图像
        undistortedImage,      // 输出图像
        map1,                 // 第一个映射
        map2,                 // 第二个映射
        INTER_LINEAR,     // 插值方法
        BORDER_CONSTANT   // 边界填充方式
    );

    distortedImage = undistortedImage;

}

/**
    @brief 透视变换
    @param img [IN] 原始图像
    @param imgWarp [OUT] 输出的透视变换图
*/
void Detect::perspective_transformation(Mat& img, Mat& imgWarp){
	
    float w = 250, h = 350;
    // Point2f src[4] = { {529,142},{771,190},{405,395},{674,457} };
	// Point2f dst[4] = { {0.0f,0.0f},{w,0.0f},{0.0f,h},{w,h} };

    // 将源点转换为Point2f格式（透视变换需要浮点坐标）
    std::vector<cv::Point2f> src;
    for (const auto& pt : border_) {
        src.emplace_back(pt.x, pt.y);
    }
    // 定义目标矩形的四个角点（按相同顺序）
    std::vector<cv::Point2f> dst = {
            cv::Point2f(0, 0),
            cv::Point2f(WIDTH-1, 0),
            cv::Point2f(WIDTH-1, HEIGHT-1),
            cv::Point2f(0, HEIGHT-1)
        };
        
    
	Mat matrix = getPerspectiveTransform(src, dst);
	warpPerspective(img, imgWarp, matrix, Point(WIDTH, HEIGHT));

}

/**
    @brief 将输入的点按顺时针重修排序，只适合矩形
    @param points [IN] [OUT] 矩形轮廓，size 必须是 4,会修改 points 元素的排序
*/
void Detect::sortPointsClockwise(std::vector<cv::Point> &points) {
    // 确保输入是4个点
    if (points.size() != 4) return;

    // 1. 找到左上角的点（x+y最小）
    std::sort(points.begin(), points.end(), [](const cv::Point& a, const cv::Point& b) {
        return (a.x + a.y) < (b.x + b.y);
    });
    cv::Point topLeft = points[0];

    // 2. 剩下的三个点
    std::vector<cv::Point> remainingPoints(points.begin() + 1, points.end());

    // 3. 计算这三个点相对于左上角点的角度
    std::sort(remainingPoints.begin(), remainingPoints.end(), [topLeft](const cv::Point& a, const cv::Point& b) {
        double angleA = atan2(a.y - topLeft.y, a.x - topLeft.x);
        double angleB = atan2(b.y - topLeft.y, b.x - topLeft.x);
        return angleA < angleB;
    });

    // 4. 重新组合点：左上角 + 按角度排序的三个点
    points.clear();
    points.push_back(topLeft);
    points.insert(points.end(), remainingPoints.begin(), remainingPoints.end());

}

/**
    @brief 判断输入的轮廓是否是矩形
    @note 通过对边夹角和长宽比判断
    @param contour [IN] 要识别的轮廓
    @return 输入的轮廓是否是矩形
*/
bool Detect::isRectangle(vector<cv::Point>& contour){
    sortPointsClockwise(contour);
    // 获取四个顶点
    vector<Point> approx = contour;
                
    // 计算四条边的向量
    vector<Point> edges;
    for (int j = 0; j < 4; j++) {
        edges.push_back(approx[(j+1)%4] - approx[j]);
    }
    
    // 判断是否为平行四边形（通过检查对边是否平行）
    bool isParallelogram = true;
    
    // 检查对边是否平行（0与2，1与3）
    for (int j = 0; j < 2; j++) {
        // 计算两个向量的叉积，如果平行，叉积应该接近0
        Point v1 = edges[j];
        Point v2 = edges[j+2];
        
        // 归一化向量
        float norm1 = norm(v1);
        float norm2 = norm(v2);
        Point v1_normalized = v1 / norm1;
        Point v2_normalized = v2 / norm2;
        
        // 计算叉积的模（sin值）
        float cross_product = v1_normalized.x * v2_normalized.y - v1_normalized.y * v2_normalized.x;
        
        // 如果叉积不接近0，则不是平行四边形
        if (fabs(cross_product) > parameter->parallelThreshold) {
            isParallelogram = false;
            break;
        }
    }
    
    // 如果是平行四边形，计算长宽比
    if (isParallelogram) {
        // 计算两组对边的长度
        float length1 = norm(edges[0]);
        float length2 = norm(edges[1]);
        float length3 = norm(edges[2]);
        float length4 = norm(edges[3]);
        


        // 计算平均长度
        float avgLength1 = (length1 + length3) / 2.0;
        float avgLength2 = (length2 + length4) / 2.0;
            
        // 确定长边和短边
        float longSide = std::max(avgLength1, avgLength2);
        float shortSide = std::min(avgLength1, avgLength2);
            
        // 计算长宽比
        float aspectRatio = longSide / shortSide;
        if(aspectRatio > parameter->aspectRatioThreshold){
            isParallelogram = false;
        }    

        // cout << "平行四边形长宽比: " << aspectRatio << endl;
            
        // 这里可以根据长宽比进行额外的判断
        // 例如，判断是否接近标准A4纸的长宽比(1.414)
        // if (fabs(aspectRatio - 1.414) < 0.2) {
        //     cout << "检测到A4纸" << endl;
        // }
            
        
    }
    
    return isParallelogram;
}

/**
    @brief 计算轮廓的平均边长
    @param points [IN] 要计算的多边形轮廓
    @return 多边形的平均边长
*/
double Detect::Calculate_side_lengths(vector<Point> points){
    
    double totalLength = 0.0;
    size_t numEdges = points.size();

    // 计算相邻点之间的距离（包括闭合边：最后一个点与第一个点）
    for (size_t i = 0; i < numEdges; ++i) {
        size_t next = (i + 1) % numEdges; // 处理闭合多边形
        double dx = points[next].x - points[i].x;
        double dy = points[next].y - points[i].y;
        totalLength += std::sqrt(dx * dx + dy * dy);
    }

    // 返回平均边长
    return totalLength / numEdges;

}

/**
    @brief 根据边框横竖更新 pnp 用的 世界坐标系点位
    @param border [IN] 边框的四点
*/
void Detect::update_objectPoints(const vector<Point>& border){
    // 计算边框的宽度和高度
    double width = norm(border[1] - border[0]) + norm(border[3] - border[2]);
    double height = norm(border[3] - border[0]) + norm(border[2] - border[1]);
    
    // 判断是横向还是竖向
    bool isHorizontal = width > height;
    
    if (isHorizontal) {
        WIDTH = parameter->LONG;
        HEIGHT = parameter->SHORT;
    } else {
        WIDTH = parameter->SHORT;
        HEIGHT = parameter->LONG;
    }
    
    // 更新objectPoints，以中心为原点，Z=0
    objectPoints = vector<Point3f>{
        {-WIDTH/2,  HEIGHT/2, 0},  // 左上
        { WIDTH/2,  HEIGHT/2, 0},  // 右上
        { WIDTH/2, -HEIGHT/2, 0},  // 右下
        {-WIDTH/2, -HEIGHT/2, 0}   // 左下
    };


}

/**
    @brief 根据已知矩形三点，找到第四点
    @param p1 [IN] 矩形的第一个点
    @param p2 [IN] 矩形的第二个点，必须是识别到的直角角点
    @param p3 [IN] 矩形的第三个点
    @return 矩形的第四个点
*/
cv::Point Detect::findFourthPoint(const cv::Point2f& p1, const cv::Point2f& p2, const cv::Point2f& p3) {
    // 计算向量
    cv::Point2f v1 = p1 - p2;
    cv::Point2f v2 = p3 - p2;

    // 检查是否垂直（点积接近 0）
    float dot = v1.dot(v2);
    // cout << "dot:   "<<dot<<endl;

    // 计算第四个点
    return p1 + p3 - p2;
}

/**
    @brief  从重叠矩形中分离矩形
    @param contour [IN] 重叠矩形的轮廓
    @return 从重叠矩形分离出来的矩形轮廓 vector
*/
vector<vector<Point>> Detect::Calculate_overlapping_contours(vector<Point>& contour){
    vector<Point2f> imagePoints;
    for (const auto& pt : contour) {
        imagePoints.emplace_back(static_cast<float>(pt.x), static_cast<float>(pt.y));
    }

    vector<vector<Point>> contours;
    
    Point2f line1,line2;
    Point2f p1,p2,p3;
    int size = imagePoints.size();
    for(int i = 0; i < size; i++){
        p1 = imagePoints[i % size];
        p2 = imagePoints[(i+1)%size];
        p3 = imagePoints[(i+2)%size];
        line1 = p1- p2;
        line2 = p2 - p3;

        double dx = abs(norm(line1) - norm(line2));
        cout << "dx:    "<<dx<<endl;
        if(dx < parameter->dx){
            auto p4 = findFourthPoint(p1, p2, p3);
            
            // p4 在轮廓外
            if(cv::pointPolygonTest(imagePoints, p4, false) < 0) continue;

            contours.emplace_back(vector<Point>{p1, p2, p3, p4});
        }
    }

    return contours;
}

/**
    @brief 识别图像里的矩形、圆形、三角形
    @param [IN] 透视变换后的 a4 纸图像
    @return 识别到的多边形 vector
*/
vector<vector<Point>> Detect::detect_contour_all_in_one(Mat& imgWarp){
    // 预处理
    Mat& roi = imgWarp;
    Mat gray;
    cvtColor(roi, gray, COLOR_BGR2GRAY);
    Mat binary;
    threshold(gray, binary, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
    Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));	//卷积核
    dilate(binary, binary, kernel);	//膨胀
    erode(binary, binary, kernel);	//腐蚀

    // 轮廓检测
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(binary, contours, hierarchy, RETR_TREE, CHAIN_APPROX_SIMPLE);

    // 轮廓筛选
    vector<vector<Point>> conPoly(contours.size()); // 存储多边形逼近结果
    vector<vector<Point>> detect_contours;             // 识别到的多边形
    double roi_area = roi.rows * roi.cols;
    for (size_t i = 0; i < contours.size(); i++) {
        double area = contourArea(contours[i]);
        if ((area < 1000) || (area > roi_area * 0.7)) continue;
            

        float peri = arcLength(contours[i], true);	//周长计算
        approxPolyDP(contours[i], conPoly[i], 0.01 * peri, true);	//多边形逼近
        

        // 圆形度检测 (4*pi*A/P^2 ≈ 1 表示圆形)
        double circularity = 4 * CV_PI * area / (peri * peri);
        cout << "circularity    "   << circularity<< endl;
        if(circularity > 0.8) { // 阈值可根据实际情况调整
            detect_contours.emplace_back(contours[i]);
            break;
        }
            
        int objCor = (int)conPoly[i].size();
        
        // 三角形
        if(objCor == 3){
            detect_contours.emplace_back(conPoly[i]);
            break;
        }

        // 矩形，多边形
        if(objCor  == 4){
            detect_contours.emplace_back(conPoly[i]);
            
        }
        else if(objCor % 4 == 0){

            auto contours = Calculate_overlapping_contours(conPoly[i]);
            if(!contours.empty()){
                for(auto& contour : contours){
                    detect_contours.emplace_back(contour);
                }
            }
        }
        
    }

    // canny_img = binary;

    return detect_contours;

}

/**
    @brief 计算多边形轮廓的边长或半径
    @param contours [IN] 多边形轮廓的 vector
    @param im [IN] [OUT] 原图，用于绘制可视化
    @return 多边形轮廓的边长或半经，题目中要求的 x
*/
vector<double> Detect::Calculate_x_all_in_one(vector<vector<Point>>& contours,  Mat& img){

    vector<double> x_all;

    // 基础题只会有一个目标物
    if(contours.size() == 1){
        if(contours[0].size() > 4){
            Point2f center;
            float radius;
            minEnclosingCircle(contours[0], center, radius);
            x_all.emplace_back(static_cast<double>(radius));
            
        }
        else{
            x_all.emplace_back(Calculate_side_lengths(contours[0]));

        }
    }
    // 发挥题
    else{

        vector<std::pair<Point, double>> squares;   //存放矩形的中心和边长

        // lamble 表达式，获取轮廓质心函数
        auto get_center = [&](const vector<Point>& contour){
            Point centroid = {0, 0};
            for (const auto& point : contour) {
                centroid.x += point.x;
                centroid.y += point.y;
            }
        
            centroid.x /= contour.size();
            centroid.y /= contour.size();
        
            return centroid;
        };

        for(auto& contour : contours){

            squares.emplace_back(std::pair{get_center(contour), Calculate_side_lengths(contour)});
        }

        // 给矩形排序
        std::sort(squares.begin(), squares.end(), 
        [](const auto& a, const auto& b) {
            if (a.first.x != b.first.x) {
                return a.first.x < b.first.x;
            } else {
                return a.first.y < b.first.y;
            }
        });

        for(auto& square : squares){
            x_all.emplace_back(square.second);
        }

        // 可视化
        for(int i = 0; i < squares.size(); ++i){
            putText(img, to_string(i), squares[i].first, FONT_HERSHEY_DUPLEX, 0.75, Scalar(0, 69, 255),2);

        }
    }

    return x_all;
}