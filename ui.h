#pragma once 
#include <Adafruit_SSD1306.h>
#include <Wire.h>

typedef enum {
  PACE_SCREEN = 0, 
  DISTANCE_SCREEN, 
  DIRECTIONS_SCREEN,
  TIME_SCREEN,
  NUM_STATES
} Screens; 

typedef struct {
  String Pace; 
  String Distance; 
  String Direction;
  String Time;  
  uint8_t Screen; 

}DisplayData; 

void ui_draw(DisplayData& data, Adafruit_SSD1306& display);
void ui_next_screen(DisplayData& data);