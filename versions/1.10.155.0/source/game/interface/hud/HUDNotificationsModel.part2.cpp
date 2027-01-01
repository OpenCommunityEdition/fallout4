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

// @f4 0x140a67d90
// BSTArray<nsHUDTypes::NotificationInfo,BSTArrayHeapAllocator>::Add<HUDNotificationEvent>   bstarray.inl:629
namespace f4m_140a67da0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a67da0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// The case-sensitive pooled string handle.  src: f4decomp_symbols.json (BSFixedStringCS destructor)
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

class TESQuest;
class BGSQuestObjective;
class MapMarkerData;

// An experience change shown by the HUD.  src: PC_PDB_2019 XPChangeData
struct XPChangeData {
    uint32_t PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    bool SyncedXP;
};

// An optional value.  src: PC_PDB_2019 BSTOptional<XPChangeData>
template <class T>
class BSTOptional {
public:
    ~BSTOptional() { Reset(); }

    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T value;
    bool hasValue;
};

// A HUD notification.  src: PC_PDB_2019 HUDNotificationEvent
struct HUDNotificationEvent {
    HUDNotificationEvent(const HUDNotificationEvent& aRHS);

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};

// A countdown.  src: PC_PDB_2019 CountdownTimer
class CountdownTimer {
public:
    uint64_t StartTime;
    uint64_t EndTime;
    bool IsActive;
};

// A BSTArray<nsHUDTypes::ObjectiveData> on the heap allocator.
class Unknown140a67da0ObjectiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

namespace nsHUDTypes {

// A notification the HUD shows.  src: PC_PDB_2019 nsHUDTypes::NotificationInfo
class NotificationInfo {
public:
    NotificationInfo(const HUDNotificationEvent& aEvent);

    BSFixedStringCS Title;
    BSFixedStringCS Prefix;
    BSFixedString strSoundName;
    Unknown140a67da0ObjectiveArray ObjectivesA;
    BSFixedString MessageType;
    TESQuest* pQuest;
    CountdownTimer WaitTime;
    BSTOptional<XPChangeData> XPChange;
};

}

// A BSTArray on the heap allocator.
template <class T>
class Unknown140a67da0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A>
    static void Construct(T* item, A aArg)
    {
        new (item) T(aArg);
    }

    // Appends an item built from the argument and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x140a67da0 (BSTArray<nsHUDTypes::NotificationInfo>::Add<HUDNotificationEvent>)
    template <class A>
    uint32_t BSTArray_Add(A aP0)
    {
        Unknown140a67da0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Construct(static_cast<T*>(data) + index, aP0);
        }
        return index;
    }
};

template uint32_t Unknown140a67da0Array<nsHUDTypes::NotificationInfo>::BSTArray_Add<HUDNotificationEvent>(HUDNotificationEvent aP0);
}   // namespace f4m_140a67da0

// @f4 0x140a67e70
// BSTArray<nsHUDTypes::ObjectiveData,BSTArrayHeapAllocator>::Add<HUDNotificationEvent>   bstarray.inl:629
namespace f4m_140a67e80 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a67e80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// The case-sensitive pooled string handle.  src: f4decomp_symbols.json (BSFixedStringCS destructor)
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

class TESQuest;
class BGSQuestObjective;
class MapMarkerData;

// An experience change shown by the HUD.  src: PC_PDB_2019 XPChangeData
struct XPChangeData {
    uint32_t PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    bool SyncedXP;
};

// An optional value.  src: PC_PDB_2019 BSTOptional<XPChangeData>
template <class T>
class BSTOptional {
public:
    ~BSTOptional() { Reset(); }

    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T value;
    bool hasValue;
};

// A HUD notification.  src: PC_PDB_2019 HUDNotificationEvent
struct HUDNotificationEvent {
    HUDNotificationEvent(const HUDNotificationEvent& aRHS);

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};


namespace nsHUDTypes {

// A quest objective the HUD shows.  src: PC_PDB_2019 nsHUDTypes::ObjectiveData
class ObjectiveData {
public:
    ObjectiveData(const HUDNotificationEvent& aEvent);

    BSFixedStringCS strObjectiveName;
    bool bCompleted;
    bool OrWithPrevious;
};

}

// A BSTArray on the heap allocator.
template <class T>
class Unknown140a67e80Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A>
    static void Construct(T* item, A aArg)
    {
        new (item) T(aArg);
    }

    // Appends an item built from the argument and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x140a67e80 (BSTArray<nsHUDTypes::ObjectiveData>::Add<HUDNotificationEvent>)
    template <class A>
    uint32_t BSTArray_Add_2(A aP0)
    {
        Unknown140a67e80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Construct(static_cast<T*>(data) + index, aP0);
        }
        return index;
    }
};

template uint32_t Unknown140a67e80Array<nsHUDTypes::ObjectiveData>::BSTArray_Add_2<HUDNotificationEvent>(HUDNotificationEvent aP0);

}   // namespace f4m_140a67e80

// @f4 0x140a68440
// BSTArray<nsHUDTypes::NotificationInfo,BSTArrayHeapAllocator>::ConstructItems<HUDNotificationEvent>   bstarray.inl:1352
namespace f4m_140a68450 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct ParamList {
    void BSFixedStringCS_dtor();
};

struct ScriptParam {
    __forceinline ~ScriptParam() {
        if (bound) {
            bound = false;
        }
        params.BSFixedStringCS_dtor();
    }

    BSFixedString name;
    ParamList params;
    uint8_t unk09[0x2f];
    bool bound;
    uint8_t unk39[0x37];
};

void nsHUDTypes_NotificationInfo_ctor(ScriptParam* dest, const ScriptParam& source);

struct ParamArray {
    void BSTArray_ConstructItems(uint32_t start, uint32_t count, ScriptParam& value);

    ScriptParam* data;
};

// Copies value into count slots from start, then destroys the by-value argument.
void ParamArray::BSTArray_ConstructItems(uint32_t start, uint32_t count, ScriptParam& value) {
    ScriptParam* item = &data[start];
    if (count) {
        uint64_t remaining = count;
        do {
            if (item) {
                nsHUDTypes_NotificationInfo_ctor(item, value);
            }
            ++item;
        } while (--remaining);
    }
    value.~ScriptParam();
}
}   // namespace f4m_140a68450

