


#include <Arduino.h>
#include "camera.h"
#include "webserver.h"
#include "audio.h"

// Main setup function
void setup() {
    Serial.begin(115200);
    Serial.println("Starting ESP32 Video Doorbell");

    // Initialize camera
    if (!initCamera()) {
        Serial.println("Failed to initialize camera!");
        while (true) {}
    }

    // Initialize audio
    if (!initAudio()) {
        Serial.println("Failed to initialize audio!");
        while (true) {}
    }

    // Start web server
    startWebServer();
}

// Main loop function
void loop() {
    // Handle web server requests
    handleWebServer();

    // Process audio (if needed)
    processAudio();
}


