


import http.server
import socketserver
import threading
import time
import requests

PORT = 8001

class CustomHTTPRequestHandler(http.server.SimpleHTTPRequestHandler):
    def do_GET(self):
        if self.path == '/':
            self.send_response(200)
            self.send_header('Content-type', 'text/html')
            self.end_headers()
            response = """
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
"""
            self.wfile.write(response.encode('utf-8'))
        elif self.path == '/settings':
            self.send_response(200)
            self.send_header('Content-type', 'text/html')
            self.end_headers()
            response = """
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
"""
            self.wfile.write(response.encode('utf-8'))
        elif self.path == '/mjpeg':
            self.send_response(200)
            self.send_header('Content-type', 'text/plain')
            self.end_headers()
            response = "HTTP/1.1 200 OK\r\nContent-Type: multipart/x-mixed-replace; boundary=frame\r\n\r\n"
            self.wfile.write(response.encode('utf-8'))
        else:
            super().do_GET()

def start_server():
    Handler = CustomHTTPRequestHandler
    with socketserver.TCPServer(("", PORT), Handler) as httpd:
        print(f"Serving at port {PORT}")
        httpd.serve_forever()

def test_webserver():
    # Wait for server to start
    time.sleep(2)

    try:
        # Test root page
        response = requests.get(f'http://localhost:{PORT}/')
        print(f"Root page status: {response.status_code}")

        # Test settings page
        response = requests.get(f'http://localhost:{PORT}/settings')
        print(f"Settings page status: {response.status_code}")

        # Test MJPEG stream
        response = requests.get(f'http://localhost:{PORT}/mjpeg')
        print(f"MJPEG stream status: {response.status_code}")

    except Exception as e:
        print(f"Error testing web server: {e}")

if __name__ == "__main__":
    # Start the web server in a separate thread
    server_thread = threading.Thread(target=start_server)
    server_thread.daemon = True
    server_thread.start()

    # Run tests
    test_webserver()
    print("Web server test completed")

    # Keep main thread alive for testing
    try:
        while True:
            time.sleep(1)
    except KeyboardInterrupt:
        print("Test completed")

