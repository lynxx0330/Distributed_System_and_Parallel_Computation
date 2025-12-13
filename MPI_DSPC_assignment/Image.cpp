#include "Image.h"
#include <string>
#include <opencv2/opencv.hpp>

// Default constructor
Image_Process::Image_Process() = default;

// Destructor
Image_Process::~Image_Process() = default;

// Setter for imageName  
void Image_Process::setImageName(const std::string& name) {  
    imageName = name;  
}  

// Getter for imageName  
std::string Image_Process::getImageName() const {  
    return imageName;  
}  

// Setter for imageType  
void Image_Process::setImageType(const std::string& type) {  
    imageType = type;  
}  

// Getter for imageType  
std::string Image_Process::getImageType() const {  
    return imageType;  
}  

// Setter for input_image  
void Image_Process::setInputImage(const cv::Mat& image) {
    input_image = image;
}

// Getter for input_image  
cv::Mat Image_Process::getInputImage() const {
    return input_image;
}

// Setter for output_image  
void Image_Process::setOutputImage(const cv::Mat& image) {
    output_image = image;
}

// Getter for output_image  
cv::Mat Image_Process::getOutputImage() const {
    return output_image;
}

void Image_Process::setDimensionBefore(const std::string& dim) {
    dimension_before = dim;
}

std::string Image_Process::getDimensionBefore() const {
    return dimension_before;
}

void Image_Process::setDimensionAfter(const std::string& dim) {
    dimension_after = dim;
}

std::string Image_Process::getDimensionAfter() const {
    return dimension_after;
}

// Setter for scale_factor  
void Image_Process::setScaleFactor(double scale) {  
    scale_factor = scale;  
}  

// Getter for scale_factor  
double Image_Process::getScaleFactor() const {  
    return scale_factor;  
}  

// Setter for sharpen_level  
void Image_Process::setSharpenLevel(double sharpen) {  
    sharpen_level = sharpen;  
}  

// Getter for sharpen_level  
double Image_Process::getSharpenLevel() const {  
    return sharpen_level;  
}

// Setter for image_size
void Image_Process::setImageSizeBefore(double size) { 
    image_size_before = size;
}

// Getter for image_size
double Image_Process::getImageSizeBefore() const { 
    return image_size_before;
}

// Setter for image_size_after
void Image_Process::setImageSizeAfter(double size) { 
	image_size_after = size;
}

//Getter for image_size_after
double Image_Process::getImageSizeAfter() const {
	return image_size_after;
}

// Setter for process_dateTime
void Image_Process::setProcessDateTime(const std::string& dateTime) {
    process_dateTime = dateTime;
}

// Getter for process_dateTime
std::string Image_Process::getProcessDateTime() const {
    return process_dateTime;
}

// Setter for processed_time
void Image_Process::setProcessedTime(double time) {
    processed_time = time;
}

// Getter for processed_time
double Image_Process::getProcessedTime() const {
    return processed_time;
}

// Setter for thread used
void Image_Process::setThreadsUsed(int threads) {
	threads_used = threads;
}

std::string Image_Process::toString() const {
    return "\t\tImageName: " + imageName + imageType + "\n" +
           "\t\tImageSizeBefore: " + std::to_string(image_size_before) + " KB\n" +
		   "\t\tImageSizeAfter: " + std::to_string(image_size_after) + " KB\n" +
           "\t\tDimensionBefore: " + dimension_before + "\n" +
           "\t\tDimensionAfter: " + dimension_after + "\n" +
           "\t\tProcessDateTime: " + process_dateTime + "\n" +
           "\t\tProcessedTime: " + std::to_string(processed_time) + " s\n" +
           "\t\tScaleFactor: " + std::to_string(scale_factor) + "\n" +
           "\t\tSharpenLevel: " + std::to_string(sharpen_level) + "\n";
	        "\t\tThreadsUsed: " + std::to_string(threads_used) + "\n";
}

std::string Image_Process::toCsv() const {
    return "\'" + imageName + imageType + "\'," + std::to_string(image_size_before) + "," + std::to_string(image_size_after) + "," +
           dimension_before + "," + dimension_after + "," + process_dateTime + "," + std::to_string(processed_time) + "," +
           std::to_string(scale_factor) + "," + std::to_string(sharpen_level) + "," + std::to_string(threads_used);
}