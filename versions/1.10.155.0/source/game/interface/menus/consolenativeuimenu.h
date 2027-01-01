#pragma once
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"

class UIMessage;

class ConsoleNativeUIMenu : public GameMenuBase {
public:
    ConsoleNativeUIMenu(const UIMessage &);
    virtual ~ConsoleNativeUIMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
protected:
    bool bShiftKeyUpDetected;  // 0xe0
};
