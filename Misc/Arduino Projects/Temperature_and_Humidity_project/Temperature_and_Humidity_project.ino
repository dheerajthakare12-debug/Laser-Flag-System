#include "DHT.h"

// --- Define the LED Pin and Sensor Pins ---
#define LED_PIN 8 
#define DHTPIN 2 
#define DHTTYPE DHT22 

// --- Set the temperature threshold (in Celsius) ---
const float TempT = 26.0; // Change this value to test easily (e.g., set to 20.0)

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  Serial.println(F("Start Test"));
  dht.begin();
  
  // Set the LED Pin as an OUTPUT
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  delay(3000);

  float t = dht.readTemperature(); // Read Celsius temp
  float h = dht.readHumidity();
  
  // Check if read failed
  if (isnan(t)) {
    Serial.println(F("Failed to read from sensor! Check for issues."));
    // Turn LED off if there's an error
    digitalWrite(LED_PIN, LOW); 
    return;
  }
  
  Serial.print(F("Current Humidity: "));
  Serial.print(h);
  Serial.print(F("% Current Temp: "));
  Serial.print(t);
  Serial.print(F("°C | Threshold: "));
  Serial.print(TempT);
  
  if (t >= TempT) {
    // Turn the LED ON
    digitalWrite(LED_PIN, HIGH); 
    Serial.println(F("°C Light: ON!"));
  } else {
    // Turn the LED OFF
    digitalWrite(LED_PIN, LOW); 
    Serial.println(F("°C Light: OFF"));
  }
}