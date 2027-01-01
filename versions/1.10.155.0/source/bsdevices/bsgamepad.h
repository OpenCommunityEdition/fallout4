#pragma once
#include "bsdevices/bscontrollerdevice.h"

class BSGamepad : public BSControllerDevice {
public:
    enum Button {
        BUTTON_ACCEPT,
        BUTTON_CANCEL,
        BUTTON1,
        BUTTON2,
        BUTTON3,
        BUTTON4,
        BUTTON5,
        BUTTON6,
        BUTTON_DPAD_UP,
        BUTTON_DPAD_DOWN,
        BUTTON_DPAD_LEFT,
        BUTTON_DPAD_RIGHT,
        BUTTON_START,
        BUTTON_SELECT,
        BUTTON_LEFT_THUMB,
        BUTTON_RIGHT_THUMB,
        MAX_BUTTONS,
    };
    enum AnalogStick {
        ANALOG_STICK_LEFT,
        ANALOG_STICK_RIGHT,
        MAX_ANALOG_STICKS,
    };
    enum AnalogStickAxis {
        ANALOG_STICK_AXIS_X,
        ANALOG_STICK_AXIS_Y,
        MAX_ANALOG_STICK_AXES,
    };
    virtual float GetAnalogStickValue(BSGamepad::AnalogStick, BSGamepad::AnalogStickAxis) = 0;
protected:
    virtual bool QButton(BSGamepad::Button) = 0;
    virtual bool QButtonPrev(BSGamepad::Button) = 0;
public:
    BSGamepad();
    virtual ~BSGamepad();
    bool QButtonDown(BSGamepad::Button);
    bool QButtonPressed(BSGamepad::Button);
    bool QButtonReleased(BSGamepad::Button);
    static const char * QPlatformButtonName(BSGamepad::Button);
    static const char * QAnalogStickName(BSGamepad::AnalogStick);
    static const char * QAnalogStickAxisName(BSGamepad::AnalogStickAxis);
protected:
    static const char * cPlatformButtonName[16];
    static const char * cAnalogStickName[2];
    static const char * cAnalogStickAxisName[2];
};
