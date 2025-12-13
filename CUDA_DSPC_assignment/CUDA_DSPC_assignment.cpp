#include <iostream>
#include <iomanip>
#include <string>
#include <filesystem>
#include <opencv2/opencv.hpp>
#include <cmath>
#include <stdexcept>
#include <chrono> 

#include "util.h"
#include "cuda.h"
#include "Image.h"
#include <omp.h>

void apply_postProcessing(cv::Mat& img) {
    //post process sharpening
    GaussianBlur(img, img, cv::Size(0, 0), 1.0);
    cv::addWeighted(img, 1.5, img, -0.5, 0, img);
    img.convertTo(img, -1, 1.15, -5);

    cv::Mat hsv_image;
    cv::cvtColor(img, hsv_image, cv::COLOR_BGR2HSV);

    std::vector<cv::Mat> hsv_channels;
    cv::split(hsv_image, hsv_channels);

    hsv_channels[1] *= 1.2;
    cv::threshold(hsv_channels[1], hsv_channels[1], 255, 255, cv::THRESH_TRUNC);

    cv::merge(hsv_channels, hsv_image);
    cv::cvtColor(hsv_image, img, cv::COLOR_HSV2BGR);
}

int main(int argc, char* argv[]) {
    cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_ERROR);

    std::string folder_path = get_folder_path();
    std::vector<Image_Process> image_list;
    double scale_factor = 0;

    folder_path = get_folder_path();
    std::string raw_path = "../raw_image";
    bool image_found = false;

    if (argc > 2 && argv[1] != nullptr && argv[2] != nullptr) {
        std::string raw_path = "../raw_image";
        std::string image_filename = argv[1];

        if (image_filename == "0") {
            image_list = readAllImages();
            image_found = true;
        }
        else {
            std::filesystem::path image_path = raw_path + "/" + image_filename;

            if (std::filesystem::exists(image_path)) {
                std::cout << "Image found via CLI argument: " << image_filename << std::endl;
                Image_Process img;
                img.setImageName(std::filesystem::path(image_filename).stem().string());
                img.setImageType(std::filesystem::path(image_filename).extension().string());
                image_list.push_back(img);
                image_found = true;
            }
            else {
                std::cerr << "Image not found in ../raw_image. Reverting to interactive selection.\n";
            }
        }

        try {
            scale_factor = std::stod(argv[2]);
        }
        catch (...) {
            std::cerr << "Invalid sharpen level argument. Using default." << std::endl;
        }
    }
    else {
        std::cerr << "Insufficient CLI argument. Reverting to interactive selection.\n";
    }

    if (!image_found) {
        image_list = select_valid_image(folder_path);
        scale_factor = read_scale_factor();
    }

    if (image_list.empty()) {
        std::cerr << "No valid images found in the folder. Exiting.\n";
        return -1;
    }

    auto start_processing_time = std::chrono::high_resolution_clock::now();
    for (auto& image_process : image_list) {
        std::string image_path = folder_path + "/" + image_process.getImageName() + image_process.getImageType();
        cv::Mat input_image;

        try {
            read_image(image_path, input_image);
            if (input_image.empty()) {
                throw std::runtime_error("Failed to read image: " + image_path);
            }

            // Set the input image in the Image_Process object
            image_process.setInputImage(input_image);
            std::cout << "Input image read successfully: " << image_path << "\n";
            std::string imageDimansion = std::to_string(input_image.rows) + " x " + std::to_string(input_image.cols);
            image_process.setDimensionBefore(imageDimansion);

            std::filesystem::path img_path(image_path);
            double imageSize = static_cast<double>(std::filesystem::file_size(img_path)) / 1024.0; // in KB
            image_process.setImageSizeBefore(imageSize);

            std::cout << "Image dimensions: " << imageDimansion << "\n";
        }
        catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return -1;
        }

        // Process the image with OpenMP
        double sharpen_level = 2.0;
        cv::Mat output_image;

        double scale_factor_list[] = { 1, 1.2, 1.4, 1.6, 1.8, 2, 2.2, 2.4, 2.6, 2.8, 3 }; // 11 elements
        int iteration;
        if (scale_factor != -1) {
            iteration = 1;
        }
        else {
            iteration = sizeof(scale_factor_list) / sizeof(scale_factor_list[0]);
        }
        for (int i = 0; i < iteration; i++) {
            if (iteration != 1) {
                scale_factor = scale_factor_list[i];
            }
			double threadUsed = 0;
            double time_used = process_with_cuda(input_image, output_image, scale_factor, threadUsed);

            //post process sharpening
			apply_postProcessing(output_image);

            auto now = std::chrono::system_clock::now();
            std::time_t now_time = std::chrono::system_clock::to_time_t(now);
            std::tm local_time;
            localtime_s(&local_time, &now_time);
            std::ostringstream dateTimeStream;
            dateTimeStream << std::put_time(&local_time, "%Y-%m-%d %H:%M:%S");
            std::string currentDateTime = dateTimeStream.str();
            image_process.setThreadsUsed(threadUsed);
            image_process.setProcessDateTime(currentDateTime);
            image_process.setOutputImage(output_image);
            image_process.setProcessedTime(time_used);
            image_process.setSharpenLevel(sharpen_level);
            image_process.setScaleFactor(scale_factor);
            //image_process.setImageSizeAfter(output_image.total() / 1024.0);
            std::string updated_image_size = std::to_string(output_image.rows) + " x " + std::to_string(output_image.cols);
            image_process.setDimensionAfter(updated_image_size);

            // Save the processed image
            std::string path = "./processed_image";
            if (!std::filesystem::exists(path)) {
                try {
                    std::filesystem::create_directories(path);
                    std::cout << "Created log folder: " << path << "\n"; // Debug
                }
                catch (const std::exception& e) {
                    throw std::runtime_error("Failed to create log folder: " + path + ". Error: " + e.what());
                }
            }
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(1) << image_process.getScaleFactor();
            std::string output_path = "./processed_image/cuda_" + image_process.getImageName() + "_sc" + oss.str() + image_process.getImageType();
            try {
                save_image(output_path, image_process.getOutputImage());
            }
            catch (const std::exception& e) {
                std::cerr << "Error: " << e.what() << "\n";
                return -1;
            }

            std::filesystem::path img_path(output_path);
            double imageSize = static_cast<double>(std::filesystem::file_size(img_path)) / 1024.0; // in KB
            image_process.setImageSizeAfter(imageSize);


            update_process_log("Cuda", image_process);
            write_to_csv(image_process, "Cuda");
        }
    }
    auto end_processing_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed_time = end_processing_time - start_processing_time;
    update_process_time(elapsed_time.count(), "Cuda");
    return 0;
}