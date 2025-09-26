#include "sense/decide_blink.hpp"
#include "communication/serial_communication.hpp"

#define LED_LEFT 2
#define LED_RIGHT 3
#define BLINK_RATE 2
#define IDLE_TURN_OFF 40

#if !defined(LED_HPP)
#define LED_HPP

blink_decision _state = blink_decision::NONE;
int timer = 0;
bool is_on = false;

void blink(){

    int led_pin;
    if (_state == blink_decision::NONE){
        return;
    } else if (_state == blink_decision::LEFT){
        led_pin = LED_LEFT;
    } else {
        led_pin = LED_RIGHT;
    }

    if (timer % (BLINK_RATE * 2) == 0){
        digitalWrite(led_pin, HIGH);
        is_on = true;
    } else if (timer % (BLINK_RATE * 2) == BLINK_RATE) {
        digitalWrite(led_pin, LOW);

        is_on = false;
    }
}

void update_led_state(blink_decision decision){
    if (is_on) {
        return;
    }

    _state = decision;
    timer = 0;
}

void setup_led() {
    pinMode(LED_LEFT, OUTPUT);
    pinMode(LED_RIGHT, OUTPUT);
    digitalWrite(LED_LEFT, LOW);
    digitalWrite(LED_RIGHT, LOW);
}

void update_led(blink_decision new_state) {
    _state = new_state;
    if (_state == blink_decision::NONE){
        digitalWrite(LED_LEFT, LOW);
        digitalWrite(LED_RIGHT, LOW);
        return;
    }

    if (timer % BLINK_RATE == 0){
        blink();
    }

    if (timer >= IDLE_TURN_OFF) {
        update_led_state(blink_decision::NONE);
        return;
    }

    timer++;
}



#endif // LED_HPP