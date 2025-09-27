#include "sense/gyro.hpp"
#include <Arduino.h>

#if !defined(DECIDE_BLINK_HPP)
#define DECIDE_BLINK_HPP

enum blink_decision {
    LEFT,
    RIGHT,
    NONE
};

template<typename T>
void swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

blink_decision decide_blink(gyro_d_point* history, int size, blink_decision last) {
    // empirische Centerwerte
    const int GYRO_Y_OFFSET = -90;
    const int ACC_Y_OFFSET  = -160;

    // Trigger-Schwellen
    const int GYRO_TRIGGER_START = 90;   // starker Lenkimpuls
    const int ACC_HOLD_START     = 140;  // deutliche Schräglage
    const int ACC_HOLD_STOP      = 80;   // kleinere Schräglage reicht zum Halten

    // ---- Median für Ausreißer-Schutz ----
    int gyroVals[10];
    int accVals[10];
    int count = min(size, 10);
    for (int i=0; i<count; i++) {
        gyroVals[i] = history[size-1-i].gyro_y - GYRO_Y_OFFSET;
        accVals[i]  = history[size-1-i].acc_y  - ACC_Y_OFFSET;
    }
    // einfacher Median (sortieren)
    for (int i=0; i<count-1; i++) {
        for (int j=i+1; j<count; j++) {
            if (gyroVals[i] > gyroVals[j]) swap(gyroVals[i], gyroVals[j]);
            if (accVals[i]  > accVals[j])  swap(accVals[i], accVals[j]);
        }
    }
    int medianGyro = gyroVals[count/2];
    int medianAcc  = accVals[count/2];

    // ---- Gewichteter Mittelwert ----
    long gyroSum=0, accSum=0, weightSum=0;
    for (int i=0; i<count; i++) {
        int gyro = history[size-1-i].gyro_y - GYRO_Y_OFFSET;
        int acc  = history[size-1-i].acc_y  - ACC_Y_OFFSET;

        // Ausreißer ignorieren
        if (abs(gyro - medianGyro) > 200) continue;

        int w = (i < 2) ? 3 : (i < 5 ? 2 : 1); // neueste Werte stärker
        gyroSum += gyro * w;
        accSum  += acc * w;
        weightSum += w;
    }
    int avgGyro = (weightSum>0) ? gyroSum/weightSum : 0;
    int avgAcc  = (weightSum>0) ? accSum/weightSum : 0;

    // ---- HOLD-Logik ----
    if (last == LEFT) {
        if (avgAcc > ACC_HOLD_STOP) return LEFT;
        else return NONE;
    }
    if (last == RIGHT) {
        if (avgAcc < -ACC_HOLD_STOP) return RIGHT;
        else return NONE;
    }

    // ---- TRIGGER-Logik ----
    if (avgGyro > GYRO_TRIGGER_START && avgAcc > ACC_HOLD_START) {
        if (last != RIGHT) return LEFT;  // blocke Sofortwechsel
    }
    if (avgGyro < -GYRO_TRIGGER_START && avgAcc < -ACC_HOLD_START) {
        if (last != LEFT) return RIGHT;
    }

    return NONE;
}

#endif // DECIDE_BLINK_HPP
