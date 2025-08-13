
# ESP32 Video Doorbell System

This repository contains the software for an ESP32-based video doorbell system.

## Project Structure

- `outside_unit/` - Software for the outside unit (camera + microphone)
- `inside_unit/` - Software for the inside unit (display + speaker)

## Outside Unit Features

1. Live MJPEG video streaming
2. Two-way audio communication
3. Web server with basic controls
4. Settings page for configuration

## Libraries Used

- ESP32-Camera: For capturing MJPEG video
- ESP32_I2S_MIC + AudioTools: For audio recording/playback
- SerialTransfer: For UART/RS-485 communication
