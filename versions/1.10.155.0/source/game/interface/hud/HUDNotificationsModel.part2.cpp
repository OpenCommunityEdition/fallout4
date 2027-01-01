#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "Setting.h"

// @f4 0x140a657f0
// HUDNotificationsModel::ProcessEvent   hudnotificationsmodel.cpp:499
namespace f4m_140a65800 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

class BSFixedStringCS {
public:
    const char* pData;
};

class TESQuest;
class BGSQuestObjective;
class MapMarkerData;

// A change of the player's experience.  src: PC_PDB_2019 (XPChangeData)
struct XPChangeData {
    uint32_t PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    bool SyncedXP;
};

// An optional experience change.  src: PC_PDB_2019 (BSTOptional<XPChangeData> layout)
struct Unknown140a65800OptionalXP {
    XPChangeData Value;
    bool hasValue;
};

// Sent to show a notification on the HUD.  src: PC_PDB_2019 (HUDNotificationEvent)
struct HUDNotificationEvent {
    HUDNotificationEvent(const HUDNotificationEvent& arEvent);
    ~HUDNotificationEvent();

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    Unknown140a65800OptionalXP XPChange;
    bool SuppressNotification;
};

class HUDNotificationsModel;

// What the lambda handed to ForEachReverse captures: the model, the event and whether an entry took the event.
struct Unknown140a65800Captures {
    HUDNotificationsModel* pModel;
    const HUDNotificationEvent* pEvent;
    bool* pHandled;
};

// The BSTArray<nsHUDTypes::NotificationInfo> of the model.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140a65800NotificationArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // ForEachReverse<lambda> and Add<HUDNotificationEvent>.  src: PC_PDB_2019 0x140a68d70, f4decomp_symbols.json 0x140a67da0
    void BSTArray_ForEachReverse(const Unknown140a65800Captures& arFunctor);
    uint32_t BSTArray_Add(HUDNotificationEvent aItem);
};

// A BSTArray<HUDModeType> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140a65800ModeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// The HUD modes in which a part of the HUD shows.  src: PC_PDB_2019 (HUDModes)
struct HUDModes {
    Unknown140a65800ModeArray ValidHUDModesA;
    uint32_t ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

namespace nsHUDNotifications {
// IsObjectiveNotification.  src: PC_PDB_2019 0x140ae29d0
bool nsHUDNotifications_IsObjectiveNotification(const BSFixedString& arType);
}

class HUDExperienceUpdateEvent;
class HUDModeEvent;

namespace nsUIDebug {
// src: PC_PDB_2019 (nsUIDebug::UIDebugLogger_NoOp)
class UIDebugLogger_NoOp {
};
}

// The model behind the HUD's notifications; only the members up to the notification lock are modelled.
// src: PC_PDB_2019 (HUDNotificationsModel)
class HUDNotificationsModel : public BSTEventSink<HUDExperienceUpdateEvent>,
                              public BSTEventSink<HUDNotificationEvent>,
                              public BSTEventSink<HUDModeEvent>,
                              public nsUIDebug::UIDebugLogger_NoOp {
private:
    virtual BSEventNotifyControl ProcessEvent(const HUDNotificationEvent& arEvent, BSTEventSource<HUDNotificationEvent>*);

    HUDModes QuestUpdateModes;
    HUDModes ExperienceMeterModes;
    HUDModes TutorialTextModes;
    HUDModes MessagesModes;
    Unknown140a65800NotificationArray NotificationsA;
    BSSpinLock NotificationsArrayLock;
};

// Queues the notification, unless it is an objective update a queued notification took over.
// src: PC_PDB_2019 0x140a65800
BSEventNotifyControl HUDNotificationsModel::ProcessEvent(const HUDNotificationEvent& arEvent, BSTEventSource<HUDNotificationEvent>*)
{
    BSAutoLock<BSSpinLock> lock(NotificationsArrayLock);
    bool bHandled = false;
    if (nsHUDNotifications::nsHUDNotifications_IsObjectiveNotification(arEvent.MessageType)) {
        Unknown140a65800Captures captures = { this, &arEvent, &bHandled };
        NotificationsA.BSTArray_ForEachReverse(captures);
    }
    if (!bHandled) {
        NotificationsA.BSTArray_Add(arEvent);
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140a65800

// @f4 0x140a66370
// HUDNotificationsModel::UpdateLocationVignette   hudnotificationsmodel.cpp:333
namespace f4m_140a66380 {
// src: PC_PDB_2019 0x140a66380

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    BSFixedStringCS(const BSFixedStringCS& arOther);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);
    const char* pData;
};

struct XPChangeData
{
    char pad00[0x14];
};

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);
}

