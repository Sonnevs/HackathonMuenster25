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
    } else if (timer % (BLINK_RATE * 2) == BLINK_RATE) {
        digitalWrite(led_pin, LOW);
    }
}

void setup_led() {
    pinMode(LED_LEFT, OUTPUT);
    pinMode(LED_RIGHT, OUTPUT);
    digitalWrite(LED_LEFT, LOW);
    digitalWrite(LED_RIGHT, LOW);
}

void update_led(blink_decision new_state) {
    if(_state != new_state){
        _state = new_state;
        timer = 0;
    }

    if (_state == blink_decision::NONE || timer >= IDLE_TURN_OFF){
        digitalWrite(LED_LEFT, LOW);
        digitalWrite(LED_RIGHT, LOW);
        return;
    }

    if (timer % BLINK_RATE == 0){
        blink();
    }

    timer++;
}


#endif // LED_HPP