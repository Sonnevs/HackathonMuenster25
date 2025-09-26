#include <Adafruit_SSD1306.h>

#ifndef SMALL_DISPLAY_HPP
#define SMALL_DISPLAY_HPP

// ===== OLED Setup =====
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup_display() {
    delay(200);
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("OLED nicht gefunden!");
        while(1);
    }
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(2);
    display.setCursor(0,0);
    display.println("Init...");
    display.display();
    delay(200);
}

void clear_display() {
    display.clearDisplay();
    display.display();
}


void show_arrow_left() {
    display.clearDisplay();
    display.setCursor(0,0);
    display.println("<---");
    display.display();
}

void show_arrow_right() {
    display.clearDisplay();
    display.setCursor(0,0);
    display.println("--->");
    display.display();
}

void show_rect_in_middle() {
    display.clearDisplay();
    display.fillRect((SCREEN_WIDTH/2)-10, (SCREEN_HEIGHT/2)-10, 20, 20, WHITE);
    display.display();
}

void show_int_value(int value) {
    display.clearDisplay();
    display.setCursor(0,0);
    display.println(value);
    display.display();
}

#endif