#include <iostream>
#include <iomanip>
#include <string>
#include <filesystem>
#include <opencv2/opencv.hpp>
#include <cmath>
#include <omp.h>
#include <stdexcept>
#include <chrono> 

#include "util.h"


inline float lerp(float a, float b, float t) {
    return a + t * (b - a);
}


double process_with_openmp(const cv::Mat& input_image, cv::Mat& output_image, double& scale_factor, double& sharpen_level, const int threadSize) {

    if (input_image.empty()) {
        throw std::invalid_argument("Input image is empty.");
    }

    std::cout << "Processing with OpenMP...\n";
    double start_time = omp_get_wtime();
    
    const int new_rows = static_cast<int>(input_image.rows * scale_factor);
    const int new_cols = static_cast<int>(input_image.cols * scale_factor);

    output_image = cv::Mat(new_rows, new_cols, input_image.type());

    // Perform bilinear interpolation with pixel adjustment
    #pragma omp parallel num_threads(threadSize)
    {
        int id = omp_get_thread_num();
        int sqrt_threads = static_cast<int>(sqrt(threadSize));
        bool is_sqrt = (static_cast<int>(threadSize) / sqrt_threads) % sqrt_threads == 0;

        int start_row, end_row, start_col, end_col;

        if (is_sqrt) {
            //segment block distribution
            start_row = (id / sqrt_threads) * (new_rows / sqrt_threads);
            end_row = std::min(start_row + (new_rows / sqrt_threads), new_rows);
            start_col = (id % sqrt_threads) * (new_cols / sqrt_threads);
            end_col = std::min(start_col + (new_cols / sqrt_threads), new_cols);
        }
        else {
            //horizontal block distribution
            start_row = 0;
            end_row = start_row + new_rows;
            start_col = id * (new_cols / threadSize);
            end_col = (id + 1) * (new_cols / threadSize);
        }

        // Ensure each thread operates on distinct regions of the output image
        for (int i = start_row; i < end_row; ++i) {
            for (int j = start_col; j < end_col; ++j) {
                // Calculate source coordinates in the input image
                double src_x = j / scale_factor;
                double src_y = i / scale_factor;

                // Identify the four nearest neighbors
                int x1 = static_cast<int>(std::floor(src_x));
                int y1 = static_cast<int>(std::floor(src_y));
                int x2 = std::min(x1 + 1, input_image.cols - 1);
                int y2 = std::min(y1 + 1, input_image.rows - 1);

                // Calculate interpolation weights
                double alpha = src_x - x1;
                double beta = src_y - y1;

                for (int c = 0; c < input_image.channels(); ++c) {
                    // Perform bilinear interpolation
                    double I_top = (1 - alpha) * input_image.at<cv::Vec3b>(y1, x1)[c] 
                        + alpha * input_image.at<cv::Vec3b>(y1, x2)[c];

                    double I_bottom = (1 - alpha) * input_image.at<cv::Vec3b>(y2, x1)[c] 
                        + alpha * input_image.at<cv::Vec3b>(y2, x2)[c];

                    double I_final = (1 - beta) * I_top + beta * I_bottom;

                    output_image.at<cv::Vec3b>(i, j)[c] = cv::saturate_cast<uchar>(I_final);
                }
            }
        }
    }
    
    double used_time = omp_get_wtime() - start_time;
    std::cout << "OpenMP processing completed in " << used_time << " seconds.\n";
    return used_time;
}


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
    cv::threshold(hsv_channels[1], hsv_channels[1], 255, 255, cv::THRESH_TRUNC); // cap max at 255

    cv::merge(hsv_channels, hsv_image);
    cv::cvtColor(hsv_image, img, cv::COLOR_HSV2BGR);
}


