#include <M5Unified.h>
#include <wifi.h>
#include "../menu/wifi.h"
#include "../menu/main_menu.h"
#include "../main.h"
#include "scanwifi.h"
#define MAX_SSID 30

int SSIDselectedTool = 0;
int SSIDscrollOffset = 0;
static int SSIDcount = 0;
static int SSIDtotal = 0;
static const int SSIDvisibleItems = 7;
static String SSIDlist[MAX_SSID + 2];

void scanSSID() {
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    delay(100);

    int n = WiFi.scanNetworks();
    
    if (n < 0) {
        n = 0;
    }

    SSIDcount = min(n, MAX_SSID);
    for (int i = 0; i < SSIDcount; i++) {
        SSIDlist[i] = WiFi.SSID(i);
    }
    SSIDlist[SSIDcount] = "Rescan";
    SSIDlist[SSIDcount + 1] = "Main Menu";
    SSIDtotal = SSIDcount + 2;

    SSIDselectedTool = 0;
    SSIDscrollOffset = 0;

    WiFi.scanDelete();
}

void drawSSIDListMenu() {
    M5.Display.fillScreen(TFT_BLACK);

    for (int i = 0; i < SSIDvisibleItems; i++) {
        int itemIndex = i + SSIDscrollOffset;
        if (itemIndex >= SSIDtotal) {
            break;
        }
        if (itemIndex == SSIDselectedTool) {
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
        M5.Display.println(SSIDlist[itemIndex].substring(0, 20));
    }
}

void updateSSIDMenu() {
    if (M5.BtnA.wasPressed()) {
        if (SSIDselectedTool == SSIDcount) {
            M5.Display.fillScreen(TFT_BLACK);
            current_screen = 11;
            drawSSIDSCANProgressMenu();
            return;
        }
        if (SSIDselectedTool == SSIDcount + 1) {
            SSIDselectedTool = 0;
            SSIDscrollOffset = 0;
            current_screen = 0;
            drawMainMenu();
            return;
        }
    }
    if (M5.BtnB.wasPressed()) {
        SSIDselectedTool++;
        if (SSIDselectedTool >= SSIDtotal) {
            SSIDselectedTool = 0;
            SSIDscrollOffset = 0;
        }
        if (SSIDselectedTool >= SSIDscrollOffset + 6) {
            SSIDscrollOffset++;
        } else if (SSIDselectedTool < SSIDscrollOffset) {
            SSIDscrollOffset = SSIDselectedTool;
        }

        drawSSIDListMenu();
    }
}

void drawSSIDSCANProgressMenu() {
    M5.Display.startWrite();
    M5.Display.fillRect(0, 0, 240, 50, TFT_PURPLE);
    M5.Display.setTextSize(4);
    M5.Display.setCursor(15, 10);
    M5.Display.setTextColor(TFT_BLACK, TFT_PURPLE);
    M5.Display.println("SCAN SSID");
    M5.Display.setTextSize(2);
    M5.Display.setCursor(0, 110);
    M5.Display.setTextColor(TFT_PURPLE, TFT_BLACK);
    M5.Display.println("Scanning SSID...");
    M5.Display.endWrite();

    scanSSID();
    current_screen = 12;
    drawSSIDListMenu();
}

void updateSSIDSCANProgressMenu() {
    
}


void gotoSSIDSCANProgressMenu() {
    current_screen = 11;
    M5.Display.fillScreen(TFT_BLACK);
    drawSSIDSCANProgressMenu();
}
