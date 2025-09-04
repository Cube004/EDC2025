#pragma once
#include <iostream>
#include <memory>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <utility>
#include <vector>
#include <cmath>


using namespace cv;
using namespace std;


class Detect {

struct Params{

    double Canny_threshold1 = 25;
    double Canny_threshold2 = 75;

    // 边框检测参数
    int brightness_threshold = 130; // 内边缘的平均亮度
    int edge_width = 5; // 内边缘检测宽度（像素）,筛选边框线用

    // 矩形识别用，用于边框和基础题
    double parallelThreshold = 0.1; // 四边形对边夹角误差，弧度制
    double aspectRatioThreshold = 2; // 长宽比

    // 单位毫米
    float LONG = 250;
    float SHORT = 160;

    // imshow 可视化
    bool border_canny = false;
    bool imgWarp = false;

    // 识别模式
    bool isExert = false;
    bool isNumber = false;

    int dx = 15;
    double errors = 2;
};


public:
    Detect(Mat camera_matrix, Mat distortion_coefficients, int camera_width, int camera_height);
    ~Detect() = default;

    // 识别主函数
    vector<std::pair<double, double>> detect(Mat& image);

    Params* parameter;
    Params* parameter_buff;


    Mat canny_img, warp_img;
    bool hasImg;

private:
    
    // 计算去畸变矩阵
    void Calculate_distortion_mapping();
    
    // 重新排序矩形点
    void sortPointsClockwise(std::vector<cv::Point> &points);
    // 判断矩形
    bool isRectangle(vector<cv::Point>& contour);
    // 检查矩形内边缘是否为白色
    bool isInnerEdgeWhite(const Mat& img, const vector<Point>& contour, int edge_width, int brightness_threshold);
    // 边长计算
    double Calculate_side_lengths(vector<Point> points);
    // 更新 pnp 的 object
    void update_objectPoints(const vector<Point>& border);
    // 分离矩形
    vector<vector<Point>> Calculate_overlapping_contours(vector<Point>& contour);
    // 找到第四个点
    cv::Point findFourthPoint(const cv::Point2f& p1, const cv::Point2f& p2, const cv::Point2f& p3);

    // 汇总 all in one
    // 去畸变
    void de_warp(Mat& distortedImage);
    // 透视变换
    void perspective_transformation(Mat& img, Mat& imgWarp);
    // 获得边框
    vector<Point> get_border(Mat& img);
    // 获得多边形
    vector<vector<Point>> detect_contour_all_in_one(Mat& imgWarp);
    // 计算 x
    vector<double> Calculate_x_all_in_one(vector<vector<Point>>& contours, Mat& img);


    
private:

    // 畸变映射矩阵
    Mat map1, map2;

    // 相机长宽
    int camera_width_,camera_height_;

    // 相机参数
    Mat camera_matrix_;
    Mat distortion_coefficients_;


    vector<Point> border_;    // 边框线


    std::vector<cv::Point3f> objectPoints;   // 边线框坐标系位置,pnp用
    Mat tvec,rvec;
    
    float WIDTH,HEIGHT;

   
};