// @f4 0x140a6b6e0
// BSTGlobalEvent::EventSource<HUDNotificationEvent>::EventSource<HUDNotificationEvent>   bstglobalevent.h:112
namespace f4m_140a6b6f0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDNotificationEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDNotificationEvent>* DAT_145a64bf0;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<HUDNotificationEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDNotificationEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64bf0 = static_cast<BSTGlobalEvent::EventSource<HUDNotificationEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDNotificationEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a6b6f0

// @f4 0x140a6b790
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >   bstglobalevent.h:112
namespace f4m_140a6b7a0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class CanDisplayNextHUDObjective;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >* DAT_145a64c20;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64c20 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a6b7a0

// @f4 0x140a6b840
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >   bstglobalevent.h:112
namespace f4m_140a6b850 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDNotificationDisplayEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >* DAT_145a64c08;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64c08 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a6b850

// @f4 0x140a6b8f0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >   bstglobalevent.h:112
namespace f4m_140a6b900 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDObjectiveDisplayEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >* DAT_145a64c00;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64c00 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a6b900

// @f4 0x140a6b9a0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >   bstglobalevent.h:112
namespace f4m_140a6b9b0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDTutorialTextEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >* DAT_145a64bf8;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDTutorialTextEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64bf8 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a6b9b0

// @f4 0x140a6ba50
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >   bstglobalevent.h:112
namespace f4m_140a6ba60 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingExperienceEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >* DAT_145a64c10;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<ShowingExperienceEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ShowingExperienceEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64c10 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a6ba60

// @f4 0x140a6bb00
// BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>::EventSource<CanDisplayNextHUDObjective>   bstglobalevent.h:112
namespace f4m_140a6bb10 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class CanDisplayNextHUDObjective;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>* DAT_145a64c18;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<CanDisplayNextHUDObjective> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<CanDisplayNextHUDObjective> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64c18 = static_cast<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a6bb10

// @f4 0x140a6bbb0
// BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>::EventSource<HUDExperienceUpdateEvent>   bstglobalevent.h:112
namespace f4m_140a6bbc0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDExperienceUpdateEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>* DAT_145a64be8;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<HUDExperienceUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDExperienceUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64be8 = static_cast<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a6bbc0

// @f4 0x140a6bc60
// BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>::EventSource<HUDNotificationDisplayEvent>   bstglobalevent.h:112
namespace f4m_140a6bc70 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDNotificationDisplayEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>* DAT_145a64c38;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<HUDNotificationDisplayEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDNotificationDisplayEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64c38 = static_cast<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a6bc70

// @f4 0x140a6bd10
// BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>::EventSource<HUDObjectiveDisplayEvent>   bstglobalevent.h:112
namespace f4m_140a6bd20 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDObjectiveDisplayEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>* DAT_145a64c30;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<HUDObjectiveDisplayEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDObjectiveDisplayEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64c30 = static_cast<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a6bd20

// @f4 0x140a6bdc0
// BSTGlobalEvent::EventSource<HUDTutorialTextEvent>::EventSource<HUDTutorialTextEvent>   bstglobalevent.h:112
namespace f4m_140a6bdd0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDTutorialTextEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDTutorialTextEvent>* DAT_145a64c28;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<HUDTutorialTextEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDTutorialTextEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64c28 = static_cast<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDTutorialTextEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a6bdd0

// @f4 0x140a6be70
// BSTGlobalEvent::EventSource<ShowingExperienceEvent>::EventSource<ShowingExperienceEvent>   bstglobalevent.h:112
namespace f4m_140a6be80 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingExperienceEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ShowingExperienceEvent>* DAT_145a64c40;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ShowingExperienceEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ShowingExperienceEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64c40 = static_cast<BSTGlobalEvent::EventSource<ShowingExperienceEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ShowingExperienceEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a6be80

// @f4 0x140a6d500
// BSTValueEventSource<HUDNotificationDisplayEvent>::~BSTValueEventSource<HUDNotificationDisplayEvent>   bstvalueevent.h:343
namespace f4m_140a6d510 {
// BSFixedString: a pooled engine string, one pointer wide (the game's own destructor is called).
class BSFixedString
{
public:
	~BSFixedString();

	const char* m_data;
};

void BSFixedStringCS_dtor(void* a_string);

// The other one-pointer string kind the value holds; its destructor is the routine at 0x141b427e0.
struct PooledStringB
{
	~PooledStringB() { BSFixedStringCS_dtor(this); }

	const char* m_data;
};

// The value this source holds: two one-pointer strings (layout from this destructor).
class HUDNotificationDisplayEvent
{
public:
	PooledStringB m_first;
	PooledStringB m_second;
};

template <class T>
class BSTValueRequestEvent
{
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ProcessEvent(const Event* a_event, void* a_source);
};

// An optional value: storage for one T and a flag saying whether it holds one.
template <class T>
class BSTOptional
{
public:
	~BSTOptional() { Reset(); }

	void Reset()
	{
		if (m_hasValue)
		{
			reinterpret_cast<T*>(m_storage)->~T();
			m_hasValue = false;
		}
	}

	__declspec(align(8)) char m_storage[sizeof(T)];
	bool m_hasValue;
};

// The global source of value requests; value event sources register with its sink list at +0x10.
struct ValueRequestEventSourceLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

extern ValueRequestEventSourceLayout* DAT_145a64c08;

void BSTEventSource_UnregisterSink(void* a_sinks, void* a_sink);
void BSTValueEventSource_ClearValue(void* a_source);

// A value event source: answers value requests for T with the value it holds (the lock after the value).
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	void* m_lock;
};

// src: RTTI (the vtable ??_7?$BSTValueEventSource@VHUDNotificationDisplayEvent@@@@6B@ this destructor installs)
// Unregisters from the global source of value requests, clears the held value through BSTValueEventSource_ClearValue, then the
// members and the base are destroyed.
template <>
BSTValueEventSource<HUDNotificationDisplayEvent>::~BSTValueEventSource()
{
	if (DAT_145a64c08)
		BSTEventSource_UnregisterSink(&DAT_145a64c08->m_sinks, this);
	BSTValueEventSource_ClearValue(this);
}
}   // namespace f4m_140a6d510

// @f4 0x140a6d570
// BSTValueEventSource<HUDObjectiveDisplayEvent>::~BSTValueEventSource<HUDObjectiveDisplayEvent>   bstvalueevent.h:343
namespace f4m_140a6d580 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional() { Reset(); }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDObjectiveDisplayEvent;
template <class Event>
class BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_op_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_op_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_op_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

