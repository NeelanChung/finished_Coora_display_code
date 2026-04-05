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
#define LED_PIN 2
#define BUTTON_PIN 17
#define DEBOUNCE_TIME 20
#define DEBOUNCE_ON 0
#define DEBOUNCE_OFF 1

#define SDA 1
#define SCL 2


volatile uint8_t pace_flag = 0;
volatile uint8_t distance_flag = 0; 
volatile uint8_t direction_flag = 0; 
volatile uint8_t time_flag = 0; 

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
#define TIME_CHARACTERISTIC_UUID "08748858-ab6a-48ed-82b8-130ae7c8a8b9"

BLEServer *pServer = NULL; 
BLEService *pService = NULL; 
BLECharacteristic *PaceCharacteristic = NULL; 
BLECharacteristic *DistanceCharacteristic = NULL; 
BLECharacteristic *DirectionCharacteristic = NULL; 
BLECharacteristic *TimeCharacteristic = NULL; 
 


class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer){
    digitalWrite(LED_PIN, HIGH); 
    display.clearDisplay();   // clear buffer
    display.setCursor(0, 0);
    display.print("MODULE CONNECTED");
    display.display();
    delay(3000); 
  }

  void onDisconnect(BLEServer *pServer){
    digitalWrite(LED_PIN, LOW); 
    digitalWrite(LED_PIN, HIGH); 
    display.clearDisplay();   // clear buffer
    display.setCursor(0, 0);
    display.print("MODULE DISCONNECTED");
    display.display();
    delay(3000);  

    BLEDevice::startAdvertising(); 
  }
};

// characteristic callback functions
class MyCharacteristicCallbacks : public BLECharacteristicCallbacks {
  void onRead(BLECharacteristic *pCharacteristic){
    
  }
// define behaviour for when a characteristic is written to. 
  void onWrite(BLECharacteristic *pCharacteristic){
    BLEUUID uuid = pCharacteristic->getUUID();
  
    // Compare it against your defined constants by casting them to BLEUUIDs
    if (uuid.equals(BLEUUID(PACE_CHARACTERISTIC_UUID))) {
      pace_flag = 1;
    } else if (uuid.equals(BLEUUID(DIRECTION_CHARACTERISTIC_UUID))) {
      direction_flag = 1;
    } else if (uuid.equals(BLEUUID(DISTANCE_CHARACTERISTIC_UUID))) {
      distance_flag = 1;
    } else if (uuid.equals(BLEUUID(TIME_CHARACTERISTIC_UUID))) {
      time_flag = 1; 
    }
  

    digitalWrite(LED_PIN, !digitalRead(LED_PIN)); 
  }
};


void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP); 
  Serial.begin(9600);
  Serial.println("ESP32 BLE Server setup beggining... ");
  //Wire.setPins(SDA, SCL); 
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
  pServer = BLEDevice::createServer();

  pServer->setCallbacks(new MyServerCallbacks()); 
// create a service 
  pService = pServer->createService(SERVICE_1_UUID);
// create characteristics. 
  PaceCharacteristic = pService->createCharacteristic(PACE_CHARACTERISTIC_UUID, 
  BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

  DistanceCharacteristic = pService->createCharacteristic(DISTANCE_CHARACTERISTIC_UUID, 
  BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

  DirectionCharacteristic = pService->createCharacteristic(DIRECTION_CHARACTERISTIC_UUID, 
  BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

  TimeCharacteristic = pService->createCharacteristic(TIME_CHARACTERISTIC_UUID, 
  BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

// set callbacks for characteristics 
  PaceCharacteristic->setCallbacks(new MyCharacteristicCallbacks());
  DistanceCharacteristic->setCallbacks(new MyCharacteristicCallbacks());
  DirectionCharacteristic->setCallbacks(new MyCharacteristicCallbacks());
  TimeCharacteristic->setCallbacks(new MyCharacteristicCallbacks());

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

  BLEDescriptor *TimeDescriptor = new BLEDescriptor(BLEUUID((uint16_t)0x2901));
  TimeDescriptor->setValue("Time");
  TimeCharacteristic->addDescriptor(TimeDescriptor); 


   //start service
  pService->start(); 

  //Start Advertising
  BLEDevice::startAdvertising(); 
}

void loop() {
  if(button_signal_debounced()){
    ui_next_screen(Oled_64x32);
    //digitalWrite(LED_PIN, !digitalRead(LED_PIN)); 
    ui_draw(Oled_64x32, display); 
  }

  if(Oled_64x32.Screen == TIME_SCREEN){
    ui_draw(Oled_64x32, display); 
  }

  if(pace_flag){
    Oled_64x32.Pace = PaceCharacteristic->getValue();
    pace_flag = 0; 
    ui_draw(Oled_64x32, display); 
  }

  if(distance_flag){
    Oled_64x32.Distance = DistanceCharacteristic->getValue(); 
    distance_flag = 0; 
    ui_draw(Oled_64x32, display); 
  }

  if(direction_flag){
    Oled_64x32.Direction = DirectionCharacteristic->getValue(); 
    direction_flag = 0; 
    ui_draw(Oled_64x32, display); 
  }

  if(time_flag){
    Oled_64x32.Time = TimeCharacteristic->getValue(); 
    time_flag = 0; 
    ui_draw(Oled_64x32, display); 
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


