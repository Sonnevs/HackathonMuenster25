#include "sense/gyro.hpp"


#if !defined(DECIDE_BLINK_HPP)
#define DECIDE_BLINK_HPP
enum blink_decision {
    LEFT,
    RIGHT,
    NONE
};

blink_decision decide_blink(gyro_d_point* history, int size, blink_decision last) {
    // Kalibrier-Offsets (ausgemessene Ruhewerte)
    const int GYRO_Y_OFFSET = -150;
    const int ACC_Y_OFFSET  = -310;

    // Schwellwerte
    const int GYRO_TRIGGER = 50;   // deg/s (wie stark dreht man ein?)
    const int ACC_HOLD     = 50;   // „wie stark geneigt“ für halten
    const int ACC_RESET    = 30;   // kleinerer Wert, um zurückzusetzen

    // Neueste Messung
    gyro_d_point latestRaw = history[size-1];
    int gyroY = latestRaw.gyro_y - GYRO_Y_OFFSET;
    int accY  = latestRaw.acc_y  - ACC_Y_OFFSET;

    // Hold-Logik
    if (last == LEFT) {
        if (accY < -ACC_RESET) return LEFT;
        else return NONE;
    }
    if (last == RIGHT) {
        if (accY > ACC_RESET) return RIGHT;
        else return NONE;
    }

    // Trigger-Logik (falls vorher NONE)
    for (int i = size-3; i < size; i++) {
        int gyro = history[i].gyro_y - GYRO_Y_OFFSET;
        int acc  = history[i].acc_y  - ACC_Y_OFFSET;

        if (gyro > GYRO_TRIGGER && acc > ACC_HOLD)
            return RIGHT;
        if (gyro < -GYRO_TRIGGER && acc < -ACC_HOLD)
            return LEFT;
    }

    return NONE;
}

#endif // DECIDE_BLINK_HPP