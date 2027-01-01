#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/imenu.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/playercontrols.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/multiactivatemenu.h"
#include "game/interface/uiutils.h"
#include "scaleform/gfx/gfx_player.h"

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

void MultiActivateManager::OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
    if (ButtonsActive && !ButtonsDirty && aIndex < ButtonsDataA.QSize()) {
        ButtonInfo *entry = &ButtonsDataA[aIndex];
        if (entry->IsEnabled && entry->spCallbackObj.GetPtr())
            entry->spCallbackObj->OnButtonRelease(aIndex);
    }
}

bool MultiActivateManager::SetButtonArrayIfDifferent(const BSTSmallArray<MultiActivateManager::ButtonInfo, 4> &arButtonsA) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(RWLock);
    bool added;
    if (!UIUtils::ArraysEqual(ButtonsDataA, arButtonsA)) {
        arButtonsA.CopyTo(ButtonsDataA);
        added = true;
    } else {
        added = false;
    }
    return added;
}

MultiActivateMenu::~MultiActivateMenu() {
    if (&ControlMap::QInstance())
        ControlMap::QInstance().PopInputContext(UserEvents::ICI_MULTI_ACTIVATE);
    SendHUDMessage::PopHudMode(HUDMode::QDialogueMode());
    if (&PlayerControls::QInstance())
        PlayerControls::QInstance().SetCameraAutoRotation(0.0f, 0.0f);
}

UI_MESSAGE_RESULTS MultiActivateMenu::ProcessMessage(UIMessage &arMessage) {
    UI_MESSAGE_RESULTS eValue = UIMR_HANDLED;
    switch (arMessage.QType()) {
    case UIMT_SHOW:
    case UIMT_RESHOW:
        if (MenuObj.IsDisplayObject())
            MultiActivateManager::QInstance().SetButtonData(MenuObj);
        break;
    default:
        eValue = IMenu::ProcessMessage(arMessage);
        break;
    }
    return eValue;
}

void MultiActivateMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("registerObjects", 0);
    MapCodeMethodToASFunction("onButtonRelease", 1);
}

void MultiActivateMenu::SetButtonText() {
    if (MenuObj.IsDisplayObject())
        MultiActivateManager::QInstance().SetButtonData(MenuObj);
}

bool MultiActivateMenu::ShouldHandleEvent(const InputEvent *apEvent) {
    if (apEvent->QEventType() != IET_CURSOR_MOVE || BSInputDeviceManager::QInstance().QUsingGamepad()) {
        if (!IMenu::ShouldHandleEvent(apEvent))
            return false;
    }
    return true;
}