extern "C" unsigned int DAT_14376bee0;   // display time of a notification, in milliseconds
extern "C" unsigned int DAT_14376be38;
extern "C" float DAT_145b5b6d4;         // frame time

namespace nsHUDTypes
{
    class ObjectiveData
    {
    public:
        char pad00[0x10];
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

struct QuestVaultBoyData
{
    char pad00[0xe8];
    BSFixedString sVaultBoySwf;   // +E8
};

namespace nsHUDTypes
{
    struct NotificationInfo
    {
        BSFixedStringCS sText;                          // +00
        BSFixedStringCS sTitle;                         // +08
        BSFixedString sSound;                           // +10
        BSTArray<ObjectiveData, BSTArrayHeapAllocator> ObjectivesA;      // +18
        char pad30[0x38 - 0x30];
        QuestVaultBoyData* pVaultBoy;                   // +38
        char pad40[0x58 - 0x40];
        XPChangeData kXPData;                           // +58
    };
}

struct HUDNotificationDisplayData
{
    BSFixedStringCS sTitle;   // +00
    BSFixedStringCS sText;    // +08
};

class HUDNotificationDisplayEvent;

template <class Event>
class BSTValueEventSource;

template <>
class BSTValueEventSource<HUDNotificationDisplayEvent>
{
public:
    bool HasValue()
    {
        BSAutoLock<BSSpinLock> kLock(kLock_);
        return bHasValue;
    }
    void SetValue(HUDNotificationDisplayData& arValue);
    void* pSinks;                       // +00
    HUDNotificationDisplayData kValue;  // +08
    bool bHasValue;                     // +18
    char pad19[0x20 - 0x19];
    BSSpinLock kLock_;                  // +20
};

class BSIMusicType
{
public:
    virtual ~BSIMusicType();
};

class BGSMusicTypeBase
{
public:
    virtual ~BGSMusicTypeBase();
    char pad08[0x20 - 0x08];
};

class BGSMusicType : public BGSMusicTypeBase, public BSIMusicType
{
};

BGSMusicType* BGSAudio_QBattleMusic();   // the battle music type

namespace BSMusicManager
{
    const BSIMusicType* QCurrentMusic();
}

class HUDQuestVaultBoySwfName;
class HUDObjectiveDisplayEvent;

template <>
class BSTValueEventSource<HUDQuestVaultBoySwfName>
{
public:
    void SetValue(const BSFixedString& arValue);
    char pad00[0x20];
};

template <>
class BSTValueEventSource<HUDObjectiveDisplayEvent>
{
public:
    void SetValue(const nsHUDTypes::ObjectiveData& arValue);
    char pad00[0x28];
};

class CanDisplayNextHUDObjective;

template <class Event>
class BSTValueEventSink
{
public:
    bool HasValueAndValueIs(const bool& arValue) const;
    char pad00[0x18];
};

struct ManualCountdownTimer
{
    void Start(float afDuration)
    {
        bRunning = true;
        fRemaining = afDuration;
        fDuration = afDuration;
    }
    float fRemaining;   // +00
    float fDuration;    // +04
    bool bRunning;      // +08
};


class HUDNotificationsModel
{
public:
    void UpdateLocationVignette();
private:
    void UpdateDisplayTimers(unsigned int auiDisplayTime, unsigned int auiCooldownTime);
    bool IsExperienceMeterReadyToShowSyncedXP(const XPChangeData& arData) const;
    void SetSyncedXPUpdate(const XPChangeData& arData, unsigned int auiDisplayTime);

