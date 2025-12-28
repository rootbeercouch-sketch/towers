#include <Wire.h>
#include <Adafruit_GFX.h>
#include <RTClib.h>
#include "Adafruit_LEDBackpack.h"

#define MENU_BUTTON A1

#define RED_BUTTON A0
#define BLUE_BUTTON A2

#define RED_DISPLAY 0x70
#define BLUE_DISPLAY 0x71

Adafruit_7segment redClock = Adafruit_7segment();
Adafruit_7segment blueClock = Adafruit_7segment();

int current_mode = 0;
int modes[] = {0, 5, 10, 20, 30};
int max_mode = 4; //Mode count starts at 0

bool menu_pressed = false;

bool red_pressed = false;
bool blue_pressed = false;

bool red_timer_active = false;
bool blue_timer_active = false;

float red_display_value = 00;
float blue_display_value = 00;

void setup() {
  // put your setup code here, to run once:
  redClock.begin(RED_DISPLAY);
  blueClock.begin(BLUE_DISPLAY);
}

void loop() {
  toggleMode();
  checkTimerButtons(); //updates the timer_active booleans
  update_timers(); //updates the display_value variables
  update_displays(); //writes to the displays
}

void toggleMode(){
   //1 is added to mode each time the button reads high, until it reaches a given digit when  it resets to mode 1 
  if(digitalRead(MENU_BUTTON) == HIGH){
    menu_pressed = true;
  }
  if(isMenuButtonReleased()){
    menu_pressed = false;
    if (current_mode < max_mode){
      current_mode += 1;
    }else{
      current_mode = 0;
    }
  }
  //See modes array for times (in minutes)
  red_display_value = (modes[current_mode]);
  blue_display_value = (modes[current_mode]);
}

bool isMenuButtonReleased(){
  return digitalRead(MENU_BUTTON) == LOW && menu_pressed;
}

void checkTimerButtons(){
  bool red_button = false;
   if (digitalRead(RED_BUTTON) == HIGH){
    red_pressed = true;
  } else if (just_released(RED_BUTTON, red_pressed)){
    red_button = true;
  }
  
  bool blue_button = false;
    if (digitalRead(BLUE_BUTTON) == HIGH){
    blue_pressed = true;
  } else if (just_released(BLUE_BUTTON, blue_pressed)){
    blue_button = true;
  }

  if (red_button && !blue_button){
    red_timer_active = true;
    blue_timer_active = false;
  } else if (blue_button && !red_button){
    blue_timer_active = true;
    red_timer_active = false;
  }
}

void update_timers(){
  if (red_timer_active){
    red_display_value = 12.34;
  } else {
    red_display_value = (modes[current_mode]);
  }
   if (blue_timer_active){
    blue_display_value = 12.34;
  } else {
    blue_display_value = (modes[current_mode]);
  }
}

void update_displays(){
  redClock.print(red_display_value);
  blueClock.print(blue_display_value);

  redClock.drawColon(true);
  blueClock.drawColon(true);

  redClock.writeDisplay();
  blueClock.writeDisplay();
}

String lead_zero(int num){
	if (num<10){
    return "0" +String(num);
  }
  else{
    return String(num);
  } 
}

//Convert milliseconds to minues/seconds string format
String minutes_seconds(int milliseconds){
  int total_seconds = floor(milliseconds / 1000);
  int minutes = floor(total_seconds / 60);
  int remaining_seconds = total_seconds % 60;

  String string_minutes = lead_zero(minutes);
  String string_seconds = lead_zero(remaining_seconds);
  return string_minutes + string_seconds;
}

//button helper functions
bool buttonState(int button, bool& is_pressed){
  if (just_pressed(button, is_pressed)){
    is_pressed = true;
  } else if (just_released(button, is_pressed)){
    return true;
  } else {
    return false;
  }
}

bool just_pressed(int button, bool is_pressed){
  return digitalRead(button == HIGH && is_pressed == false);
}

bool just_released(int button, bool is_pressed){
  return digitalRead(button == LOW && is_pressed == true);
}

//(note: Convert millis to minutes/seconds format)
/*
String minutes_seconds(int num){
  if (num<60){
    return "00:"+lead_zero((num)%60);
  }
  else if (num>=60){
    return lead_zero((num)/60)+":"+lead_zero((num)%60);
  }
}
  
void timer_up(){
  if (red_hi==true && (millis()-btn_switch)%1000<=2){//change back to 1000
    red+=1;
    display_time();
  }
  else if (blue_hi==true&& (millis()-btn_switch)%1000<=2){//change back to 1000
    blue+=1; 
    display_time();
  } 
}
  
void timer_down(){
  if (red_hi==true && (millis()-btn_switch)%1000<=2){//change back to 1000
    red-=1;
    display_time();
  }
  else if (blue_hi==true&& (millis()-btn_switch)%1000<=2){//change back to 1000
    blue-=1; 
    display_time();
  }
}*/
