#include <mpi.h>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <string>
#include <chrono>
#include <iomanip>
#include <vector>
#include <stdexcept>

#include "util.h"
#include "Image.h"

// Function to broadcast folder path
void broadcastFolderPath(std::string& folder_path, int rank) {
    int folder_path_length = folder_path.size();
    MPI_Bcast(&folder_path_length, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank != 0) {
        folder_path.resize(folder_path_length);
    }
    MPI_Bcast(folder_path.data(), folder_path_length, MPI_CHAR, 0, MPI_COMM_WORLD);
}

// Function to broadcast Image_Process object
void broadcastImageProcess(Image_Process& image_process, int rank) {
    // Serialize the necessary attributes of Image_Process
    std::string imageName = image_process.getImageName();
    std::string imageType = image_process.getImageType();
    double scaleFactor = image_process.getScaleFactor();
    double sharpenLevel = image_process.getSharpenLevel();
    std::string dimensionBefore = image_process.getDimensionBefore();
    double imageSizeBefore = image_process.getImageSizeBefore();

    // Broadcast attributes
    int nameLength = imageName.size();
    MPI_Bcast(&nameLength, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (rank != 0) imageName.resize(nameLength);
    MPI_Bcast(imageName.data(), nameLength, MPI_CHAR, 0, MPI_COMM_WORLD);

    int typeLength = imageType.size();
    MPI_Bcast(&typeLength, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (rank != 0) imageType.resize(typeLength);
    MPI_Bcast(imageType.data(), typeLength, MPI_CHAR, 0, MPI_COMM_WORLD);

    MPI_Bcast(&scaleFactor, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Bcast(&sharpenLevel, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    int dimLength = dimensionBefore.size();
    MPI_Bcast(&dimLength, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (rank != 0) dimensionBefore.resize(dimLength);
    MPI_Bcast(dimensionBefore.data(), dimLength, MPI_CHAR, 0, MPI_COMM_WORLD);

    MPI_Bcast(&imageSizeBefore, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    // Update Image_Process object for non-rank-0 processes
    if (rank != 0) {
        image_process.setImageName(imageName);
        image_process.setImageType(imageType);
        image_process.setScaleFactor(scaleFactor);
        image_process.setSharpenLevel(sharpenLevel);
        image_process.setDimensionBefore(dimensionBefore);
        image_process.setImageSizeBefore(imageSizeBefore);
    }
}

// Function to split image into segments
void splitImage(Image_Process image_process, std::vector<cv::Mat>& segments, int rank, int size) {
    // Cyclic distribution of the image into segments
    const cv::Mat& input_image = image_process.getInputImage();
    int rows = input_image.rows;
    int block_size = rows / size;
    int start_row = rank * block_size;
    int end_row = (rank == size - 1) ? rows : start_row + block_size;

    segments.push_back(input_image.rowRange(start_row, end_row).clone());
}

cv::Mat mergeSegments(const std::vector<cv::Mat>& segments, int resized_rows, int resized_cols, int size) {
    // Validate matrix dimensions before merging
    if (segments.empty() || segments[0].empty()) {
        throw std::runtime_error("Segments are empty before merging.");
    }

    // Debugging logs for merging
    std::cout << "Merging segments. Total segments: " << segments.size() << "\n";

    cv::Mat output_image(resized_rows, resized_cols, segments[0].type());
    int block_size = resized_rows / size;

    for (int i = 0; i < size; ++i) {
        int start_row = i * block_size;
        int end_row = (i == size - 1) ? resized_rows : start_row + block_size;

        // Debugging logs
        std::cout << "Processing segment " << i << ": start_row=" << start_row << ", end_row=" << end_row << "\n";
        std::cout << "Segment size: " << segments[i].rows << "x" << segments[i].cols << "\n";

        // Validate dimensions
        if (segments[i].rows != (end_row - start_row) || segments[i].cols != resized_cols) {
            throw std::runtime_error("Segment dimensions do not match the expected size for merging.");
        }

        // Copy segment to output image
        segments[i].copyTo(output_image.rowRange(start_row, end_row));
    }
    return output_image;
}

// Function to process a single image segment
void processSegment(cv::Mat& segment, const Image_Process& image_process) {
    double scale_factor = image_process.getScaleFactor();
    int new_rows = static_cast<int>(segment.rows * scale_factor);
    int new_cols = static_cast<int>(segment.cols * scale_factor);

    // Validate matrix dimensions
    if (segment.empty() || segment.rows <= 0 || segment.cols <= 0) {
        throw std::runtime_error("Invalid segment dimensions: " + std::to_string(segment.rows) + "x" + std::to_string(segment.cols));
    }

    cv::Mat resized_segment(new_rows, new_cols, segment.type());

    for (int i = 0; i < new_rows; ++i) {
        for (int j = 0; j < new_cols; ++j) {
            double src_x = j / scale_factor;
            double src_y = i / scale_factor;

            int x1 = static_cast<int>(std::floor(src_x));
            int y1 = static_cast<int>(std::floor(src_y));
            int x2 = std::min(x1 + 1, segment.cols - 1);
            int y2 = std::min(y1 + 1, segment.rows - 1);

            double alpha = src_x - x1;
            double beta = src_y - y1;

            for (int c = 0; c < segment.channels(); ++c) {
                double I_top = (1 - alpha) * segment.at<cv::Vec3b>(y1, x1)[c] + alpha * segment.at<cv::Vec3b>(y1, x2)[c];
                double I_bottom = (1 - alpha) * segment.at<cv::Vec3b>(y2, x1)[c] + alpha * segment.at<cv::Vec3b>(y2, x2)[c];
                double I_final = (1 - beta) * I_top + beta * I_bottom;

                resized_segment.at<cv::Vec3b>(i, j)[c] = cv::saturate_cast<uchar>(I_final);
            }
        }
    }

    segment = resized_segment;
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
    cv::threshold(hsv_channels[1], hsv_channels[1], 255, 255, cv::THRESH_TRUNC);

    cv::merge(hsv_channels, hsv_image);
    cv::cvtColor(hsv_image, img, cv::COLOR_HSV2BGR);
}

// Validate MPI communication
void validateMPICommunication(const cv::Mat& segment, int rank) {
    if (segment.empty()) {
        throw std::runtime_error("Rank " + std::to_string(rank) + ": Segment is empty before MPI communication.");
    }
    std::cout << "Rank " << rank << ": Segment size before MPI communication: " << segment.rows << "x" << segment.cols << "\n";
}

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    std::vector<Image_Process> image_list;
    std::string folder_path;
    double scale_factor = 1.0, sharpen_level = 2.0;
    if (rank == 0) {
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
    }
    int num_images = image_list.size();
    double full_process_time = 0.0;
    MPI_Bcast(&num_images, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (rank != 0) image_list.resize(num_images);
    if (rank == 0) {
        full_process_time = MPI_Wtime();
    }

    for (int idx = 0; idx < num_images; ++idx) {
        Image_Process& imgp = image_list[idx];
		imgp.setThreadsUsed(size);
        // Only rank 0 tracks the full-image processing time
        double image_t0 = 0;
        if (rank == 0) {
            image_t0 = MPI_Wtime();
        }

        // Rank0 init and broadcast metadata
        if (rank == 0) {
            imgp.setScaleFactor(scale_factor);
            imgp.setSharpenLevel(sharpen_level);
            std::string path = folder_path + "/" + imgp.getImageName() + imgp.getImageType();
            cv::Mat in;

            std::filesystem::path img_path(path);
            double imageSize = static_cast<double>(std::filesystem::file_size(img_path)) / 1024.0; // in KB
            imgp.setImageSizeBefore(imageSize);

            read_image(path, in);
            imgp.setInputImage(in);
			//imgp.setImageSizeBefore(in.total() * in.channels() / 1024.0);
			imgp.setDimensionBefore(std::to_string(in.rows) + " x " + std::to_string(in.cols));
        }
        broadcastImageProcess(imgp, rank);

        // Broadcast image matrix
        cv::Mat inImage = imgp.getInputImage();
        int rows = inImage.rows, cols = inImage.cols, type = inImage.type();
        MPI_Bcast(&rows, 1, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Bcast(&cols, 1, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Bcast(&type, 1, MPI_INT, 0, MPI_COMM_WORLD);
        if (rank != 0) inImage.create(rows, cols, type);
        MPI_Bcast(inImage.data, rows * cols * inImage.elemSize(), MPI_BYTE, 0, MPI_COMM_WORLD);

        // Compute local block
        int base = rows / size, rem = rows % size;
        int start = rank * base + std::min(rank, rem);
        int count = base + (rank < rem ? 1 : 0);
        cv::Mat local = inImage.rowRange(start, start + count).clone();

        // Process segment (no per-segment timing)
        processSegment(local, imgp);

        // Gather processed blocks
        int out_cols = static_cast<int>(cols * imgp.getScaleFactor());
        int out_rows = static_cast<int>(rows * imgp.getScaleFactor());
        int elemSize = inImage.elemSize();
        int local_bytes = local.rows * local.cols * elemSize;

        std::vector<int> recvcounts, displs;
        std::vector<uchar> gathered;
        if (rank == 0) {
            recvcounts.resize(size);
            displs.resize(size);
            int offset = 0;
            for (int r = 0; r < size; ++r) {
                int origBlock = base + (r < rem ? 1 : 0);
                int scaledBlock = static_cast<int>(origBlock * imgp.getScaleFactor());
                recvcounts[r] = scaledBlock * out_cols * elemSize;
                displs[r] = offset;
                offset += recvcounts[r];
            }
            gathered.resize(offset);
        }
        MPI_Gatherv(
            local.data, local_bytes, MPI_BYTE,
            rank == 0 ? gathered.data() : nullptr,
            rank == 0 ? recvcounts.data() : nullptr,
            rank == 0 ? displs.data() : nullptr,
            MPI_BYTE, 0, MPI_COMM_WORLD
        );

        if (rank == 0) {
            // Build output image
            cv::Mat output(out_rows, out_cols, type, gathered.data());

            // Record processing time for the entire image
            double fullTime = MPI_Wtime() - image_t0;
            imgp.setProcessedTime(fullTime);

            //apply post processing
			apply_postProcessing(output);

            // Set other recorded attributes
			imgp.setOutputImage(output);
            imgp.setDimensionAfter(std::to_string(output.rows) + " x " + std::to_string(output.cols));
            imgp.setImageSizeAfter(output.total() * output.channels() / 1024.0);
            {
                auto now = std::chrono::system_clock::now();
                std::time_t now_time = std::chrono::system_clock::to_time_t(now);
                std::tm local_tm;
                localtime_s(&local_tm, &now_time);
                std::ostringstream dtss;
                dtss << std::put_time(&local_tm, "%Y-%m-%d %H:%M:%S");
                imgp.setProcessDateTime(dtss.str());
            }

            // Save and log
            std::ostringstream oss;
			oss << std::fixed << std::setprecision(1) << imgp.getScaleFactor();
            std::string output_path = "./processed_image/MPI_" + imgp.getImageName() + "_sc" + oss.str() + imgp.getImageType();
            try {
                save_image(output_path, imgp.getOutputImage());
            }
            catch (const std::exception& e) {
                std::cerr << "Error: " << e.what() << "\n";
                return -1;
            }
            update_process_log("MPI", imgp);
            write_to_csv(imgp, "MPI");

        }

        MPI_Barrier(MPI_COMM_WORLD);
    }
	if (rank == 0) {
        update_process_time(full_process_time - MPI_Wtime(), "MPI");
	}

    MPI_Finalize();
    return 0;
}