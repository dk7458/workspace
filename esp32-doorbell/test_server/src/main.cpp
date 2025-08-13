




#include <WiFi.h>
#include <WebServer.h>

// WiFi credentials - replace with your actual credentials
const char* ssid = "YourSSID";
const char* password = "YourPassword";

// Web server on port 80
WebServer server(80);

// Simple HTML content for testing
const char* htmlContent = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Test Web Server</title>
</head>
<body>
  <h1>ESP32 Test Web Server</h1>
  <p>This is a test page to verify web server functionality.</p>
</body>
</html>
)rawliteral";

// Handle root URL
void handleRoot() {
  server.send(200, "text/html", htmlContent);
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

  // Set up web server
  server.on("/", HTTP_GET, handleRoot);

  // Start the server
  server.begin();
  Serial.println("Web server started!");
}

void loop() {
  server.handleClient();
}



