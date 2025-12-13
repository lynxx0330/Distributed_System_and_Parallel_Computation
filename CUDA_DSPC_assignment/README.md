### This is CUDA image processing for the super resolution task.

It requires the setup of the OpenCV library and CUDA Toolkit to be installed in your system.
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

The step to install CUDA Toolkit: (Required NVIDIA GPU)
    1. Proceed to their official website: https://developer.nvidia.com/cuda-downloads.
    2. Download the latest version of CUDA Toolkit according to your operating system and GPU architecture.
    3. Run the installer and follow the instructions to install CUDA Toolkit.
    4. After installation, add the path of CUDA Toolkit to your system's PATH environment variable. (or select the automatically add to path option during setup)

To set up the OpenCV and CUDA in Visual Studio 2022, follow these steps:
    1. In Vs2022, open the project and go to Build Dependencies > Build Customizations, check on the CUDA customization tools in our case. (CUDA 12.8(.targets, .props))
    2. Then go to Project > Properties.
    3. In the Configuration Properties, select the 'VC++ Directories' > 'Include Directories'.
    4. Add:
            - the CUDA include directory (e.g., C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.0\include) or ($(CUDA_PATH)/include).
            - the CUDA library directory (e.g., C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.0\lib\x64) or ($(CUDA_PATH)/lib/x64).

    5. In the left pane, select 'C/C++' > 'General'.
    6. In the right pane, find 'Additional Include Directories' and add the path to the OpenCV and MPI include directories.
            ``` <your openCv's 'include' path> ```   (e.g. C:\Users\user\Documents\liabraries\opencv\build\include)

    7. In the left pane, select 'CUDA C/C++' > 'Command Line', add following command in the Additional Options:
            ``` -allow-unsupported-compiler -D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH ```

    8. In the left pane, select 'Linker' > 'General'.
    9. In the right pane, find 'Additional Library Directories' and add the path to the OpenCV and CUDA library directories.
            ``` <your openCv's 'lib' path> ``` (e.g. C:\Users\user\Documents\liabraries\build\x64\vc16\lib)
            ``` C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.0\lib\x64 ``` or ```$(CudaToolkitLibDir); ```  //direct copy the CUDA lib path from here
            
    10. Go to 'Linker' > 'Input'.
    11. In the right pane, find 'Additional Dependencies' and add both OpenCV libraries and CUDA library files 
            ``` opencv_world4110.lib;opencv_world4110d.lib; ```

    12. On the Configuration Properties > General > C++ Language Standard, Use ISO C++20 Standard (/std:c++20) to suit the filesystem usage in the code.
    13. Click Apply and OK to save the changes.
```

It is an image processing task that takes a low resolution image and upscales it to a higher resolution image using OpenCV and CUDA.

The task is done using GPU acceleration via CUDA. Each pixel transformation is offloaded to the GPU, enabling faster computation for large images. The task is done under bilinear interpolation algorithm.

The task is done in a single function that takes a list of images and a scale factor as input. The function returns a list of upscaled images.

To use the application, you can just double click on the compiled application.
```
If use terminal, you have to perform the following steps:
     1. proceed to the folder where the compiled application is located (in project folder/x64/debug).
     2. move or copy the application back to the project folder where the source code is located (in project folder).
     3. right click on the empty space in the folder and select "Open in Terminal" or "Open Command Prompt Here" (or you can use the shortcut Shift + Right Click).
     4. run the following command:
        <folder path> > <exe name> <image name> <scale factor>
        e.g. <path to the folder> > CUDA_DSPC_assignment.exe image.jpg 2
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
