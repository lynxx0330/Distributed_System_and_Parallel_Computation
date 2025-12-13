#pragma once
#include <string>
#include <opencv2/opencv.hpp> 
#include "Image.h"

std::string get_folder_path();

std::vector<Image_Process> select_valid_image(const std::string& folder_path);

std::vector<Image_Process> readAllImages();

void read_image(const std::string& path, cv::Mat& image);

void display_image(const std::string& window_name, const cv::Mat& image);

double read_scale_factor();

void save_image(const std::string& path, const cv::Mat& image);

void update_process_log(const std::string& process_method, Image_Process img);

void write_to_csv(const Image_Process& images, std::string method);

void update_process_time(double timeTaken, std::string method);

