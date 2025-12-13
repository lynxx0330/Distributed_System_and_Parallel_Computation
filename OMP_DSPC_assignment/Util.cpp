#include "util.h"
#include "Image.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

bool validate_folder_path(const std::string& folder_path) {
    return std::filesystem::exists(folder_path) && std::filesystem::is_directory(folder_path);
}

std::vector<Image_Process> select_valid_image(const std::string& folder_path) {
    std::vector<Image_Process> imageList;
    std::vector<std::filesystem::path> validImagePaths;
    int selection = 0;

    // Display available images in the folder
    std::cout << "Available images in the folder:\n";
    int imageCount = 0;
    for (const auto& entry : std::filesystem::directory_iterator(folder_path)) {
        if (entry.is_regular_file()) {
            std::string extension = entry.path().extension().string();
            if (extension == ".jpg" || extension == ".jpeg" || extension == ".png") {
                validImagePaths.push_back(entry.path());
                std::cout << "[" << imageCount + 1 << "] " << entry.path().filename() << "\n";
                imageCount++;
            }
        }
    }

    if (validImagePaths.empty()) {
        std::cerr << "No valid images found in the folder. Please check the folder and try again.\n";
        return imageList; // Return empty list
    }

    // Ask user for selection
    do {
        std::cout << "Select an image by number (1 - " << validImagePaths.size() << ", 0 for all): ";
        try {
            std::cin >> selection;
            if (std::cin.fail()) {
                throw std::runtime_error("Invalid input. Please enter a number.");
            }
            if (selection < 0 || selection > validImagePaths.size()) {
                throw std::out_of_range("Selection out of range. Please select available choices.");
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            selection = -1; // Reset selection to retry
        }
    } while (selection < 0 || selection > validImagePaths.size());

    // Populate the Image array based on selection
    if (selection == 0) {
        for (const auto& path : validImagePaths) {
            Image_Process img;
            img.setImageName(path.stem().string());
            img.setImageType(path.extension().string());
            imageList.push_back(img);
        }
    }
    else {
        // Add only the selected image
        const auto& selectedPath = validImagePaths[selection - 1];
        Image_Process img;
        img.setImageName(selectedPath.stem().string());
        img.setImageType(selectedPath.extension().string());
        imageList.push_back(img);
    }

    return imageList;
}

std::string get_folder_path() {
    std::string folder_path = "../raw_image";
    if (!validate_folder_path(folder_path)) {
        std::cerr << "Error: Folder path is invalid or does not exist.\n";
        std::cout << "folder path : " << folder_path << std::endl;

        return "";
    }
    return folder_path;
}

void read_image(const std::string& path, cv::Mat& image) {
    std::cout << "Attempting to read image from path: " << path << "\n";
    std::filesystem::path resolved_path;

    if (!std::filesystem::exists(path)) {
        resolved_path = std::filesystem::absolute(path);
        std::cout << "Resolved absolute path: " << resolved_path << "\n";
    }
    else {
        resolved_path = path;
    }

    if (!std::filesystem::exists(resolved_path)) {
        throw std::runtime_error("Image file does not exist: " + resolved_path.string());
    }
    if (!std::filesystem::is_regular_file(resolved_path)) {
        throw std::runtime_error("Path is not a valid file: " + resolved_path.string());
    }

    // Validate the file extension
    std::string extension = resolved_path.extension().string();
    if (extension != ".jpg" && extension != ".jpeg" && extension != ".png") {
        throw std::runtime_error("Unsupported file format: " + extension);
    }


    try {
        cv::imread(resolved_path.string(), image, cv::IMREAD_COLOR);
        if (image.empty()) {
            throw std::runtime_error("Failed to read image: " + resolved_path.string());
        }
    }
    catch (const std::exception& e) {
        throw std::runtime_error("Error reading image: " + resolved_path.string() + ". Exception: " + e.what());
    }
}

std::vector<Image_Process> readAllImages() {
    std::string folder_path = "../raw_image";
    std::vector<Image_Process> imageList;
    // Iterate through all files in the folder
    for (const auto& entry : std::filesystem::directory_iterator(folder_path)) {
        if (entry.is_regular_file()) {
            std::string extension = entry.path().extension().string();
            if (extension == ".jpg" || extension == ".jpeg" || extension == ".png") {
                Image_Process img;
                img.setImageName(entry.path().stem().string());
                img.setImageType(entry.path().extension().string());
                imageList.push_back(img);
            }
        }
    }
    return imageList;
}

void display_image(const std::string& window_name, const cv::Mat& image) {
    if (image.empty()) {
        throw std::runtime_error("Cannot display an empty image. Ensure the image is processed correctly.");
    }

    // Define the desired window size
    const int window_width = 800;
    const int window_height = 600;

    // Calculate the scaling factor to fit the image within the window
    double scale_width = static_cast<double>(window_width) / image.cols;
    double scale_height = static_cast<double>(window_height) / image.rows;
    double scale = std::min(scale_width, scale_height);

    // Resize the image while maintaining the aspect ratio
    cv::Mat resized_image;
    cv::resize(image, resized_image, cv::Size(), scale, scale, cv::INTER_LINEAR);

    // Display the resized image
    cv::imshow(window_name, resized_image);

    system("cls");
    // Wait for a key press and close the window
    cv::waitKey(500);
    cv::destroyAllWindows();
}

double read_scale_factor() {
    double scale_factor;
    std::cout << "Enter scale factor (1 ~ 3) (other number will use includes values set): ";
    try {
        std::cin >> scale_factor;
        if (std::cin.fail()) {
            throw std::runtime_error("Invalid input. Please enter a number.");
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    if (scale_factor < 1 || scale_factor > 3) {
        std::cerr << "Using list of scaling..." << std::endl;
        return -1;
    }

    return scale_factor;
}

void save_image(const std::string& path, const cv::Mat& image) {
    if (image.empty()) {
        throw std::runtime_error("Cannot save an empty image. Ensure the image is processed correctly.");
    }

    // Resolve the absolute path for debugging
    std::filesystem::path resolved_path = std::filesystem::absolute(path);

    // Ensure the directory exists
    std::filesystem::path directory = resolved_path.parent_path();
    if (!std::filesystem::exists(directory)) {
        try {
            std::filesystem::create_directories(directory);
            std::cout << "Created directory: " << directory << "\n";
        }
        catch (const std::exception& e) {
            throw std::runtime_error("Failed to create directory: " + directory.string() + ". Exception: " + e.what());
        }
    }

    // Determine the file extension
    std::string extension = resolved_path.extension().string();
    std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);

    // Set compression parameters based on the file format
    std::vector<int> compression_params;
    if (extension == ".jpg" || extension == ".jpeg") {
        compression_params.push_back(cv::IMWRITE_JPEG_QUALITY);
        compression_params.push_back(90); // Adjust quality (1-100, higher is better quality)
    }
    else if (extension == ".png") {
        compression_params.push_back(cv::IMWRITE_PNG_COMPRESSION);
        compression_params.push_back(3); // Adjust compression level (0-9, lower is faster)
    }
    else {
        throw std::runtime_error("Unsupported file format for saving: " + extension);
    }

    // Attempt to save the image with compression
    try {
        if (!cv::imwrite(resolved_path.string(), image, compression_params)) {
            throw std::runtime_error("cv::imwrite failed to save the image.");
        }
    }
    catch (const std::exception& e) {
        throw std::runtime_error("Failed to save compressed image: " + resolved_path.string() + ". Exception: " + e.what());
    }

    std::cout << "Image saved successfully" << std::endl;
}

void update_process_log(const std::string& process_method, Image_Process img) {
    std::string log_folder = "../logfolder";
    std::string log_file_path = log_folder + "/omp_process_log.txt";

    // Check if the folder exists, and create it if necessary
    if (!std::filesystem::exists(log_folder)) {
        try {
            std::filesystem::create_directories(log_folder);
            std::cout << "Created log folder: " << log_folder << "\n"; // Debug
        }
        catch (const std::exception& e) {
            throw std::runtime_error("Failed to create log folder: " + log_folder + ". Error: " + e.what());
        }
    }

    // Check if the file exists, and create it if necessary
    if (!std::filesystem::exists(log_file_path)) {
        std::ofstream create_file(log_file_path);
        if (!create_file.is_open()) {
            throw std::runtime_error("Failed to create process_log.txt in " + log_folder);
        }
        create_file.close();
        std::cout << "Created log file: " << log_file_path << "\n"; // Debug
    }

    // Open the file in append mode
    std::fstream log_file(log_file_path, std::ios::app);
    if (!log_file.is_open()) {
        throw std::runtime_error("Failed to open process_log.txt for writing in " + log_folder);
    }

    // Get the current date and time
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm local_time;

    if (localtime_s(&local_time, &now_time) != 0) {
        throw std::runtime_error("Failed to convert time to local time.");
    }

    // Write the log entry
    log_file << "\n" << std::put_time(&local_time, "%Y-%m-%d %H:%M:%S") << ":\n"
        << img.toString();

    log_file.close();
    std::cout << "Log entry written to: " << log_file_path << "\n"; // Debug
}

bool is_csv_file_empty(const std::string& csv_file_path) {
    // Open the CSV file in read mode
    std::ifstream csv_file(csv_file_path, std::ios::in);
    if (!csv_file.is_open()) {
        throw std::runtime_error("Failed to open CSV file: " + csv_file_path);
    }

    // Check if the file is empty
    csv_file.seekg(0, std::ios::end);
    bool is_empty = (csv_file.tellg() == 0);
    csv_file.close();

    return is_empty;
}

void write_to_csv(const Image_Process& images, std::string method) {
    std::string log_folder = "../logfolder";
    std::string csv_file_path = log_folder + "/image_process_data.csv";

    // Check if the folder exists, and create it if necessary
    if (!std::filesystem::exists(log_folder)) {
        try {
            std::filesystem::create_directories(log_folder);
            std::cout << "Created log folder: " << log_folder << "\n"; // Debug
        }
        catch (const std::exception& e) {
            throw std::runtime_error("Failed to create log folder: " + log_folder + ". Error: " + e.what());
        }
    }

    // Open the CSV file in append mode
    std::ofstream csv_file(csv_file_path, std::ios::app);
    if (!csv_file.is_open()) {
        throw std::runtime_error("Failed to open CSV file for writing: " + csv_file_path);
    }

    // Write the CSV header only if the file is empty
    if (is_csv_file_empty(csv_file_path)) {
        csv_file << "ImageName,ImageSizeBefore,ImageSizeAfter,Dimension_Before,DimensionAfter,ProcessDateTime,ProcessedTime,ScaleFactor,SharpenLevel,ThreadUsed,ProcessMethod\n";
    }

    // Append the new record
    csv_file << images.toCsv() << "," << method << std::endl;

    csv_file.close();
    std::cout << "CSV data appended to: " << csv_file_path << "\n"; // Debug
}

void update_process_time(double timeTaken, std::string method) {
    std::string log_folder = "../logfolder";
    std::string log_file_path = log_folder + "/process_time.txt";

    // Check if the folder exists, and create it if necessary
    if (!std::filesystem::exists(log_folder)) {
        try {
            std::filesystem::create_directories(log_folder);
            std::cout << "Created log folder: " << log_folder << "\n"; // Debug
        }
        catch (const std::exception& e) {
            throw std::runtime_error("Failed to create log folder: " + log_folder + ". Error: " + e.what());
        }
    }

    // Check if the file exists, and create it if necessary
    if (!std::filesystem::exists(log_file_path)) {
        std::ofstream create_file(log_file_path);
        if (!create_file.is_open()) {
            throw std::runtime_error("Failed to create process_time.txt in " + log_folder);
        }
        create_file.close();
        std::cout << "Created log file: " << log_file_path << "\n"; // Debug
    }

    // Open the file in append mode
    std::fstream log_file(log_file_path, std::ios::app);
    if (!log_file.is_open()) {
        throw std::runtime_error("Failed to open process_time.txt for writing in " + log_folder);
    }

    // Get the current date and time
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm local_time;

    if (localtime_s(&local_time, &now_time) != 0) {
        throw std::runtime_error("Failed to convert time to local time.");
    }

    // Write the log entry
    log_file << "\nDateTime " << std::put_time(&local_time, "%Y-%m-%d %H:%M:%S") << ": \n"
        << "\t\tProcessing Method : " << method << "\n"
        << "Process Time Taken: " << timeTaken << " seconds\n";

    log_file.close();
}

