/*
  The circuit:
 * LCD RS pin to digital pin 12
 * LCD Enable pin to digital pin 11
 * LCD D4 pin to digital pin 5
 * LCD D5 pin to digital pin 4
 * LCD D6 pin to digital pin 3
 * LCD D7 pin to digital pin 2
 * LCD R/W pin to ground
 * LCD VSS pin to ground
 * LCD VCC pin to 5V
 * 10K resistor:
 * ends to +5V and ground
 * wiper to LCD VO pin (pin 3)
*/

// include the library code:
#include <Arduino.h>
#include <LiquidCrystal.h>

// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to

#define SQUARE_CHAR 0

byte square_char[] = {
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111
};

#define BLINKER_WIDTH 4

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
int  millis_since_last_valid;    
char incomingByte = 0; 
void setup() {
  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);
  lcd.createChar(SQUARE_CHAR, square_char);

  // Print a message to the LCD.
  lcd.print("hello, world!");
  Serial.begin(9600);

}

void blink(bool left, bool right, bool stop){
  for(int y = 0; y < 2; y++){
    lcd.setCursor(0, y);
    for(int x = 0; x < 16; x++){
      if (x < BLINKER_WIDTH && right){
        lcd.write(byte(SQUARE_CHAR));
      } else if (x > 16 - BLINKER_WIDTH - 1 && left){
        lcd.write(byte(SQUARE_CHAR));
      } else if (x > BLINKER_WIDTH && x < 16 - BLINKER_WIDTH && stop){
        lcd.write(byte(SQUARE_CHAR));
      } else {
        lcd.print(" ");
      }
    }
  }
}

void loop() {
  if (Serial.available() > 0) {
    while(Serial.available > 0) {
      incomingByte = Serial.read();
    }
    Serial.print(incomingByte);

    bool stop = false;
    bool left = false;
    bool right = false;
    if (incomingByte == 'l' || incomingByte == 'r' || incomingByte == 'S') {
      stop = true;
    }
    if (incomingByte == 'L' || incomingByte == 'l'){
      left = true;
    }
    if (incomingByte == 'R' || incomingByte == 'r'){
      right = true;
    }

    blink(left, right, stop);
    delay(500);
    blink(false, false, false);
    delay(250);
  }
}