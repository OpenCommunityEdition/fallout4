#pragma once

struct _XINPUT_GAMEPAD {
    unsigned short wButtons;  // 0x0
    unsigned char bLeftTrigger;  // 0x2
    unsigned char bRightTrigger;  // 0x3
    short sThumbLX;  // 0x4
    short sThumbLY;  // 0x6
    short sThumbRX;  // 0x8
    short sThumbRY;  // 0xa
};

struct _XINPUT_STATE {
    unsigned long dwPacketNumber;  // 0x0
    _XINPUT_GAMEPAD Gamepad;  // 0x4
};

struct _XINPUT_VIBRATION {
    unsigned short wLeftMotorSpeed;  // 0x0
    unsigned short wRightMotorSpeed;  // 0x2
};

struct _XINPUT_CAPABILITIES {
    unsigned char Type;  // 0x0
    unsigned char SubType;  // 0x1
    unsigned short Flags;  // 0x2
    _XINPUT_GAMEPAD Gamepad;  // 0x4
    _XINPUT_VIBRATION Vibration;  // 0x10
};
