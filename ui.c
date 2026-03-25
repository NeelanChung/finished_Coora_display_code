#include "ui.h"
#include 
void draw_start_screen()
void draw_pace_screen(DisplayData *data)
void draw_distance_screen(DisplayData *data)
void draw_directions_screen(DisplayData *data)


void ui_draw(DisplayData *data){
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
    break; 

  }

}

void ui_next_screen(DisplayData *data){
  DisplayData.screen =  (DisplayData.screen + 1) % NUM_STATES;

}

void draw_start_screen(){
  
}

void draw_pace_screen(DisplayData *data){

}

void draw_distance_screen(DisplayData *data){


}


void draw_directions_screen(DisplayData *data){


}