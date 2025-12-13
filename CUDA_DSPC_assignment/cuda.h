#pragma once
#include <opencv2/opencv.hpp>

double process_with_cuda(const cv::Mat& input_image, cv::Mat& output_image, double& scale_factor, double& threadUsed);