namespace nsHUDTypes {
// The value of HUDObjectiveDisplayEvent: a string and 8 bytes of plain data.  src: modding community (Buffout 4 PDB,
// name); layout src: reasoned (one BSFixedStringCS destroyed, 16 bytes before the flag)
struct ObjectiveData {
    BSFixedStringCS text;
    uint32_t pad08;
    uint32_t pad0C;
};
}
template <>
struct BSTValueEventValue<HUDObjectiveDisplayEvent> {
    typedef nsHUDTypes::ObjectiveData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
class BSTValueRequestEvent {
public:
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    ~BSTValueEventSource();
    // BSTValueEventSource<HUDObjectiveDisplayEvent>::ClearValue  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_ClearValue_2();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// The global source of value requests for HUDObjectiveDisplayEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >* DAT_145a64c00;

// Stops answering requests and announces that the value is gone.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSource<HUDObjectiveDisplayEvent>::~BSTValueEventSource()
{
    if (DAT_145a64c00) {
        DAT_145a64c00->source.BSTEventSource_UnregisterSink_2(this);
    }
    BSTValueEventSource_ClearValue_2();
}
}   // namespace f4m_140a6d580

// @f4 0x140a6da60
// nsHUDTypes::NotificationInfo::~NotificationInfo
namespace f4m_140a6da70 {
// src: PC_PDB_2019 0x140a6da70

class TESQuest;

// An array's destructor is not declared by the shared header yet.
void BSTArrayBase_dtor(void* arrayBase);
void BSTArrayHeapAllocator_dtor(void* arrayAllocator);

// A reference-counted string the game keeps in a fixed-string cache.
class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;                    // 0x00
};

// A fixed string whose text carries its code page in a tag.
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    void* pData;                    // 0x00
};

// The experience change a notification may carry.
struct XPChangeData
{
    uint32_t amount;                // 0x00
    float    delay;                 // 0x04
    float    duration;              // 0x08
    bool     showMeter;             // 0x0C
};

// A value that remembers whether it currently holds one.
template <class T>
class BSTOptional
{
public:
    ~BSTOptional()
    {
        if (m_present)
        {
            m_value.~T();
            m_present = false;
        }
    }

    T    m_value;                   // 0x00
    bool m_present;                 // sizeof(T)
};

// Three 64-bit tick counts.
struct CountdownTimer
{
    int64_t duration;               // 0x00
    int64_t accumulatedTicks;       // 0x08
    int64_t startTick;              // 0x10
};

namespace nsHUDTypes
{

// One objective line of a notification.
struct ObjectiveData
{
    BSFixedStringCS text;           // 0x00
    uint32_t        index;          // 0x08
    uint32_t        state;          // 0x0C
};

// An array that owns the heap block its allocator hands out.
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            T* pItem = static_cast<T*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
            {
                pItem[i].~T();
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
        BSTArrayHeapAllocator_dtor(static_cast<Alloc*>(this));
    }
};

class NotificationInfo
{
public:
    ~NotificationInfo();

    BSFixedStringCS Title;                                      // 0x00
    BSFixedStringCS Prefix;                                     // 0x08
    BSFixedString   strSoundName;                               // 0x10
    BSTArray<ObjectiveData, BSTArrayHeapAllocator> ObjectivesA; // 0x18
    BSFixedString   MessageType;                                // 0x30
    TESQuest*       pQuest;                                     // 0x38
    CountdownTimer  WaitTime;                                   // 0x40
    BSTOptional<XPChangeData> XPChange;                         // 0x58
};

NotificationInfo::~NotificationInfo()
{
}

}
}   // namespace f4m_140a6da70

// @f4 0x140a6e690
// BSTValueEventSource<HUDObjectiveDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a6e6a0 {
// src: PC_PDB_2019 0x140a6e6a0
// Game/Interface/HUD/HUDNotificationsModel.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* pString;
};

template <class T>
class BSTOptional
{
public:
    ~BSTOptional()
    {
        if (bHasValue)
        {
            reinterpret_cast<T*>(auiStorage)->~T();
            bHasValue = false;
        }
    }

