





#include "webserver.h"
#include "camera.h"
#include <WiFi.h>
#include <WebServer.h>

// Web server configuration
#define WIFI_SSID "YourSSID"
#define WIFI_PASSWORD "YourPassword"

WebServer server(80);

// HTML content for the web page
const char* htmlContent = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>ESP32 Video Doorbell</title>
  <style>
    body { font-family: Arial; text-align: center; }
    .content { max-width: 600px; margin: auto; }
    video { width: 100%; height: auto; border: 1px solid #ccc; }
    .controls { margin-top: 20px; }
    button { padding: 10px 20px; margin: 5px; cursor: pointer; }
    a { text-decoration: none; color: blue; }
  </style>
</head>
<body>
  <div class="content">
    <h1>ESP32 Video Doorbell</h1>
    <video id="video" autoplay></video>
    <div class="controls">
      <button onclick="toggleAudio()">Toggle Audio</button>
      <a href="/settings">Settings</a>
    </div>
  </div>

  <script>
    var video = document.getElementById('video');
    var mjpegUrl = window.location.href + 'mjpeg';

    // Set up MJPEG stream
    video.src = mjpegUrl;
    video.onerror = function() {
      console.log('Error loading MJPEG stream');
    };

    function toggleAudio() {
      // Implement audio toggle functionality
      console.log('Audio toggle clicked');
    }
  </script>
</body>
</html>
)rawliteral";

// Settings page content
const char* settingsContent = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Settings - ESP32 Video Doorbell</title>
  <style>
    body { font-family: Arial; text-align: center; }
    .content { max-width: 600px; margin: auto; }
    form { display: inline-block; text-align: left; }
    label { display: block; margin-top: 10px; }
    input[type="text"], input[type="password"] { width: 100%; padding: 8px; box-sizing: border-box; }
    button { padding: 10px 20px; margin-top: 20px; cursor: pointer; }
  </style>
</head>
<body>
  <div class="content">
    <h1>Settings</h1>
    <form action="/save-settings" method="POST">
      <label for="ssid">WiFi SSID:</label>
      <input type="text" id="ssid" name="ssid" required>

      <label for="password">WiFi Password:</label>
      <input type="password" id="password" name="password">

      <button type="submit">Save Settings</button>
    </form>
  </div>
</body>
</html>
)rawliteral";

// MJPEG stream handler
void handleMjpeg() {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Pragma", "no-cache");
  server.sendHeader("Connection", "close");

  // Set content type to multipart/x-mixed-replace for MJPEG streaming
  String response = "HTTP/1.1 200 OK\r\n";
  response += "Content-Type: multipart/x-mixed-replace; boundary=frame\r\n\r\n";

  server.send(200, "text/plain", ""); // Empty content to keep connection open

  // Start streaming frames
  while (true) {
    if (server.client().connected()) {
      uint8_t *buffer;
      size_t bufferSize = 64000; // Allocate a large enough buffer for JPEG frame

      if (captureFrame(buffer, bufferSize)) {
        String frameHeader = "--frame\r\n";
        frameHeader += "Content-Type: image/jpeg\r\n";
        frameHeader += "Content-Length: " + String(bufferSize) + "\r\n\r\n";

        server.client().write(frameHeader.c_str(), frameHeader.length());
        server.client().write(buffer, bufferSize);
        server.client().write("\r\n");

        // Free the buffer
        free(buffer);

        // Small delay between frames
        delay(50);
      } else {
        break; // Exit if frame capture fails
      }
    } else {
      break; // Client disconnected
    }
  }
}

// Handle root URL (main page)
void handleRoot() {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Pragma", "no-cache");
  server.send(200, "text/html", htmlContent);
}

// Handle settings page
void handleSettings() {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Pragma", "no-cache");
  server.send(200, "text/html", settingsContent);
}

// Handle settings save
void handleSaveSettings() {
  String ssid = server.arg("ssid");
  String password = server.arg("password");

  // Save to preferences or flash storage
  Serial.println("Saving settings: SSID=" + ssid + ", Password=" + password);

  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Pragma", "no-cache");
  server.send(200, "text/plain", "Settings saved!");
}

// Start the web server
void startWebServer() {
  // Connect to WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Connecting to WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected!");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  // Set up web server routes
  server.on("/", HTTP_GET, handleRoot);
  server.on("/mjpeg", HTTP_GET, handleMjpeg);
  server.on("/settings", HTTP_GET, handleSettings);
  server.on("/save-settings", HTTP_POST, handleSaveSettings);

  // Start the server
  server.begin();
  Serial.println("Web server started!");
}

// Handle web server requests in loop
void handleWebServer() {
  server.handleClient();
}





