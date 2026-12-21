#include <M5Unified.h>
#include "main_menu.h"
#include "ir.h"
#include "../main.h"

int IRselectedTool = 0;
int IRscrollOffset = 0;

static const char* IRmenuTools[] = {
    "TV-B-Gone",
    "Read IR",
    "Main Menu"
};

const int IRmenuLength = 3;
const int IRvisibleItems = 7;

void drawIRMenu() {
    M5.Display.fillScreen(TFT_BLACK);

    for (int i = 0; i < IRvisibleItems; i++) {
        int itemIndex = i + IRscrollOffset;
        if (itemIndex >= IRmenuLength) {
            break;
        }
        if (itemIndex == IRselectedTool) {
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
        M5.Display.println(IRmenuTools[itemIndex]);
    };

}

void updateIRMenu() {
    if (M5.BtnA.wasPressed()) {
        switch (IRselectedTool) {
            case 0:
                break;
            case 1:
                break;
            case 2:
                current_screen = 0;
                IRselectedTool = 0;
                drawMainMenu();
                break;
        }
    }
    if (M5.BtnB.wasPressed()) {
        IRselectedTool++;
        if (IRselectedTool >= IRmenuLength) {
            IRselectedTool = 0;
            IRscrollOffset = 0;
        }
        if (IRselectedTool >= IRscrollOffset + 6) {
            IRscrollOffset++;
        } else if (IRselectedTool < IRscrollOffset) {
            IRscrollOffset = IRselectedTool;
        }

        drawIRMenu();
    }
}

void gotoIRMenu() {
    current_screen = 8;
    drawIRMenu();
}