    unsigned __int64 auiStorage[(sizeof(T) + 7) / 8];  // a T, constructed only while bHasValue is set
    bool bHasValue;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Policy>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

namespace nsHUDTypes
{
    // Reasoned from BSTValueEventSource<HUDObjectiveDisplayEvent>::SetValue (0x140a74f30): a string and two bytes.
    struct ObjectiveData
    {
        BSFixedStringCS strText;
        unsigned char cState;
        unsigned char cFlags;
    };
}

class HUDObjectiveDisplayEvent
{
public:
    typedef nsHUDTypes::ObjectiveData ValueType;
};

template <class Event>
class BSTValueRequestEvent
{
};

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >'s singleton pointer
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >* DAT_145a64c00;

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >* BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::GetInstance()
{
    return DAT_145a64c00;
}

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> >
{
public:
    virtual ~BSTValueEventSource()
    {
        BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<Event> >(this);
        ClearValue();
    }

    void ClearValue();

    BSTOptional<typename Event::ValueType> OptionalValue;
    BSSpinLock DataLock;
};

// BSTValueEventSource<HUDObjectiveDisplayEvent>::`scalar deleting destructor'
void* BSTValueEventSource_scalar_deleting_destructor(BSTValueEventSource<HUDObjectiveDisplayEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSource<HUDObjectiveDisplayEvent>::~BSTValueEventSource();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140a6e6a0

// @f4 0x140a6e740
// BSTValueEventSource<HUDQuestVaultBoySwfName>::`scalar deleting destructor'
namespace f4m_140a6e750 {
// src: PC_PDB_2019 0x140a6e750
// Game/Interface/HUD/HUDNotificationsModel.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

template <class T>
class BSTOptional
{
public:
    ~BSTOptional()
    {
        if (bHasValue)
        {
            reinterpret_cast<T*>(auiStorage)->~T();
            bHasValue = false;
        }
    }

    unsigned __int64 auiStorage[(sizeof(T) + 7) / 8];  // a T, constructed only while bHasValue is set
    bool bHasValue;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Policy>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

// The value type, from BSTValueEventSource<HUDQuestVaultBoySwfName>::SetValue(const BSFixedString&) (0x140a74fd0).
class HUDQuestVaultBoySwfName
{
public:
    typedef BSFixedString ValueType;
};

template <class Event>
class BSTValueRequestEvent
{
};

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >'s singleton pointer
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >* DAT_145a61b88;

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >* BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::GetInstance()
{
    return DAT_145a61b88;
}

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> >
{
public:
    virtual ~BSTValueEventSource()
    {
        BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<Event> >(this);
        ClearValue();
    }

    void ClearValue();

    BSTOptional<typename Event::ValueType> OptionalValue;
    BSSpinLock DataLock;
};

// BSTValueEventSource<HUDQuestVaultBoySwfName>::`scalar deleting destructor'
void* BSTValueEventSource_scalar_deleting_destructor_2(BSTValueEventSource<HUDQuestVaultBoySwfName>* p, unsigned int uiFlags)
{
    p->BSTValueEventSource<HUDQuestVaultBoySwfName>::~BSTValueEventSource();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140a6e750

// @f4 0x140a6e7f0
// BSTValueEventSource<HUDTutorialTextEvent>::`scalar deleting destructor'
namespace f4m_140a6e800 {
// src: PC_PDB_2019 0x140a6e800
// Game/Interface/HUD/HUDNotificationsModel.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

template <class T>
class BSTOptional
{
public:
    ~BSTOptional()
    {
        if (bHasValue)
        {
            reinterpret_cast<T*>(auiStorage)->~T();
            bHasValue = false;
        }
    }

    unsigned __int64 auiStorage[(sizeof(T) + 7) / 8];  // a T, constructed only while bHasValue is set
    bool bHasValue;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Policy>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

// The value type: BSTValueEventSource<HUDTutorialTextEvent>::OptionalValue is a BSTOptional<BSFixedString>.
class HUDTutorialTextEvent
{
public:
    typedef BSFixedString ValueType;
};

template <class Event>
class BSTValueRequestEvent
{
};

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >'s singleton pointer
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >* DAT_145a64bf8;

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >* BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >::GetInstance()
{
    return DAT_145a64bf8;
}

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> >
{
public:
    virtual ~BSTValueEventSource()
    {
        BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<Event> >(this);
        ClearValue();
    }

    void ClearValue();

    BSTOptional<typename Event::ValueType> OptionalValue;
    BSSpinLock DataLock;
};

// BSTValueEventSource<HUDTutorialTextEvent>::`scalar deleting destructor'
void* BSTValueEventSource_scalar_deleting_destructor_3(BSTValueEventSource<HUDTutorialTextEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSource<HUDTutorialTextEvent>::~BSTValueEventSource();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140a6e800

// @f4 0x140a6f7d0
// BSTValueEventSource<ExperienceMeterDisplayEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a6f7e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_140a6f7e0
{
    explicit BSAutoLock_140a6f7e0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_140a6f7e0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};


class ExperienceMeterDisplayEvent;

namespace BSTGlobalEvent
{
	template <class Event>
	class EventSource
	{
	public:
		EventSource(void* manager);

		char pad[0x10];
		char sinks[0x20];
	};
}

extern BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>* DAT_145a61110;
extern BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent> DAT_145a61120;
extern char* DAT_1458cec18;

struct Event_140a6f7e0
{
	uint32_t a;
	uint32_t b;
	uint32_t c;
	bool d;
};

void BSTEventSource_Notify(void* sinks, Event_140a6f7e0* ev);

struct Meter_140a6f7e0
{
	char pad00[8];
	uint32_t a;				// 0x08
	uint32_t b;				// 0x0c
	uint32_t c;				// 0x10
	bool active;			// 0x14
	char pad15[3];
	BSSpinLock lock;		// 0x18

	void BSTValueEventSource_BroadcastEvent();
};

static BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>* GetSource_140a6f7e0()
{
	BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>* src = DAT_145a61110;
	if (!src) {
		src = new (&DAT_145a61120) BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>(DAT_1458cec18 + 0x10);
		DAT_145a61110 = src;
	}
	return src;
}

void Meter_140a6f7e0::BSTValueEventSource_BroadcastEvent()
{
	BSAutoLock_140a6f7e0 guard(&lock);
	if (active) {
		Event_140a6f7e0 ev;
		ev.a = a;
		ev.b = b;
		ev.c = c;
		ev.d = true;
		BSTEventSource_Notify(GetSource_140a6f7e0()->sinks, &ev);
	} else {
		Event_140a6f7e0 ev;
		ev.d = false;
		BSTEventSource_Notify(GetSource_140a6f7e0()->sinks, &ev);
	}
}
}   // namespace f4m_140a6f7e0

// @f4 0x140a70350
// BSTValueEventSource<HUDNotificationDisplayEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140a70360 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDNotificationDisplayEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// What a HUD notification shows: two strings.  src: reasoned (destroyed as two BSFixedStringCS)
struct HUDNotificationDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDNotificationDisplayEvent> {
    typedef HUDNotificationDisplayData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(const ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValue();
    // BSTValueEventSource<HUDNotificationDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_BroadcastEvent_2();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDNotificationDisplayEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    BSTValueEventSource_BroadcastEvent_2();
}
}   // namespace f4m_140a70360

// @f4 0x140a70620
// BSTValueEventSource<HUDNotificationDisplayEvent>::ClearValueIfHasValue   bstvalueevent.h:400
namespace f4m_140a70630 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDNotificationDisplayEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_op_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_op_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDNotificationDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDNotificationDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDNotificationDisplayEvent> {
    typedef HUDNotificationDisplayData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValueIfHasValue();
    // BSTValueEventSource<HUDNotificationDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_BroadcastEvent_2();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces it, when there is one.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDNotificationDisplayEvent>::ClearValueIfHasValue()
{
    BSAutoLock locker(dataLock);
    if (optionalValue.HasValue()) {
        optionalValue.Reset();
        BSTValueEventSource_BroadcastEvent_2();
    }
}
}   // namespace f4m_140a70630

// @f4 0x140a728e0
// BSTValueEventSource<ExperienceMeterDisplayEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140a728f0 {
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

// An optional value.  src: PC_PDB_2019 BSTOptional<ExperienceMeterDisplayData>
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const T& aValue) : value(aValue), hasValue(true) {}

    T value;
    bool hasValue;
};

// What the experience meter shows.  src: PC_PDB_2019 ExperienceMeterDisplayData
struct ExperienceMeterDisplayData {
    uint32_t XPAmount;
    float ProgressPercent;
    bool ShowLevelUp;
    bool SyncedXP;
};

// An event that carries an optional value.  src: PC_PDB_2019 BSTValueEvent<ExperienceMeterDisplayData>
template <class T>
class BSTValueEvent {
public:
    BSTValueEvent() {}
    BSTValueEvent(const T& aValue) : OptionalValue(aValue) {}

    BSTOptional<T> OptionalValue;
};

// Sent to show the experience meter.  src: PC_PDB_2019 ExperienceMeterDisplayEvent
class ExperienceMeterDisplayEvent : public BSTValueEvent<ExperienceMeterDisplayData> {
public:
    ExperienceMeterDisplayEvent() {}
    ExperienceMeterDisplayEvent(const ExperienceMeterDisplayData& aValue) : BSTValueEvent<ExperienceMeterDisplayData>(aValue) {}
};

// Asks a value event source to send its current value to one sink.  src: PC_PDB_2019 BSTValueRequestEvent
template <class T>
class BSTValueRequestEvent {
public:
    BSTEventSink<T>& rValueEventSink;
};

// The source of the experience meter's value.  src: PC_PDB_2019 (BSTValueEventSource<ExperienceMeterDisplayEvent>)
class Unknown140a728f0ValueEventSource : public BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> > {
public:
    // ProcessEvent.  src: PC_PDB_2019 0x140a728f0
    BSEventNotifyControl BSTValueEventSource_ProcessEvent(const BSTValueRequestEvent<ExperienceMeterDisplayEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >*);

    // Sends the current value, or none, to one sink.
    void SendValue(BSTEventSink<ExperienceMeterDisplayEvent>& arSink)
    {
        if (OptionalValue.hasValue) {
            arSink.ProcessEvent(ExperienceMeterDisplayEvent(OptionalValue.value), nullptr);
        } else {
            arSink.ProcessEvent(ExperienceMeterDisplayEvent(), nullptr);
        }
    }

    BSTOptional<ExperienceMeterDisplayData> OptionalValue;
    BSSpinLock DataLock;
};

// Sends the current value, or none, to the sink that asked for it.
// src: PC_PDB_2019 0x140a728f0
BSEventNotifyControl Unknown140a728f0ValueEventSource::BSTValueEventSource_ProcessEvent(const BSTValueRequestEvent<ExperienceMeterDisplayEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >*)
{
    BSAutoLock<BSSpinLock> guard(DataLock);
    SendValue(arEvent.rValueEventSink);
    return BSEventNotify_Continue;
}
}   // namespace f4m_140a728f0

// @f4 0x140a72990
// BSTValueEventSource<HUDNotificationDisplayEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140a729a0 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDNotificationDisplayEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_op_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_op_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_op_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDNotificationDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDNotificationDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDNotificationDisplayEvent> {
    typedef HUDNotificationDisplayData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    // BSTValueEventSource<HUDNotificationDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_BroadcastEvent_2();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<HUDNotificationDisplayEvent>::ProcessEvent(const BSTValueRequestEvent<HUDNotificationDisplayEvent>& event, BSTEventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<HUDNotificationDisplayEvent> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<HUDNotificationDisplayEvent>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<HUDNotificationDisplayEvent>(), 0);
    }
    return kContinue;
}
}   // namespace f4m_140a729a0

// @f4 0x140a72a80
// BSTValueEventSource<HUDObjectiveDisplayEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140a72a90 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    __forceinline BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDObjectiveDisplayEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_op_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_op_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_op_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

namespace nsHUDTypes {
// The value of HUDObjectiveDisplayEvent: a string and two flags.  src: modding community (Buffout 4 PDB, name);
// layout src: reasoned (copied as a BSFixedStringCS and two bytes)
struct ObjectiveData {
    BSFixedStringCS text;
    bool flag0;
    bool flag1;
};
}
template <>
struct BSTValueEventValue<HUDObjectiveDisplayEvent> {
    typedef nsHUDTypes::ObjectiveData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<HUDObjectiveDisplayEvent>::ProcessEvent(const BSTValueRequestEvent<HUDObjectiveDisplayEvent>& event, BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<HUDObjectiveDisplayEvent> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<HUDObjectiveDisplayEvent>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<HUDObjectiveDisplayEvent>(), 0);
    }
    return kContinue;
}
}   // namespace f4m_140a72a90

