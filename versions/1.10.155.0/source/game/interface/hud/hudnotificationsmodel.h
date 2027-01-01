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

class HUDNotificationsModel : public BSTEventSink<HUDExperienceUpdateEvent>, public BSTEventSink<HUDNotificationEvent>, public BSTEventSink<HUDModeEvent>, public nsUIDebug::UIDebugLogger_NoOp {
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
    bool CanDisplayXPChange(const ExperienceModelData & arData) const;
    void OnExperienceRollupComplete();
    void OnNextExperienceDisplayed(bool aExperienceMeterCurrentlyDisplaying);
    void SetSyncedXPUpdate(const XPChangeData & arXPChange, unsigned int aStartDelayMS);
    void ClearSyncedXPUpdate();
    bool IsShowingXP() const;
    bool IsExperienceMeterReadyToShowSyncedXP(const XPChangeData & arXPChangeData) const;
    bool IsFrontXPChange(const XPChangeData & arXPChangeData) const;
    bool IsExperienceMeterDoneShowingSyncedXP(const XPChangeData & arXPChangeData) const;
    HUDModes QuestUpdateModes;  // 0x18
    HUDModes ExperienceMeterModes;  // 0x38
    HUDModes TutorialTextModes;  // 0x58
    HUDModes MessagesModes;  // 0x78
    BSTArray<nsHUDTypes::NotificationInfo, BSTArrayHeapAllocator> NotificationsA;  // 0x98
    BSSpinLock NotificationsArrayLock;  // 0xb0
    BSTValueEventSource<HUDTutorialTextEvent> TutorialText;  // 0xb8
    BSTValueEventSource<HUDObjectiveDisplayEvent> CurrentObjective;  // 0xd8
    BSTValueEventSource<HUDQuestVaultBoySwfName> CurrentQuestVaultBoy;  // 0x100
    BSTValueEventSource<HUDNotificationDisplayEvent> CurrentNotification;  // 0x120
    BSTValueEventSource<ShowingExperienceEvent> ShowingExperience;  // 0x148
    BSTValueEventSink<CanDisplayNextHUDObjective> CanShowNextObjective;  // 0x160
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;  // 0x178
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;  // 0x190
    ManualCountdownTimer DisplayTimer;  // 0x1a8
    ManualCountdownTimer PostDisplayCooldownTimer;  // 0x1b4
    ManualCountdownTimer SyncedEventTimer;  // 0x1c0
    BSTObjectArena<ExperienceModelData, BSTObjectArenaHeapAlloc, 32> ExperienceUpdatesA;  // 0x1d0
    BSSpinLock ExperienceArenaLock;  // 0x208
    BSTValueEventSource<ExperienceMeterDisplayEvent> ExperienceDisplayData;  // 0x210
    BSTOptional<XPChangeData> CurrentSyncedXP;  // 0x230
    ManualCountdownTimer ExperienceDisplayTimer;  // 0x244
    ManualCountdownTimer ExperienceSoundDelayTimer;  // 0x250
    ManualCountdownTimer ExperienceDisplayCooldownTimer;  // 0x25c
    CountdownTimer ExperienceSoundCooldownTimer;  // 0x268
};
