#include <Wire.h>
#include <Arduino.h>

#ifndef GYRO_HPP
#define GYRO_HPP
const int MPU = 0x68; 

int16_t AcX, AcY, AcZ, Tmp, GyX, GyY, GyZ;

#define HISTORY_SIZE 10

struct gyro_d_point {
    int gyro_y;
    int acc_y;
};

gyro_d_point gyro_history[HISTORY_SIZE];
int history_index = -1;  

// --- Setup ---
void gyro_setup() {
    Wire.begin();
    Wire.beginTransmission(MPU);
    Wire.write(0x6B);  
    Wire.write(0);   
    Wire.endTransmission(true);
}

// --- Neue Messung einlesen ---
gyro_d_point get_gyro_data() {
    Wire.beginTransmission(MPU);
    Wire.write(0x3B);  
    Wire.endTransmission(false);

    Wire.requestFrom(MPU, 14, true); 

    AcX = Wire.read()<<8 | Wire.read();    
    AcY = Wire.read()<<8 | Wire.read();  
    AcZ = Wire.read()<<8 | Wire.read();  

    Tmp = Wire.read()<<8 | Wire.read(); 

    GyX = Wire.read()<<8 | Wire.read();  
    GyY = Wire.read()<<8 | Wire.read();  
    GyZ = Wire.read()<<8 | Wire.read();  

    // In Ringpuffer speichern
    history_index = (history_index + 1) % HISTORY_SIZE;
    gyro_history[history_index] = {GyY, AcY};

    return gyro_history[history_index];
}

// --- Zugriff auf History (ältester -> neuester) ---
void get_gyro_history(gyro_d_point* out_array) {
    for (int i = 0; i < HISTORY_SIZE; i++) {
        int idx = (history_index + 1 + i) % HISTORY_SIZE;
        out_array[i] = gyro_history[idx];
    }
}

#endif