// @f4 0x140a72b60
// BSTValueEventSource<HUDQuestVaultBoySwfName>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140a72b70 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDQuestVaultBoySwfName;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};
template <>
struct BSTValueEventValue<HUDQuestVaultBoySwfName> {
    typedef BSFixedString Type;  // src: reasoned (copied and destroyed as a BSFixedString)
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(const ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<HUDQuestVaultBoySwfName>::ProcessEvent(const BSTValueRequestEvent<HUDQuestVaultBoySwfName>& event, BSTEventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<HUDQuestVaultBoySwfName> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<HUDQuestVaultBoySwfName>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<HUDQuestVaultBoySwfName>(), 0);
    }
    return kContinue;
}
}   // namespace f4m_140a72b70

// @f4 0x140a72c30
// BSTValueEventSource<HUDTutorialTextEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140a72c40 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDTutorialTextEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};
template <>
struct BSTValueEventValue<HUDTutorialTextEvent> {
    typedef BSFixedString Type;  // src: reasoned (copied and destroyed as a BSFixedString)
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(const ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<HUDTutorialTextEvent>::ProcessEvent(const BSTValueRequestEvent<HUDTutorialTextEvent>& event, BSTEventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<HUDTutorialTextEvent> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<HUDTutorialTextEvent>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<HUDTutorialTextEvent>(), 0);
    }
    return kContinue;
}
}   // namespace f4m_140a72c40

// @f4 0x140a74e80
// BSTValueEventSource<HUDNotificationDisplayEvent>::SetValue   bstvalueevent.h:367
namespace f4m_140a74e90 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDNotificationDisplayEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_op_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_op_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_op_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDNotificationDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDNotificationDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDNotificationDisplayEvent> {
    typedef HUDNotificationDisplayData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void SetValue(ValueType& value);
    // BSTValueEventSource<HUDNotificationDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_BroadcastEvent_2();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDNotificationDisplayEvent>::SetValue(ValueType& value)
{
    BSAutoLock locker(dataLock);
    optionalValue = value;
    BSTValueEventSource_BroadcastEvent_2();
}
}   // namespace f4m_140a74e90

