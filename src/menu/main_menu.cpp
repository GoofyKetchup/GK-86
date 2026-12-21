#include <M5Unified.h>
#include "main_menu.h"
#include "ir.h"
#include "wifi.h"

int selectedTool = 0;
int scrollOffset = 0;

static const char* menuTools[] = {
    "Wi-fi",
    "BLE",
    "SubGhz Radio",
    "NRF24",
    "Low RFID",
    "High RFID",
    "NFC",
    "IR",
    "LittleFS",
    "Settings"
};

static const int menuLength = 10;
static const int visibleItems = 7;

void drawMainMenu() {
    M5.Display.fillScreen(TFT_BLACK);

    for (int i = 0; i < visibleItems; i++) {
        int itemIndex = i + scrollOffset;
        if (itemIndex >= menuLength) {
            break;
        }
        if (itemIndex == selectedTool) {
            M5.Display.setTextColor(
                TFT_BLACK,
                TFT_PURPLE
            );
        }
        else {
            M5.Display.setTextColor(
                TFT_PURPLE,
                TFT_BLACK
            );
        }

        M5.Display.setCursor(5, 5 + i * 20);
        M5.Display.println(menuTools[itemIndex]);
    }

}

void updateMainMenu() {
    if (M5.BtnA.wasPressed()) {
        switch (selectedTool) {
            case 0:
                gotoWIFIMenu();
                break;
            case 1:
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                break;
            case 7:
                gotoIRMenu();
                break;
            case 8:
                break;
            case 9:
                break;
        }
    }
    if (M5.BtnB.wasPressed()) {
        selectedTool++;
        if (selectedTool >= menuLength) {
            selectedTool = 0;
            scrollOffset = 0;
        }
        if (selectedTool >= scrollOffset + 6) {
            scrollOffset++;
        } else if (selectedTool < scrollOffset) {
            scrollOffset = selectedTool;
        }

        drawMainMenu();
    }
}