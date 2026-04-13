#include <Arduino.h>

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <ESP32Servo.h>

Servo myServo;
const int servoPin = 5; 

// Unique IDs for your BLE Service and Characteristic
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      std::string value = pCharacteristic->getValue(); 
      
      if (value.length() > 0) {
        if (value[0] == '1') {
          myServo.write(90); // Move to Vertical
          Serial.println(">> Signal Received: LIFTING (Horizontal/Block)");
        } else if (value[0] == '0') {
          myServo.write(0);  // Move to Horizontal
          Serial.println(">> Signal Received: DROPPING (Vertical/Rest)");
        }
      }
    }
};

void setup() {
  Serial.begin(115200);
  
  // --- Servo Configuration ---
  ESP32PWM::allocateTimer(0);
  myServo.setPeriodHertz(50); 
  
  // 1. Set the initial logical position to 90 (Vertical)
  myServo.write(90); 
  
  // 2. Now attach the pin. It will immediately hold 90 degrees.
  myServo.attach(servoPin, 500, 2400); 

  // --- BLE Configuration ---
  BLEDevice::init("Optic-Flag-01");
  
  Serial.print("Device MAC Address: ");
  Serial.println(BLEDevice::getAddress().toString().c_str());

  BLEServer *pServer = BLEDevice::createServer();
  BLEService *pService = pServer->createService(SERVICE_UUID);
  
  BLECharacteristic *pCharacteristic = pService->createCharacteristic(
                                         CHARACTERISTIC_UUID,
                                         BLECharacteristic::PROPERTY_READ |
                                         BLECharacteristic::PROPERTY_WRITE
                                       );

  pCharacteristic->setCallbacks(new MyCallbacks());
  pService->start();
  
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  BLEDevice::startAdvertising();
  
  Serial.println("BLE Flag System is LIVE. Default: VERTICAL");
}

void loop() 
{
  
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 2000) {
    Serial.println(">> Flag System: Active & Waiting for BLE...");
    lastPrint = millis();
  }
  delay(20); 
}