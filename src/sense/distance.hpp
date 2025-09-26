#include <Wire.h>
#include <Arduino.h>


int obstacle_detector = 8; // Declaration of the sensor input pin
int value; // Temporary variable
   
void distance_setup () {
  pinMode(obstacle_detector, INPUT); // Initialization sensor pin
  digitalWrite(obstacle_detector, HIGH); // Activation of internal pull-up resistor
  Serial.begin(9600); // Initialization of the serial monitor
  Serial.println("KY-032 Obstacle detection");
}
   
void distance_loop () {
  // The current signal at the sensor is read out.
  value = digitalRead(obstacle_detector);
  // If a signal could be detected, this is displayed on the serial monitor.
  if (value == LOW) {
    Serial.println("Obstacle recognized");
    delay(200); // 200 ms break
  }
}