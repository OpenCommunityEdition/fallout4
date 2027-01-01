#pragma once
#include "bsmenu/uidefs.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"

class UIMessage;

extern char g_pConsoleNativeUIMenuNameA[];

class ConsoleNativeUIMenu : public GameMenuBase {
public:
    ConsoleNativeUIMenu(const UIMessage &) : bShiftKeyUpDetected(false) { SetFlag(UIMF_PAUSES_GAME); }
    virtual ~ConsoleNativeUIMenu() {}
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
protected:
    bool bShiftKeyUpDetected;
};
