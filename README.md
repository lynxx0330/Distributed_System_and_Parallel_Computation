## Distributed & Parallel Computing Project: Image Super Resolution Tool

*Accelerating Image Processing using CUDA, OpenMP, and MPI*

## Project Goal & Technical Focus

This project explores various **distributed and parallel computing models** to optimize the performance of a computationally intensive task: **Image Super Resolution**. The goal is to compare the speedup achieved across different architectures and programming models.

The application is engineered in **C/C++ (Microsoft Visual Studio)** to demonstrate proficiency in low-level memory management and high-performance computing techniques.

-----

## Implemented Parallel Processing Models

The application is designed to switch processing modes via a command-line flag (`--mode`) to showcase four distinct implementation paradigms:

| Mode | Technology | Paradigm | Technical Focus |
| :--- | :--- | :--- | :--- |
| **`serial`** | C/C++ | Sequential | Baseline performance measurement for comparison. |
| **`openmp`** | **OpenMP** | Shared Memory Parallelism | Utilizing multi-core CPUs for parallel loop execution and load balancing. |
| **`cuda`** | **NVIDIA CUDA Toolkit** | GPU Parallelism (Massive Threading) | Leveraging NVIDIA GPU architecture for maximum throughput and demonstrating GPU memory management. |
| **`mpi`** | **Microsoft MPI (MS-MPI)** | Distributed Memory Parallelism | Using message passing for concurrent calculation across multiple processes or nodes. |

## Usage and Performance

The application processes the first valid image within a specified folder path and saves the upscaled result. The core demonstration is achieved by comparing execution times across the different modes.

### Command Line Usage

The application requires a folder path containing the input image.

```
# General Syntax:
> [ApplicationName] [Folder/Path] --mode [MODE]

# Example using CUDA for GPU acceleration:
> ImageSuperResolution.exe C:\images\test --mode cuda
```

### Supported Formats & Output

  * **Input Formats:** JPG, JPEG, PNG
  * **Output:** The upscaled image is saved in the input folder with `_upscaled` appended to the filename.

-----

## Required Setup & Dependencies

To compile and run all modes of this high-performance application, specific toolkits are required. We recommend using **Microsoft Visual Studio with C/C++** as the development environment.

| Dependency | Purpose | Reference Link |
| :--- | :--- | :--- |
| **OpenMP Support** | Required for the `openmp` mode. | Supported natively by modern compilers (e.g., GCC, MSVC). |
| **NVIDIA CUDA Toolkit** | Required for the **`cuda`** mode and GPU acceleration. | [NVIDIA CUDA Toolkit Download](https://developer.nvidia.com/cuda-toolkit) |
| **Microsoft MPI (MS-MPI)** | Required for the **`mpi`** mode and distributed calculations. | [Microsoft MPI SDK and Redistributable](https://learn.microsoft.com/en-us/message-passing-interface/microsoft-mpi) |

> Please refer to the dedicated `README` files within the respective OpenMP, CUDA, and MPI sub-directories for detailed project setup and configuration instructions.
