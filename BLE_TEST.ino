// define BLE setup 
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

//define hardware pins and debounce logic stuff
#define BUTTON_PIN 3 
#define DEBOUCE_TIME
#define DEBOUNCE_ON 0
#define DEBOUNCE_OFF 1
// define uuid and characteristic flags
#define DEVICE_NAME "CIA Monitoring Device"
#define SERVICE_1_UUID "0d3a14c3-75f8-484c-8d1b-6201210119a1"
#define CHARACTERISTIC_PACE_UUID "91f965bc-06ff-4b3b-8426-f1ac72732341"
#define CHARACTERISTIC_DISTANCE_UUID ""
#define CHARACTERISTIC_DIRECTION_UUID ""

volatile uint8_t pace_flag = 0;  
volatile uint8_t distance_flag = 0; 
volatile uint8_t direction_flag = 0; 

String Distance; 
String Pace; 
String Direction; 





// define display stuff 

#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH 64  // Updated for 64x32
#define SCREEN_HEIGHT 32 // Updated for 64x32
#define OLED_RESET    -1 // Reset pin # (or -1 if sharing Arduino reset pin)

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// define screen modes
DisplayData Oled_64x32; 

//callbak functions that get excuted whenever client connects to server. 
class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer){
    digitalWrite(2, HIGH); 
    Serial.println("Client Connected"); 
  }

  void onDisconnect(BLEServer *pServer){
    digitalWrite(2, LOW); 
    Serial.println("Client Disconnected");
    BLEDevice::startAdvertising(); 
  }
};

// characteristic callback functions
class MyCharacteristicCallbacks : public BLECharacteristicCallbacks {
  void onRead(BLECharacteristic *pCharacteristic){
    uint32_t currentMillis = millis() / 1000; 
    pCharacteristic->setValue(currentMillis);
  }
// define behaviour for when a characteristic is written to. 
  void onWrite(BLECharacteristic *pCharacteristic){
    switch(BLECharaceteristic.getServiceUUID()){
      case CHARACTERISTIC_PACE_UUID: 
        pace_flag = 1; 
      break; 
      case CHARACTERISTIC_DISTANCE_UUID: 
        distance_flag = 1; 
      break; 
      case CHARACTERISTIC_DIRECTION_UUID: 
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

  BLEDevice::init(DEVICE_NAME); // bleDevice is a class, and init is a static function 

  //create the server, and initailize server callbacks
  BLEServer *pServer = BLEDevice::createServer();

  pServer->setCallbacks(new MyServerCallbacks()); 
// create a service 
  BLEService *pService = pServer->createService(SERVICE_1_UUID);

// create a characteristic. 
  BLECharacteristic *pCharacteristic = pService->createCharacteristic(CHARACTERISTIC_PACE_UUID, 
  BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);
  //set characteristic callbacks.
  pCharacteristic->setCallbacks(new MyCharacteristicCallbacks());


  //start service
  pService->start(); 

  //Start Advertising
  BLEDevice::startAdvertising(); 



}

void loop() {
  if(button_signal_debounced()){
    ui_next_screen();
  }
  
  ui_draw(&Oled_64x32); 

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
  }
  return edge_trigger;
}


