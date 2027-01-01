#include "bscore/bstevent.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/playercontrols.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/multiactivatemenu.h"

namespace InterfaceStrings { const BSFixedString &QMultiActivateMenu(); }
namespace nsMultiActivateMenu { bool CanShowMenu(); }
namespace HUDMode { const HUDModeType &QDialogueMode(); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &); }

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

MultiActivateMenu::~MultiActivateMenu() {
    if (&ControlMap::QInstance())
        ControlMap::QInstance().PopInputContext(UserEvents::ICI_MULTI_ACTIVATE);
    SendHUDMessage::PopHudMode(HUDMode::QDialogueMode());
    if (&PlayerControls::QInstance())
        PlayerControls::QInstance().SetCameraAutoRotation(0.0f, 0.0f);
}

void MultiActivateMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("registerObjects", 0);
    MapCodeMethodToASFunction("onButtonRelease", 1);
}
