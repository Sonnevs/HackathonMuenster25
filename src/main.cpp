#include <Arduino.h>
#include "sense/i2c_scanner.hpp"
#include "sense/gyro.hpp"
#include "display/led_display.hpp"
#include "sense/decide_blink.hpp"
#include "sense/distance.hpp"
#include "display/led.hpp"
#include "input/blinker_buttons.hpp"

#define REMEASURE_TIME 250
#define REBLINK_CYCLE 3

int cycle_num = 0;


// Testkommentar
void setup() {
  Serial.begin(9600);
  setup_led();
  gyro_setup();
  setup_display();
  distance_setup();
  setup_buttons();
}


void printGyroHistory(gyro_d_point* hist, int size) {
    Serial.println("Gyro History:");
    for (int i = 0; i < size; i++) {
        Serial.print("Index ");
        Serial.print(i);
        Serial.print(": Gyro Y = ");
        Serial.print(hist[i].gyro_y);
        Serial.print(", Acc Y = ");
        Serial.println(hist[i].acc_y);
    }
}

blink_decision last_decision = blink_decision::NONE;
gyro_d_point* ordered_gp_hist = new gyro_d_point[HISTORY_SIZE];
void loop() {
  //i2c_loop();

  get_gyro_data();
  get_gyro_history(ordered_gp_hist);
  // printGyroHistory(ordered_gp_hist, HISTORY_SIZE);



  blink_decision button_decision = check_buttons();
  if (button_decision != blink_decision::NONE){
    last_decision = button_decision;
  } else {
    last_decision = decide_blink(ordered_gp_hist, HISTORY_SIZE, last_decision);
  }


  if (last_decision == blink_decision::LEFT) {
      show_arrow_left();
  } else if (last_decision == blink_decision::RIGHT) {
      show_arrow_right();
  } else {
      //clear_display();
      show_rect_in_middle();
  }

  update_led(last_decision);

  cycle_num = (cycle_num + 1) % REBLINK_CYCLE;
  if (cycle_num == 0) {
    if (check_brake()) {
      if (last_decision == blink_decision::LEFT){
        serial_send_left_stop();
      } else if (last_decision == blink_decision::RIGHT){
        serial_send_right_stop();
      } else {
        serial_send_stop();
      }
    } else if (last_decision == blink_decision::LEFT) {
        serial_send_left();
    } else if (last_decision == blink_decision::RIGHT) {
        serial_send_right();
    } 
  }

  delay(REMEASURE_TIME);
}

