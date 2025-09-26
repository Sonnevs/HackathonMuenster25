#include <Arduino.h>

void setup() {
    Serial.begin(9600);
}

void serial_send_left() {
    Serial.println("R");
}

void serial_send_right() {
    Serial.println("R");
}

void serial_send_stop() {
    Serial.println("S");
}