int main(int argc, char* argv[]) {
    cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_ERROR);
    int threadSize = 16;

    std::vector<Image_Process> image_list;
    std::string folder_path = get_folder_path();
    double scale_factor = 1.0, sharpen_level = 2.0;
    std::string raw_path = "../raw_image";
    bool image_found = false;

    if (argc > 3 && argv[1] != nullptr && argv[2] != nullptr && argv[3]) {
        std::string image_filename = argv[1];
        std::filesystem::path image_path = raw_path + "/" + image_filename;

        if (image_filename == "0") {
			image_list = readAllImages();
			image_found = true;
        }else{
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
            if (scale_factor < 0 || scale_factor > 3) {
                scale_factor = 2; 
                throw std::out_of_range("Scale factor must be between 1 and 3. Using Default Scale Factor 2");
            }else if(scale_factor == 0){
				scale_factor = -1; 
            }
            threadSize = std::stoi(argv[3]);
            if (threadSize < 1) {
                throw std::out_of_range("Thread number must be larger than 1.");
            }
        }
        catch (...) {
            std::cerr << "Invalid scale facor or thread Num argument. Using default." << std::endl;
        }
    }
    else {
		std::cerr << "Insufficient argument. Reverting to interactive selection.\n";
    }

    if (!image_found) {
        image_list = select_valid_image(folder_path);
        scale_factor = read_scale_factor();
        do {
            std::cout << "Enter the number of Threads to use (0 to use max): ";
            try {
                std::cin >> threadSize;
				if (threadSize == 0) {
					threadSize = omp_get_max_threads();
                    break;
				}
                if (std::cin.fail() && threadSize < 0) {
                    throw std::out_of_range("Invalid input. Please enter a number that is larger than 1.");
                }
            }
            catch (const std::exception& e) {
                std::cerr << "Error: " << e.what() << "\n";
                return -1;
            }
        } while (threadSize < 0);
    }

    double start_process_time = omp_get_wtime();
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
			image_process.setThreadsUsed(threadSize);
            std::cout << "Input image read successfully: " << image_path << "\n";
            std::string imageDimansion = std::to_string(input_image.rows) + " x " + std::to_string(input_image.cols);
			image_process.setDimensionBefore(imageDimansion);
			double imageSize = input_image.total() / 1024.0; // Convert to KB
			image_process.setImageSizeBefore(imageSize);
            std::cout << "Image dimensions: " << imageDimansion <<  "\n";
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

            double time_used = process_with_openmp(input_image, output_image, scale_factor, sharpen_level, threadSize);
		    
			apply_postProcessing(output_image);

            auto now = std::chrono::system_clock::now();
            std::time_t now_time = std::chrono::system_clock::to_time_t(now);
            std::tm local_time;
            localtime_s(&local_time, &now_time);
            std::ostringstream dateTimeStream;
            dateTimeStream << std::put_time(&local_time, "%Y-%m-%d %H:%M:%S");
            std::string currentDateTime = dateTimeStream.str();
            image_process.setProcessDateTime(currentDateTime);
            image_process.setOutputImage(output_image);
		    image_process.setProcessedTime(time_used);
		    image_process.setSharpenLevel(sharpen_level);
		    image_process.setScaleFactor(scale_factor);
			image_process.setImageSizeAfter(output_image.total() / 1024.0);
		    std::string updated_image_size = std::to_string(output_image.rows) + " x " + std::to_string(output_image.cols);
		    image_process.setDimensionAfter(updated_image_size);

		    // Save the processed image
			std::string output_dir = "./processed_image";
			if (!std::filesystem::exists(output_dir)) {
				std::filesystem::create_directories(output_dir);
				std::cout << "Created output directory: " << output_dir << "\n";
			}
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(1) << image_process.getScaleFactor();
            std::string output_path = "./processed_image/omp_" + image_process.getImageName() + "_sc" + oss.str() + image_process.getImageType();
            try {
                save_image(output_path, image_process.getOutputImage());
		    }
            catch (const std::exception& e) {
                std::cerr << "Error: " << e.what() << "\n";
                return -1;
            }

            update_process_log("OpenMP", image_process);
            write_to_csv(image_process, "OpenMP");
        }

	}
    update_process_time(omp_get_wtime() - start_process_time, "OpenMP");    

    return 0;
}





