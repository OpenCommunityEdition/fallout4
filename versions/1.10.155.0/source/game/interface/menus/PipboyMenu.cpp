#include "bscore/bsassert.h"
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "game/ai/movement/playercontrols.h"
#include "game/interface/bsidleinputwatcher.h"
#include "game/interface/menus/pipboymenu.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboymanager.h"
#include "game/misc/joblistmanager.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

namespace { extern unsigned int CurrPage; }
namespace { extern unsigned int StoredTabs[5]; }
#undef BS_FILE
#define BS_FILE "Interface\\Menus\\PipboyMenu.cpp"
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
    BSASSERT(143, auiPage < 256 && auiTab < 256,
        "Invalid Pipboy page/tab values used to generate tutorial data.  Data truncation occurred.");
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

void PipboyMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("PlaySound", 0);
    MapCodeMethodToASFunction("PlaySmallTransition", 1);
    MapCodeMethodToASFunction("PopulatePipboyInfoObj", 2);
    MapCodeMethodToASFunction("onNewPage", 3);
    MapCodeMethodToASFunction("onNewTab", 4);
    MapCodeMethodToASFunction("toggleMovementToDirectional", 40);
    MapCodeMethodToASFunction("UseStimpak", 5);
    MapCodeMethodToASFunction("UseRadaway", 6);
    MapCodeMethodToASFunction("ShowPerksMenu", 7);
    MapCodeMethodToASFunction("PlayPerkSound", 8);
    MapCodeMethodToASFunction("StopPerkSound", 9);
    MapCodeMethodToASFunction("onPerksTabOpen", 10);
    MapCodeMethodToASFunction("onPerksTabClose", 11);
    MapCodeMethodToASFunction("SelectItem", 12);
    MapCodeMethodToASFunction("onInvItemSelection", 13);
    MapCodeMethodToASFunction("updateItem3D", 14);
    MapCodeMethodToASFunction("SetQuickkey", 15);
    MapCodeMethodToASFunction("ItemDrop", 16);
    MapCodeMethodToASFunction("SortItemList", 17);
    MapCodeMethodToASFunction("ExamineItem", 18);
    MapCodeMethodToASFunction("onComponentViewToggle", 19);
    MapCodeMethodToASFunction("ToggleComponentFavorite", 20);
    MapCodeMethodToASFunction("onShowHotKeys", 39);
    MapCodeMethodToASFunction("onQuestSelection", 22);
    MapCodeMethodToASFunction("SetQuestActive", 21);
    MapCodeMethodToASFunction("ShowQuestOnMap", 23);
    MapCodeMethodToASFunction("ShowWorkshopOnMap", 24);
    MapCodeMethodToASFunction("RegisterMap", 25);
    MapCodeMethodToASFunction("UnregisterMap", 26);
    MapCodeMethodToASFunction("FastTravel", 29);
    MapCodeMethodToASFunction("HasSetPlayerMarkerRequest", 32);
    MapCodeMethodToASFunction("SetPlayerMarker", 33);
    MapCodeMethodToASFunction("ClearPlayerMarker", 34);
    MapCodeMethodToASFunction("onSwitchBetweenWorldLocalMap", 35);
    MapCodeMethodToASFunction("CenterMarkerRequest", 36);
    MapCodeMethodToASFunction("onModalOpen", 37);
    MapCodeMethodToASFunction("CheckHardcoreModeFastTravel", 30);
    MapCodeMethodToASFunction("RefreshMapMarkers", 31);
    MapCodeMethodToASFunction("ToggleRadioStationActiveStatus", 38);
}

void PipboyMenu::SetShowingModalMessage(bool abShow) {
    ShowingModalMessage = abShow;
    RefreshCursor();
    PipboyManager::QInstance().TriggerScreenEffect(PipboyManager::PSETT_SMALL_TRANSITION);
}

BSEventNotifyControl PipboyMenu::ProcessEvent(const IdleInputEvent &arEvent, BSTEventSource<IdleInputEvent> *) {
    if (arEvent.bStarting)
        PlayerControls::QInstance().DoAction(DO_ACTION_IDLE, ActionInput::AP_TRY);
    else
        PlayerControls::QInstance().DoAction(DO_ACTION_IDLE_STOP, ActionInput::AP_TRY);
    return Continue;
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

void PipboyMenu::RemoveAllDataListeners() {
    PipboyDataManager::QInstance().UnregisterSink(StatsMenuObj, PipboyDataManager::STATS);
    PipboyDataManager::QInstance().UnregisterSink(SpecialMenuObj, PipboyDataManager::SPECIAL);
    PipboyDataManager::QInstance().UnregisterSink(PerksMenuObj, PipboyDataManager::PERKS);
    PipboyDataManager::QInstance().UnregisterSink(InventoryMenuObj, PipboyDataManager::INVENTORY);
    PipboyDataManager::QInstance().UnregisterSink(QuestMenuObj, PipboyDataManager::QUEST);
    PipboyDataManager::QInstance().UnregisterSink(WorkshopMenuObj, PipboyDataManager::WORKSHOP);
    PipboyDataManager::QInstance().UnregisterSink(LogMenuObj, PipboyDataManager::LOG);
    PipboyDataManager::QInstance().UnregisterSink(RadioMenuObj, PipboyDataManager::RADIO);
    PipboyDataManager::QInstance().UnregisterSink(MapMenuObj, PipboyDataManager::MAP);
    PipboyDataManager::QInstance().UnregisterSink(PlayerInfoMenuObj, PipboyDataManager::PLAYER_INFO);
}

void PipboyMenu::DisableInput() {
    ++DisableInputCounter;
}

void PipboyMenu::EnableInput() {
    if (DisableInputCounter != 0)
        --DisableInputCounter;
}
