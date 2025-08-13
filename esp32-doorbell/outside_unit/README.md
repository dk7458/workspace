

# Outside Unit Software

This directory contains the software for the outside unit of the ESP32 video doorbell system.

## Features

1. **Live Video Streaming**: MJPEG streaming via web server
2. **Audio Capture**: I2S microphone input
3. **Web Interface**: Basic controls and settings page
4. **WiFi Configuration**: Built-in WiFi setup

## Project Structure

- `src/` - Source code files
  - `main.cpp` - Main application entry point
  - `camera.h/cpp` - Camera module for video capture
  - `webserver.h/cpp` - Web server module for serving content
  - `audio.h/cpp` - Audio module for microphone input

## Development Setup

### Prerequisites

- PlatformIO installed
- ESP32-S3 development board
- OV2640 camera module
- I2S microphone

### Building and Uploading

1. Open the project in PlatformIO
2. Select the correct board (ESP32-S3)
3. Build and upload using PlatformIO

### Configuration

Edit `platformio.ini` to match your development environment:
- Adjust `upload_port` to match your serial port
- Configure WiFi credentials in `src/webserver.cpp`

## Next Steps

1. **Implement two-way audio**: Add I2S speaker output
2. **Enhance web interface**: Add more controls and settings
3. **Optimize performance**: Fine-tune buffer sizes and frame rates
4. **Add security**: Implement authentication for the web server

