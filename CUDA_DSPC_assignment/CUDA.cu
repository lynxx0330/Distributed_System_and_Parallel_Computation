#include <cuda_runtime.h>
#include <device_launch_parameters.h>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <chrono>

#include "cuda.h"

using namespace std;

// CUDA device function for bilinear interpolation
__device__ double bilinear_interpolation_cuda(const uchar3* input, int x1, int y1, int x2, int y2, double alpha, double beta, int channel, int cols) {
    double I_top = (1 - alpha) * (channel == 0 ? input[y1 * cols + x1].x : (channel == 1 ? input[y1 * cols + x1].y : input[y1 * cols + x1].z)) +
        alpha * (channel == 0 ? input[y1 * cols + x2].x : (channel == 1 ? input[y1 * cols + x2].y : input[y1 * cols + x2].z));

    double I_bottom = (1 - alpha) * (channel == 0 ? input[y2 * cols + x1].x : (channel == 1 ? input[y2 * cols + x1].y : input[y2 * cols + x1].z)) +
        alpha * (channel == 0 ? input[y2 * cols + x2].x : (channel == 1 ? input[y2 * cols + x2].y : input[y2 * cols + x2].z));

    return (1 - beta) * I_top + beta * I_bottom;
}

// CUDA kernel using 2D grid/thread layout
__global__ void process_kernel(const uchar3* input, uchar3* output, int input_rows, int input_cols, int output_rows, int output_cols, double scale_factor) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x >= output_cols || y >= output_rows) return;

    double src_x = x / scale_factor;
    double src_y = y / scale_factor;

    int x1 = static_cast<int>(floor(src_x));
    int y1 = static_cast<int>(floor(src_y));
    int x2 = min(x1 + 1, input_cols - 1);
    int y2 = min(y1 + 1, input_rows - 1);

    double alpha = src_x - x1;
    double beta = src_y - y1;

    uchar3 interpolated;
    interpolated.x = bilinear_interpolation_cuda(input, x1, y1, x2, y2, alpha, beta, 0, input_cols);
    interpolated.y = bilinear_interpolation_cuda(input, x1, y1, x2, y2, alpha, beta, 1, input_cols);
    interpolated.z = bilinear_interpolation_cuda(input, x1, y1, x2, y2, alpha, beta, 2, input_cols);

    output[y * output_cols + x] = interpolated;
}

// CUDA processing function
double process_with_cuda(const cv::Mat& input_image, cv::Mat& output_image, double& scale_factor, double& threadUsed) {
    if (input_image.empty()) {
        throw std::runtime_error("Input image is empty.");
    }

    std::cout << "Processing with CUDA...\n";
    auto start_time = std::chrono::high_resolution_clock::now();

    int input_rows = input_image.rows;
    int input_cols = input_image.cols;
    int output_rows = static_cast<int>(input_rows * scale_factor);
    int output_cols = static_cast<int>(input_cols * scale_factor);

    output_image.create(output_rows, output_cols, CV_8UC3);

    uchar3* d_input = nullptr;
    uchar3* d_output = nullptr;

    size_t input_size = input_rows * input_cols * sizeof(uchar3);
    size_t output_size = output_rows * output_cols * sizeof(uchar3);

    cudaMalloc(&d_input, input_size);
    cudaMalloc(&d_output, output_size);

    cudaMemcpy(d_input, input_image.ptr<uchar3>(), input_size, cudaMemcpyHostToDevice);

    threadUsed = 12; // your limit

    // Set block size (e.g., 16x16 = 256 threads per block)
    dim3 blockDim(3, 3);

    // Calculate total threads needed
    double total_work_items = output_rows * output_cols;

    // Limit total number of blocks to not exceed maxThreads
    int totalThreads = std::min(total_work_items, threadUsed);

    // Grid size based on block size
    int grid_x = (totalThreads + blockDim.x * blockDim.y - 1) / (blockDim.x * blockDim.y);
    dim3 gridDim(grid_x, 1);


    cudaDeviceSynchronize();

    cudaMemcpy(output_image.ptr<uchar3>(), d_output, output_size, cudaMemcpyDeviceToHost);

    auto end_time = std::chrono::high_resolution_clock::now();
    double elapsed_time = std::chrono::duration<double>(end_time - start_time).count();

    std::cout << "CUDA processing completed in " << elapsed_time << " seconds.\n";

    cudaFree(d_input);
    cudaFree(d_output);

    return elapsed_time;
}