    char pad00[0x98];
    nsHUDTypes::NotificationInfo* pNotifications;                           // +98 (NotificationsA)
    char padA0[0xd8 - 0xa0];
    BSTValueEventSource<HUDObjectiveDisplayEvent> CurrentObjective;         // +D8
    BSTValueEventSource<HUDQuestVaultBoySwfName> CurrentQuestVaultBoy;      // +100
    BSTValueEventSource<HUDNotificationDisplayEvent> CurrentNotification;   // +120
    char pad148[0x160 - 0x148];
    BSTValueEventSink<CanDisplayNextHUDObjective> CanShowNextObjective;     // +160
    char pad178[0x1a8 - 0x178];
    ManualCountdownTimer DisplayTimer;                                      // +1A8
    ManualCountdownTimer PostDisplayCooldownTimer;                          // +1B4
    ManualCountdownTimer SyncedEventTimer;                                  // +1C0
};

void HUDNotificationsModel::UpdateLocationVignette()
{
    if (!CurrentNotification.HasValue()) {
        nsHUDTypes::NotificationInfo& rInfo = pNotifications[0];
        if (IsExperienceMeterReadyToShowSyncedXP(rInfo.kXPData)) {
            HUDNotificationDisplayData newData;
            newData.sText = pNotifications[0].sText;
            newData.sTitle = pNotifications[0].sTitle;
            CurrentNotification.SetValue(newData);
            const BSIMusicType* pBattleMusic = BGSAudio_QBattleMusic();
            if (BSMusicManager::QCurrentMusic() != pBattleMusic)
                UIUtils::PlayMenuSound(pNotifications[0].sSound.QString());
            UIUtils::PlayMenuSound("UIDiscoverLocation");
            SetSyncedXPUpdate(rInfo.kXPData, DAT_14376bee0);
        }
    }
    else {
        UpdateDisplayTimers(DAT_14376be38, DAT_14376be38);
    }
}
}   // namespace f4m_140a66380

// @f4 0x140a66d60
// HUDNotificationsModel::ClearSyncedXPUpdate   hudnotificationsmodel.cpp:659
namespace f4m_140a66d70 {
template <class T>
struct BSTOptional {
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T value;
    bool hasValue;
};

struct ExperienceMeterDisplayData {
    uint32_t XPAmount;       // +0x00
    float ProgressPercent;   // +0x04
    bool ShowLevelUp;        // +0x08
    bool SyncedXP;           // +0x09
};

struct XPChangeData {
    uint32_t PlayerLevel;            // +0x00
    float InitialExperiencePoints;   // +0x04
    float ExperiencePointsAdded;     // +0x08
    bool SyncedXP;                   // +0x0c
};

struct ManualCountdownTimer {
    void Start(float a_duration)
    {
        TimeRemaining = a_duration;
        CountdownDuration = a_duration;
        IsActive = true;
    }
    void Stop() { IsActive = false; }

    float TimeRemaining;       // +0x00
    float CountdownDuration;   // +0x04
    bool IsActive;             // +0x08
};

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    __forceinline void ClearValue()
    {
        BSAutoLock<BSSpinLock> guard(DataLock);
        OptionalValue.Reset();
        BroadcastEvent();
    }

    uint64_t unk00;
    BSTOptional<ExperienceMeterDisplayData> OptionalValue;   // +0x08
    BSSpinLock DataLock;                                     // +0x18
};

class ExperienceMeterDisplayEvent;

extern uint32_t DAT_14376be80;

class HUDNotificationsModel {
public:
    uint8_t unk000[0x210];
    BSTValueEventSource<ExperienceMeterDisplayEvent> ExperienceDisplayData;   // +0x210
    BSTOptional<XPChangeData> CurrentSyncedXP;                               // +0x230
    ManualCountdownTimer ExperienceDisplayTimer;                             // +0x244
    ManualCountdownTimer ExperienceSoundDelayTimer;                          // +0x250
    ManualCountdownTimer ExperienceDisplayCooldownTimer;                     // +0x25c

private:
    void ClearSyncedXPUpdate();
};

// src: PC_PDB_2019 0x140a66d70
// Drops the shown and the synced XP update, stops the display timer and starts the display cooldown
// (the setting is in milliseconds).
void HUDNotificationsModel::ClearSyncedXPUpdate()
{
    ExperienceDisplayData.ClearValue();
    CurrentSyncedXP.Reset();
    ExperienceDisplayTimer.Stop();
    ExperienceDisplayCooldownTimer.Start(static_cast<float>(DAT_14376be80) * 0.001f);
}
}   // namespace f4m_140a66d70
