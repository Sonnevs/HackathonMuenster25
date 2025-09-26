#include "sense/gyro.hpp"

#if !defined(DECIDE_BLINK_HPP)
#define DECIDE_BLINK_HPP

enum blink_decision {
    LEFT,
    RIGHT,
    NONE
};

blink_decision decide_blink(gyro_d_point* history, int size, blink_decision last) {
    // Kalibrier-Offsets – empirisch bestimmen!
    const int GYRO_Y_OFFSET = 0;     // vorher im Setup mitteln
    const int ACC_Y_OFFSET  = -90;   // vorher im Setup mitteln

    // Schwellwerte
    const int GYRO_TRIGGER = 70;   // wie stark „Drehen“ erkannt wird
    const int ACC_HOLD     = 60;   // wie stark Neigung halten muss
    const int ACC_RESET    = 40;   // unterhalb = neutral

    // Neueste Messung
    gyro_d_point latestRaw = history[size-1];
    int gyroY = latestRaw.gyro_y - GYRO_Y_OFFSET;
    int accY  = latestRaw.acc_y  - ACC_Y_OFFSET;

    // === HOLD-LOGIK ===
    if (last == RIGHT) {
        if (accY < -ACC_RESET) return RIGHT;
        else{
            return NONE;
        } 
    }
    if (last == LEFT) {
        if (accY > ACC_RESET) return LEFT;
        else{
            return NONE;
        } 
    }

    // === TRIGGER-LOGIK ===
    for (int i = size-3; i < size; i++) {
        int gyro = history[i].gyro_y - GYRO_Y_OFFSET;
        int acc  = history[i].acc_y  - ACC_Y_OFFSET;

        if (gyro > GYRO_TRIGGER && acc > ACC_HOLD)
            return LEFT;
        if (gyro < -GYRO_TRIGGER && acc < -ACC_HOLD)
            return RIGHT;
    }

    return NONE;
}

#endif // DECIDE_BLINK_HPP
