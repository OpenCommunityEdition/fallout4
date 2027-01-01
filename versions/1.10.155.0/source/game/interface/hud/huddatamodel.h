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
#include "game/interface/menus/fadermenu.h"

class BSTimer;
class ConditionBoyEvent;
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

class GameUIModel : public BSTSingletonSDM<GameUIModel, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<ColorUpdateEvent>,
        public BSTEventSink<RevertPlayerCharacterEvent>, public BSTEventSink<DoBeforeNewOrLoadCompletedEvent>,
        public BSTEventSink<SaveLoadMessageTypeEvent>, public BSTEventSink<QueueSurvivalBumpDownMessage> {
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
        const BSTimer &GetTimer() const;
        unsigned __int64 StartTime;
        unsigned __int64 EndTime;
        bool IsActive;
    };
    GameUIModel();
    virtual ~GameUIModel();
    bool GetFaderColor(NiColorA &arFaderColor) const;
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
    BSTValueEventSource<SaveLoadMessageStringEvent> SaveLoadMessage;
    BSTValueEventSink<FaderMenuDisplayState> FaderDisplayState;
    BSTOptional<SaveLoadMessageType> eSaveLoadMessageType;
    GameUIModel::UICountdownTimer SaveLoadMessageDisplayTimer;
    int SurvivalBumpDownMessageDelayCount;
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
    virtual void PerformInputProcessing(const InputEvent *apQueueHead);
    void UpdateAmmoCount();
    void UpdateCompassModel();
    HUDRolloverModel RolloverModel;
    HUDTargetHealthModel TargetHealthModel;
    HUDRadiationModel RadiationModel;
    HUDExplosivesDataModel ExplosivesDataModel;
    HUDDirectionalHitIndicatorDataModel DirectionalHitIndicatorDataModel;
    HUDAmmoCountModel AmmoCountModel;
    HUDMessagesModel MessagesModel;
    HUDPerkVaultBoyModel PerkVaultBoyModel;
    HUDNotificationsModel NotificationsModel;
    HUDActiveEffectsModel ActiveEffectsModel;
    BSTValueEventSource<ConditionBoyEvent> ConditionBoy;
    CalculateCompassMarkersFunctor CompassMarkerFunctor;
    mutable BSSpinLock CompassMarkerArrayLock;
};
