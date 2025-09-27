#include "sense/gyro.hpp"
#include <Arduino.h>

#if !defined(DECIDE_BLINK_HPP)
#define DECIDE_BLINK_HPP

enum blink_decision {
    LEFT,
    RIGHT,
    NONE
};


blink_decision decide_blink(gyro_d_point* history, int size, blink_decision last) {
    // empirisch ermittelte Center
    const int GYRO_Y_OFFSET = -90;
    const int ACC_Y_OFFSET  = -160;

    // Trigger Schwellenwerte
    const int GYRO_TRIGGER_START = 80; // Kurvenstart
    const int ACC_HOLD_START     = 120;
    const int GYRO_TRIGGER_STOP  = 50; // Kurvenende
    const int ACC_HOLD_STOP      = 70;

    gyro_d_point latest = history[size-1];
    int gyroY = latest.gyro_y - GYRO_Y_OFFSET;
    int accY  = latest.acc_y  - ACC_Y_OFFSET;

    // === HOLD LOGIK ===
    if (last == LEFT) {
        if (accY < ACC_HOLD_STOP) return LEFT; // noch halten
        else return NONE;
    }
    if (last == RIGHT) {
        if (accY > -ACC_HOLD_STOP) return RIGHT;
        else return NONE;
    }

    // === TRIGGER LOGIK ===
    // Letzte 3 Messungen prüfen
    for (int i = size-3; i < size; i++) {
        int gyro = history[i].gyro_y - GYRO_Y_OFFSET;
        int acc  = history[i].acc_y  - ACC_Y_OFFSET;

        if (gyro > GYRO_TRIGGER_START && acc > ACC_HOLD_START) {
            if (last != RIGHT) return LEFT; // direkter Wechsel blockiert
        }
        if (gyro < -GYRO_TRIGGER_START && acc < -ACC_HOLD_START) {
            if (last != LEFT) return RIGHT;
        }
    }

    return NONE;
}


#endif // DECIDE_BLINK_HPP
