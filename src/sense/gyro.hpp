#include <Wire.h>
#include <Arduino.h>

const int MPU=0x68; 
int16_t AcX,AcY,AcZ,Tmp,GyX,GyY,GyZ;

#define history_size 4


struct gyro_d_point {
    int gyro_y;
    int acc_y;
};

gyro_d_point gyro_history[history_size];
int history_index = 0;

void  gyro_setup(){
    Wire.begin();
    Wire.beginTransmission(MPU);
    Wire.write(0x6B);  
    Wire.write(0);    
    Wire.endTransmission(true);
}

gyro_d_point get_gyro_data(){
    Wire.beginTransmission(MPU);
    Wire.write(0x3B);  
    Wire.endTransmission(false);
    Wire.requestFrom(MPU,12,true);

    GyX=Wire.read()<<8|Wire.read();  
    GyY=Wire.read()<<8|Wire.read();  
    GyZ=Wire.read()<<8|Wire.read();  
    
    AcX=Wire.read()<<8|Wire.read();    
    AcY=Wire.read()<<8|Wire.read();  
    AcZ=Wire.read()<<8|Wire.read();  

//   Serial.print("Accelerometer: ");
//   Serial.print("X = "); Serial.print(AcX);
//   Serial.print(" | Y = "); Serial.print(AcY);
//   Serial.print(" | Z = ");  Serial.println(AcZ); 
  
//   Serial.print("Gyroscope: ");
//   Serial.print("X  = "); Serial.print(GyX);
//   Serial.print(" | Y = "); Serial.print(GyY);
//   Serial.print(" | Z = "); Serial.println(GyZ);
//   Serial.println(" ");

    history_index = (history_index++) % history_size;
    gyro_history[history_index] = {GyY, AcY};

    return gyro_d_point{GyY, AcY};
}

gyro_d_point* get_gyro_history() {
    // make 0 the oldest entry and history_size-1 the newest
    gyro_d_point* ordered_history = new gyro_d_point[history_size];
    for (int i = 0; i < history_size; i++) {
        int index = (history_index + 1 + i) % history_size;
        ordered_history[i] = gyro_history[index];
    }
    return ordered_history;
}