#include <Wire.h>
#include <Arduino.h>


int obstacle_detector = 13;
int value;
   
void distance_setup () {
  pinMode(obstacle_detector, INPUT);
  Serial.begin(9600);
  Serial.println("KY-032 Obstacle detection");
}
   
bool check_brake () {
  value = digitalRead(obstacle_detector);
  return value == LOW;
}