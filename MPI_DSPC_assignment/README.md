## This is MPI image processing for the super resolution task.

It requires the setup of the OpenCV library and MPI (Message Passing Interface) environment to be installed in your system.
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

The step to install msMPI:
    1. Proceed to their official website: https://www.microsoft.com/en-us/download/details.aspx?id=105289
    2. Download the MPI setup and MPI sdk by clicking the download button and check the two checkboxes
    3. Run the Installer for both setup and sdk, next until finish
    4. After setup complete, add the path of MPI library to your system's PATH environment variable.
        4.1 Proceed to Start > enter 'environment variables' > Edit the system environment variables > Environment Variables (at the bottom right corner).
        4.2 Copy the path from MSMPI_BIN under system variable
        4.3 In the System Variables section, find the Path variable and click on 'Edit'.
        4.4 Click on 'New' and add paste the path that you'd copied.
    5. Click OK to close all the dialog boxes.

To set up the OpenCV and MPI library in Visual Studio 2022, follow these steps:
    1. In Vs2022, open the project and go to Project > Properties.
    2. In the left pane, select 'C/C++' > 'General'.
    3. In the right pane, find 'Additional Include Directories' and add the path to the OpenCV and MPI include directories.
            ``` <your openCv's 'include' path> ```  (e.g. C:\Users\user\Documents\liabraries\opencv\build\include)
            ``` C:\Program Files (x86)\Microsoft SDKs\MPI\Include ```   //direct copy the MPI include path from here

    4. In the left pane, select 'Linker' > 'General'.
    5. In the right pane, find 'Additional Library Directories' and add the path to the OpenCV and MPI library directories.
            ``` <your openCv's 'lib' path> ``` (e.g. C:\Users\user\Documents\liabraries\build\x64\vc16\lib)
            ``` C:\Program Files (x86)\Microsoft SDKs\MPI\Lib\x64 ```   //direct copy the MPI lib path from here

    6. In the left pane, select 'Linker' > 'Input'.
    7. In the right pane, find 'Additional Dependencies' and add both OpenCV libraries and MPI library files 
            ``` opencv_world4110.lib;opencv_world4110d.lib; ```
            ``` msmpi.lib; ```                                          //direct copy the dependencies here

    8. On the Configuration Properties > General > C++ Language Standard, Use ISO C++20 Standard (/std:c++20) to suit the filesystem usage in the code.
    9. Click Apply and OK to save the changes.
```

It is an image processing task that takes a low resolution image and upscales it to a higher resolution image using OpenCV and MPI.

The task is done using distributed processing with MPI, where each process handles a subset of the workload—either images or segments of images. The task is done under bilinear interpolation algorithm.

The task is done in a single function that takes a list of images and a scale factor as input. The function returns a list of upscaled images.

To use the application, you cannot just double click the executable. You must launch it through the MPI runtime. (For parallel purpose)
```
If use terminal, you have to perform the following steps:
    1. proceed to the folder where the compiled application is located (in project folder/x64/debug).
    2. move or copy the application back to the project folder where the source code is located (in project folder).
    3. right click on the empty space in the folder and select "Open in Terminal" or "Open Command Prompt Here" (or you can use the shortcut Shift + Right Click).
    4. run the following command:
   mpiexec -n <number of processes> <exe name> <image name> <scale factor>
    e.g.
     mpiexec -n 16 MPI_DSPC_assignment.exe image.jpg 2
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