// @f4 0x140a74f20
// BSTValueEventSource<HUDObjectiveDisplayEvent>::SetValue   bstvalueevent.h:367
namespace f4m_140a74f30 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    __forceinline BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDObjectiveDisplayEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_op_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_op_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_op_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

namespace nsHUDTypes {
// The value of HUDObjectiveDisplayEvent: a string and two flags.  src: modding community (Buffout 4 PDB, name);
// layout src: reasoned (copied as a BSFixedStringCS and two bytes)
struct ObjectiveData {
    BSFixedStringCS text;
    bool flag0;
    bool flag1;
};
}
template <>
struct BSTValueEventValue<HUDObjectiveDisplayEvent> {
    typedef nsHUDTypes::ObjectiveData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void SetValue(ValueType& value);
    // BSTValueEventSource<HUDObjectiveDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_BroadcastEvent_3();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDObjectiveDisplayEvent>::SetValue(ValueType& value)
{
    BSAutoLock locker(dataLock);
    optionalValue = value;
    BSTValueEventSource_BroadcastEvent_3();
}
}   // namespace f4m_140a74f30

// @f4 0x140a74fc0
// BSTValueEventSource<HUDQuestVaultBoySwfName>::SetValue   bstvalueevent.h:367
namespace f4m_140a74fd0 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDQuestVaultBoySwfName;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_op_assign(other); }
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);

    void* data;
};
template <>
struct BSTValueEventValue<HUDQuestVaultBoySwfName> {
    typedef BSFixedString Type;  // src: reasoned (copied and destroyed as a BSFixedString)
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(const ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void SetValue(const ValueType& value);
    // BSTValueEventSource<HUDQuestVaultBoySwfName>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_BroadcastEvent_4();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDQuestVaultBoySwfName>::SetValue(const ValueType& value)
{
    BSAutoLock locker(dataLock);
    optionalValue = value;
    BSTValueEventSource_BroadcastEvent_4();
}
}   // namespace f4m_140a74fd0

// @f4 0x140a751c0
// BSTValueEventSource<HUDTutorialTextEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140a751d0 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDTutorialTextEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_op_assign(other); }
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);

    void* data;
};
template <>
struct BSTValueEventValue<HUDTutorialTextEvent> {
    typedef BSFixedString Type;  // src: reasoned (copied and destroyed as a BSFixedString)
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(const ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    bool SetValueIfDifferent(const ValueType& value);
    // BSTValueEventSource<HUDTutorialTextEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_BroadcastEvent_5();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it when it differs from the one held; true when it did.  src: modding community (Buffout 4 PDB)
template <>
bool BSTValueEventSource<HUDTutorialTextEvent>::SetValueIfDifferent(const ValueType& value)
{
    BSAutoLock locker(dataLock);
    bool changed = !(optionalValue == value);
    if (changed) {
        optionalValue = value;
        BSTValueEventSource_BroadcastEvent_5();
    }
    return changed;
}
}   // namespace f4m_140a751d0

// @f4 0x140a75280
// BSTValueEventSource<ShowingExperienceEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140a75290 {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_BroadcastEvent_6(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_SetValueIfDifferent(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_BroadcastEvent_6(object);
    }
    return changed;
}
}   // namespace f4m_140a75290

// @f4 0x142a7fdd0
// `dynamic initializer for 'bCanPlayAnotherSoundIfAlreadyDisplaying''   hudnotificationsmodel.cpp:72
namespace f4m_142a7fde0 {
// src: PC_PDB_2019 0x142a7fde0: bCanPlayAnotherSoundIfAlreadyDisplaying. One definition, two functions: its dynamic initializer 0x142a7fde0 and its atexit
// destructor 0x142bca380.
SettingT<INISettingCollection> bCanPlayAnotherSoundIfAlreadyDisplaying("bCanPlayAnotherSoundIfAlreadyDisplaying:Interface", false);
}   // namespace f4m_142a7fde0

// @f4 0x142a7ff10
// `dynamic initializer for 'uDelayBeforePlayingXPSoundMS''   hudnotificationsmodel.cpp:73
namespace f4m_142a7ff20 {
// src: PC_PDB_2019 0x142a7ff20: uDelayBeforePlayingXPSoundMS. One definition, two functions: its dynamic initializer 0x142a7ff20 and its atexit
// destructor 0x142bca440.
SettingT<INISettingCollection> uDelayBeforePlayingXPSoundMS("uDelayBeforePlayingXPSoundMS:Interface", 317u);
}   // namespace f4m_142a7ff20

// @f4 0x142a7ff70
// `dynamic initializer for 'uDelayBetweenLastObjectiveAndQuestCompleteOrFailed''   hudnotificationsmodel.cpp:55
namespace f4m_142a7ff80 {
// src: PC_PDB_2019 0x142a7ff80: uDelayBetweenLastObjectiveAndQuestCompleteOrFailed. One definition, two functions: its dynamic initializer 0x142a7ff80 and its atexit
// destructor 0x142bca480.
SettingT<INISettingCollection> uDelayBetweenLastObjectiveAndQuestCompleteOrFailed("uDelayBetweenLastObjectiveAndQuestCompleteOrFailed:Interface", 1000u);
}   // namespace f4m_142a7ff80

// @f4 0x142a7ffd0
// `dynamic initializer for 'uLocationTextDisplayTime''   hudnotificationsmodel.cpp:56
namespace f4m_142a7ffe0 {
// src: PC_PDB_2019 0x142a7ffe0: uLocationTextDisplayTime. One definition, two functions: its dynamic initializer 0x142a7ffe0 and its atexit
// destructor 0x142bca4c0.
SettingT<INISettingCollection> uLocationTextDisplayTime("uLocationTextDisplayTime:Interface", 4000u);
}   // namespace f4m_142a7ffe0

// @f4 0x142a80030
// `dynamic initializer for 'uNotificationPostDisplayCooldown''   hudnotificationsmodel.cpp:59
namespace f4m_142a80040 {
// src: PC_PDB_2019 0x142a80040: uNotificationPostDisplayCooldown. One definition, two functions: its dynamic initializer 0x142a80040 and its atexit
// destructor 0x142bca500.
SettingT<INISettingCollection> uNotificationPostDisplayCooldown("uNotificationPostDisplayCooldown:Interface", 2000u);
}   // namespace f4m_142a80040

