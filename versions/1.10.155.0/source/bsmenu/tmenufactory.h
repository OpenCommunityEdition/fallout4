#pragma once
#include "bscore/memorycontexttracker.h"
#include "bsmenu/ui.h"

class IMenu;
class UIMessage;

// A static object of this class makes a menu known to the UI by its name.
template <class T, const char *pMenuName>
class TMenuFactory {
public:
    TMenuFactory(void (*apfStaticUpdate)()) {
        UI::InitSDM();
        UI::QInstance()->RegisterMenu(pMenuName, CreateMenu, apfStaticUpdate);
    }

    static IMenu *CreateMenu(const UIMessage &arMessage) {
        AutoMemContext memContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);
        return new T(arMessage);
    }
};
