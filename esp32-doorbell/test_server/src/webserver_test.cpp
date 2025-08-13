




#include <WiFi.h>
#include <WebServer.h>

// WiFi credentials - replace with your actual credentials
const char* ssid = "YourSSID";
const char* password = "YourPassword";

// Web server on port 80
WebServer server(80);

// HTML content for the test page
const char* htmlContent = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>ESP32 Web Server Test</title>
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
    <h1>ESP32 Web Server Test</h1>
    <video id="video" autoplay muted></video>
    <div class="controls">
      <button onclick="toggleAudio()">Toggle Audio</button>
      <a href="/settings">Settings</a>
    </div>
  </div>

  <script>
    var video = document.getElementById('video');
    // Set up a dummy MJPEG stream URL
    video.src = 'data:image/jpeg;base64,iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mNkYPhfDwAChwGA60e6kgAAAABJRU5ErkJggg==';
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
  <title>Settings - ESP32 Web Server Test</title>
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

// Handle dummy MJPEG stream
void handleMjpeg() {
  // Send a simple response to keep connection open
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Pragma", "no-cache");

  String response = "HTTP/1.1 200 OK\r\n";
  response += "Content-Type: multipart/x-mixed-replace; boundary=frame\r\n\r\n";

  server.send(200, "text/plain", ""); // Empty content to keep connection open

  // Simulate frame data
  String frameHeader = "--frame\r\n";
  frameHeader += "Content-Type: image/jpeg\r\n";
  frameHeader += "Content-Length: 43\r\n\r\n";

  server.client().write(frameHeader.c_str(), frameHeader.length());
  server.client().write("iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mNkYPhfDwAChwGA60e6kgAAAABJRU5ErkJggg==", 86);
  server.client().write("\r\n");

  delay(100); // Small delay between frames
}

void setup() {
  Serial.begin(115200);

  // Connect to WiFi
  WiFi.begin(ssid, password);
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

void loop() {
  server.handleClient();
}




