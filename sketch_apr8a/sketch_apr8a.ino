#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>

const char* ssid = "#GigaSmartWiFi";  
const char* password = "no-passwor";  
const char* serverName = "http://10.115.252.16/esp32/insert.php";  

void setup() {  
  Serial.begin(115200);  
  WiFi.begin(ssid, password);  
  while (WiFi.status() != WL_CONNECTED) {  
    delay(500);  
    Serial.println("Connecting to WiFi...");  
  }  
  Serial.println("Connected to WiFi");  
  Serial.println(WiFi.localIP());  
}  

void loop() {  
  if (WiFi.status() == WL_CONNECTED) {  
    WiFiClient client; // Required for ESP8266
    HTTPClient http;  
    
    float temperature = 30.5;  
    float humidity = 75.2;  
    String postData = "temperature=" + String(temperature) + "&humidity=" + String(humidity);  
    
    // For ESP8266, we pass the client and the URL
    http.begin(client, serverName);  
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");  
    
    int httpResponseCode = http.POST(postData);  
    
    if (httpResponseCode > 0) {  
      String response = http.getString(); 
      Serial.println("Server Response: " + response);  
    } else {  
      Serial.print("Error code: ");  
      Serial.println(httpResponseCode);  
    }  
    http.end();  
  } else {  
    Serial.println("WiFi Disconnected");  
  }  
  delay(5000);  
}