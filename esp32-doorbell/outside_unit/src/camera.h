



#ifndef CAMERA_H
#define CAMERA_H

#include <Arduino.h>

// Camera initialization function
bool initCamera();

// Function to capture a frame (for MJPEG streaming)
bool captureFrame(uint8_t *buffer, size_t bufferSize);

// Get camera frame size
void getFrameSize(size_t &width, size_t &height);

#endif // CAMERA_H



