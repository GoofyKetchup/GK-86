#include <M5Unified.h>
#include "menu/main_menu.h"
#include "menu/wifi.h"
#include "menu/ir.h"
#include "module/scanwifi.h"
#include "module/spamwifi.h"
#include "main.h"

int current_screen = 0;

static void showSplash() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextColor(TFT_PURPLE);

    M5.Display.setTextSize(5);
    M5.Display.setCursor(45, 15);
    M5.Display.println("GK 86");

    M5.Display.setTextSize(2);
    M5.Display.setCursor(30, 60);
    M5.Display.println("Firmware v0.1.0");

    M5.Display.setCursor(30, 115);
    M5.Display.println("By GoofyKetchup");

    delay(2500);
    M5.Display.fillScreen(TFT_BLACK);
}

void setup() {
    M5.begin();
    M5.Display.setRotation(3);

    showSplash();
    drawMainMenu();
}

void loop() {
    M5.update();
    switch(current_screen) {
        case 0: updateMainMenu(); break;
        case 1: updateWIFIMenu(); break;
        case 8: updateIRMenu(); break;
        case 11: updateSSIDSCANProgressMenu(); break;
        case 12: updateSSIDMenu(); break;
        case 13: updateWIFISPAMMenu(); break;
    }
}