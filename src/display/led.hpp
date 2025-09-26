#include "sense/decide_blink.hpp"

#define LED_LEFT 2
#define LED_RIGHT 3
#define BLINK_RATE 4
#define IDLE_TURN_OFF 40

blink_decision state = blink_decision::NONE;
int timer = 0;
int test = 0;

void setup_led() {
    pinMode(LED_LEFT, OUTPUT);
    pinMode(LED_RIGHT, OUTPUT);
    digitalWrite(LED_LEFT, LOW);
    digitalWrite(LED_RIGHT, LOW);
}

void update_led() {
    if (state == blink_decision::NONE){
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

void blink(){
    int led_pin;
    if (state == blink_decision::NONE){
        return;
    } else if (state == blink_decision::LEFT){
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

void update_led_state(blink_decision decision){
    state = decision;
    timer = 0;
}