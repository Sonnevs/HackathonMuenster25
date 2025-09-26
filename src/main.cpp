#include <Arduino.h>
#include "sense/i2c_scanner.hpp"
#include "sense/gyro.hpp"
#include "display/small_display.hpp"


#define REMEASURE_TIME 250
#define REBLINK_CYCLE 3


// Testkommentar
void setup() {
  //i2c_setup();
  gyro_setup();
  setup_display();
}

void loop() {
  //i2c_loop();
  gyro_d_point gyro = get_gyro_data();
  int gyro_y = gyro.gyro_y;

  if (gyro_y < -800) {
    show_arrow_right();
  } else if (gyro_y > 400) {
      show_arrow_left();
  } else {
      show_rect_in_middle();
  }

  delay(333);
}

