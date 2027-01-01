#pragma once
#include "bscore/bstarray.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"

class IBSGraphWidget;

class ConsoleTogglesOverlay : public BasicOverlay {
public:
    struct ConsoleToggleDef {
        bool bSet;
        const char *sDescription;
        const char *sCommand0;
        const char *sCommand1;
    };
    static ConsoleToggleDef ConsoleToggleList[0];
    static void ButtonPressCallback(const IBSButtonBar::PressResult &arPressResult);
    ConsoleTogglesOverlay();
    virtual ~ConsoleTogglesOverlay();
    virtual void Update();
    static const BSFixedString NameS;
protected:
    static BasicOverlay::CInfo CreateInfo;
    IBSGraphWidget *pGraph;
    IBSButtonBar *pButtons;
    BSTArray<IBSButtonBar::ButtonDefinition> ButtonDefinitions;
};
