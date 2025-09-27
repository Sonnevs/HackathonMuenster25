#include <Arduino.h>

#ifndef SERIAL_COMMUNICATION_HPP
#define SERIAL_COMMUNICATION_HPP

void serial_setup() {
    Serial.begin(9600);
}

void serial_send_left() {
    Serial.print('L');
}

void serial_send_right() {
    Serial.print('R');
}

void serial_send_stop() {
    Serial.print('S');
}

void serial_send_left_stop(){
    Serial.print('l');
}

void serial_send_right_stop(){
    Serial.print('r');
}

#endif // SERIAL_COMMUNICATION_HPP
