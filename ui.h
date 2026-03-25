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
  NUM_STATES
} Screens; 

typedef struct {
  uint8_t pace_image[PACE_SIZE]; 
  uint8_t distance_image[DISTANCE_SIZE]; 
  uint8_t directions_image[DIRECTIONS_SIZE]; 
  Screens screen; 

}DisplayData; 

void ui_draw(DisplayData *data);
void ui_next_screen();