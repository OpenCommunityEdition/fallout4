#include <windows.h>
#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/bsidleinputwatcher.h"

namespace InterfaceStrings { const BSFixedString &QLoadingMenu(); }
namespace InterfaceStrings { const BSFixedString &QConsole(); }
namespace InterfaceStrings { const BSFixedString &QMainMenu(); }

SettingT<INISettingCollection> fSecsBeforeIdle("fSecsBeforeIdle:General", 120.0f);

BSIdleInputWatcher::BSIdleInputWatcher() : uiLastInputTime(0xffffffffffffffff), byDisableCount(0), bIsInputIdle(false) {
}

void BSIdleInputWatcher::ResetInputTime() {
    if (!bIsInputIdle)
        uiLastInputTime = GetTickCount64();
}

BSEventNotifyControl BSIdleInputWatcher::ProcessEvent(const MenuOpenCloseEvent &arMenuOpenCloseEvent,
                                                      BSTEventSource<MenuOpenCloseEvent> *apTEventSource) {
    if (arMenuOpenCloseEvent.QMenuName() == InterfaceStrings::QLoadingMenu() ||
        arMenuOpenCloseEvent.QMenuName() == InterfaceStrings::QConsole() ||
        arMenuOpenCloseEvent.QMenuName() == InterfaceStrings::QMainMenu()) {
        if (arMenuOpenCloseEvent.QMenuOpening()) {
            ++byDisableCount;
        } else {
            if (byDisableCount != 0)
                --byDisableCount;
            uiLastInputTime = GetTickCount64();
        }
    }
    return Continue;
}
