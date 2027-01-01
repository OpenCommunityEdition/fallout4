#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstimer.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/ui.h"
#include "bsshader/imagespaceeffectvatstarget.h"
#include "bsshader/uishaderfxinfo.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/huddatamodel.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmarkerutils.h"
#include "game/interface/mapmarker.h"
#include "game/interface/menus/statsmenuutils.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace HUDMenuUtils { NiColor GetGameplayHUDBackgroundColor(); }
namespace HUDMenuUtils { NiColor GetGameplayHUDColor(); }
namespace HUDMenuUtils { NiColor GetHUDAltWarningColor(); }
namespace HUDMenuUtils { NiColor GetHUDWarningColor(); }
namespace HUDMenuUtils { NiColor GetPlayerSetBackgroundColor(); }
namespace HUDMenuUtils { NiColor GetPlayerSetColor(); }
namespace HUDMenuUtils { NiColor GetPowerArmorBackgroundColor(); }
namespace HUDMenuUtils { NiColor GetPowerArmorHUDColor(); }
extern SettingT<INISettingCollection> bShowPowerArmorCompassMarker;
namespace InterfaceStrings { const BSFixedString &QWorkshopMenu(); }
extern Main *appMain;
extern SettingT<INISettingCollection> iSurvivalBumpDownMessageDelayCount;

SettingT<INISettingCollection> bShowQuickLoadingMessage("bShowQuickLoadingMessage:Interface", false);
SettingT<INISettingCollection> uSaveLoadMessageMinDuration("uSaveLoadMessageMinDuration:Interface", 1500u);
SettingT<INISettingCollection> iSurvivalBumpDownMessageDelayCount("iSurvivalBumpDownMessageDelayCount:Interface", 5);
SettingT<INISettingCollection> bShowPowerArmorCompassMarker("bShowPowerArmorCompassMarker:Interface", false);

GameUIModel::GameUIModel() : SurvivalBumpDownMessageDelayCount(0) {
    BSTGlobalEvent::RegisterSink<SaveLoadMessageTypeEvent>(this);
    BSTGlobalEvent::RegisterSink<DoBeforeNewOrLoadCompletedEvent>(this);
    BSTGlobalEvent::RegisterSink<RevertPlayerCharacterEvent>(this);
    BSTGlobalEvent::RegisterSink<ColorUpdateEvent>(this);
    BSTGlobalEvent::RegisterSink<QueueSurvivalBumpDownMessage>(this);
    SetGameColors();
}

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

void GameUIModel::SetGameColors() const {
    GameColorData nextGameColors;
    nextGameColors.PlayerSetColor = HUDMenuUtils::GetPlayerSetColor();
    nextGameColors.PowerArmorHUDColor = HUDMenuUtils::GetPowerArmorHUDColor();
    nextGameColors.GameplayHUDColor = HUDMenuUtils::GetGameplayHUDColor();
    nextGameColors.HUDWarningColor = HUDMenuUtils::GetHUDWarningColor();
    nextGameColors.HUDAltWarningColor = HUDMenuUtils::GetHUDAltWarningColor();
    nextGameColors.PlayerSetBackgroundColor = HUDMenuUtils::GetPlayerSetBackgroundColor();
    nextGameColors.PowerArmorBackgroundColor = HUDMenuUtils::GetPowerArmorBackgroundColor();
    nextGameColors.GameplayHUDBackgroundColor = HUDMenuUtils::GetGameplayHUDBackgroundColor();
    ImageSpaceEffectVatsTarget::SetVatsEffectColor(nextGameColors.GameplayHUDColor);
    BSGFxShaderFXTarget::SetGameColors(nextGameColors);
}

HUDDataModel::HUDDataModel() {}

HUDDataModel::~HUDDataModel() {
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

void HUDDataModel::UpdateCompassModel() {
    BSAutoLock<BSSpinLock> autoLock(CompassMarkerArrayLock);
    CompassMarkerFunctor.ClearParamList();
    pPlayer->RefreshQuestTargets();
    pPlayer->ForEachQuestTarget(CompassMarkerFunctor);
    if (!UI::QInstance().GetMenuOpen(InterfaceStrings::QWorkshopMenu())) {
        if (!pPlayer->GetInterior())
            CompassMarkerFunctor.UpdateLocationMarkers();
        CompassMarkerFunctor.UpdateEnemyMarkers();
    }
    BSPointerHandle<TESObjectREFR> hplayerSetMarker = MapMarker::GetTrackingRef(pPlayer->QPlayerMapMarker(),
        pPlayer->QPlayerMarkerPath(), MapMarker::MS_LOCAL, false);
    CompassMarkerFunctor.CalculateCompassAngle(hplayerSetMarker, MIT_MARKER_PLAYERSET, false, false);
    if (bShowPowerArmorCompassMarker.uValue.b) {
        BSPointerHandle<TESObjectREFR> hpowerArmorMarker = MapMarker::GetTrackingRef(pPlayer->QLastUsedPowerArmor(),
            pPlayer->QLastUsedPowerArmorMarkerPath(), MapMarker::MS_LOCAL, false);
        CompassMarkerFunctor.CalculateCompassAngle(hpowerArmorMarker, MIT_MARKER_POWER_ARMOR, false, false);
    }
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
