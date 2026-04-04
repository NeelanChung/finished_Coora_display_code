#include "ui.h"


void draw_start_screen(DisplayData& data, Adafruit_SSD1306& display);
void draw_end_screen(DisplayData& data, Adafruit_SSD1306& display); 
void draw_pace_screen(DisplayData& data, Adafruit_SSD1306& display);
void draw_distance_screen(DisplayData& data, Adafruit_SSD1306& display);
void draw_directions_screen(DisplayData& data, Adafruit_SSD1306& display); 

/*  
  ASSUMPTIONS: 
  big endian for incoming values. 

  direction structured like: [(1byte)direction, end, or start flag, (2 bytes) distance till turn, (1byte) turn direction]

*/



void ui_draw(DisplayData& data, Adafruit_SSD1306& display){
  switch(data.Screen) {
    case PACE_SCREEN:
      draw_pace_screen(data, display); 
    break; 
    case DISTANCE_SCREEN: 
      draw_distance_screen(data, display); 
    break; 
    case DIRECTIONS_SCREEN: 
      draw_directions_screen(data, display); 
    default: 
    case TIME_SCREEN: 
      draw_time_screen(data, display); 
    break; 
    break; 
  }

}

void ui_next_screen(DisplayData& data){
  data.Screen =  (data.Screen + 1) % NUM_STATES;

}

void draw_start_screen(Adafruit_SSD1306& display){
  display.clearDisplay();   // clear buffer
  display.setCursor(0, 0);
  display.print("START\nROUTE");
  display.display();        // push to screen
}

void draw_end_screen(Adafruit_SSD1306& display){
  display.clearDisplay();   // clear buffer
  display.setCursor(0, 0);
  display.print("END_ROUTE");
  display.display();        // push to screen
}

void draw_pace_screen(DisplayData& data, Adafruit_SSD1306& display){
 float pace_number;
    
    // 1. Point to the bytes in the string
  const uint8_t* p = (const uint8_t*)data.Pace.c_str();

    // 2. Create a pointer to our float so we can access its individual bytes
  uint8_t* f = (uint8_t*)&pace_number;

    // 3. Manually map the bytes in REVERSE order
    // Phone [0,1,2,3] -> ESP32 [3,2,1,0]
  f[0] = p[3];
  f[1] = p[2];
  f[2] = p[1];
  f[3] = p[0];

    // Now 'distance_number' is correctly populated and ready to print!
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Pace:");
  display.print(pace_number, 1);
  display.print("min/km"); 
  display.display();
}

void draw_time_screen(DisplayData& data, Adafruit_SSD1306& display){
 float pace_number;
    
    // 1. Point to the bytes in the string
  const uint8_t* p = (const uint8_t*)data.Pace.c_str();

    // 2. Create a pointer to our float so we can access its individual bytes
  uint8_t* f = (uint8_t*)&pace_number;

    // 3. Manually map the bytes in REVERSE order
    // Phone [0,1,2,3] -> ESP32 [3,2,1,0]
  f[0] = p[3];
  f[1] = p[2];
  f[2] = p[1];
  f[3] = p[0];

    // Now 'distance_number' is correctly populated and ready to print!
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Pace:");
  display.print(pace_number, 1);
  display.print("min/km"); 
  display.display();
}



void draw_distance_screen(DisplayData& data, Adafruit_SSD1306& display) {
  float distance_number;
    
    // 1. Point to the bytes in the string
  const uint8_t* p = (const uint8_t*)data.Distance.c_str();

    // 2. Create a pointer to our float so we can access its individual bytes
  uint8_t* f = (uint8_t*)&distance_number;

    // 3. Manually map the bytes in REVERSE order
    // Phone [0,1,2,3] -> ESP32 [3,2,1,0]
  f[0] = p[3];
  f[1] = p[2];
  f[2] = p[1];
  f[3] = p[0];

    // Now 'distance_number' is correctly populated and ready to print!
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Distance:"); 
  display.print(distance_number, 1);
  display.print("km"); 
  display.display();
}





void draw_directions_screen(DisplayData& data, Adafruit_SSD1306& display){
  typedef enum : uint8_t {STRAIGHT = 0, SLIGHT_RIGHT, RIGHT, SHARP_RIGHT, U_TURN, SHARP_LEFT, LEFT, SLIGHT_LEFT}DirectionSignals;
  const uint8_t START = 0; 
  const uint8_t DIRECTION = 1;
  const uint8_t END = 2; 
   
  // set up display 
  display.clearDisplay(); 
  display.setCursor(0,0); 

  // make sure we have the right direction type(start route will exist here)
  uint8_t direction_type = (uint8_t)data.Direction[0]; 
  switch(direction_type){
    case DIRECTION: 
    break; 
    case START: 
      draw_start_screen(display);
    return;  
    case END: 
      draw_end_screen(display); 
    return; 
  }



  DirectionSignals arrow = (DirectionSignals)data.Direction[3];

  switch(arrow) {
    case STRAIGHT:
      display.println("S"); 
    break; 
    case SLIGHT_RIGHT:
      display.println("SlR"); 
    break; 
    case RIGHT:
      display.println("R");
    break;
    case SHARP_RIGHT: 
      display.println("ShR"); 
    break; 
    case U_TURN: 
      display.println("UT"); 
    break; 
    case SHARP_LEFT:
      display.println("ShL"); 
    break; 
    case LEFT: 
      display.println("L"); 
    break; 
    case SLIGHT_LEFT:
      display.println("SlL"); 
    break; 
    default: 
    break; 
  }

  uint16_t direction_number;

  String OnlyNum = data.Direction.substring(1,3); 
  //create a pointer to OnlyNum
  const uint8_t *p = (const uint8_t*)OnlyNum.c_str();

    // 2. Create a pointer to our float so we can access its individual bytes
  uint8_t *f = (uint8_t*)&direction_number;

    // 3. Manually map the bytes in REVERSE order
    // Phone [0,1,2,3] -> ESP32 [3,2,1,0]
  f[0] = p[1];
  f[1] = p[0];
  
  display.setCursor(30,0); 
  display.print(direction_number);
  display.print("m");
  display.display(); 
}



