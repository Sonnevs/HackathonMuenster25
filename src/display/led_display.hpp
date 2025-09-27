#include <Adafruit_SSD1306.h>
#include <LedControl.h>

#ifndef SMALL_DISPLAY_HPP
#define SMALL_DISPLAY_HPP

// ===== MAX7219 Setup =====
// Die Pins 11, 13 und 10 sind für DIN, CLK, LOAD (CS) konfiguriert.
// Der letzte Parameter (1) gibt die Anzahl der verketteten Module an.
LedControl lc = LedControl(11, 13, 10, 1);

// Muster (Bitmaps) für die 8x8 Matrix
// Jedes Byte repräsentiert eine Zeile. 1 = LED AN, 0 = LED AUS.
// Bit 0 ist Spalte 0, Bit 7 ist Spalte 7.

void setup_display() {
    delay(200);
    // 1. Das MAX7219-Modul aus dem Shutdown-Modus holen
    lc.shutdown(0, false);
    
    // 2. Die Helligkeit einstellen (0=dunkel, 15=hell)
    lc.setIntensity(0, 5); 
    
    // 3. Das Display löschen
    lc.clearDisplay(0);
    
    // 4. Testmodus deaktivieren
    lc.setScanLimit(0, 7); // Zeigt alle 8 Zeilen
    
    delay(200);
}

void clear_display() {
    lc.clearDisplay(0);
}

void clear_display() {
    display.clearDisplay();
    display.display();//wieso da display? oben vorgeschlagen
}


void show_arrow_left() {
    clear_display();
    draw_pattern(ARROW_LEFT);
}

void show_arrow_right() {
    clear_display();
    draw_pattern(ARROW_RIGHT);
}

void show_rect_in_middle() {
    clear_display();
    draw_pattern(RECT_MIDDLE);
}

// Hilfsfunktion zum Anzeigen eines 8-Byte-Musters
void draw_pattern(const byte pattern[]) {
    for (int i = 0; i < 8; i++) {
        // Setzt die gesamte Zeile i mit dem entsprechenden Byte
        lc.setRow(0, i, pattern[i]);
    }
}

// Pfeil nach links (<)
const byte ARROW_LEFT[] = {
    0b00000000,
    0b00010000,
    0b00101000,
    0b01000100,
    0b01000100,
    0b00101000,
    0b00010000,
    0b00000000
};

// Pfeil nach rechts (>)
const byte ARROW_RIGHT[] = {
    0b00000000,
    0b00001000,
    0b00010100,
    0b00100010,
    0b00100010,
    0b00010100,
    0b00001000,
    0b00000000
};

// 4x4 Rechteck in der Mitte
const byte RECT_MIDDLE[] = {
    0b00000000,
    0b00000000,
    0b00111100,
    0b00100100,
    0b00100100,
    0b00111100,
    0b00000000,
    0b00000000
};


#endif