// @f4 0x142a80090
// `dynamic initializer for 'uNotificationSyncedXPStartDelayMS''   hudnotificationsmodel.cpp:66
namespace f4m_142a800a0 {
// src: PC_PDB_2019 0x142a800a0: uNotificationSyncedXPStartDelayMS. One definition, two functions: its dynamic initializer 0x142a800a0 and its atexit
// destructor 0x142bca540.
SettingT<INISettingCollection> uNotificationSyncedXPStartDelayMS("uNotificationSyncedXPStartDelayMS:Interface", 1000u);
}   // namespace f4m_142a800a0

// @f4 0x142a800f0
// `dynamic initializer for 'uObjectiveVignetteDisplayTime_Max''   hudnotificationsmodel.cpp:61
namespace f4m_142a80100 {
// src: PC_PDB_2019 0x142a80100: uObjectiveVignetteDisplayTime_Max. One definition, two functions: its dynamic initializer 0x142a80100 and its atexit
// destructor 0x142bca580.
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Max("uObjectiveVignetteDisplayTime_Max:Interface", 8000u);
}   // namespace f4m_142a80100

// @f4 0x142a80150
// `dynamic initializer for 'uObjectiveVignetteDisplayTime_Min''   hudnotificationsmodel.cpp:60
namespace f4m_142a80160 {
// src: PC_PDB_2019 0x142a80160: uObjectiveVignetteDisplayTime_Min. One definition, two functions: its dynamic initializer 0x142a80160 and its atexit
// destructor 0x142bca5c0.
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Min("uObjectiveVignetteDisplayTime_Min:Interface", 4000u);
}   // namespace f4m_142a80160

// @f4 0x142a801b0
// `dynamic initializer for 'uQuestVignetteDisplayTime_Max''   hudnotificationsmodel.cpp:57
namespace f4m_142a801c0 {
// src: PC_PDB_2019 0x142a801c0: uQuestVignetteDisplayTime_Max. One definition, two functions: its dynamic initializer 0x142a801c0 and its atexit
// destructor 0x142bca600.
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Max("uQuestVignetteDisplayTime_Max:Interface", 10000u);
}   // namespace f4m_142a801c0

// @f4 0x142a80210
// `dynamic initializer for 'uQuestVignetteDisplayTime_Min''   hudnotificationsmodel.cpp:58
namespace f4m_142a80220 {
// src: PC_PDB_2019 0x142a80220: uQuestVignetteDisplayTime_Min. One definition, two functions: its dynamic initializer 0x142a80220 and its atexit
// destructor 0x142bca640.
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Min("uQuestVignetteDisplayTime_Min:Interface", 6000u);
}   // namespace f4m_142a80220

// @f4 0x142a80270
// `dynamic initializer for 'uXPCooldownTimer''   hudnotificationsmodel.cpp:70
namespace f4m_142a80280 {
// src: PC_PDB_2019 0x142a80280: uXPCooldownTimer. One definition, two functions: its dynamic initializer 0x142a80280 and its atexit
// destructor 0x142bca680.
SettingT<INISettingCollection> uXPCooldownTimer("uXPCooldownTimer:Interface", 250u);
}   // namespace f4m_142a80280

// @f4 0x142a802d0
// `dynamic initializer for 'uXPLevelUpDelay''   hudnotificationsmodel.cpp:68
namespace f4m_142a802e0 {
// src: PC_PDB_2019 0x142a802e0: uXPLevelUpDelay. One definition, two functions: its dynamic initializer 0x142a802e0 and its atexit
// destructor 0x142bca6c0.
SettingT<INISettingCollection> uXPLevelUpDelay("uXPLevelUpDelay:Interface", 5250u);
}   // namespace f4m_142a802e0

// @f4 0x142a80330
// `dynamic initializer for 'uXPNormalDelay''   hudnotificationsmodel.cpp:69
namespace f4m_142a80340 {
// src: PC_PDB_2019 0x142a80340: uXPNormalDelay. One definition, two functions: its dynamic initializer 0x142a80340 and its atexit
// destructor 0x142bca700.
SettingT<INISettingCollection> uXPNormalDelay("uXPNormalDelay:Interface", 1000u);
}   // namespace f4m_142a80340

// @f4 0x142a80390
// `dynamic initializer for 'uXPSoundCooldownTimer''   hudnotificationsmodel.cpp:71
namespace f4m_142a803a0 {
// src: PC_PDB_2019 0x142a803a0: uXPSoundCooldownTimer. One definition, two functions: its dynamic initializer 0x142a803a0 and its atexit
// destructor 0x142bca740.
SettingT<INISettingCollection> uXPSoundCooldownTimer("uXPSoundCooldownTimer:Interface", 1000u);
}   // namespace f4m_142a803a0

// @f4 0x142bca370
// `dynamic atexit destructor for 'bCanPlayAnotherSoundIfAlreadyDisplaying''
namespace f4m_142bca380 {
// src: PC_PDB_2019 0x142a7fde0: bCanPlayAnotherSoundIfAlreadyDisplaying. One definition, two functions: its dynamic initializer 0x142a7fde0 and its atexit
// destructor 0x142bca380.
SettingT<INISettingCollection> bCanPlayAnotherSoundIfAlreadyDisplaying("bCanPlayAnotherSoundIfAlreadyDisplaying:Interface", false);
}   // namespace f4m_142bca380

// @f4 0x142bca3b0
// `dynamic atexit destructor for 'fQuestFadePerSecond''
namespace f4m_142bca3c0 {
// src: PC_PDB_2019 0x142a7fe40: fQuestFadePerSecond. One definition, two functions: its dynamic initializer 0x142a7fe40 and its atexit
// destructor 0x142bca3c0.
SettingT<INISettingCollection> fQuestFadePerSecond("fQuestFadePerSecond:Interface", 150.0f);
}   // namespace f4m_142bca3c0

// @f4 0x142bca3f0
// `dynamic atexit destructor for 'fXPAnimSpeed''
namespace f4m_142bca400 {
// src: PC_PDB_2019 0x142a7feb0: fXPAnimSpeed. One definition, two functions: its dynamic initializer 0x142a7feb0 and its atexit
// destructor 0x142bca400.
SettingT<INISettingCollection> fXPAnimSpeed("fXPAnimSpeed:Interface", 0.0025f);
}   // namespace f4m_142bca400

