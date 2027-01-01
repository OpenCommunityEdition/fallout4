#pragma once
#include "external/program_files__x86_/sce/common/external_tools/libscepad_for_pc_games/include/pad_types.h"

enum ScePadButtonDataOffset {
    SCE_PAD_BUTTON_L3 = 2,
    SCE_PAD_BUTTON_R3 = 4,
    SCE_PAD_BUTTON_OPTIONS = 8,
    SCE_PAD_BUTTON_UP = 16,
    SCE_PAD_BUTTON_RIGHT = 32,
    SCE_PAD_BUTTON_DOWN = 64,
    SCE_PAD_BUTTON_LEFT = 128,
    SCE_PAD_BUTTON_L2 = 256,
    SCE_PAD_BUTTON_R2 = 512,
    SCE_PAD_BUTTON_L1 = 0x400,
    SCE_PAD_BUTTON_R1 = 0x800,
    SCE_PAD_BUTTON_TRIANGLE = 0x1000,
    SCE_PAD_BUTTON_CIRCLE = 0x2000,
    SCE_PAD_BUTTON_CROSS = 0x4000,
    SCE_PAD_BUTTON_SQUARE = 0x8000,
    SCE_PAD_BUTTON_TOUCH_PAD = 0x100000,
    SCE_PAD_BUTTON_INTERCEPTED = -2147483648,
};

struct ScePadAnalogStick {
    unsigned char x;  // 0x0
    unsigned char y;  // 0x1
};

struct ScePadAnalogButtons {
    unsigned char l2;  // 0x0
    unsigned char r2;  // 0x1
    unsigned char padding[2];  // 0x2
};

struct ScePadTouch {
    unsigned short x;  // 0x0
    unsigned short y;  // 0x2
    unsigned char id;  // 0x4
    unsigned char reserve[3];  // 0x5
};

struct ScePadTouchData {
    unsigned char touchNum;  // 0x0
    unsigned char reserve[7];  // 0x1
    ScePadTouch touch[2];  // 0x8
};

struct ScePadExtensionUnitData {
    unsigned int extensionUnitId;  // 0x0
    unsigned char reserve[1];  // 0x4
    unsigned char dataLength;  // 0x5
    unsigned char data[10];  // 0x6
};

struct ScePadData {
    unsigned int buttons;  // 0x0
    ScePadAnalogStick leftStick;  // 0x4
    ScePadAnalogStick rightStick;  // 0x6
    ScePadAnalogButtons analogButtons;  // 0x8
    SceFQuaternion orientation;  // 0xc
    SceFVector3 acceleration;  // 0x1c
    SceFVector3 angularVelocity;  // 0x28
    ScePadTouchData touchData;  // 0x34
    bool connected;  // 0x4c
    unsigned __int64 timestamp;  // 0x50
    ScePadExtensionUnitData extensionUnitData;  // 0x58
    unsigned char connectedCount;  // 0x68
    unsigned char reserve[2];  // 0x69
    unsigned char deviceUniqueDataLen;  // 0x6b
    unsigned char deviceUniqueData[12];  // 0x6c
};

struct ScePadOpenParam {
    unsigned char reserve[8];  // 0x0
};

struct ScePadVibrationParam {
    unsigned char largeMotor;  // 0x0
    unsigned char smallMotor;  // 0x1
};

struct ScePadColor {
    unsigned char r;  // 0x0
    unsigned char g;  // 0x1
    unsigned char b;  // 0x2
    unsigned char reserve[1];  // 0x3
};
