#include <WiFi.h>
#include <WebServer.h>

// Replace with your network credentials
const char* ssid = "Souljaboytelem";
const char* password = "felo@007";

// LED pins
#define LED1 23
#define LED2 22
#define LED3 21

// Variable to store the HTTP request
String header;

// Current output state
String led1State = "off";
String led2State = "off";
String led3State = "off";

// Set web server port number to 80
WebServer server(80);

void setup() {
  Serial.begin(115200);
  
  // Initialize the output variables as outputs
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  
  // Set outputs to LOW
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);

  // Connect to Wi-Fi network with SSID and password
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  // Print local IP address and start web server
  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  
  // Route for root / web page
  server.on("/", HTTP_GET, handleRoot);
  
  // Route to handle LED control
  server.on("/control", HTTP_GET, handleControl);
  
  // Start server
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}

void handleRoot() {
  String html = "<!DOCTYPE html><html>";
  html += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
  html += "<title>An Intelligent Light Systems - LED Control</title>";
  html += "<style>";
  html += "html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}";
  html += ".button { background-color: #4CAF50; border: none; color: white; padding: 16px 40px;";
  html += "text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}";
  html += ".button2 {background-color: #555555;}";
  html += ".header {background-color: #1a237e; color: white; padding: 20px;}";
  html += ".footer {background-color: #1a237e; color: white; padding: 10px; position: fixed; bottom: 0; width: 100%;}";
  html += "</style></head>";
  
  html += "<body>";
  html += "<div class=\"header\"><h1>Felix Ogenrwoth Systems</h1>";
  html += "<h2>Intelligent Lighting Control</h2></div>";
  
  html += "<p>LED 1 - State: " + led1State + "</p>";
  html += "<p><a href=\"/control?led=1\"><button class=\"button\">Toggle</button></a></p>";
  
  html += "<p>LED 2 - State: " + led2State + "</p>";
  html += "<p><a href=\"/control?led=2\"><button class=\"button\">Toggle</button></a></p>";
  
  html += "<p>LED 3 - State: " + led3State + "</p>";
  html += "<p><a href=\"/control?led=3\"><button class=\"button\">Toggle</button></a></p>";
  
  html += "<div class=\"footer\">";
  html += "<p>Felix Ogenrwoth  Systems &copy; 2025 | Team 3 Intelligent Light System</p>";
  html += "</div>";
  
  html += "</body></html>";
  
  server.send(200, "text/html", html);
}

void handleControl() {
  String ledNumber = server.arg("led");
  
  if (ledNumber == "1") {
    if (led1State == "off") {
      digitalWrite(LED1, HIGH);
      led1State = "on";
    } else {
      digitalWrite(LED1, LOW);
      led1State = "off";
    }
  } else if (ledNumber == "2") {
    if (led2State == "off") {
      digitalWrite(LED2, HIGH);
      led2State = "on";
    } else {
      digitalWrite(LED2, LOW);
      led2State = "off";
    }
  } else if (ledNumber == "3") {
    if (led3State == "off") {
      digitalWrite(LED3, HIGH);
      led3State = "on";
    } else {
      digitalWrite(LED3, LOW);
      led3State = "off";
    }
  }
  
  server.sendHeader("Location", "/");
  server.send(303);
}