// @f4 0x142bca430
// `dynamic atexit destructor for 'uDelayBeforePlayingXPSoundMS''
namespace f4m_142bca440 {
// src: PC_PDB_2019 0x142a7ff20: uDelayBeforePlayingXPSoundMS. One definition, two functions: its dynamic initializer 0x142a7ff20 and its atexit
// destructor 0x142bca440.
SettingT<INISettingCollection> uDelayBeforePlayingXPSoundMS("uDelayBeforePlayingXPSoundMS:Interface", 317u);
}   // namespace f4m_142bca440

// @f4 0x142bca470
// `dynamic atexit destructor for 'uDelayBetweenLastObjectiveAndQuestCompleteOrFailed''
namespace f4m_142bca480 {
// src: PC_PDB_2019 0x142a7ff80: uDelayBetweenLastObjectiveAndQuestCompleteOrFailed. One definition, two functions: its dynamic initializer 0x142a7ff80 and its atexit
// destructor 0x142bca480.
SettingT<INISettingCollection> uDelayBetweenLastObjectiveAndQuestCompleteOrFailed("uDelayBetweenLastObjectiveAndQuestCompleteOrFailed:Interface", 1000u);
}   // namespace f4m_142bca480

// @f4 0x142bca4b0
// `dynamic atexit destructor for 'uLocationTextDisplayTime''
namespace f4m_142bca4c0 {
// src: PC_PDB_2019 0x142a7ffe0: uLocationTextDisplayTime. One definition, two functions: its dynamic initializer 0x142a7ffe0 and its atexit
// destructor 0x142bca4c0.
SettingT<INISettingCollection> uLocationTextDisplayTime("uLocationTextDisplayTime:Interface", 4000u);
}   // namespace f4m_142bca4c0

// @f4 0x142bca4f0
// `dynamic atexit destructor for 'uNotificationPostDisplayCooldown''
namespace f4m_142bca500 {
// src: PC_PDB_2019 0x142a80040: uNotificationPostDisplayCooldown. One definition, two functions: its dynamic initializer 0x142a80040 and its atexit
// destructor 0x142bca500.
SettingT<INISettingCollection> uNotificationPostDisplayCooldown("uNotificationPostDisplayCooldown:Interface", 2000u);
}   // namespace f4m_142bca500

// @f4 0x142bca530
// `dynamic atexit destructor for 'uNotificationSyncedXPStartDelayMS''
namespace f4m_142bca540 {
// src: PC_PDB_2019 0x142a800a0: uNotificationSyncedXPStartDelayMS. One definition, two functions: its dynamic initializer 0x142a800a0 and its atexit
// destructor 0x142bca540.
SettingT<INISettingCollection> uNotificationSyncedXPStartDelayMS("uNotificationSyncedXPStartDelayMS:Interface", 1000u);
}   // namespace f4m_142bca540

// @f4 0x142bca570
// `dynamic atexit destructor for 'uObjectiveVignetteDisplayTime_Max''
namespace f4m_142bca580 {
// src: PC_PDB_2019 0x142a80100: uObjectiveVignetteDisplayTime_Max. One definition, two functions: its dynamic initializer 0x142a80100 and its atexit
// destructor 0x142bca580.
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Max("uObjectiveVignetteDisplayTime_Max:Interface", 8000u);
}   // namespace f4m_142bca580

// @f4 0x142bca5b0
// `dynamic atexit destructor for 'uObjectiveVignetteDisplayTime_Min''
namespace f4m_142bca5c0 {
// src: PC_PDB_2019 0x142a80160: uObjectiveVignetteDisplayTime_Min. One definition, two functions: its dynamic initializer 0x142a80160 and its atexit
// destructor 0x142bca5c0.
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Min("uObjectiveVignetteDisplayTime_Min:Interface", 4000u);
}   // namespace f4m_142bca5c0

// @f4 0x142bca5f0
// `dynamic atexit destructor for 'uQuestVignetteDisplayTime_Max''
namespace f4m_142bca600 {
// src: PC_PDB_2019 0x142a801c0: uQuestVignetteDisplayTime_Max. One definition, two functions: its dynamic initializer 0x142a801c0 and its atexit
// destructor 0x142bca600.
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Max("uQuestVignetteDisplayTime_Max:Interface", 10000u);
}   // namespace f4m_142bca600

// @f4 0x142bca630
// `dynamic atexit destructor for 'uQuestVignetteDisplayTime_Min''
namespace f4m_142bca640 {
// src: PC_PDB_2019 0x142a80220: uQuestVignetteDisplayTime_Min. One definition, two functions: its dynamic initializer 0x142a80220 and its atexit
// destructor 0x142bca640.
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Min("uQuestVignetteDisplayTime_Min:Interface", 6000u);
}   // namespace f4m_142bca640

// @f4 0x142bca670
// `dynamic atexit destructor for 'uXPCooldownTimer''
namespace f4m_142bca680 {
// src: PC_PDB_2019 0x142a80280: uXPCooldownTimer. One definition, two functions: its dynamic initializer 0x142a80280 and its atexit
// destructor 0x142bca680.
SettingT<INISettingCollection> uXPCooldownTimer("uXPCooldownTimer:Interface", 250u);
}   // namespace f4m_142bca680

// @f4 0x142bca6b0
// `dynamic atexit destructor for 'uXPLevelUpDelay''
namespace f4m_142bca6c0 {
// src: PC_PDB_2019 0x142a802e0: uXPLevelUpDelay. One definition, two functions: its dynamic initializer 0x142a802e0 and its atexit
// destructor 0x142bca6c0.
SettingT<INISettingCollection> uXPLevelUpDelay("uXPLevelUpDelay:Interface", 5250u);
}   // namespace f4m_142bca6c0

// @f4 0x142bca6f0
// `dynamic atexit destructor for 'uXPNormalDelay''
namespace f4m_142bca700 {
// src: PC_PDB_2019 0x142a80340: uXPNormalDelay. One definition, two functions: its dynamic initializer 0x142a80340 and its atexit
// destructor 0x142bca700.
SettingT<INISettingCollection> uXPNormalDelay("uXPNormalDelay:Interface", 1000u);
}   // namespace f4m_142bca700

// @f4 0x142bca730
// `dynamic atexit destructor for 'uXPSoundCooldownTimer''
namespace f4m_142bca740 {
// src: PC_PDB_2019 0x142a803a0: uXPSoundCooldownTimer. One definition, two functions: its dynamic initializer 0x142a803a0 and its atexit
// destructor 0x142bca740.
SettingT<INISettingCollection> uXPSoundCooldownTimer("uXPSoundCooldownTimer:Interface", 1000u);
}   // namespace f4m_142bca740
