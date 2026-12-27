find_package(OpenCV 5.1.0 EXACT REQUIRED COMPONENTS 
    core 
    dnn 
    highgui 
    imgproc 
    objdetect 
    videoio
)

set(DEPENDENCIES ${OpenCV_LIBS})
