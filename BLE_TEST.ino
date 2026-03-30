// define BLE setup 
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
// include display libraries 
#include <Adafruit_SSD1306.h>
#include <Wire.h>

// include ui library
#include "ui.h"
//define hardware pins and debounce logic stuff
#define BUTTON_PIN 3 
#define DEBOUNCE_TIME 20
#define DEBOUNCE_ON 0
#define DEBOUNCE_OFF 1


volatile uint8_t pace_flag = 0;  
volatile uint8_t distance_flag = 0; 
volatile uint8_t direction_flag = 0; 



// define display stuff 
#define SCREEN_WIDTH 64  // Updated for 64x32
#define SCREEN_HEIGHT 32 // Updated for 64x32
#define OLED_RESET    -1 // Reset pin # (or -1 if sharing Arduino reset pin)

// declare display information
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DisplayData Oled_64x32; 

//callbak functions that get excuted whenever client connects to server. 
#define SCREEN_WIDTH 64  // Updated for 64x32
#define SCREEN_HEIGHT 32 // Updated for 64x32
#define OLED_RESET    -1 // Reset pin # (or -1 if sharing Arduino reset pin)

#define DEVICE_NAME "COORA_Goggles"
#define SERVICE_1_UUID "0d3a14c3-75f8-484c-8d1b-6201210119a1"
#define PACE_CHARACTERISTIC_UUID "91f965bc-06ff-4b3b-8426-f1ac72732341"
#define DIRECTION_CHARACTERISTIC_UUID "0c423f0d-3717-4389-b77c-6584aec8e590"
#define DISTANCE_CHARACTERISTIC_UUID "6c4c3ba5-d342-4057-9b3d-a90b709908fc"


 BLEServer *pServer = NULL; 
 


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

// characteristic callback functions
class MyCharacteristicCallbacks : public BLECharacteristicCallbacks {
  void onRead(BLECharacteristic *pCharacteristic){
    
  }
// define behaviour for when a characteristic is written to. 
  void onWrite(BLECharacteristic *pCharacteristic){
    switch(pCharacteristic.getCharacteristicUUID()){
      case PACE_CHARACTERISTIC_UUID: 
        pace_flag = 1; 
      break; 
      case DIRECTION_CHARACTERISTIC_UUID: 
        distance_flag = 1; 
      break; 
      case DISTANCE_CHARACTERISTIC_UUID: 
        direction_flag = 1; 
      break;
      default: 
      return; 
    }
  }

};


void setup() {
  pinMode(2, OUTPUT);
  Serial.begin(9600);
  Serial.println("ESP32 BLE Server setup beggining... ");

  // display initialization 
   if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println("display setup failed");
    for(;;); // Loop forever if failed
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.ssd1306_command(0xA0); // horizontal mirror


  //BLE initialization

  BLEDevice::init(DEVICE_NAME); // bleDevice is a class, and init is a static function 

  //create the server, and initailize server callbacks
  BLEServer *pServer = BLEDevice::createServer();

  pServer->setCallbacks(new MyServerCallbacks()); 
// create a service 
  BLEService *pService = pServer->createService(SERVICE_1_UUID);
// create characteristics. 
  BLECharacteristic *PaceCharacteristic = pService->createCharacteristic(PACE_CHARACTERISTIC_UUID, 
  BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

  BLECharacteristic *DistanceCharacteristic = pService->createCharacteristic(DISTANCE_CHARACTERISTIC_UUID, 
  BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

  BLECharacteristic *DirectionCharacteristic = pService->createCharacteristic(DIRECTION_CHARACTERISTIC_UUID, 
  BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

// set callbacks for characteristics 
  PaceCharacteristic->setCallbacks(new MyCharacteristicCallbacks());
  DistanceCharacteristic->setCallbacks(new MyCharacteristicCallbacks());
  DirectionCharacteristic->setCallbacks(new MyCharacteristicCallbacks());

// give the characteristics descriptors
  BLEDescriptor *PaceDescriptor = new BLEDescriptor(BLEUUID((uint16_t)0x2901));
  PaceDescriptor->setValue("Pace");
  PaceCharacteristic->addDescriptor(PaceDescriptor); 

  BLEDescriptor *DistanceDescriptor = new BLEDescriptor(BLEUUID((uint16_t)0x2901));
  DistanceDescriptor->setValue("Distance");
  DistanceCharacteristic->addDescriptor(DistanceDescriptor); 

  BLEDescriptor *DirectionDescriptor = new BLEDescriptor(BLEUUID((uint16_t)0x2901));
  DirectionDescriptor->setValue("Direction");
  DirectionCharacteristic->addDescriptor(DirectionDescriptor); 


   //start service
  pService->start(); 

  //Start Advertising
  BLEDevice::startAdvertising(); 
}

void loop() {
  if(button_signal_debounced()){
    ui_next_screen(Oled_64x32);
  }
  
  ui_draw(Oled_64x32, display); 

  if(pace_flag){
    Oled_64x32.Pace = PaceCharacteristic->readValue();
    pace_flag = 0; 
  }

  if(distance_flag){
    Oled_64x32.Distance = DistanceCharacteristic->readValue(); 
    distance_flag = 0; 
  }

  if(direction_flag){
    Oled_64x32.Direction = DirectionCharacteristic->readValue(); 
    direction_flag = 0; 
  }
}


uint8_t button_signal_debounced() {
  static uint8_t raw_signal = DEBOUNCE_OFF;
  static uint8_t stable_signal = DEBOUNCE_OFF;
  static unsigned long time_since_sigchange = 0;

  uint8_t edge_trigger = 0;
  uint8_t current_read = digitalRead(BUTTON_PIN);

  if (raw_signal != current_read) {
    time_since_sigchange = millis();
    raw_signal = current_read;
  }

  if (millis() - time_since_sigchange >= DEBOUNCE_TIME) {
      if (raw_signal == DEBOUNCE_ON && stable_signal == DEBOUNCE_OFF) {
        edge_trigger = 1;
      }

      stable_signal = raw_signal;
    }
  return edge_trigger;
}


