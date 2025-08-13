
#include <Arduino.h>
#include "WebServer.h"
#include "ESP32Camera.h"
#include "AudioTools.h"

// Web server port
const int WEB_SERVER_PORT = 80;

// Create web server instance
WebServer server(WEB_SERVER_PORT);

// Camera configuration
camera_config_t config;

void setup() {
    Serial.begin(115200);
    Serial.println("Starting ESP32 Video Doorbell");

    // Initialize camera
    initCamera();

    // Set up web server routes
    setupRoutes();

    // Start the web server
    server.begin();
}

void loop() {
    server.handleClient();
}

// Initialize camera with OV2640 sensor
void initCamera() {
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer   = LEDC_TIMER_0;
    config.pin_d0       = Y2_GPIO_NUM;
    config.pin_d1       = Y3_GPIO_NUM;
    config.pin_d2       = Y4_GPIO_NUM;
    config.pin_d3       = Y5_GPIO_NUM;
    config.pin_d4       = Y6_GPIO_NUM;
    config.pin_d5       = Y7_GPIO_NUM;
    config.pin_d6       = Y8_GPIO_NUM;
    config.pin_d7       = Y9_GPIO_NUM;
    config.pin_xclk     = XCLK_GPIO_NUM;
    config.pin_pclk     = PCLK_GPIO_NUM;
    config.pin_vsync   = VSYNC_GPIO_NUM;
    config.pin_href    = HREF_GPIO_NUM;
    config.pin_sscb_sda= SIOD_GPIO_NUM;
    config.pin_sscb_scl= SIOC_GPIO_NUM;
    config.pin_pwdn    = PWDN_GPIO_NUM;
    config.pin_reset   = RESET_GPIO_NUM;
    config.xclk_freq_hz = 20000000;
    config.pixel_format = PIXFORMAT_JPEG;

    // Initialize the camera
    if(esp_camera_init(&config) != ESP_OK) {
        Serial.println("Camera Init Failed");
        return;
    }
}

// Set up web server routes
void setupRoutes() {
    // Root route for live video feed
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        AsyncResponseStream *response = request->beginResponseStream("multipart/x-mixed-replace; boundary=frame");
        camera_fb_t * fb = NULL;
        while(true) {
            fb = esp_camera_fb_get();
            if(!fb) {
                Serial.println("Camera capture failed");
                continue;
            }
            response->addHeader("Content-Disposition", "inline; filename=capture.jpg");
            response->addHeader("Content-Type", "image/jpeg");
            response->write(fb->buf, fb->len);
            esp_camera_fb_return(fb);
        }
    });

    // Settings page
    server.on("/settings", HTTP_GET, [](AsyncWebServerRequest *request){
        String html = "<h1>Settings</h1><p>WiFi, Video, Audio configuration will go here</p>";
        request->send(200, "text/html", html);
    });
}

