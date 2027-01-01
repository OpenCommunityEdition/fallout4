#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/uidebug.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudnotificationevents.h"
#ifdef BETAVERSION
class HUDNotificationsOverlay;
#endif

class BSTArrayHeapAllocator;
class CanDisplayNextHUDObjective;
class ExperienceMeterDisplayEvent;
class HUDExperienceUpdateEvent;
class HUDNotificationDisplayEvent;
class HUDObjectiveDisplayEvent;
class HUDQuestVaultBoySwfName;
class HUDTutorialTextEvent;
class HasHUDMessagesEvent;
class ShowingExperienceEvent;
class ShowingFeaturedItemVaultBoyEvent;
struct BSTObjectArenaHeapAlloc;
struct ExperienceModelData;
struct HUDModeEvent;
struct HUDNotificationEvent;
struct XPChangeData;
template <class T> class BSTEventSource;
namespace nsHUDTypes { class NotificationInfo; }

class HUDNotificationsModel : public BSTEventSink<HUDExperienceUpdateEvent>, public BSTEventSink<HUDNotificationEvent>,
#ifdef BETAVERSION
        public BSTEventSink<HUDModeEvent>, public nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDNotificationsOverlay> > {
#else
        public BSTEventSink<HUDModeEvent>, public nsUIDebug::UIDebugLogger_NoOp {
#endif
public:
    typedef BSTObjectArena<ExperienceModelData, BSTObjectArenaHeapAlloc, 32> XPChangeArena;
    HUDNotificationsModel();
    virtual ~HUDNotificationsModel();
    void UpdateHUDModel();
private:
    virtual BSEventNotifyControl ProcessEvent(const HUDModeEvent &, BSTEventSource<HUDModeEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const HUDExperienceUpdateEvent &, BSTEventSource<HUDExperienceUpdateEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const HUDNotificationEvent &, BSTEventSource<HUDNotificationEvent> *);
    void UpdateNotificationVignette();
    void UpdateObjectivesVignette();
    void UpdateQuestVignette();
    void UpdateQuestVignette_QuestAdded();
    void UpdateQuestVignette_QuestFailed();
    void UpdateQuestVignette_QuestCompleted();
    void UpdateLocationVignette();
    void UpdateDisplayTimers(const unsigned int aMinTime, const unsigned int aMaxTime);
    void UpdateExperienceMeter();
    bool CanDisplayXPChange(const ExperienceModelData &arData) const;
    void OnExperienceRollupComplete();
    void OnNextExperienceDisplayed(bool aExperienceMeterCurrentlyDisplaying);
    void SetSyncedXPUpdate(const XPChangeData &arXPChange, unsigned int aStartDelayMS);
    void ClearSyncedXPUpdate();
    bool IsShowingXP() const;
    bool IsExperienceMeterReadyToShowSyncedXP(const XPChangeData &arXPChangeData) const;
    bool IsFrontXPChange(const XPChangeData &arXPChangeData) const;
    bool IsExperienceMeterDoneShowingSyncedXP(const XPChangeData &arXPChangeData) const;
    HUDModes QuestUpdateModes;
    HUDModes ExperienceMeterModes;
    HUDModes TutorialTextModes;
    HUDModes MessagesModes;
    BSTArray<nsHUDTypes::NotificationInfo> NotificationsA;
    BSSpinLock NotificationsArrayLock;
    BSTValueEventSource<HUDTutorialTextEvent> TutorialText;
    BSTValueEventSource<HUDObjectiveDisplayEvent> CurrentObjective;
    BSTValueEventSource<HUDQuestVaultBoySwfName> CurrentQuestVaultBoy;
    BSTValueEventSource<HUDNotificationDisplayEvent> CurrentNotification;
    BSTValueEventSource<ShowingExperienceEvent> ShowingExperience;
    BSTValueEventSink<CanDisplayNextHUDObjective> CanShowNextObjective;
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
    ManualCountdownTimer DisplayTimer;
    ManualCountdownTimer PostDisplayCooldownTimer;
    ManualCountdownTimer SyncedEventTimer;
    BSTObjectArena<ExperienceModelData, BSTObjectArenaHeapAlloc, 32> ExperienceUpdatesA;
    mutable BSSpinLock ExperienceArenaLock;
    BSTValueEventSource<ExperienceMeterDisplayEvent> ExperienceDisplayData;
    BSTOptional<XPChangeData> CurrentSyncedXP;
    ManualCountdownTimer ExperienceDisplayTimer;
    ManualCountdownTimer ExperienceSoundDelayTimer;
    ManualCountdownTimer ExperienceDisplayCooldownTimer;
    CountdownTimer ExperienceSoundCooldownTimer;
};
