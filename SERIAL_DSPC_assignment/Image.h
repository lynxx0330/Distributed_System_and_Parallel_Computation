#pragma once
#include <string>
#include <opencv2/opencv.hpp>

class Image_Process
{
private:
    std::string imageName;
    std::string imageType;  //.png .jpg .jpeg   
    double image_size_before = 0.0;      //800kb
    double image_size_after = 0.0;       //800kb
    cv::Mat input_image;
    cv::Mat output_image;
    std::string dimension_before;
    std::string dimension_after;
    std::string process_dateTime;
    double processed_time = 0.0;    //0.03s = 30ms
    double scale_factor = 1.0;      //1~3
    double sharpen_level = 0.0;
    int threads_used = 0;

public:
    // Default constructor and destructor
    Image_Process();
    ~Image_Process();

    // Setter for imageName  
    void setImageName(const std::string& name);

    // Getter for imageName  
    std::string getImageName() const;

    // Setter for imageType  
    void setImageType(const std::string& type);

    // Getter for imageType  
    std::string getImageType() const;

    // Setter for input_image  
    void setInputImage(const cv::Mat& image);

    // Getter for input_image  
    cv::Mat getInputImage() const;

    // Setter for output_image  
    void setOutputImage(const cv::Mat& image);

    // Getter for output_image  
    cv::Mat getOutputImage() const;

    void setDimensionBefore(const std::string& dim);

    std::string getDimensionBefore() const;

    void setDimensionAfter(const std::string& dim);

    std::string getDimensionAfter() const;

    // Setter for scale_factor  
    void setScaleFactor(double scale);

    // Getter for scale_factor  
    double getScaleFactor() const;

    // Setter for sharpen_level  
    void setSharpenLevel(double sharpen);

    // Getter for sharpen_level  
    double getSharpenLevel() const;

    // Setter for image_size_before
    void setImageSizeBefore(double size);

    // Getter for image_size_before
    double getImageSizeBefore() const;

    // Setter for image_size_after
    void setImageSizeAfter(double size);

    // Getter for image_size_after
    double getImageSizeAfter() const;

    // Setter for process_dateTime
    void setProcessDateTime(const std::string& dateTime);

    // Getter for process_dateTime
    std::string getProcessDateTime() const;

    // Setter for processed_time
    void setProcessedTime(double time);

    // Getter for processed_time
    double getProcessedTime() const;

    // Setter for threads_used
    void setThreadsUsed(int threads);

    std::string toString() const;

    std::string toCsv() const;
};

