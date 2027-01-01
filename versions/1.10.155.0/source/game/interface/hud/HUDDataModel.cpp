#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bsshader/uishaderfxinfo.h"
#include "game/interface/hud/huddatamodel.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/statsmenuutils.h"
#include "game/misc/main.h"

extern Main *appMain;
extern SettingT<INISettingCollection> iSurvivalBumpDownMessageDelayCount;

SettingT<INISettingCollection> bShowQuickLoadingMessage("bShowQuickLoadingMessage:Interface", false);
SettingT<INISettingCollection> uSaveLoadMessageMinDuration("uSaveLoadMessageMinDuration:Interface", 1500u);
SettingT<INISettingCollection> iSurvivalBumpDownMessageDelayCount("iSurvivalBumpDownMessageDelayCount:Interface", 5);
SettingT<INISettingCollection> bShowPowerArmorCompassMarker("bShowPowerArmorCompassMarker:Interface", false);

void GameUIModel::OnIdle_PollControls() {
    if (Main::QGameDataLoaded() && appMain->GetOnIdle() && &HUDDataModel::QInstance())
        BSInputEventQueue::QInstance().StartInputProcessing(HUDDataModel::QInstance());
}

BSEventNotifyControl GameUIModel::ProcessEvent(const ColorUpdateEvent &arColorUpdateEvent,
                                               BSTEventSource<ColorUpdateEvent> *apTEventSource) {
    SetGameColors();
    return Continue;
}

BSEventNotifyControl GameUIModel::ProcessEvent(const QueueSurvivalBumpDownMessage &arQueueSurvivalBumpDownMessage,
                                               BSTEventSource<QueueSurvivalBumpDownMessage> *apTEventSource) {
    SurvivalBumpDownMessageDelayCount = iSurvivalBumpDownMessageDelayCount.Int();
    return Continue;
}

void HUDDataModel::PerformInputProcessing(const InputEvent *apQueueHead) {
    RolloverModel.ProcessInputEventQueue(apQueueHead);
    RolloverModel.UpdateHUDModel();
}

void HUDDataModel::UpdateHUDModels() {
    TargetHealthModel.UpdateHUDModel();
    RadiationModel.UpdateHUDModel();
    ExplosivesDataModel.UpdateHUDModel();
    DirectionalHitIndicatorDataModel.UpdateHUDModel();
    AmmoCountModel.UpdateHUDModel();
    MessagesModel.UpdateHUDModel();
    PerkVaultBoyModel.UpdateHUDModel();
    NotificationsModel.UpdateHUDModel();
    ActiveEffectsModel.UpdateHUDModel();
    nsStatsMenuUtils::ConditionBoyFunctor kConditionBoyFunctor;
    ConditionBoy.SetValueIfDifferent(kConditionBoyFunctor);
    UpdateCompassModel();
}

bool GameUIModel::UICountdownTimer::operator==(const GameUIModel::UICountdownTimer &arRHS) const {
    return IsActive == arRHS.IsActive && StartTime == arRHS.StartTime && EndTime == arRHS.EndTime;
}

GameUIModel::UICountdownTimer::UICountdownTimer(unsigned int arMilliSeconds) : StartTime(UI::QInstance().QUITimer().QTimeMS()),
                                                EndTime(arMilliSeconds + UI::QInstance().QUITimer().QTimeMS()), IsActive(true) {}

GameUIModel::UICountdownTimer::UICountdownTimer() : StartTime(0), EndTime(0), IsActive(false) {}

void GameUIModel::UICountdownTimer::StartCountdownMS(unsigned int arMilliSeconds) {
    StartTime = UI::QInstance().QUITimer().QTimeMS();
    EndTime = arMilliSeconds + UI::QInstance().QUITimer().QTimeMS();
    IsActive = true;
}

void GameUIModel::UICountdownTimer::CompleteCountdown() {
    unsigned __int64 uiTimeMS = UI::QInstance().QUITimer().QTimeMS();
    IsActive = true;
    EndTime = uiTimeMS;
}

void GameUIModel::UICountdownTimer::DeactivateTimer() {
    IsActive = false;
}

bool GameUIModel::UICountdownTimer::QIsActiveAndCountingDown() const {
    return IsActive && UI::QInstance().QUITimer().QTimeMS() < EndTime;
}

bool GameUIModel::UICountdownTimer::QIsActiveAndCountdownComplete() const {
    return IsActive && UI::QInstance().QUITimer().QTimeMS() >= EndTime;
}

bool GameUIModel::UICountdownTimer::QIsActive() const {
    return IsActive;
}

unsigned __int64 GameUIModel::UICountdownTimer::GetElapsedTime() const {
    return UI::QInstance().QUITimer().QTimeMS() - StartTime;
}

unsigned __int64 GameUIModel::UICountdownTimer::GetTimeLeft() const {
    return EndTime - UI::QInstance().QUITimer().QTimeMS();
}

const BSTimer &GameUIModel::UICountdownTimer::GetTimer() const {
    return UI::QInstance().QUITimer();
}
