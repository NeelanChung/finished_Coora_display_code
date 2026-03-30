#pragma once 
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define PACE_SIZE 
#define DISTANCE_SIZE
#define DIRECTIONS_SZE

typedef enum {
  START_SCREEN = 0, 
  PACE_SCREEN, 
  DISTANCE_SCREEN, 
  DIRECTIONS_SCREEN,
  END_SCREEN,
  NUM_STATES
} Screens; 

typedef struct {
  String Pace; 
  String Distance; 
  String Direction; 
  Screens screen; 

}DisplayData; 

void ui_draw(DisplayData *data);
void ui_next_screen();