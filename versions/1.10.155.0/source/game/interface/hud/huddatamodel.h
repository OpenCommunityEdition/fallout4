#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputevent.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudactiveeffectsmodel.h"
#include "game/interface/hud/hudammocountmodel.h"
#include "game/interface/hud/huddirectionalhitindicatordatamodel.h"
#include "game/interface/hud/hudexplosivesdatamodel.h"
#include "game/interface/hud/hudmarkerutils.h"
#include "game/interface/hud/hudmessagesmodel.h"
#include "game/interface/hud/hudnotificationsmodel.h"
#include "game/interface/hud/hudperkvaultboymodel.h"
#include "game/interface/hud/hudradiationmodel.h"
#include "game/interface/hud/hudrollovermodel.h"
#include "game/interface/hud/hudtargethealthmodel.h"

class BSTimer;
class ConditionBoyEvent;
class FaderMenuDisplayState;
class GameUIModel;
class HUDDataModel;
class InputEvent;
class NiColorA;
class SaveLoadMessageStringEvent;
class SaveLoadMessageTypeEvent;
struct ColorUpdateEvent;
struct DoBeforeNewOrLoadCompletedEvent;
struct QueueSurvivalBumpDownMessage;
struct RevertPlayerCharacterEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class GameUIModel : public BSTSingletonSDM<GameUIModel, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<ColorUpdateEvent>, public BSTEventSink<RevertPlayerCharacterEvent>, public BSTEventSink<DoBeforeNewOrLoadCompletedEvent>, public BSTEventSink<SaveLoadMessageTypeEvent>, public BSTEventSink<QueueSurvivalBumpDownMessage> {
public:
    class UICountdownTimer {
    public:
        UICountdownTimer(unsigned int arMilliSeconds);
        UICountdownTimer();
        void StartCountdownMS(unsigned int arMilliSeconds);
        void CompleteCountdown();
        void DeactivateTimer();
        bool QIsActiveAndCountingDown() const;
        bool QIsActiveAndCountdownComplete() const;
        bool QIsActive() const;
        unsigned __int64 GetElapsedTime() const;
        unsigned __int64 GetTimeLeft() const;
        bool operator==(const GameUIModel::UICountdownTimer & arRHS) const;
    private:
        const BSTimer & GetTimer() const;
        unsigned __int64 StartTime;  // 0x0
        unsigned __int64 EndTime;  // 0x8
        bool IsActive;  // 0x10
    };
    GameUIModel();
    virtual ~GameUIModel();
    bool GetFaderColor(NiColorA & arFaderColor) const;
    void OnIdle_PollControls();
    void UpdateSaveLoadMessage();
    void UpdateDataModels();
private:
    virtual BSEventNotifyControl ProcessEvent(const QueueSurvivalBumpDownMessage &, BSTEventSource<QueueSurvivalBumpDownMessage> *);
    virtual BSEventNotifyControl ProcessEvent(const DoBeforeNewOrLoadCompletedEvent &, BSTEventSource<DoBeforeNewOrLoadCompletedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const RevertPlayerCharacterEvent &, BSTEventSource<RevertPlayerCharacterEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const ColorUpdateEvent &, BSTEventSource<ColorUpdateEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const SaveLoadMessageTypeEvent &, BSTEventSource<SaveLoadMessageTypeEvent> *);
    void SetGameColors() const;
    void ResetHUDDataModel() const;
    BSTValueEventSource<SaveLoadMessageStringEvent> SaveLoadMessage;  // 0x30
    BSTValueEventSink<FaderMenuDisplayState> FaderDisplayState;  // 0x58
    BSTOptional<SaveLoadMessageType> eSaveLoadMessageType;  // 0x80
    GameUIModel::UICountdownTimer SaveLoadMessageDisplayTimer;  // 0x88
    int SurvivalBumpDownMessageDelayCount;  // 0xa0
};

class HUDDataModel : public BSTSingletonSDM<HUDDataModel, BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver {
public:
    virtual ~HUDDataModel();
    HUDDataModel();

    template <class MarkerArena>
    void CopyOutHUDMarkerData(MarkerArena &arDestination) const {
        BSAutoLock<BSSpinLock> lock(CompassMarkerArrayLock);
        CompassMarkerFunctor.CopyOutHUDMarkerData(arDestination);
    }

    void UpdateHUDModels();
private:
    virtual void PerformInputProcessing(const InputEvent * apQueueHead);
    void UpdateAmmoCount();
    void UpdateCompassModel();
    HUDRolloverModel RolloverModel;  // 0x18
    HUDTargetHealthModel TargetHealthModel;  // 0x5c0
    HUDRadiationModel RadiationModel;  // 0x698
    HUDExplosivesDataModel ExplosivesDataModel;  // 0x910
    HUDDirectionalHitIndicatorDataModel DirectionalHitIndicatorDataModel;  // 0x968
    HUDAmmoCountModel AmmoCountModel;  // 0x9e0
    HUDMessagesModel MessagesModel;  // 0xa08
    HUDPerkVaultBoyModel PerkVaultBoyModel;  // 0xb68
    HUDNotificationsModel NotificationsModel;  // 0xc40
    HUDActiveEffectsModel ActiveEffectsModel;  // 0xec0
    BSTValueEventSource<ConditionBoyEvent> ConditionBoy;  // 0x1320
    CalculateCompassMarkersFunctor CompassMarkerFunctor;  // 0x1340
    mutable BSSpinLock CompassMarkerArrayLock;  // 0x1398
};
