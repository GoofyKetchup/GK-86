#include <M5Unified.h>
#include "main_menu.h"
#include "wifi.h"
#include "../main.h"
#include "../module/scanwifi.h"
#include "../module/spamwifi.h"

int WIFIselectedTool = 0;
int WIFIscrollOffset = 0;

static const char* WIFImenuTools[] = {
    "Scan SSID",
    "Spam SSID",
    "Main Menu"
};

const int WIFImenuLength = 3;
const int WIFIvisibleItems = 7;

void drawWIFIMenu() {
    M5.Display.fillScreen(TFT_BLACK);

    for (int i = 0; i < WIFIvisibleItems; i++) {
        int itemIndex = i + WIFIscrollOffset;
        if (itemIndex >= WIFImenuLength) {
            break;
        }
        if (itemIndex == WIFIselectedTool) {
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
        M5.Display.println(WIFImenuTools[itemIndex]);
    };

}

void updateWIFIMenu() {
    if (M5.BtnA.wasPressed()) {
        switch (WIFIselectedTool) {
            case 0:
                WIFIselectedTool = 0;
                WIFIscrollOffset = 0;
                gotoSSIDSCANProgressMenu();
                break;
            case 1:
                WIFIselectedTool = 0;
                WIFIscrollOffset = 0;
                gotoWIFISPAMMenu();
                break;
            case 2:
                current_screen = 0;
                WIFIselectedTool = 0;
                WIFIscrollOffset = 0;
                drawMainMenu();
                break;
        }
    }
    if (M5.BtnB.wasPressed()) {
        WIFIselectedTool++;
        if (WIFIselectedTool >= WIFImenuLength) {
            WIFIselectedTool = 0;
            WIFIscrollOffset = 0;
        }
        if (WIFIselectedTool >= WIFIscrollOffset + 6) {
            WIFIscrollOffset++;
        } else if (WIFIselectedTool < WIFIscrollOffset) {
            WIFIscrollOffset = WIFIselectedTool;
        }

        drawWIFIMenu();
    }
}

void gotoWIFIMenu() {
    current_screen = 1;
    drawWIFIMenu();
}