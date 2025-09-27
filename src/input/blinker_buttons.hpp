#include <Arduino.h>
#include "sense/decide_blink.hpp"

const int button_left_pin = 9;
const int button_right_pin = 10;
const int led_left_pin = 2;
const int led_right_pin = 3;

void setup_buttons() {
    pinMode(button_left_pin, INPUT);
    pinMode(button_right_pin, INPUT);
    pinMode(led_left_pin, OUTPUT);
    pinMode(led_right_pin, OUTPUT);
}

blink_decision check_buttons() {
    if(digitalRead(button_left_pin) == HIGH){
        return LEFT;
    }
    if(digitalRead(button_right_pin) == HIGH){
        return RIGHT;
    }

    return NONE;
}