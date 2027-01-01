#include "bscore/bstevent.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/multiactivatemenu.h"

namespace InterfaceStrings { const BSFixedString &QMultiActivateMenu(); }
namespace nsMultiActivateMenu { bool CanShowMenu(); }

bool MultiActivateManager::ButtonInfo::IsPopulated() const {
    return spCallbackObj != 0;
}

BSEventNotifyControl MultiActivateManager::ProcessEvent(const MenuOpenCloseEvent &arMenuOpenCloseEvent,
                                                        BSTEventSource<MenuOpenCloseEvent> *apTEventSource) {
    if (arMenuOpenCloseEvent.QMenuName() != InterfaceStrings::QMultiActivateMenu() && !nsMultiActivateMenu::CanShowMenu()) {
        ClearButtons();
        if (UI::QInstance().GetMenuOpen(InterfaceStrings::QMultiActivateMenu()))
            UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QMultiActivateMenu(), UIMT_HIDE);
    }
    return Continue;
}

void MultiActivateMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("registerObjects", 0);
    MapCodeMethodToASFunction("onButtonRelease", 1);
}
