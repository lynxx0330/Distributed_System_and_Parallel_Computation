### This is OpenMP image processing for the super resolution task.

It requires the setup of the OpenCV library to be installed in your system.

```
The step to install the OpenCV library is as follows:
     1. Proceed to their official website: https://opencv.org/releases/.
     2. Download the latest version of OpenCV according to your operating system.
     3. Extract the downloaded file to a location of your choice (in our case is users\documents\liabraries\opencv).
     4. Add the path to the OpenCV library to your system's PATH environment variable.
          4.1 Proceed to Start > enter 'environment variables' > Edit the system environment variables > Environment Variables (at the bottom right corner).
          4.2 In the System Variables section, find the Path variable and click on 'Edit'.
          4.3 Click on 'New' and add the 'bin' path to the OpenCV library (e.g., C:\Users\user\Documents\libraries\opencv\build\x64\vc16\bin).
     5. Click OK to close all the dialog boxes.

To set up the OpenCV library in Visual Studio 2022, follow these steps:
     1. In Vs2022, open the project and go to Project > Properties.
     2. In the left pane, select 'C/C++' > 'General'.
     3. In the right pane, find 'Additional Include Directories' and add the path to the OpenCV include directory.
     4. In the left pane, select 'Linker' > 'General'.
     5. In the right pane, find 'Additional Library Directories' and add the path to the OpenCV library directory.
     6. In the left pane, select 'Linker' > 'Input'.
     7. In the right pane, find 'Additional Dependencies' and add the OpenCV library files you need.
     8. On the Configuration Properties > General > C++ Language Standard, Use ISO C++20 Standard (/std:c++20) to suit the filesystem usage in the code.
     9. Enable OpenMP by going to C/C++ > Language > OpenMP Support and select Yes (/openmp).
     10. Click Apply and OK to save the changes.
```
It is an image processing task that takes a low resolution image and upscales it to a higher resolution image using OpenCV.

The task is done using OpenMP parallelism, meaning that each image is processed using multiple threads to increase performance. The task is done under bilinear interpolation algorithm.

The task is done in a single function that takes a list of images and a scale factor as input. The function returns a list of upscaled images.

To use the application, you can just double click on the compiled application.
```
If use terminal, you have to perform the following steps:
 1. proceed to the folder where the compiled application is located (in project folder/x64/debug).
 2. move or copy the application back to the project folder where the source code is located (in project folder).
 3. right click on the empty space in the folder and select "Open in Terminal" or "Open Command Prompt Here" (or you can use the shortcut Shift + Right Click).
 4. run the following command:
   <folder path> > super_resolution_openmp.exe <image name> <scale factor>
    e.g.
             e.g. <path to the folder> > OMP_DSPC_assignment.exe image.jpg 2
```
Additional Information:

<exe name> is the must to enter to run the application with the terminal

<image name> is the image name that you want to upscale, or you can enter "0" to process all the image in the given folder : assignment\raw_image
```
    ensure the folder arrangement is arrange as below: <path to> assignment
                                                        |-- raw_image
                                                        |-- <your project folder>
```
<scale factor> is the scale factor that you want to use to upscale the image, or you can enter "-1" to use a declared list of scale for the processing (from 1 to 3, interval 0.2)

<image name> and <scale factor> is not the must, if you leave them empty you will redirected to interactive Command-Line Interface.
