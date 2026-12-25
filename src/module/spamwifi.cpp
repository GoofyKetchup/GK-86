#include <M5Unified.h>
#include "../menu/wifi.h"
#include "spamwifi.h"
#include "../main.h"

int SPAMselectedTool = 0;
int SPAMscrollOffset = 0;

static const char* SPAMmenuTools[] = {
    "Spam Rickroll",
    "Spam Big Dick Randy",
    "Spam FBI Vans",
    "Spam Random SSID",
    "Spam Fake Hidden AP",
    "Main Menu"
};

static const char* SSIDrickroll[] {
    "Never gonna give you up.",
    "Never gonna let you down.",
    "Never gonna run around or,",
    "Desert you.",
    "Never gonna make you cry!",
    "Never gonna say goodbye!",
    "Never gonna tell a lie,",
    "Or hurt you!"
};

static const char* SSIDbdr[] {
    "On halloween, there will be a",
    "N gga you won't take his peen",
    "He's big and black he will take",
    "Ur candies that n gga name is",
    "BIG DICK RANDY!",
    "Ay big big dick randy, he take",
    "Bootys not just candies he",
    "Dress up like he a granny."
};

static const char* SSIDFBIvans[] {
    "FBI Surveillance Van 1",
    "FBI Surveillance Van 2",
    "FBI Surveillance Van 3",
    "FBI Surveillance Van 4",
    "FBI Surveillance Van 5",
    "FBI Surveillance Van 6",
    "FBI Surveillance Van 7",
    "FBI Surveillance Van 8",
    "FBI Surveillance Van 9",
    "FBI Surveillance Van 10",
    "FBI Surveillance Van 11",
    "FBI Surveillance Van 12",
    "FBI Surveillance Van 13",
    "FBI Surveillance Van 14",
    "FBI Surveillance Van 15",
    "FBI Surveillance Van 16"
};

static const char* SSIDFakeHidden[] {
    "Hidden Network",
    "Hidden Network ",
    "Hidden Network  ",
    "Hidden Network   ",
    "Hidden Network    ",
    "Hidden Network     ",
    "Hidden Network      ",
    "Hidden Network       ",
    "Hidden Network        ",
    "Hidden Network         ",
};

const int SPAMmenuLength = 6;
const int SPAMvisibleItems = 7;

void drawWIFISPAMMenu() {
    M5.Display.fillScreen(TFT_BLACK);

    for (int i = 0; i < SPAMvisibleItems; i++) {
        int itemIndex = i + SPAMscrollOffset;
        if (itemIndex >= SPAMmenuLength) {
            break;
        }
        if (itemIndex == SPAMselectedTool) {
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
        M5.Display.println(SPAMmenuTools[itemIndex]);
        
    };
}

void updateWIFISPAMMenu() {
    if (M5.BtnA.wasPressed()) {
        switch (SPAMselectedTool) {
            case 0:
                break;
            case 1:
                break;
            case 5:
            current_screen = 1;
            SPAMscrollOffset = 0;
            SPAMselectedTool = 0;
            drawWIFIMenu();
            break;
        }
    }

    if (M5.BtnB.wasPressed()) {
        SPAMselectedTool++;
    if (SPAMselectedTool >= SPAMmenuLength) {
        SPAMselectedTool = 0;
        SPAMscrollOffset = 0;
    }
    if (SPAMselectedTool >= SPAMscrollOffset + 6) {
        SPAMscrollOffset++;
    } else if (SPAMselectedTool < SPAMscrollOffset) {
        SPAMscrollOffset = SPAMselectedTool;
    }

    drawWIFISPAMMenu();
        }
    }

void gotoWIFISPAMMenu() {
    current_screen = 13;
    drawWIFISPAMMenu();
}