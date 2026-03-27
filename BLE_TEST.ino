#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
// include display libraries 
#include <Adafruit_SSD1306.h>
#include <Wire.h>


#define DEVICE_NAME "COORA_Goggles"
#define SERVICE_1_UUID "0d3a14c3-75f8-484c-8d1b-6201210119a1"
#define CHARACTERISTIC_1A_UUID "91f965bc-06ff-4b3b-8426-f1ac72732341"

//define display object

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


/*
  TODO
  [x] create BLE device
  
  [x] Create Server 
    []Bluetooth low energy
    []Bluetooth low energy

  [x] create Server Callbacks 

  [x] Create Service 

  [x] Create charactersitic
    [] Define a characteristic UUID
    [] Create a characteristic 
    [] Add Charactersitic to Service

  [x] create characteristic callback 
    [] create a sub class to override BLECharracteristicCallbacks
    [] send millis value every time request comes in?N 


*/
//callbak functions that get excuted whenever client connects to server. 
class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer){
    digitalWrite(2, HIGH); 
    Serial.println("Client Connected"); 
  }

  void onDisconnect(BLEServer *pServer){
    digitalWrite(2, LOW); 
    Serial.println("Client Disconnected");
    delay(200); 
    BLEDevice::startAdvertising(); 
  }
};

class MyCharacteristicCallbacks : public BLECharacteristicCallbacks {
  void onRead(BLECharacteristic *pCharacteristic){
    uint32_t currentMillis = millis() / 1000; 
    pCharacteristic->setValue(currentMillis);
  }

  void onWrite(BLECharacteristic *pCharacteristic){
    String rxValue = pCharacteristic->getValue(); 
    if(rxValue.length() > 0) {
      Serial.print("Received Bytes(in hexadecimal): ");
      for (int i = 0; i < rxValue.length(); i++){
        display.clearDisplay(); 
        display.setCursor(3,3);
        display.println();
        display.display();

        Serial.printf("%02X ", (uint8_t)rxValue[i]);

      }
      
    }
    Serial.println(rxValue); 
  }

};



void setup() {
  pinMode(2, OUTPUT);
  Serial.begin(9600);
  Serial.println("ESP32 BLE Server setup beggining... ");

  // setup display: 
  Serial.begin(9600);
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println("display setup failed");
    for(;;); // Loop forever if failed
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.ssd1306_command(0xA0); // horizontal mirror

  BLEDevice::init(DEVICE_NAME); // bleDevice is a class, and init is a static function 

  //create the server, and initailize server callbacks
  BLEServer *pServer = BLEDevice::createServer();

  pServer->setCallbacks(new MyServerCallbacks()); 
// create a service 
  BLEService *pService = pServer->createService(SERVICE_1_UUID);

// create a characteristic. 
  BLECharacteristic *pCharacteristic = pService->createCharacteristic(CHARACTERISTIC_1A_UUID, 
  BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

  pCharacteristic->setCallbacks(new MyCharacteristicCallbacks());


  //start service
  pService->start(); 

  //Start Advertising
  BLEDevice::startAdvertising(); 



}

void loop() {
  // put your main code here, to run repeatedly:

}
