#include <Arduino.h>
#include "sense/i2c_scanner.hpp"
#include "sense/gyro.hpp"
#include "display/small_display.hpp"
#include "sense/decide_blink.hpp"


#define REMEASURE_TIME 250
#define REBLINK_CYCLE 3


// Testkommentar
void setup() {
  Serial.begin(9600);
  //i2c_setup();
  gyro_setup();
  setup_display();
}

blink_decision last_decision = blink_decision::NONE;
void loop() {
  //i2c_loop();
  gyro_d_point gyro = get_gyro_data();

  Serial.print("Gyro history: ");
  for (int i = 0; i < history_size; ++i) {
    const gyro_d_point& point = get_gyro_history()[i];
    Serial.print("(");
    Serial.print(point.acc_y);
    Serial.print(", ");
    Serial.print(point.gyro_y);
    Serial.print(") ");
  }
  Serial.println();

  last_decision = decide_blink(get_gyro_history(), history_size, last_decision);

  if (last_decision == blink_decision::LEFT) {
      show_arrow_left();
  } else if (last_decision == blink_decision::RIGHT) {
      show_arrow_right();
  } else {
      clear_display();
  }

  delay(REMEASURE_TIME);
}

