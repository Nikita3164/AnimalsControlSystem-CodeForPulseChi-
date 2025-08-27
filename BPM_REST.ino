#include <PulseSensorPlayground.h>     // Includes the PulseSensorPlayground Library.   
#include <HTTPClient.h>
#include <WiFi.h>

//  Variables
const int PulseWire = 14;       // PulseSensor PURPLE WIRE connected to ANALOG PIN 0
const int LED = 2;          // The on-board Arduino LED, close to PIN 13.
int Threshold = 550;           // Determine which Signal to "count as a beat" and which to ignore.
                               // Use the "Gettting Started Project" to fine-tune Threshold Value beyond default setting.
                               // Otherwise leave the default "550" value. 
                               
PulseSensorPlayground pulseSensor;  // Creates an instance of the PulseSensorPlayground object called "pulseSensor"


// Подключение к Wi-Fi
void beginWiFi(){
  WiFi.mode(WIFI_STA);
  WiFi.begin("Nekit31", "Nekit228");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
}

void setup() {   

  Serial.begin(115200);          // For Serial Monitor
  delay(100);
  beginWiFi();
  delay(100);

  // Configure the PulseSensor object, by assigning our variables to it. 
  pulseSensor.analogInput(PulseWire);   
  pulseSensor.blinkOnPulse(LED);       //auto-magically blink Arduino's LED with heartbeat.
  pulseSensor.setThreshold(Threshold);   

  // Double-check the "pulseSensor" object was created and "began" seeing a signal. 
   if (pulseSensor.begin()) {
    Serial.println("We created a pulseSensor Object !");  //This prints one time at Arduino power-up,  or on Arduino reset.  
  }
}


void sendDataToServer(int value) {
  HTTPClient http;
  String url = "http://192.168.1.68:8000/api/sensor/";  // Локальный IP Django-сервера
  
  // Формируем JSON
  String payload = "{\"value\": " + String(value) + "}";
  
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  
  int httpCode = http.POST(payload);
  
  if (httpCode == HTTP_CODE_CREATED) {
    Serial.println("Data sent!");
  } else {
    Serial.printf("Error: %s\n", http.errorToString(httpCode).c_str());
  }
  
  http.end();
}


void loop() {
  Serial.println("ku");
  Serial.printf("Свободная RAM: %d байт\n", esp_get_free_heap_size());
  delay(20);
  if (pulseSensor.sawStartOfBeat()) {            // Constantly test to see if "a beat happened".
  int myBPM = pulseSensor.getBeatsPerMinute();  // Calls function on our pulseSensor object that returns BPM as an "int".
                                                // "myBPM" hold this BPM value now. 
  Serial.println("♥  A HeartBeat Happened ! "); // If test is "true", print a message "a heartbeat happened".
  Serial.print("BPM: ");                        // Print phrase "BPM: " 
  Serial.println(myBPM);                        // Print the value inside of myBPM. 
  }

  sendDataToServer(myBPM); 

  delay(60000);  //1 minute

}

  
