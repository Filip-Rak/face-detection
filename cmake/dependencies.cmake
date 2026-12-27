find_package(OpenCV REQUIRED COMPONENTS core dnn highgui imgproc objdetect videoio)

set(DEPENDENCIES ${OpenCV_LIBS})
