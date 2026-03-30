#include "ui.h"


void draw_start_screen();
void draw_pace_screen(DisplayData *data);
void draw_distance_screen(DisplayData *data);
void draw_directions_screen(DisplayData *data); 

/*  
  ASSUMPTIONS: 
  big endian. 

  direction structured like: [(1byte)turn_flag, (4bytes) distance till turn]

*/



void ui_draw(DisplayData *data, Adafruit_SSD1306& display){
  switch(DisplayData.screen()) {
    case START_SCREEN: 
      draw_start_screen(); 
    break; 
    case PACE_SCREEN:
      draw_pace_screen(); 
    break; 
    case DISTANCE_SCREEN: 
      draw_distance_screen(); 
    break; 
    case DIRECTIONS_SCREEN: 
      draw_directions_screen(); 
    case DIRECTIOS
    break; 

  }

}

void ui_next_screen(DisplayData *data){
  DisplayData.screen =  (DisplayData.screen + 1) % NUM_STATES;

}

void draw_start_screen(Adafruit_SSD1306& display){
  display.clearDisplay();   // clear buffer
  display.setCursor(0, 0);
  display.print("START_ROUTE");
  display.display();        // push to screen
}

void draw_end_screen(Adafruit_SSD1306& display){
  display.clearDisplay();   // clear buffer
  display.setCursor(0, 0);
  display.print("END_ROUTE");
  display.display();        // push to screen
}

void draw_pace_screen(DisplayData *data, Adafruit_SSD1306& display){

  data.Pace 


  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Pace:");
  display.display();     
}

void draw_distance_screen(DisplayData *data, Adafruit_SSD1306& display){


}


void draw_directions_screen(DisplayData *data, Adafruit_SSD1306& display){
  uint8_t arrow_type = data.Direction[0]; 
  uint32_t value =
    ((uint32_t)data.Direction[1] << 24) |
    ((uint32_t)data.Direction[2] << 16) |
    ((uint32_t)data.Direction[3] << 8)  |
    ((uint32_t)data.Direction[4]);
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Pace:");
  
  display.display();     

}