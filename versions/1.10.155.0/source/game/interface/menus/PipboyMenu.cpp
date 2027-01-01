#include "bscore/bstimer.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "game/ai/movement/playercontrols.h"
#include "game/interface/menus/pipboymenu.h"
#include "game/interface/pipboymanager.h"
#include "game/misc/joblistmanager.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

namespace { extern unsigned int CurrPage; }
namespace { extern unsigned int StoredTabs[5]; }
namespace JobListManager { bool CheckState(RUNNING_STATE); }
extern SettingT<INISettingCollection> fPipboyItemRotateSpeed;
extern BSTimer appTimer;

SettingT<INISettingCollection> fGamepadCursorSpeedPipboy_G("fGamepadCursorSpeed:Pipboy", 500.0f);
SettingT<INISettingCollection> iPipboyColorR("iPipboyColorR", 20);
SettingT<INISettingCollection> iPipboyColorG("iPipboyColorG", 255);
SettingT<INISettingCollection> iPipboyColorB("iPipboyColorB", 23);
SettingT<INISettingCollection> fPipboyItemRotateSpeed("fPipboyItemRotateSpeed", 0.5f);

namespace {

unsigned short GetMapKey(unsigned int auiPage, unsigned int auiTab) {
    return static_cast<unsigned char>(auiPage) << 8 | static_cast<unsigned char>(auiTab);
}

}  // namespace

namespace nsPipboyMenu {

void ClearPipboyPageSelection() {
    CurrPage = 0;
    StoredTabs[0] = 0;
    StoredTabs[1] = 0;
    StoredTabs[2] = 0;
    StoredTabs[3] = 0;
    StoredTabs[4] = 0;
}

}  // namespace nsPipboyMenu

void PipboyMenu::SetShowingModalMessage(bool abShow) {
    ShowingModalMessage = abShow;
    RefreshCursor();
    PipboyManager::QInstance().TriggerScreenEffect(PipboyManager::PSETT_SMALL_TRANSITION);
}

void PipboyMenu::UpdateSitWaitVisibility() {
    if (!bPipboyHiddenByAnotherMenu && PipboyManager::QInstance().QPipboyActive())
        SetMenuCanBeVisible(true);
    else
        SetMenuCanBeVisible(false);
}

void PipboyMenu::DoInitAnimation() {
    switch (CurrPage) {
    case 4:
        PlayerControls::QInstance().DoAction(DO_ACTION_PIPBOY_RADIO_ON, ActionInput::AP_TRY);
        break;
    case 3:
        PlayerControls::QInstance().DoAction(DO_ACTION_PIPBOY_MAP, ActionInput::AP_TRY);
        break;
    case 2:
        PlayerControls::QInstance().DoAction(DO_ACTION_PIPBOY_DATA, ActionInput::AP_TRY);
        break;
    case 1:
        PlayerControls::QInstance().DoAction(DO_ACTION_PIPBOY_INVENTORY, ActionInput::AP_TRY);
        break;
    case 0:
        PlayerControls::QInstance().DoAction(DO_ACTION_PIPBOY_STATS, ActionInput::AP_TRY);
        break;
    }
}

SettingT<INISettingCollection> fPipboyDeadZone("fPipboyDeadZone:Interface", 0.85f);

void PipboyMenu::HandleEvent(const MouseMoveEvent *apEvent) {
    if (PipboyManager::QInstance().ShouldHandleEvent(apEvent))
        PipboyManager::QInstance().HandleEvent(apEvent);
}

bool PipboyMenu::CanAdvanceMovie(bool abPauseMenuShowing) const {
    return IMenu::CanAdvanceMovie(abPauseMenuShowing) && !JobListManager::CheckState(JobListManager::RS_JOBS);
}

void PipboyMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
    NiPoint2 kPoint2(fPipboyItemRotateSpeed.Float() * appTimer.QDeltaSeconds(), 0.0f);
    PipboyManager::QInstance().Q3DManager().RotateModel(kPoint2);
    MapMenuObj.CheckForMapTexturesLoaded();
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}

void PipboyMenu::DisableInput() {
    ++DisableInputCounter;
}

void PipboyMenu::EnableInput() {
    if (DisableInputCounter != 0)
        --DisableInputCounter;
}
