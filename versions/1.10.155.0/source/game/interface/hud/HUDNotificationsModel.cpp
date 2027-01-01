#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <xmmintrin.h>
#include <stdint.h>
#include "Setting.h"
#include <emmintrin.h>
#include <intrin.h>
#include "NiObject.h"
#include "MemoryManager.h"
#include <atomic>

// @f4 0x140a64d60
// HUDNotificationsModel::HUDNotificationsModel   hudnotificationsmodel.cpp:84
namespace f4m_140a64d70 {
class HUDExperienceUpdateEvent;
struct HUDNotificationEvent;
struct HUDModeEvent;

// src: RTTI and event registration signatures.
enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSource;

template <class Event>
class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array) throw();

// src: PC_PDB_2019 for the class template and its allocator and size bases.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    BSTArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }

private:
    Allocator allocator;
    BSTArrayBase array;
};

// src: RegisterSink symbols and the dynamic sink lists in the event source.
template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* sink) throw();

private:
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*> pendingUnregistrations;
    BSSpinLock lock;
    bool notifying;
};

// src: PC_PDB_2019 for the singleton and its event sources.
class BSTGlobalEvent
{
public:
    struct KillSDMEvent;
    class KillSDMEventSource;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>
    {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource) throw();
        BSEventNotifyControl ProcessEvent(const KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;
    };

    class KillSDMEventSource : public BSTEventSource<KillSDMEvent>
    {
    };

    virtual ~BSTGlobalEvent();
    void* singletonRegistration;
    KillSDMEventSource shutdownSource;
};

extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>* DAT_145a64be8;
extern BSTGlobalEvent::EventSource<HUDNotificationEvent>* DAT_145a64bf0;
extern BSTGlobalEvent::EventSource<HUDModeEvent>* DAT_145a60e70;
extern BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent> DAT_145a64c50;
extern BSTGlobalEvent::EventSource<HUDNotificationEvent> DAT_145a64cc0;
extern BSTGlobalEvent::EventSource<HUDModeEvent> DAT_145a60e90;

// src: PC_PDB_2019 for the HUD mode queries and constructor.
struct HUDModeInitParams;

extern "C" const HUDModeInitParams& nsHUDModes_QQuestUpdateModesA() throw();
extern "C" const HUDModeInitParams& nsHUDModes_QExperienceMeterModesA() throw();
extern "C" const HUDModeInitParams& nsHUDModes_QTutorialTextModesA() throw();

namespace nsHUDModes
{
    const HUDModeInitParams& QMessagesModesA() throw();
}

class HUDModeType;
class HUDModes
{
public:
    explicit HUDModes(const HUDModeInitParams& params) throw();

private:
    BSTArray<HUDModeType> modes;
    const HUDModeInitParams* initParams;
};

// src: PC_PDB_2019 for the inline optional and the value event templates.
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}

private:
    union
    {
        T value;
    };
    bool hasValue;
};

class BSTValueEventSourceBase
{
public:
    virtual ~BSTValueEventSourceBase();

private:
    void* valueEventSource;
};

template <class Event>
class BSTValueEventSource : public BSTValueEventSourceBase
{
public:
    BSTValueEventSource() throw();
    ~BSTValueEventSource() throw();

private:
    BSTOptional<typename Event::Value> latestValue;
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    BSTValueEventSink() throw();
    ~BSTValueEventSink() throw();
    BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source);

private:
    BSTValueEventSource<Event>* valueEventSource;
    BSTOptional<typename Event::Value> latestValue;
};

// src: Event payload types from the value setter signatures and model layout.
namespace nsHUDTypes
{
    class NotificationInfo;
    class ObjectiveData
    {
        void* objective;
        BSFixedString displayText;
    };
}

struct HUDNotificationDisplayData
{
    BSFixedString displayText;
    BSFixedString vaultBoySwfName;
};

struct ExperienceMeterDisplayData
{
    int32_t experience;
    int32_t level;
};

class HUDTutorialTextEvent { public: typedef BSFixedString Value; };
class HUDObjectiveDisplayEvent { public: typedef nsHUDTypes::ObjectiveData Value; };
class HUDQuestVaultBoySwfName { public: typedef BSFixedString Value; };
class HUDNotificationDisplayEvent { public: typedef HUDNotificationDisplayData Value; };
class ShowingExperienceEvent { public: typedef bool Value; };
class CanDisplayNextHUDObjective { public: typedef bool Value; };
class HasHUDMessagesEvent { public: typedef bool Value; };
class ShowingFeaturedItemVaultBoyEvent { public: typedef bool Value; };
class ExperienceMeterDisplayEvent { public: typedef ExperienceMeterDisplayData Value; };

// src: PC_PDB_2019 for the timer and experience pool types.
#pragma pack(push, 4)
struct ManualCountdownTimer
{
    uint64_t remainingTime;
    bool running;

    ManualCountdownTimer() : remainingTime(0), running(false) {}
};

struct XPChangeData
{
    int32_t initialExperience;
    int32_t earnedExperience;
    int32_t initialLevel;
    int32_t finalLevel;
};
#pragma pack(pop)

struct CountdownTimer
{
    uint64_t startTime;
    uint64_t endTime;
    bool running;

    CountdownTimer() : startTime(0), endTime(0), running(false) {}
};

struct ExperienceModelData;
class BSTObjectArenaHeapAlloc;

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
    struct Block;

public:
    BSTObjectArena()
        : firstBlock(0), lastBlock(&firstBlock), currentBlock(0), freeBlocks(0),
          nextEntry(0), firstEntry(0), size(0)
    {
    }

private:
    Block* firstBlock;
    Block** lastBlock;
    Block* currentBlock;
    Block* freeBlocks;
    T* nextEntry;
    T* firstEntry;
    uint32_t size;
};

namespace nsUIDebug
{
    class UIDebugLogger_NoOp {};
}

// src: reasoned name for an initially unlocked spin lock.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// src: PC_PDB_2019 0x140a64d70
class HUDNotificationsModel :
    public BSTEventSink<HUDExperienceUpdateEvent>,
    public BSTEventSink<HUDNotificationEvent>,
    public BSTEventSink<HUDModeEvent>,
    public nsUIDebug::UIDebugLogger_NoOp
{
public:
    HUDNotificationsModel();
    virtual ~HUDNotificationsModel();

private:
    BSEventNotifyControl ProcessEvent(const HUDExperienceUpdateEvent& event, BSTEventSource<HUDExperienceUpdateEvent>* source);
    BSEventNotifyControl ProcessEvent(const HUDNotificationEvent& event, BSTEventSource<HUDNotificationEvent>* source);
    BSEventNotifyControl ProcessEvent(const HUDModeEvent& event, BSTEventSource<HUDModeEvent>* source);

    HUDModes QuestUpdateModes;
    HUDModes ExperienceMeterModes;
    HUDModes TutorialTextModes;
    HUDModes MessagesModes;
    BSTArray<nsHUDTypes::NotificationInfo> NotificationsA;
    InitializedSpinLock NotificationsArrayLock;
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
    InitializedSpinLock ExperienceArenaLock;
    BSTValueEventSource<ExperienceMeterDisplayEvent> ExperienceDisplayData;
    BSTOptional<XPChangeData> CurrentSyncedXP;
    ManualCountdownTimer ExperienceDisplayTimer;
    ManualCountdownTimer ExperienceSoundDelayTimer;
    ManualCountdownTimer ExperienceDisplayCooldownTimer;
    CountdownTimer ExperienceSoundCooldownTimer;
};

// src: PC_PDB_2019 0x140a64d70
HUDNotificationsModel::HUDNotificationsModel()
    : QuestUpdateModes(nsHUDModes_QQuestUpdateModesA()),
      ExperienceMeterModes(nsHUDModes_QExperienceMeterModesA()),
      TutorialTextModes(nsHUDModes_QTutorialTextModesA()),
      MessagesModes(nsHUDModes::QMessagesModesA()),
      NotificationsArrayLock(),
      ExperienceArenaLock()
{
    BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>* experienceEvents = DAT_145a64be8;
    if (!experienceEvents)
    {
        experienceEvents = new (&DAT_145a64c50) BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>(&DAT_1458cec18->shutdownSource);
        DAT_145a64be8 = experienceEvents;
    }
    experienceEvents->source.RegisterSink(this);

    BSTGlobalEvent::EventSource<HUDNotificationEvent>* notificationEvents = DAT_145a64bf0;
    if (!notificationEvents)
    {
        notificationEvents = new (&DAT_145a64cc0) BSTGlobalEvent::EventSource<HUDNotificationEvent>(&DAT_1458cec18->shutdownSource);
        DAT_145a64bf0 = notificationEvents;
    }
    notificationEvents->source.RegisterSink(this);

    BSTGlobalEvent::EventSource<HUDModeEvent>* modeEvents = DAT_145a60e70;
    if (!modeEvents)
    {
        modeEvents = new (&DAT_145a60e90) BSTGlobalEvent::EventSource<HUDModeEvent>(&DAT_1458cec18->shutdownSource);
        DAT_145a60e70 = modeEvents;
    }
    modeEvents->source.RegisterSink(this);
}
}   // namespace f4m_140a64d70

// @f4 0x140a658c0
// HUDNotificationsModel::ProcessEvent   hudnotificationsmodel.cpp:697
namespace f4m_140a658d0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Vec4 {
    __m128 m;
};

extern "C" {
    void* __fastcall BSTObjectArena_Reserve(void* p);
    void __fastcall ExperienceModelData_ctor(void* p, __m128* v);
}

struct Obj {
    uint8_t unk0[0x1d0];
    uint8_t m_1d0[0x38];
    BSSpinLock m_208;

    uint32_t target(const float* v);
};

uint32_t Obj::target(const float* v) {
    LockGuard guard(&m_208);
    __m128 tmp = _mm_loadu_ps(v);
    void* p = BSTObjectArena_Reserve(m_1d0);
    if (p) {
        ExperienceModelData_ctor(p, &tmp);
    }
    return 0;
}
}   // namespace f4m_140a658d0

// @f4 0x140a65960
// HUDNotificationsModel::ProcessEvent   hudnotificationsmodel.cpp:102
namespace f4m_140a65970 {
extern "C" void HUDModes_OnHUDModesChanged(void* self, void* arg);

struct Cls_140a65970 {
    uint8_t unk00[0x28];
    uint8_t field28[0x20];
    uint8_t field48[0x20];
    uint8_t field68[0x20];
};

extern "C" uint32_t HUDNotificationsModel_ProcessEvent(Cls_140a65970* self, void** arg)
{
    void* value = *arg;
    HUDModes_OnHUDModesChanged(self->field28, value);
    value = *arg;
    HUDModes_OnHUDModesChanged(self->field68, value);
    value = *arg;
    HUDModes_OnHUDModesChanged(reinterpret_cast<uint8_t*>(self) + 8, value);
    value = *arg;
    HUDModes_OnHUDModesChanged(self->field48, value);
    return 0;
}
}   // namespace f4m_140a65970

// @f4 0x140a659c0
// HUDNotificationsModel::UpdateNotificationVignette   hudnotificationsmodel.cpp:217
namespace f4m_140a659d0 {
extern "C" void BSFixedString_ctor(void* self, const void* other);
extern "C" void BSFixedString_dtor(void* self);
extern "C" bool nsHUDNotifications_IsObjectiveNotification(void* self);
extern "C" bool nsHUDNotifications_IsQuestNotification(void* self);
extern "C" bool nsHUDNotifications_IsLocationDiscoveredNotification(void* self);
extern "C" void HUDNotificationsModel_UpdateObjectivesVignette(void* self);
extern "C" void HUDNotificationsModel_UpdateQuestVignette(void* self);
extern "C" void HUDNotificationsModel_UpdateLocationVignette(void* self);
extern "C" uint64_t DAT_145b5b6d8;

struct Cls_140a659d0 {
    uint8_t unk00[0x98];
    uint8_t* unk98;
};

struct Sub_140a659d0 {
    uint8_t unk00[0x30];
    uint8_t unk30[0x18];
    uint64_t unk48;
    uint8_t unk50;
};

extern "C" void HUDNotificationsModel_UpdateNotificationVignette(Cls_140a659d0* self)
{
    uint8_t buf[8];
    BSFixedString_ctor(buf, self->unk98 + 0x30);
    Sub_140a659d0* sub = reinterpret_cast<Sub_140a659d0*>(self->unk98);
    bool bl;
    if (sub->unk50 != 0 && DAT_145b5b6d8 >= sub->unk48) {
        bl = true;
    } else {
        bl = false;
    }
    if (nsHUDNotifications_IsObjectiveNotification(buf)) {
        if (bl) {
            HUDNotificationsModel_UpdateObjectivesVignette(self);
        }
    } else if (nsHUDNotifications_IsQuestNotification(buf)) {
        if (bl) {
            HUDNotificationsModel_UpdateQuestVignette(self);
        }
    } else if (nsHUDNotifications_IsLocationDiscoveredNotification(buf)) {
        if (bl) {
            HUDNotificationsModel_UpdateLocationVignette(self);
        }
    }
    BSFixedString_dtor(buf);
}
}   // namespace f4m_140a659d0

// @f4 0x140a65a70
// HUDNotificationsModel::UpdateObjectivesVignette   hudnotificationsmodel.cpp:248
namespace f4m_140a65a80 {
namespace nsHUDTypes {
struct ObjectiveData;
}
class HUDObjectiveDisplayEvent;

template <class T>
struct BSTValueEventSource {
    void* slot000;
    void* slot008;
    void* slot010;
    void* slot018;
    void* slot020;
    void* slot028;
    void* slot030;
    void* slot038;
    void* slot040;
    void* slot048;
    void* slot050;
    void* slot058;
    void* slot060;
    void* slot068;
    void* slot070;
    void* slot078;
    void* slot080;
    void* slot088;
    void SetValue(nsHUDTypes::ObjectiveData& value);
};

struct ObjectiveHolder {
    void* unk000;
    void* unk008;
    void* unk010;
    nsHUDTypes::ObjectiveData* data;
    void* unk020;
    uint32_t state;
    uint32_t unk02C;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* list;
};

struct LockGuard {
    BSSpinLock* lock;
    LockGuard(BSSpinLock* l) : lock(l) { lock->Lock(0); }
    void Release() { if (lock) lock->Unlock(); }
};

void BSTArray_Remove(void* slot, int a, int b);
bool nsHUDNotifications_IsObjectiveNotification(void* p);
void BSTArray_Remove_2(void* slot, int a, int b);
void HUDNotificationsModel_UpdateDisplayTimers(void* self, uint32_t a, uint32_t b);
extern uint32_t DAT_14376be98;
extern uint32_t DAT_14376beb0;

struct ObjectiveDisplay_FUN_140a65a80 {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    ObjectiveHolder* holder;
    void* unkA0;
    uint32_t count;
    uint32_t unkAC;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    BSTValueEventSource<HUDObjectiveDisplayEvent> events;
    uint8_t flagA;
    uint8_t flagB;
    uint16_t unk16A;
    BSSpinLock lock;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17C;
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18C;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19C;
    uint32_t unk1A0;
    uint32_t unk1A4;
    uint32_t unk1A8;
    uint32_t unk1AC;
    uint8_t dirty;
};

void HUDNotificationsModel_UpdateObjectivesVignette(ObjectiveDisplay_FUN_140a65a80* self)
{
    if (self->holder->state != 0) {
        LockGuard guard(&self->lock);
        bool pending = false;
        if (self->flagB != 0)
            pending = self->flagA == 1;
        guard.Release();
        if (pending) {
            self->events.SetValue(*self->holder->data);
            BSTArray_Remove(&self->holder->data, 0, 1);
            self->dirty = 0;
        }
    }
    if (self->holder->state == 0) {
        if (self->count > 1 && nsHUDNotifications_IsObjectiveNotification(&self->holder->list)) {
            BSTArray_Remove_2(&self->holder, 0, 1);
            return;
        }
        HUDNotificationsModel_UpdateDisplayTimers(self, DAT_14376be98, DAT_14376beb0);
    }
}
}   // namespace f4m_140a65a80

// @f4 0x140a65b80
// HUDNotificationsModel::UpdateQuestVignette   hudnotificationsmodel.cpp:315
namespace f4m_140a65b90 {
uint64_t BSFixedString_ctor(uint64_t, uint64_t);
uint64_t BSFixedString_dtor(uint64_t);
uint64_t HUDNotificationsModel_UpdateQuestVignette_QuestFailed(uint64_t);
uint64_t HUDNotificationsModel_UpdateQuestVignette_QuestCompleted(uint64_t);
uint64_t HUDNotificationsModel_UpdateQuestVignette_QuestAdded(uint64_t);

extern uint64_t HUDCRC32_HDT_QUEST_ADDED;
extern uint64_t HUDCRC32_HDT_QUEST_COMPLETED;
extern uint64_t HUDCRC32_HDT_QUEST_FAILED;

uint64_t HUDNotificationsModel_UpdateQuestVignette(uint64_t arg1)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    BSFixedString_ctor(reinterpret_cast<uintptr_t>(&outputValue1), (value1 + 0x30));
    const uint64_t value3 = outputValue1;
    const uint64_t value4 = HUDCRC32_HDT_QUEST_ADDED;
    if (!(value3 != value4)) {
        const uint64_t callResult2 = HUDNotificationsModel_UpdateQuestVignette_QuestAdded(arg1);
        const uint64_t callResult3 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult3;
    }
    const uint64_t value5 = HUDCRC32_HDT_QUEST_COMPLETED;
    if (!(value3 != value5)) {
        const uint64_t callResult2 = HUDNotificationsModel_UpdateQuestVignette_QuestCompleted(arg1);
        const uint64_t callResult3 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult3;
    }
    const uint64_t value6 = HUDCRC32_HDT_QUEST_FAILED;
    if (!(value3 != value6)) {
        const uint64_t callResult2 = HUDNotificationsModel_UpdateQuestVignette_QuestFailed(arg1);
        const uint64_t callResult3 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult3;
    }
    const uint64_t callResult2 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_140a65b90

// @f4 0x140a66a60
// HUDNotificationsModel::CanDisplayXPChange   hudnotificationsmodel.cpp:704
namespace f4m_140a66a70 {
// src: reasoned name. What is matched: a required flag at +0xc.
struct MatchedValue {
    char unk00[0xc];
    bool required;  // 0C
};

bool XPChangeData_op_equals(const void* key, const MatchedValue* value);  // compares the key with the value

// src: reasoned name. An object with a key at +0x230 and a has-key flag at +0x240.
struct KeyedMatcher {
    char unk000[0x230];
    char key[0x10];   // 230
    bool hasKey;      // 240
};

// src: reasoned name. True when the value is not required, or the matcher has a key equal to it.
bool HUDNotificationsModel_CanDisplayXPChange(KeyedMatcher* matcher, const MatchedValue* value)
{
    return !value->required || (matcher->hasKey && XPChangeData_op_equals(matcher->key, value));
}
}   // namespace f4m_140a66a70

// @f4 0x140a66aa0
// HUDNotificationsModel::OnExperienceRollupComplete   hudnotificationsmodel.cpp:600
namespace f4m_140a66ab0 {
struct XPChangeData {
    XPChangeData(unsigned level, float previousExperience, float experienceDelta, bool syncWithNotification);

    unsigned level;
    float previousExperience;
    float experienceDelta;
    bool syncWithNotification;
};

struct ExperienceModelData {
    explicit ExperienceModelData(const XPChangeData& change);

    XPChangeData change;
    float currentExperience;
    float levelExperience;
    float nextLevelExperience;
    float levelExperienceDelta;
    float previousProgress;
    float currentProgress;
};

struct BSTObjectArenaHeapAlloc {};

template <class T, class Allocator, unsigned PageSize> class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* write;
    T* read;
    uint32_t count;

public:
    T& Front() { return *read; }
    uint32_t size() const { return count; }

    void PopFront()
    {
        ++read;
        if (read >= head->items + PageSize) {
            Page* next = head->next;
            if (head == tail) {
                tailLink = &head;
                write = nullptr;
                read = nullptr;
                tail = nullptr;
            } else {
                read = next->items;
            }
            head->next = freePages;
            Page* page = head;
            head = next;
            freePages = page;
        }
        --count;
    }
};

extern SettingT<INISettingCollection> uXPNormalDelay;
extern SettingT<INISettingCollection> uXPLevelUpDelay;

struct NotificationTimer {
    explicit NotificationTimer(unsigned delay)
        : remaining(static_cast<float>(delay) * 0.001f), duration(remaining)
    {
    }

    float remaining;
    float duration;
};

template <class T> struct BSTOptional {
    T value;
    bool hasValue;

    template <class A> void Emplace(A argument)
    {
        hasValue = true;
        new (&value) T(argument);
    }
};

struct ExperienceMeterDisplayData {
    unsigned level;
    float progress;
    bool isLevelUp;
    bool isVisible;
};

class ExperienceMeterDisplayEvent;

template <class Event> class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();
    BSTOptional<ExperienceMeterDisplayData> current;
};

class HUDNotificationsModel {
    void OnExperienceRollupComplete();
    bool CanDisplayXPChange(const ExperienceModelData& experience) const;
    void OnNextExperienceDisplayed(bool merged);

    unsigned char notificationState[0x1d0];
    BSTObjectArena<ExperienceModelData, BSTObjectArenaHeapAlloc, 32> experienceQueue;
    BSSpinLock experienceQueueLock;
    BSTValueEventSource<ExperienceMeterDisplayEvent> experienceMeterDisplay;
    BSSpinLock experienceDisplayLock;
    BSTOptional<XPChangeData> syncedExperience;
    BSTOptional<NotificationTimer> experienceDisplayTimer;
};

// src: PC_PDB_2019 0x140a66ab0
void HUDNotificationsModel::OnExperienceRollupComplete()
{
    const ExperienceModelData completed = experienceQueue.Front();
    experienceQueue.PopFront();
    const XPChangeData& change = completed.change;
    if (!experienceQueue.size()) {
        const unsigned delay = !(experienceMeterDisplay.current.value.progress < 1.0f)
                                   ? uXPLevelUpDelay.uValue.u
                                   : uXPNormalDelay.uValue.u;
        experienceDisplayTimer.Emplace(delay);
    } else {
        ExperienceModelData& next = experienceQueue.Front();
        if (experienceMeterDisplay.current.value.progress < 1.0f &&
            change.level == next.change.level) {
            if (!change.syncWithNotification && CanDisplayXPChange(next)) {
                next.change.previousExperience = change.previousExperience;
                next.previousProgress = completed.previousProgress;
                next.change.experienceDelta += change.experienceDelta;
                OnNextExperienceDisplayed(true);
                return;
            }
            experienceDisplayTimer.Emplace(uXPNormalDelay.uValue.u);
        } else {
            experienceDisplayTimer.Emplace(uXPLevelUpDelay.uValue.u);
        }
    }
}
}   // namespace f4m_140a66ab0

// @f4 0x140a66c80
// HUDNotificationsModel::OnNextExperienceDisplayed   hudnotificationsmodel.cpp:635
namespace f4m_140a66c90 {
struct TimedObject {
    uint8_t unk000[0x250];
    float timer250;      
    float timer254;      
    uint8_t flag258;     
    uint8_t unk259[0x270 - 0x259];
    uint64_t counter270; 
    uint8_t flag278;     
};

extern uint8_t DAT_14376bf70;
extern uint32_t DAT_14376bf88;
extern uint64_t DAT_145b5b6d8;
extern float DAT_142c4b194;

void HUDNotificationsModel_OnNextExperienceDisplayed(TimedObject* object, bool force)
{
    if (force) {
        if (DAT_14376bf70 != 0) {
            if (object->flag278 != 0) {
                uint64_t counter = object->counter270;
                if (DAT_145b5b6d8 < counter)
                    return;
            }
        } else {
            return;
        }
    }
    if (object->flag258 == 0 || object->timer250 <= 0.0f) {
        uint32_t ticks = DAT_14376bf88;
        object->flag258 = 1;
        float seconds = (float)(int64_t)ticks * DAT_142c4b194;
        object->timer250 = seconds;
        object->timer254 = seconds;
    }
}
}   // namespace f4m_140a66c90

// @f4 0x140a66cf0
// HUDNotificationsModel::SetSyncedXPUpdate   hudnotificationsmodel.cpp:648
namespace f4m_140a66d00 {
extern float DAT_142c4b194;

struct Target_140a66d00
{
    uint8_t unk00[0x230];
    float a;             
    float b;             
    float c;             
    float d;             
    uint8_t initialized; 
    uint8_t unk241[0x25c - 0x241];
    float e;             
    float f;             
    uint8_t flag;        
};

void HUDNotificationsModel_SetSyncedXPUpdate(Target_140a66d00* self, const float* values, unsigned int milliseconds)
{
    self->a = values[0];
    self->b = values[1];
    self->c = values[2];
    self->d = values[3];

    if (!self->initialized)
        self->initialized = 1;

    self->flag = 1;
    float seconds = (float)(int64_t)milliseconds * DAT_142c4b194;
    self->e = seconds;
    self->f = seconds;
}
}   // namespace f4m_140a66d00

// @f4 0x140a66eb0
// HUDNotificationsModel::IsExperienceMeterReadyToShowSyncedXP   hudnotificationsmodel.cpp:676
namespace f4m_140a66ec0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t a);
extern "C" bool HUDNotificationsModel_IsShowingXP(void* self);
extern "C" bool XPChangeData_op_equals(void* self, void* a);

struct Lock_140a66ec0 {
    uint32_t owningThread;
    volatile long lockCount;
};

struct Cls_140a66ec0 {
    uint8_t unk00[0x1f8];
    void* unk_1f8;
    uint32_t unk200;
    uint8_t unk204[4];
    Lock_140a66ec0 lock208;
};

extern "C" bool HUDNotificationsModel_IsExperienceMeterReadyToShowSyncedXP(Cls_140a66ec0* self, void* arg)
{
    Lock_140a66ec0* lock = &self->lock208;
    BSSpinLock_Lock(reinterpret_cast<BSSpinLock*>(lock), 0);
    bool result;
    if (!HUDNotificationsModel_IsShowingXP(self) && self->unk200 != 0 && XPChangeData_op_equals(self->unk_1f8, arg)) {
        result = true;
    } else {
        result = false;
    }
    if (lock != nullptr) {
        long old = lock->lockCount;
        long val = old - 1;
        if (val == 0) {
            lock->owningThread = static_cast<uint32_t>(val);
            _mm_mfence();
            _InterlockedCompareExchange(&lock->lockCount, val, old);
        } else {
            _InterlockedDecrement(&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a66ec0

// @f4 0x140a66f50
// HUDNotificationsModel::IsFrontXPChange   hudnotificationsmodel.cpp:682
namespace f4m_140a66f60 {
// src: reasoned name. The handle checked for validity.
class CheckedHandle {
public:
    bool XPChangeData_op_equals();
};

// src: reasoned name. An owner with a handle at +0x1f8 and a 32-bit count at +0x200.
class HandleOwner {
public:
    bool HUDNotificationsModel_IsFrontXPChange() const;

    char unk000[0x1f8];
    CheckedHandle* handle;  // 1f8
    uint32_t count;         // 200
};

// Whether there is something and the handle is valid.
bool HandleOwner::HUDNotificationsModel_IsFrontXPChange() const
{
    return count && handle->XPChangeData_op_equals();
}
}   // namespace f4m_140a66f60

// @f4 0x140a67040
// <lambda_1a1336f5ced5e766448e1a580771345b>::operator()   bgsbasealias.h:166
namespace f4m_140a67050 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t lambda_1a1336f5_op_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::lambda_1a1336f5_op_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140a67050

// @f4 0x140a67070
// <lambda_1a1336f5ced5e766448e1a580771345b>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140a67080 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t lambda_1a1336f5(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140a67080

// @f4 0x140a67120
// <lambda_f313a7d94a8e69c7603a027283ca3c4a>::operator()   hudnotificationsmodel.cpp:140
namespace f4m_140a67130 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag byte at +0x110 kept under its spin lock at +0x118.
struct LockedFlagOwner_118_110 {
    char unk000[0x110];
    bool flag;  // 110
    char unk111[0x7];
    BSSpinLock lock;  // 118
};

// src: reasoned name. A functor holding the object.
struct LockedFlagReader_118_110 {
    LockedFlagOwner_118_110* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Reads the owner's flag under its lock.
bool lambda_f313a7d9_op_call(LockedFlagReader_118_110* reader)
{
    LockedFlagOwner_118_110* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    return owner->flag;
}
}   // namespace f4m_140a67130

// @f4 0x140a671a0
// <lambda_0cb0d514c012b35eb256a65faf80813f>::operator()   hudnotificationsmodel.cpp:143
namespace f4m_140a671b0 {
// The engine's string handle, as stored in a queued notification.  src: PDB 1.10.155
struct BSFixedString {
    const char* data;
};

// Tests whether one HUD notification is a quest notification.  src: PDB 1.10.155
bool nsHUDNotifications_IsQuestNotification(const BSFixedString* text);

// One queued HUD notification; only its text is inspected here.  src: PDB 1.10.155
struct NotificationEntry {
    uint8_t pad0[0x30];
    BSFixedString text;
    uint8_t pad1[0x38];
};

// The notifications queue: a heap block plus the shared array base.  src: PDB 1.10.155
struct NotificationArray : BSTArrayHeapAllocator, BSTArrayBase {};

// The model that owns the queue.  src: PDB 1.10.155
struct HUDNotificationsModel {
    uint8_t pad0[0x98];
    NotificationArray notifications;
};

// The predicate's capture: the notifications model.  src: PDB 1.10.155
struct QuestNotificationPredicate {
    HUDNotificationsModel* model;

    // True when any queued notification is a quest notification.  src: PDB 1.10.155
    char operator()() const;
};

char QuestNotificationPredicate::operator()() const
{
    const NotificationArray* const queue = &model->notifications;
    const NotificationEntry* end = nullptr;
    const NotificationEntry* iter = nullptr;

    if (queue->size != 0) {
        iter = static_cast<const NotificationEntry*>(queue->data);
        end = iter + queue->size;
    }

    for (const NotificationEntry* it = iter; it != end; ++it) {
        if (nsHUDNotifications_IsQuestNotification(&it->text))
            return 1;
    }
    return 0;
}
}   // namespace f4m_140a671b0

// @f4 0x140a67220
// <lambda_7adbdffeb03902e068ce22a37f5ed184>::operator()   hudnotificationsmodel.cpp:149
namespace f4m_140a67230 {
// addr: 0x140a67230
// src: public symbol name, PC_PDB_2019 0x140a67230
struct Item_140a67230 { char pad[0x30]; char sub[0x40]; };
struct Arr_140a67230 {
    char pad[0x98]; Item_140a67230* data; char pad2[0x8]; unsigned int count;
    bool AnyMatch_140a67230() const;
};
struct Ref_140a67230 { Arr_140a67230* p; };
bool nsHUDNotifications_IsQuestNotification(void* p);
bool Arr_140a67230::AnyMatch_140a67230() const {
    Item_140a67230* it = count == 0 ? 0 : data;
    Item_140a67230* last = count == 0 ? 0 : data + count;
    for (; it != last; ++it) {
        if (nsHUDNotifications_IsQuestNotification((void*)it->sub)) return true;
    }
    return false;
}
bool lambda_7adbdffe_op_call(Ref_140a67230** self) { return (*self)->p->AnyMatch_140a67230(); }
}   // namespace f4m_140a67230

// @f4 0x140a67310
// <lambda_a798ac73dd199e8f73b89c7c69881aa7>::operator()   hudnotificationsmodel.cpp:153
namespace f4m_140a67320 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x181 and a state byte at +0x180 under its spin lock at +0x184.
struct LockedStateOwner_184_181_180 {
    char unk000[0x180];
    uint8_t state;  // 180
    bool flag;  // 181
    char unk182[0x2];
    BSSpinLock lock;  // 184
};

// src: reasoned name. A functor holding the object.
struct LockedStateReader_184_181_180 {
    LockedStateOwner_184_181_180* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Under the owner's lock, whether the flag is set and the
// state is 1.
bool lambda_a798ac73_op_call(LockedStateReader_184_181_180* reader)
{
    LockedStateOwner_184_181_180* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    bool result = false;
    if (owner->flag) {
        result = owner->state == 1;
    }
    return result;
}
}   // namespace f4m_140a67320

// @f4 0x140a673a0
// <lambda_1beeb77a8f08ad88852ac5bdc70d1e9a>::operator()   hudnotificationsmodel.cpp:154
namespace f4m_140a673b0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x199 and a state byte at +0x198 under its spin lock at +0x19c.
struct LockedStateOwner_19c_199_198 {
    char unk000[0x198];
    uint8_t state;  // 198
    bool flag;  // 199
    char unk19A[0x2];
    BSSpinLock lock;  // 19C
};

// src: reasoned name. A functor holding the object.
struct LockedStateReader_19c_199_198 {
    LockedStateOwner_19c_199_198* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Under the owner's lock, whether the flag is set and the
// state is 1.
bool lambda_1beeb77a_op_call(LockedStateReader_19c_199_198* reader)
{
    LockedStateOwner_19c_199_198* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    bool result = false;
    if (owner->flag) {
        result = owner->state == 1;
    }
    return result;
}
}   // namespace f4m_140a673b0

// @f4 0x140a67450
// <lambda_00dd95b4c8ca7c0a63aa535d2008ac6e>::operator()   hudnotificationsmodel.cpp:160
namespace f4m_140a67460 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
    Object5* m10; // +0x10
    Object7* m18; // +0x18
    Object8* m20; // +0x20
    Object10* m28; // +0x28
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object3* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x74];
    unsigned char m74; // +0x74
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object6* m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x34];
    unsigned char m34; // +0x34
};

struct Object7
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object8
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object9* m8; // +0x8
};

struct Object9
{
    uint8_t pad0[0x94];
    unsigned char m94; // +0x94
};

struct Object10
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

unsigned char lambda_f313a7d9_op_call(void*, void*);
unsigned char lambda_a798ac73_op_call(void*, void*);
unsigned char lambda_1beeb77a_op_call(void*);

bool lambda_00dd95b4_op_call(Object* apArg1)
{
    Object2* value4 = apArg1->m0;
    if (value4->m1 == 0)
    {
        Object2* value = value4;
        (&value4->m0)[0] = value4->m8->m74;
        value->m1 = 1;
        value4 = value;
    }
    if (value4->m0 != 0)
    {
        Object4* value6 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4* value5 = apArg1->m8;
            value5->m0 = lambda_1beeb77a_op_call(&apArg1->m8->m8);
            if (value5->m1 == 0)
            {
                value5->m1 = 1;
            }
            value6 = value5;
        }
        if (value6->m0 == 0)
        {
            Object5* value10 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object5* value7 = apArg1->m10;
                apArg1->m10->m0 = apArg1->m10->m8->m34;
                value7->m1 = 1;
                value10 = value7;
            }
            void* value13 = value6;
            if (value10->m0 != 0)
            {
                Object7* value12 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object7* value11 = apArg1->m18;
                    value11->m0 = lambda_f313a7d9_op_call(&apArg1->m18->m8, value10);
                    if (value11->m1 == 0)
                    {
                        value11->m1 = 1;
                    }
                    value12 = value11;
                }
                if (value12->m0 != 0)
                {
                    return false;
                }
                value13 = value12;
            }
            Object8* value17 = apArg1->m20;
            if (apArg1->m20->m1 == 0)
            {
                Object8* value14 = apArg1->m20;
                apArg1->m20->m0 = apArg1->m20->m8->m94;
                value14->m1 = 1;
                value17 = value14;
            }
            void* value20 = value13;
            if (value17->m0 != 0)
            {
                Object10* value19 = apArg1->m28;
                if (apArg1->m28->m1 == 0)
                {
                    Object10* value18 = apArg1->m28;
                    value18->m0 = lambda_a798ac73_op_call(&apArg1->m28->m8, value17);
                    if (value18->m1 == 0)
                    {
                        value18->m1 = 1;
                    }
                    value19 = value18;
                }
                if (value19->m0 != 0)
                {
                    return false;
                }
                value20 = value19;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140a67460

// @f4 0x140a67580
// <lambda_ac7b54eca7608b00ba48ee7ac6682a08>::operator()   hudnotificationsmodel.cpp:171
namespace f4m_140a67590 {
// src: reasoned name. An object whose first field is its name text.
struct NamedText {
    const char* name;  // 00
};

// src: modding community (BSFixedString: one pooled string handle).
struct PooledName {
    void* handle;  // 00
};

void BSFixedString_ctor(PooledName* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name. Makes a BSFixedString of the object's name in the result and returns it.
PooledName* lambda_ac7b54ec_op_call(const NamedText* object, PooledName* result)
{
    BSFixedString_ctor(result, object->name);
    return result;
}
}   // namespace f4m_140a67590

// @f4 0x140a675e0
// <lambda_f9bdea5afe0439879a1da2862c6abb1f>::operator()   hudnotificationsmodel.cpp:182
namespace f4m_140a675f0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag byte at +0xc8 kept under its spin lock at +0xd0.
struct LockedFlagOwner_d0_c8 {
    char unk000[0xc8];
    bool flag;  // C8
    char unk0C9[0x7];
    BSSpinLock lock;  // D0
};

// src: reasoned name. A functor holding the object.
struct LockedFlagReader_d0_c8 {
    LockedFlagOwner_d0_c8* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Reads the owner's flag under its lock.
bool lambda_f9bdea5a_op_call(LockedFlagReader_d0_c8* reader)
{
    LockedFlagOwner_d0_c8* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    return owner->flag;
}
}   // namespace f4m_140a675f0

// @f4 0x140a676b0
// <lambda_e1192457b1dfb72cbbede24aeed85ccc>::operator()   hudnotificationsmodel.cpp:184
namespace f4m_140a676c0 {
// lambda_e1192457_op_call: a closure's test: true when its cached flag is set and nsHUDNotifications_IsQuestNotification accepts the target's part at
// +0x30 of the object at +0x98. The flag is worked out once, as "the cached count is above 0", and the count is read
// once from its owner (+0xa8). The closure, the caches and the target are private stand-ins in own words.

// A value that is filled in on first use (built in place, like an optional).
template <class T>
struct Cached
{
    void Emplace(const T& newValue)
    {
        new (&value) T(newValue);
        known = true;
    }

    void Assign(const T& newValue)
    {
        if (known)
            value = newValue;
        else
            Emplace(newValue);
    }

    T value;
    bool known;
};

struct CountOwner
{
    uint8_t unknown000[0xa8];
    uint32_t count;
};

struct CachedCount : Cached<uint32_t>
{
    uint32_t Get()
    {
        if (!known)
            Emplace(owner->count);
        return value;
    }

    CountOwner* owner;
};

struct CachedFlag : Cached<bool>
{
    bool Get()
    {
        if (!known)
            Assign(source->Get() > 0);
        return value;
    }

    CachedCount* source;
};

struct TargetPart
{
    uint8_t unknown000[0x8];
};

bool nsHUDNotifications_IsQuestNotification(TargetPart* part);

struct PartOwner
{
    uint8_t unknown000[0x30];
    TargetPart part;
};

struct TargetHolder
{
    uint8_t unknown000[0x98];
    PartOwner* owner;
};

struct FlagTest
{
    bool lambda_e1192457_op_call();

    CachedFlag* flag;
    TargetHolder* target;
};

bool FlagTest::lambda_e1192457_op_call()
{
    return flag->Get() && nsHUDNotifications_IsQuestNotification(&target->owner->part);
}
}   // namespace f4m_140a676c0

// @f4 0x140a67750
// <lambda_5a4d9b6998c55d50b8bbb597146f5757>::operator()   hudnotificationsmodel.cpp:185
namespace f4m_140a67760 {
// HUDNotificationsModel data used by the cached notification count.  // src: PDB 1.10.155
struct NotificationModel
{
    unsigned __int64 unk00, unk08, unk10, unk18;
    unsigned __int64 unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58;
    unsigned __int64 unk60, unk68, unk70, unk78;
    unsigned __int64 unk80, unk88, unk90, unk98;
    unsigned __int64 unkA0;
    unsigned int notificationCount; // +0xa8
};

// The cached flag is published after its value, so a reader that sees the
// flag set always sees the new value.  // src: PDB 1.10.155
union ValueFlag
{
    bool hasValue;
    volatile bool published;
};

// BSTOptional<unsigned int> with the lambda that computes the count.  // src: PDB 1.10.155
struct NotificationCountCache
{
    unsigned int count;            // AlignedBuffer._Val, +0
    ValueFlag flag;                // hasValue, +4
    NotificationModel* model;      // Functor.__this, +8
};

// BSTOptional<bool> with the lambda that consumes the count.  // src: PDB 1.10.155
struct HasNotificationsCache
{
    bool hasNotifications;         // AlignedBuffer._Val, +0
    bool hasValue;                 // +1
    NotificationCountCache* countCache; // Functor.numNotifications, +8
};

struct NotificationOwner // HUDNotificationsModel  // src: PDB 1.10.155
{
    char pad[0x98];
    const char* objectiveName; // +0x98
};

// capture object of <lambda_5a4d9b6998c55d50b8bbb597146f5757>  // src: PDB 1.10.155
struct NotificationLambda
{
    HasNotificationsCache* hasNotifications;
    NotificationOwner* owner; // __this
};

bool nsHUDNotifications_IsObjectiveNotification(const char* name); // nsHUDNotifications::IsObjectiveNotification  // src: PDB 1.10.155

// <lambda_5a4d9b6998c55d50b8bbb597146f5757>::operator()  // src: PDB 1.10.155
bool lambda_5a4d9b69_op_call(NotificationLambda* ctx)
{
    HasNotificationsCache* state = ctx->hasNotifications;
    if (state->hasValue == 0)
    {
        NotificationCountCache* cache = state->countCache;
        if (cache->flag.hasValue == 0)
        {
            cache->count = cache->model->notificationCount;
            cache->flag.published = true;
        }
        bool wasUnchecked = state->hasValue == 0;
        state->hasNotifications = cache->count > 0;
        if (wasUnchecked)
            state->hasValue = true;
    }
    return state->hasNotifications && nsHUDNotifications_IsObjectiveNotification(ctx->owner->objectiveName + 0x30);
}
}   // namespace f4m_140a67760

// @f4 0x140a677f0
// <lambda_b38698cca22570e7bfbdf721b21db120>::operator()   hudnotificationsmodel.cpp:186
namespace f4m_140a67800 {
// lambda_b38698cc_op_call: a closure's test: true when its cached flag is set and nsHUDNotifications_IsLocationDiscoveredNotification accepts the target's part at
// +0x30 of the object at +0x98. The flag is worked out once, as "the cached count is above 0", and the count is read
// once from its owner (+0xa8). The closure, the caches and the target are private stand-ins in own words.

// A value that is filled in on first use (built in place, like an optional).
template <class T>
struct Cached
{
    void Emplace(const T& newValue)
    {
        new (&value) T(newValue);
        known = true;
    }

    void Assign(const T& newValue)
    {
        if (known)
            value = newValue;
        else
            Emplace(newValue);
    }

    T value;
    bool known;
};

struct CountOwner
{
    uint8_t unknown000[0xa8];
    uint32_t count;
};

struct CachedCount : Cached<uint32_t>
{
    uint32_t Get()
    {
        if (!known)
            Emplace(owner->count);
        return value;
    }

    CountOwner* owner;
};

struct CachedFlag : Cached<bool>
{
    bool Get()
    {
        if (!known)
            Assign(source->Get() > 0);
        return value;
    }

    CachedCount* source;
};

struct TargetPart
{
    uint8_t unknown000[0x8];
};

bool nsHUDNotifications_IsLocationDiscoveredNotification(TargetPart* part);

struct PartOwner
{
    uint8_t unknown000[0x30];
    TargetPart part;
};

struct TargetHolder
{
    uint8_t unknown000[0x98];
    PartOwner* owner;
};

struct FlagTest
{
    bool lambda_b38698cc_op_call();

    CachedFlag* flag;
    TargetHolder* target;
};

bool FlagTest::lambda_b38698cc_op_call()
{
    return flag->Get() && nsHUDNotifications_IsLocationDiscoveredNotification(&target->owner->part);
}
}   // namespace f4m_140a67800

// @f4 0x140a67890
// <lambda_8228188a208cfa56238c454f2b1538a0>::operator()   hudnotificationsmodel.cpp:188
namespace f4m_140a678a0 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

unsigned char lambda_f9bdea5a_op_call(void*);
unsigned char lambda_e1192457_op_call(void*);

unsigned char lambda_8228188a_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = lambda_f9bdea5a_op_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r1 = lambda_e1192457_op_call(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (v1->u0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140a678a0

// @f4 0x140a67930
// <lambda_3d999affbd9235e74a929e678753b667>::operator()   hudnotificationsmodel.cpp:194
namespace f4m_140a67940 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object2* m0;
    Object5* m8;
    Object7* m10;
    Object9* m18;
};

struct Object2
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object3* m8;
};

struct Object3
{
    unsigned int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0xa8];
    int ma8;
};

struct Object5
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object6* m8;
};

struct Object6
{
    uint8_t pad0[0x1bc];
    unsigned char m1bc;
};

struct Object7
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object8* m8;
};

struct Object8
{
    uint8_t pad0[0x34];
    unsigned char m34;
};

struct Object9
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    unsigned char m8;
};

unsigned char lambda_8228188a_op_call(void*);

bool lambda_3d999aff_op_call(Object* apArg1)
{
    Object2* p0 = apArg1->m0;
    if (p0->m1 == 0)
    {
        Object3* p08 = p0->m8;
        if (p08->m4 == 0)
        {
            (&p08->m0)[0] = p08->m8->ma8;
            p08->m4 = 1;
        }
        p0->m0 = (p08->m0 > 0);
        if (p0->m1 == 0)
        {
            p0->m1 = 1;
        }
    }
    if (p0->m0 != 0)
    {
        Object5* p8 = apArg1->m8;
        if (p8->m1 == 0)
        {
            (&p8->m0)[0] = p8->m8->m1bc;
            p8->m1 = 1;
        }
        if (p8->m0 == 0)
        {
            Object7* p10 = apArg1->m10;
            if (p10->m1 == 0)
            {
                (&p10->m0)[0] = p10->m8->m34;
                p10->m1 = 1;
            }
            if (p10->m0 != 0)
            {
                Object9* p18 = apArg1->m18;
                if (p18->m1 == 0)
                {
                    p18->m0 = lambda_8228188a_op_call(&p18->m8);
                    if (p18->m1 == 0)
                    {
                        p18->m1 = 1;
                    }
                }
                if (p18->m0 == 0)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_140a67940

// @f4 0x140a67a10
// <lambda_7e4df549f1fe3a668cbc69fb44eb09da>::operator()   hudnotificationsmodel.cpp:206
namespace f4m_140a67a20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object4* m10; // +0x10
    Object5* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0xa8];
    int ma8; // +0xa8
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object6* m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x94];
    unsigned char m94; // +0x94
};

unsigned char HUDNotificationsModel_IsShowingXP(void*);
unsigned char lambda_a798ac73_op_call(void*);
unsigned char lambda_f9bdea5a_op_call(void*);

bool lambda_7e4df549_op_call(Object* apArg1)
{
    unsigned char result = HUDNotificationsModel_IsShowingXP(apArg1->m0);
    if (result == 0 && apArg1->m0->ma8 == 0)
    {
        Object3* value4 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value2 = apArg1->m8;
            unsigned char result2 = lambda_f9bdea5a_op_call(&apArg1->m8->m8);
            value2->m0 = result2;
            if (value2->m1 == 0)
            {
                value2->m1 = 1;
            }
            value4 = value2;
        }
        void* value12 = value4;
        if (value4->m0 == 0)
        {
            Object4* value7 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object4* value5 = apArg1->m10;
                unsigned char result3 = lambda_a798ac73_op_call(&apArg1->m10->m8);
                value5->m0 = result3;
                if (value5->m1 == 0)
                {
                    value5->m1 = 1;
                }
                value7 = value5;
            }
            if (value7->m0 == 0)
            {
                Object5* value11 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object5* value8 = apArg1->m18;
                    apArg1->m18->m0 = apArg1->m18->m8->m94;
                    value8->m1 = 1;
                    value11 = value8;
                }
                if (value11->m0 != 0)
                {
                    return true;
                }
            }
            value12 = value7;
        }
    }
    return false;
}
}   // namespace f4m_140a67a20

// @f4 0x140a67af0
// <lambda_f971ccf48fa92093fe0ceb6d282636a7>::operator()   hudnotificationsmodel.cpp:509
namespace f4m_140a67b00 {
struct TESQuest;

// BSTOptional<XPChangeData> payload: the optional's storage plus its flag.  src: PDB 1.10.155
struct XPChangeOptional {
    unsigned char buffer[16]; // std::_Align_type<double,16> AlignedBuffer
    bool hasValue;            // +0x10
};

// A HUD notification as it is queued.  src: PDB 1.10.155
struct HUDNotificationEvent {
    void* MessageType;               // +0x00  BSFixedString
    void* MessageTitle;              // +0x08  BSFixedStringCS
    TESQuest* pQuest;                // +0x10
    void* pObjective;                // +0x18  BGSQuestObjective
    const void* pMarkerData;         // +0x20  MapMarkerData
    XPChangeOptional XPChange;       // +0x28
    bool SuppressNotification;       // +0x38
};

// BSTArray<nsHUDTypes::ObjectiveData, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct ObjectiveArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// nsHUDTypes::NotificationInfo, fields this function touches.  src: PDB 1.10.155
struct NotificationInfo {
    void* Title;                 // +0x00  BSFixedStringCS
    void* Prefix;                // +0x08  BSFixedStringCS
    void* strSoundName;          // +0x10  BSFixedString
    ObjectiveArray ObjectivesA;  // +0x18
    void* MessageType;           // +0x30  BSFixedString
    TESQuest* pQuest;            // +0x38
};

// Capture of HUDNotificationsModel::ProcessEvent's notification lambda.  src: PDB 1.10.155
struct NotificationCapture {
    void* model;                        // +0x00  HUDNotificationsModel
    const HUDNotificationEvent* arEvent; // +0x08
    bool* addToExisting;                 // +0x10
};

HUDNotificationEvent* HUDNotificationEvent_ctor(HUDNotificationEvent* pEvent, const HUDNotificationEvent* pSource);
void BSTArray_Add(ObjectiveArray* pObjectives, HUDNotificationEvent* pEvent);

// HUDNotificationsModel::ProcessEvent::<lambda_f971...>::operator()  // src: PDB 1.10.155
bool lambda_f971ccf4_op_call(NotificationCapture* self, NotificationInfo* pInfo)
{
    const HUDNotificationEvent* pEvent = self->arEvent;
    if (pInfo->pQuest == pEvent->pQuest) {
        HUDNotificationEvent copy;
        HUDNotificationEvent* pCopy = HUDNotificationEvent_ctor(&copy, pEvent);
        BSTArray_Add(&pInfo->ObjectivesA, pCopy);
        *self->addToExisting = true;
    }
    return *self->addToExisting == false;
}
}   // namespace f4m_140a67b00

// @f4 0x140a67b60
// <lambda_e17b909704099f739ffca5b054bd384e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a67b70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e17b9097_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a67b70

// @f4 0x140a67be0
// <lambda_3f1edebeec39f2ac67874eb62c5e1d80>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a67bf0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3f1edebe_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a67bf0

// @f4 0x140a67c70
// <lambda_308d7cf7465858f9273cd524c4bc250a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a67c80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_308d7cf7_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a67c80

// @f4 0x140a67cc0
// <lambda_308d7cf7465858f9273cd524c4bc250a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a67cd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_308d7cf7(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a67cd0

// @f4 0x140a67d40
// <lambda_58f7649ec340d1741915bccfc2e1a502>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a67d50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_58f7649e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a67d50

// @f4 0x140a67d60
// <lambda_58f7649ec340d1741915bccfc2e1a502>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a67d70 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_58f7649e(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a67d70

// @f4 0x140a67f50
// BSTObjectArena<ExperienceModelData,BSTObjectArenaHeapAlloc,32>::Add<XPChangeData>   bstobjectarena.h:195
namespace f4m_140a67f60 {
// Arena-backed entry list.  src: reasoned from BSTObjectArena_Reserve (bump allocator,
// count at +0x30) and ExperienceModelData_ctor (fills a 0x28-byte entry).
struct EntryArena {
    void* block00;
    void* block08;
    void* block10;
    void* block18;
    void* block20;
    void* block28;
    uint32_t count;
};

struct EntryData;

void* BSTObjectArena_Reserve(EntryArena* arena);
void ExperienceModelData_ctor(void* entry, const EntryData* data);

int BSTObjectArena_Add(EntryArena* arena, const EntryData* data)
{
    void* entry = BSTObjectArena_Reserve(arena);
    if (entry)
        ExperienceModelData_ctor(entry, data);
    return arena->count - 1;
}
}   // namespace f4m_140a67f60

// @f4 0x140a67f90
// ConditionalClearValue<BSTValueEventSource<HUDTutorialTextEvent> >   bstoptional.h:106
namespace f4m_140a67fa0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140a67fa0
{
    explicit BSAutoLock_140a67fa0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_140a67fa0() throw()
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

class Obj_140a67fa0
{
public:
    bool ConditionalClearValue_f(uint32_t useLock);
    void BSTValueEventSource_ClearValue() throw();

    void* vtable;           // 0x00
    char pad08[8];
    uint8_t ready;          // 0x10
    char pad11[7];
    BSSpinLock lock;        // 0x18
};

bool Obj_140a67fa0::ConditionalClearValue_f(uint32_t useLock)
{
    if (useLock) {
        uint8_t isReady;
        {
            BSAutoLock_140a67fa0 guard(&lock);
            isReady = ready;
        }
        if (!isReady)
            return false;
    }
    BSTValueEventSource_ClearValue();
    return true;
}
}   // namespace f4m_140a67fa0

// @f4 0x140a684b0
// BSTArray<nsHUDTypes::ObjectiveData,BSTArrayHeapAllocator>::ConstructItems<HUDNotificationEvent>   bstarray.inl:1352
namespace f4m_140a684c0 {
class BSFixedString;
class BSFixedStringCS;
extern void BSFixedString_dtor(BSFixedString*) throw();
extern void BSFixedStringCS_dtor(BSFixedStringCS*) throw();

class BSFixedString {
    const void* entry;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};
class BSFixedStringCS {
    const void* entry;
public:
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

struct XPChangeData {
    unsigned changeData[4];
};

template<class T> struct BSTOptional {
    T value;
    bool engaged;
    ~BSTOptional() {
        if (engaged) {
            value.~T();
            engaged = false;
        }
    }
};

class TESQuest;
class BGSQuestObjective;
struct MapMarkerData;
struct HUDNotificationEvent {
    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};

namespace nsHUDTypes {
    class ObjectiveData {
        unsigned char objectiveState[16];
    };
}

extern nsHUDTypes::ObjectiveData* nsHUDTypes_ObjectiveData_ctor(nsHUDTypes::ObjectiveData*, const HUDNotificationEvent&) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<>
template<>
// src: PC_PDB_2019 0x140a684c0
void BSTArray<nsHUDTypes::ObjectiveData, BSTArrayHeapAllocator>::ConstructItems<HUDNotificationEvent>(
    unsigned aiStartIndex, unsigned aiCount, HUDNotificationEvent aP0)
{
    nsHUDTypes::ObjectiveData* next = static_cast<nsHUDTypes::ObjectiveData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        if (next)
            nsHUDTypes_ObjectiveData_ctor(next, aP0);
}
}   // namespace f4m_140a684c0

// @f4 0x140a685e0
// Find<BSTEventSink<HUDNotificationEvent> *,ArrayEqualFunctor<BSTEventSink<HUDNotificationEvent> *,BSTEventSink<HUDNotificationEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDNotificationEvent> *>   bstarrayalg.h:197
namespace f4m_140a685f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a685f0

// @f4 0x140a68630
// Find<BSTEventSink<HUDNotificationEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDNotificationEvent> *>   bstarrayalg.h:220
namespace f4m_140a68640 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68640

// @f4 0x140a68680
// Find<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTEventSink<BSTValueRequestEvent<CanDisplayN   bstarrayalg.h:197
namespace f4m_140a68690 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68690

// @f4 0x140a686d0
// Find<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *>   bstarrayalg.h:220
namespace f4m_140a686e0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a686e0

// @f4 0x140a68720
// Find<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDNotifi   bstarrayalg.h:197
namespace f4m_140a68730 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68730

// @f4 0x140a68770
// Find<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *>   bstarrayalg.h:220
namespace f4m_140a68780 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68780

// @f4 0x140a687c0
// Find<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDObjectiveDis   bstarrayalg.h:197
namespace f4m_140a687d0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_7(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a687d0

// @f4 0x140a68810
// Find<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *>   bstarrayalg.h:220
namespace f4m_140a68820 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_8(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68820

// @f4 0x140a68860
// Find<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> >   bstarrayalg.h:197
namespace f4m_140a68870 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_9(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68870

// @f4 0x140a688b0
// Find<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *>   bstarrayalg.h:220
namespace f4m_140a688c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_10(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a688c0

// @f4 0x140a68900
// Find<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTEventSink<BSTValueRequestEvent<ShowingExperienceEv   bstarrayalg.h:197
namespace f4m_140a68910 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_11(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68910

// @f4 0x140a68950
// Find<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *>   bstarrayalg.h:220
namespace f4m_140a68960 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_12(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68960

// @f4 0x140a689a0
// Find<BSTEventSink<CanDisplayNextHUDObjective> *,ArrayEqualFunctor<BSTEventSink<CanDisplayNextHUDObjective> *,BSTEventSink<CanDisplayNextHUDObjective> *>,BSTArrayHeapAllocator,BSTEventSink<CanDisplayNe   bstarrayalg.h:197
namespace f4m_140a689b0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_13(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a689b0

// @f4 0x140a689f0
// Find<BSTEventSink<CanDisplayNextHUDObjective> *,BSTArrayHeapAllocator,BSTEventSink<CanDisplayNextHUDObjective> *>   bstarrayalg.h:220
namespace f4m_140a68a00 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_14(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68a00

// @f4 0x140a68a40
// Find<BSTEventSink<HUDExperienceUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<HUDExperienceUpdateEvent> *,BSTEventSink<HUDExperienceUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDExperienceUpdat   bstarrayalg.h:197
namespace f4m_140a68a50 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_15(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68a50

// @f4 0x140a68a90
// Find<BSTEventSink<HUDExperienceUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDExperienceUpdateEvent> *>   bstarrayalg.h:220
namespace f4m_140a68aa0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_16(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68aa0

// @f4 0x140a68ae0
// Find<BSTEventSink<HUDNotificationDisplayEvent> *,ArrayEqualFunctor<BSTEventSink<HUDNotificationDisplayEvent> *,BSTEventSink<HUDNotificationDisplayEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDNotifi   bstarrayalg.h:197
namespace f4m_140a68af0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_17(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68af0

// @f4 0x140a68b30
// Find<BSTEventSink<HUDNotificationDisplayEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDNotificationDisplayEvent> *>   bstarrayalg.h:220
namespace f4m_140a68b40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_18(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68b40

// @f4 0x140a68b80
// Find<BSTEventSink<HUDObjectiveDisplayEvent> *,ArrayEqualFunctor<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTEventSink<HUDObjectiveDisplayEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDObjectiveDispla   bstarrayalg.h:197
namespace f4m_140a68b90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_19(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68b90

// @f4 0x140a68bd0
// Find<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDObjectiveDisplayEvent> *>   bstarrayalg.h:220
namespace f4m_140a68be0 {
struct PointerArray140a68be0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name (index of the first element equal to item, or -1)
int PointerArray140a68be0_Find(PointerArray140a68be0* array, void* const& item)
{
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == item)
            index = i;
    }
    return index;
}
}   // namespace f4m_140a68be0

// @f4 0x140a68c20
// Find<BSTEventSink<HUDTutorialTextEvent> *,ArrayEqualFunctor<BSTEventSink<HUDTutorialTextEvent> *,BSTEventSink<HUDTutorialTextEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDTutorialTextEvent> *>   bstarrayalg.h:197
namespace f4m_140a68c30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_20(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68c30

// @f4 0x140a68c70
// Find<BSTEventSink<HUDTutorialTextEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDTutorialTextEvent> *>   bstarrayalg.h:220
namespace f4m_140a68c80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_21(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68c80

// @f4 0x140a68cc0
// Find<BSTEventSink<ShowingExperienceEvent> *,ArrayEqualFunctor<BSTEventSink<ShowingExperienceEvent> *,BSTEventSink<ShowingExperienceEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ShowingExperienceEvent>    bstarrayalg.h:197
namespace f4m_140a68cd0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_22(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68cd0

// @f4 0x140a68d10
// Find<BSTEventSink<ShowingExperienceEvent> *,BSTArrayHeapAllocator,BSTEventSink<ShowingExperienceEvent> *>   bstarrayalg.h:220
namespace f4m_140a68d20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_23(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a68d20

// @f4 0x140a68d60
// BSTArray<nsHUDTypes::NotificationInfo,BSTArrayHeapAllocator>::ForEachReverse<<lambda_f971ccf48fa92093fe0ceb6d282636a7> >   bstarray.h:724
namespace f4m_140a68d70 {
// addr: 0x140a68d70
// src: public symbol name, PC_PDB_2019 0x140a68d70
// BSTArray<NotificationInfo>::ForEachReverse with a functor that appends a copy of an event to the matching entry.

struct Event_140a68d70
{
    unsigned char data[0x40];
};

struct Info_140a68d70
{
    unsigned char pad00[0x18];
    unsigned char events[0x20];
    unsigned long long handle;
    unsigned char pad40[0x30];
};

struct Array_140a68d70
{
    Info_140a68d70* data;
    unsigned int cap;
    unsigned int pad;
    unsigned int size;
};

struct EventData_140a68d70
{
    unsigned char pad00[0x10];
    unsigned long long handle;
};

struct Functor_140a68d70
{
    void* field00;
    EventData_140a68d70* event;
    bool* found;
};

Event_140a68d70* HUDNotificationEvent_ctor(Event_140a68d70* apDest, const void* apSrc);
void BSTArray_Add(void* apArray, Event_140a68d70* apItem);

int BSTArray_ForEachReverse(Array_140a68d70* apThis, Functor_140a68d70& arFunctor)
{
    int result = 1;
    for (int i = (int)apThis->size - 1; i >= 0; --i)
    {
        if (result != 1)
        {
            break;
        }
        Info_140a68d70& info = apThis->data[i];
        if (info.handle == arFunctor.event->handle)
        {
            Event_140a68d70 copy;
            BSTArray_Add(info.events, HUDNotificationEvent_ctor(&copy, arFunctor.event));
            *arFunctor.found = true;
        }
        result = (*arFunctor.found == false);
    }
    return result;
}
}   // namespace f4m_140a68d70

// @f4 0x140a68e00
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDNotificationEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a68e10 {
// Creates the shared instance on first use from the given argument.
// src: reasoned name unknown; kept as the placeholder.

extern void* DAT_145a64bf0;       // the instance
extern uint8_t DAT_145a64cc0[];   // its storage

void* BSTGlobalEvent_EventSource_ctor(void* storage, void* argument);

void BSTSingletonSDM_InitSDM(void* argument)
{
    if (!DAT_145a64bf0)
        DAT_145a64bf0 = BSTGlobalEvent_EventSource_ctor(DAT_145a64cc0, argument);
}
}   // namespace f4m_140a68e10

// @f4 0x140a68e30
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a68e40 {
extern unsigned char DAT_145a64f60[];
extern void* DAT_145a64c20;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_145a64c20 == 0)
    {
        DAT_145a64c20 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a64f60, apArg1);
    }
}
}   // namespace f4m_140a68e40

// @f4 0x140a68e60
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a68e70 {
extern unsigned char DAT_145a64e10[];
extern void* DAT_145a64c08;
void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);

void BSTSingletonSDM_InitSDM_3(void* apArg1)
{
    if (DAT_145a64c08 == 0)
    {
        DAT_145a64c08 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a64e10, apArg1);
    }
}
}   // namespace f4m_140a68e70

// @f4 0x140a68e90
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a68ea0 {
extern unsigned char DAT_145a64da0[];
extern void* DAT_145a64c00;
void* BSTGlobalEvent_EventSource_ctor_4(void*, void*);

void BSTSingletonSDM_InitSDM_4(void* apArg1)
{
    if (DAT_145a64c00 == 0)
    {
        DAT_145a64c00 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a64da0, apArg1);
    }
}
}   // namespace f4m_140a68ea0

// @f4 0x140a68ec0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a68ed0 {
extern unsigned char DAT_145a64d30[];
extern void* DAT_145a64bf8;
void* BSTGlobalEvent_EventSource_ctor_5(void*, void*);

void BSTSingletonSDM_InitSDM_5(void* apArg1)
{
    if (DAT_145a64bf8 == 0)
    {
        DAT_145a64bf8 = BSTGlobalEvent_EventSource_ctor_5(DAT_145a64d30, apArg1);
    }
}
}   // namespace f4m_140a68ed0

// @f4 0x140a68ef0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a68f00 {
extern unsigned char DAT_145a64e80[];
extern void* DAT_145a64c10;
void* BSTGlobalEvent_EventSource_ctor_6(void*, void*);

void BSTSingletonSDM_InitSDM_6(void* apArg1)
{
    if (DAT_145a64c10 == 0)
    {
        DAT_145a64c10 = BSTGlobalEvent_EventSource_ctor_6(DAT_145a64e80, apArg1);
    }
}
}   // namespace f4m_140a68f00

// @f4 0x140a68f20
// BSTSingletonSDM<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a68f30 {
extern unsigned char DAT_145a64ef0[];
extern void* DAT_145a64c18;
void* BSTGlobalEvent_EventSource_ctor_7(void*, void*);

void BSTSingletonSDM_InitSDM_7(void* apArg1)
{
    if (DAT_145a64c18 == 0)
    {
        DAT_145a64c18 = BSTGlobalEvent_EventSource_ctor_7(DAT_145a64ef0, apArg1);
    }
}
}   // namespace f4m_140a68f30

// @f4 0x140a68f50
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a68f60 {
extern unsigned char DAT_145a64c50[];
extern void* DAT_145a64be8;
void* BSTGlobalEvent_EventSource_ctor_8(void*, void*);

void BSTSingletonSDM_InitSDM_8(void* apArg1)
{
    if (DAT_145a64be8 == 0)
    {
        DAT_145a64be8 = BSTGlobalEvent_EventSource_ctor_8(DAT_145a64c50, apArg1);
    }
}
}   // namespace f4m_140a68f60

// @f4 0x140a68f80
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a68f90 {
extern unsigned char DAT_145a650b0[];
extern void* DAT_145a64c38;
void* BSTGlobalEvent_EventSource_ctor_9(void*, void*);

void BSTSingletonSDM_InitSDM_9(void* apArg1)
{
    if (DAT_145a64c38 == 0)
    {
        DAT_145a64c38 = BSTGlobalEvent_EventSource_ctor_9(DAT_145a650b0, apArg1);
    }
}
}   // namespace f4m_140a68f90

// @f4 0x140a68fb0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a68fc0 {
extern unsigned char DAT_145a65040[];
extern void* DAT_145a64c30;
void* BSTGlobalEvent_EventSource_ctor_10(void*, void*);

void BSTSingletonSDM_InitSDM_10(void* apArg1)
{
    if (DAT_145a64c30 == 0)
    {
        DAT_145a64c30 = BSTGlobalEvent_EventSource_ctor_10(DAT_145a65040, apArg1);
    }
}
}   // namespace f4m_140a68fc0

// @f4 0x140a68fe0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a68ff0 {
extern unsigned char DAT_145a64fd0[];
extern void* DAT_145a64c28;
void* BSTGlobalEvent_EventSource_ctor_11(void*, void*);

void BSTSingletonSDM_InitSDM_11(void* apArg1)
{
    if (DAT_145a64c28 == 0)
    {
        DAT_145a64c28 = BSTGlobalEvent_EventSource_ctor_11(DAT_145a64fd0, apArg1);
    }
}
}   // namespace f4m_140a68ff0

// @f4 0x140a69010
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingExperienceEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a69020 {
extern unsigned char DAT_145a65120[];
extern void* DAT_145a64c40;
void* BSTGlobalEvent_EventSource_ctor_12(void*, void*);

void BSTSingletonSDM_InitSDM_12(void* apArg1)
{
    if (DAT_145a64c40 == 0)
    {
        DAT_145a64c40 = BSTGlobalEvent_EventSource_ctor_12(DAT_145a65120, apArg1);
    }
}
}   // namespace f4m_140a69020

// @f4 0x140a69040
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDNotificationEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDNotificationEvent> > > >::InitSDM<BSTGlobalEvent::KillSD   bstsingleton.h:111
namespace f4m_140a69050 {
extern unsigned char DAT_145a64cc0[];
extern void* DAT_145a64bf0;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a64bf0 == 0)
    {
        DAT_145a64bf0 = BSTGlobalEvent_EventSource_ctor(DAT_145a64cc0, apArg1);
    }
}
}   // namespace f4m_140a69050

// @f4 0x140a69070
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDispla   bstsingleton.h:111
namespace f4m_140a69080 {
extern void* DAT_145a64c20;
extern char DAT_145a64f60;

void* BSTGlobalEvent_EventSource_ctor_2(void* owner, void* arg);

void BSTSingletonSDMBase_InitSDM_2(void* arg)
{
    if (DAT_145a64c20 == NULL) {
        DAT_145a64c20 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a64f60, arg);
    }
}
}   // namespace f4m_140a69080

// @f4 0x140a690a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotif   bstsingleton.h:111
namespace f4m_140a690b0 {
extern unsigned char DAT_145a64e10[];
extern void* DAT_145a64c08;
void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);

void BSTSingletonSDMBase_InitSDM_3(void* apArg1)
{
    if (DAT_145a64c08 == 0)
    {
        DAT_145a64c08 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a64e10, apArg1);
    }
}
}   // namespace f4m_140a690b0

// @f4 0x140a690d0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiv   bstsingleton.h:111
namespace f4m_140a690e0 {
extern unsigned char DAT_145a64da0[];
extern void* DAT_145a64c00;
void* BSTGlobalEvent_EventSource_ctor_4(void*, void*);

void BSTSingletonSDMBase_InitSDM_4(void* apArg1)
{
    if (DAT_145a64c00 == 0)
    {
        DAT_145a64c00 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a64da0, apArg1);
    }
}
}   // namespace f4m_140a690e0

// @f4 0x140a69100
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialText   bstsingleton.h:111
namespace f4m_140a69110 {
extern unsigned char DAT_145a64d30[];
extern void* DAT_145a64bf8;
void* BSTGlobalEvent_EventSource_ctor_5(void*, void*);

void BSTSingletonSDMBase_InitSDM_5(void* apArg1)
{
    if (DAT_145a64bf8 == 0)
    {
        DAT_145a64bf8 = BSTGlobalEvent_EventSource_ctor_5(DAT_145a64d30, apArg1);
    }
}
}   // namespace f4m_140a69110

// @f4 0x140a69130
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperi   bstsingleton.h:111
namespace f4m_140a69140 {
extern unsigned char DAT_145a64e80[];
extern void* DAT_145a64c10;
void* BSTGlobalEvent_EventSource_ctor_6(void*, void*);

void BSTSingletonSDMBase_InitSDM_6(void* apArg1)
{
    if (DAT_145a64c10 == 0)
    {
        DAT_145a64c10 = BSTGlobalEvent_EventSource_ctor_6(DAT_145a64e80, apArg1);
    }
}
}   // namespace f4m_140a69140

// @f4 0x140a69160
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective> > > >::InitSDM<BSTGlobalE   bstsingleton.h:111
namespace f4m_140a69170 {
extern unsigned char DAT_145a64ef0[];
extern void* DAT_145a64c18;
void* BSTGlobalEvent_EventSource_ctor_7(void*, void*);

void BSTSingletonSDMBase_InitSDM_7(void* apArg1)
{
    if (DAT_145a64c18 == 0)
    {
        DAT_145a64c18 = BSTGlobalEvent_EventSource_ctor_7(DAT_145a64ef0, apArg1);
    }
}
}   // namespace f4m_140a69170

// @f4 0x140a69190
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent> > > >::InitSDM<BSTGlobalEvent   bstsingleton.h:111
namespace f4m_140a691a0 {
extern unsigned char DAT_145a64c50[];
extern void* DAT_145a64be8;
void* BSTGlobalEvent_EventSource_ctor_8(void*, void*);

void BSTSingletonSDMBase_InitSDM_8(void* apArg1)
{
    if (DAT_145a64be8 == 0)
    {
        DAT_145a64be8 = BSTGlobalEvent_EventSource_ctor_8(DAT_145a64c50, apArg1);
    }
}
}   // namespace f4m_140a691a0

// @f4 0x140a691c0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent> > > >::InitSDM<BSTGloba   bstsingleton.h:111
namespace f4m_140a691d0 {
extern unsigned char DAT_145a650b0[];
extern void* DAT_145a64c38;
void* BSTGlobalEvent_EventSource_ctor_9(void*, void*);

void BSTSingletonSDMBase_InitSDM_9(void* apArg1)
{
    if (DAT_145a64c38 == 0)
    {
        DAT_145a64c38 = BSTGlobalEvent_EventSource_ctor_9(DAT_145a650b0, apArg1);
    }
}
}   // namespace f4m_140a691d0

// @f4 0x140a691f0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent> > > >::InitSDM<BSTGlobalEvent   bstsingleton.h:111
namespace f4m_140a69200 {
extern unsigned char DAT_145a65040[];
extern void* DAT_145a64c30;
void* BSTGlobalEvent_EventSource_ctor_10(void*, void*);

void BSTSingletonSDMBase_InitSDM_10(void* apArg1)
{
    if (DAT_145a64c30 == 0)
    {
        DAT_145a64c30 = BSTGlobalEvent_EventSource_ctor_10(DAT_145a65040, apArg1);
    }
}
}   // namespace f4m_140a69200

// @f4 0x140a69220
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDTutorialTextEvent> > > >::InitSDM<BSTGlobalEvent::KillSD   bstsingleton.h:111
namespace f4m_140a69230 {
extern unsigned char DAT_145a64fd0[];
extern void* DAT_145a64c28;
void* BSTGlobalEvent_EventSource_ctor_11(void*, void*);

void BSTSingletonSDMBase_InitSDM_11(void* apArg1)
{
    if (DAT_145a64c28 == 0)
    {
        DAT_145a64c28 = BSTGlobalEvent_EventSource_ctor_11(DAT_145a64fd0, apArg1);
    }
}
}   // namespace f4m_140a69230

// @f4 0x140a69250
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingExperienceEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingExperienceEvent> > > >::InitSDM<BSTGlobalEvent::Ki   bstsingleton.h:111
namespace f4m_140a69260 {
extern unsigned char DAT_145a65120[];
extern void* DAT_145a64c40;
void* BSTGlobalEvent_EventSource_ctor_12(void*, void*);

void BSTSingletonSDMBase_InitSDM_12(void* apArg1)
{
    if (DAT_145a64c40 == 0)
    {
        DAT_145a64c40 = BSTGlobalEvent_EventSource_ctor_12(DAT_145a65120, apArg1);
    }
}
}   // namespace f4m_140a69260

// @f4 0x140a69280
// IsInArray<BSTEventSink<HUDNotificationEvent> *,ArrayEqualFunctor<BSTEventSink<HUDNotificationEvent> *,BSTEventSink<HUDNotificationEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDNotificationEvent> *>   bstarrayalg.h:305
namespace f4m_140a69290 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_f(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69290

// @f4 0x140a692e0
// IsInArray<BSTEventSink<HUDNotificationEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDNotificationEvent> *>   bstarrayalg.h:310
namespace f4m_140a692f0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_2(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a692f0

// @f4 0x140a69340
// IsInArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTEventSink<BSTValueRequestEvent<CanDis   bstarrayalg.h:305
namespace f4m_140a69350 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_3(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69350

// @f4 0x140a693a0
// IsInArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *>   bstarrayalg.h:310
namespace f4m_140a693b0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_4(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a693b0

// @f4 0x140a69400
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDN   bstarrayalg.h:305
namespace f4m_140a69410 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_5(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69410

// @f4 0x140a69460
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *>   bstarrayalg.h:310
namespace f4m_140a69470 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_6(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69470

// @f4 0x140a694c0
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDObjecti   bstarrayalg.h:305
namespace f4m_140a694d0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_7(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a694d0

// @f4 0x140a69520
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *>   bstarrayalg.h:310
namespace f4m_140a69530 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_8(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69530

// @f4 0x140a69580
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEve   bstarrayalg.h:305
namespace f4m_140a69590 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_9(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69590

// @f4 0x140a695e0
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *>   bstarrayalg.h:310
namespace f4m_140a695f0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_10(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a695f0

// @f4 0x140a69640
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTEventSink<BSTValueRequestEvent<ShowingExperie   bstarrayalg.h:305
namespace f4m_140a69650 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_11(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69650

// @f4 0x140a696a0
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *>   bstarrayalg.h:310
namespace f4m_140a696b0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_12(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a696b0

// @f4 0x140a69700
// IsInArray<BSTEventSink<CanDisplayNextHUDObjective> *,ArrayEqualFunctor<BSTEventSink<CanDisplayNextHUDObjective> *,BSTEventSink<CanDisplayNextHUDObjective> *>,BSTArrayHeapAllocator,BSTEventSink<CanDisp   bstarrayalg.h:305
namespace f4m_140a69710 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_13(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69710

// @f4 0x140a69760
// IsInArray<BSTEventSink<CanDisplayNextHUDObjective> *,BSTArrayHeapAllocator,BSTEventSink<CanDisplayNextHUDObjective> *>   bstarrayalg.h:310
namespace f4m_140a69770 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_14(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69770

// @f4 0x140a697c0
// IsInArray<BSTEventSink<HUDExperienceUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<HUDExperienceUpdateEvent> *,BSTEventSink<HUDExperienceUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDExperience   bstarrayalg.h:305
namespace f4m_140a697d0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_15(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a697d0

// @f4 0x140a69820
// IsInArray<BSTEventSink<HUDExperienceUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDExperienceUpdateEvent> *>   bstarrayalg.h:310
namespace f4m_140a69830 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_16(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69830

// @f4 0x140a69880
// IsInArray<BSTEventSink<HUDNotificationDisplayEvent> *,ArrayEqualFunctor<BSTEventSink<HUDNotificationDisplayEvent> *,BSTEventSink<HUDNotificationDisplayEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDN   bstarrayalg.h:305
namespace f4m_140a69890 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_17(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69890

// @f4 0x140a698e0
// IsInArray<BSTEventSink<HUDNotificationDisplayEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDNotificationDisplayEvent> *>   bstarrayalg.h:310
namespace f4m_140a698f0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_18(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a698f0

// @f4 0x140a69940
// IsInArray<BSTEventSink<HUDObjectiveDisplayEvent> *,ArrayEqualFunctor<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTEventSink<HUDObjectiveDisplayEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDObjectiveD   bstarrayalg.h:305
namespace f4m_140a69950 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_19(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69950

// @f4 0x140a699a0
// IsInArray<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDObjectiveDisplayEvent> *>   bstarrayalg.h:310
namespace f4m_140a699b0 {
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

bool IsInArray_20(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_140a699b0

// @f4 0x140a69a00
// IsInArray<BSTEventSink<HUDTutorialTextEvent> *,ArrayEqualFunctor<BSTEventSink<HUDTutorialTextEvent> *,BSTEventSink<HUDTutorialTextEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDTutorialTextEvent> *>   bstarrayalg.h:305
namespace f4m_140a69a10 {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDTutorialTextEvent>*, BSTEventSink<HUDTutorialTextEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDTutorialTextEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDTutorialTextEvent* a, const BSTEventSinkHUDTutorialTextEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDTutorialTextEventPtrArray& array, BSTEventSinkHUDTutorialTextEvent*& key, BSTEventSinkHUDTutorialTextEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHUDTutorialTextEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a69a10

// @f4 0x140a69a60
// IsInArray<BSTEventSink<HUDTutorialTextEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDTutorialTextEvent> *>   bstarrayalg.h:310
namespace f4m_140a69a70 {
// A BSTArray of pointers: the heap block, then the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Whether the array holds the given pointer.
bool IsInArray_21(PointerArray* array, void* const& item)
{
    uint32_t index = 0xFFFFFFFF;
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140a69a70

// @f4 0x140a69ac0
// IsInArray<BSTEventSink<ShowingExperienceEvent> *,ArrayEqualFunctor<BSTEventSink<ShowingExperienceEvent> *,BSTEventSink<ShowingExperienceEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ShowingExperienceEv   bstarrayalg.h:305
namespace f4m_140a69ad0 {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingExperienceEvent>*, BSTEventSink<ShowingExperienceEvent>*>: tells whether two items are the same.
struct BSTEventSinkShowingExperienceEventEqualFunctor {
    bool operator()(const BSTEventSinkShowingExperienceEvent* a, const BSTEventSinkShowingExperienceEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingExperienceEventPtrArray& array, BSTEventSinkShowingExperienceEvent*& key, BSTEventSinkShowingExperienceEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkShowingExperienceEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a69ad0

// @f4 0x140a69b20
// IsInArray<BSTEventSink<ShowingExperienceEvent> *,BSTArrayHeapAllocator,BSTEventSink<ShowingExperienceEvent> *>   bstarrayalg.h:310
namespace f4m_140a69b30 {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingExperienceEventPtrArray& array, BSTEventSinkShowingExperienceEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingExperienceEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a69b30

// @f4 0x140a69b80
// BSTGlobalEvent::Notify<BSTValueRequestEvent<CanDisplayNextHUDObjective> >   bstglobalevent.h:86
namespace f4m_140a69b90 {
struct Manager140a69b90 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a69b90 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a69b90* DAT_145a64c20;
extern Source140a69b90* DAT_1458cec18;
extern char DAT_145a64f60[];
Manager140a69b90* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140a69b90* manager = DAT_145a64c20;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_2(DAT_145a64f60, DAT_1458cec18->data);
        DAT_145a64c20 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140a69b90

// @f4 0x140a69bd0
// BSTGlobalEvent::Notify<ExperienceMeterDisplayEvent>   bstglobalevent.h:86
namespace f4m_140a69be0 {
struct Event;

struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventRegistry
{
    void* dispatch;
    void* owner;
    EventSource source;
};

extern EventRegistry* DAT_145a61110;
extern EventRegistry* DAT_1458cec18;
extern EventRegistry DAT_145a61120;

EventRegistry* BSTGlobalEvent_EventSource_ctor_13(EventRegistry* storage, EventSource* parent);
void BSTEventSource_Notify_2(EventSource* source, Event* sink);

void BSTGlobalEvent_Notify_2(Event* sink)
{
    EventRegistry* registry = DAT_145a61110;
    if (!registry)
    {
        registry = BSTGlobalEvent_EventSource_ctor_13(&DAT_145a61120, &DAT_1458cec18->source);
        DAT_145a61110 = registry;
    }

    return BSTEventSource_Notify_2(&registry->source, sink);
}
}   // namespace f4m_140a69be0

// @f4 0x140a69c20
// BSTGlobalEvent::Notify<HUDNotificationDisplayEvent>   bstglobalevent.h:86
namespace f4m_140a69c30 {
struct Manager140a69c30 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a69c30 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a69c30* DAT_145a64c38;
extern Source140a69c30* DAT_1458cec18;
extern char DAT_145a650b0[];
Manager140a69c30* BSTGlobalEvent_EventSource_ctor_9(void* storage, void* source);
void BSTEventSource_Notify_3(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_3(void* item)
{
    Manager140a69c30* manager = DAT_145a64c38;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_9(DAT_145a650b0, DAT_1458cec18->data);
        DAT_145a64c38 = manager;
    }
    BSTEventSource_Notify_3(manager->items, item);
}
}   // namespace f4m_140a69c30

// @f4 0x140a69c70
// BSTGlobalEvent::Notify<HUDObjectiveDisplayEvent>   bstglobalevent.h:86
namespace f4m_140a69c80 {
struct Manager140a69c80 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a69c80 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a69c80* DAT_145a64c30;
extern Source140a69c80* DAT_1458cec18;
extern char DAT_145a65040[];
Manager140a69c80* BSTGlobalEvent_EventSource_ctor_10(void* storage, void* source);
void BSTEventSource_Notify_4(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_4(void* item)
{
    Manager140a69c80* manager = DAT_145a64c30;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_10(DAT_145a65040, DAT_1458cec18->data);
        DAT_145a64c30 = manager;
    }
    BSTEventSource_Notify_4(manager->items, item);
}
}   // namespace f4m_140a69c80

// @f4 0x140a69cc0
// BSTGlobalEvent::Notify<HUDQuestVaultBoySwfName>   bstglobalevent.h:86
namespace f4m_140a69cd0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61b80;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61d10;
Owner* BSTGlobalEvent_EventSource_ctor_14(Pool* pool, Part* part);
void BSTEventSource_Notify_5(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_5(Item* item)
{
    if (!DAT_145a61b80)
        DAT_145a61b80 = BSTGlobalEvent_EventSource_ctor_14(&DAT_145a61d10, &DAT_1458cec18->part);
    BSTEventSource_Notify_5(&DAT_145a61b80->part, item);
}
}   // namespace f4m_140a69cd0

// @f4 0x140a69d10
// BSTGlobalEvent::Notify<HUDTutorialTextEvent>   bstglobalevent.h:86
namespace f4m_140a69d20 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64c28;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64fd0;
Owner* BSTGlobalEvent_EventSource_ctor_11(Pool* pool, Part* part);
void BSTEventSource_Notify_6(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_6(Item* item)
{
    if (!DAT_145a64c28)
        DAT_145a64c28 = BSTGlobalEvent_EventSource_ctor_11(&DAT_145a64fd0, &DAT_1458cec18->part);
    BSTEventSource_Notify_6(&DAT_145a64c28->part, item);
}
}   // namespace f4m_140a69d20

// @f4 0x140a69d60
// BSTGlobalEvent::Notify<ShowingExperienceEvent>   bstglobalevent.h:86
namespace f4m_140a69d70 {
struct Manager140a69d70 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a69d70 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a69d70* DAT_145a64c40;
extern Source140a69d70* DAT_1458cec18;
extern char DAT_145a65120[];
Manager140a69d70* BSTGlobalEvent_EventSource_ctor_12(void* storage, void* source);
void BSTEventSource_Notify_7(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_7(void* item)
{
    Manager140a69d70* manager = DAT_145a64c40;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_12(DAT_145a65120, DAT_1458cec18->data);
        DAT_145a64c40 = manager;
    }
    BSTEventSource_Notify_7(manager->items, item);
}
}   // namespace f4m_140a69d70

// @f4 0x140a69ef0
// BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >   bstglobalevent.h:58
namespace f4m_140a69f00 {
// The engine's global event source and the sinks registered with it. The
// shared headers do not model the event classes yet, so they stay opaque here.
struct BSTEventSinkBase;
struct BSTEventSourceBase;

extern BSTEventSourceBase* DAT_145a61b88;
extern char DAT_145a61d80;
extern char* DAT_1458cec18;

extern BSTEventSourceBase* BSTGlobalEvent_EventSource_ctor_15(void* storage, char* owner);
extern void BSTEventSource_RegisterSink(char* source, BSTEventSinkBase* sink);

// Registers a sink with the global event source, creating the source from its
// static buffer on first use.
void BSTGlobalEvent_RegisterSink(BSTEventSinkBase* sink) {
    BSTEventSourceBase* source = DAT_145a61b88;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_15(&DAT_145a61d80, DAT_1458cec18 + 0x10);
        DAT_145a61b88 = source;
    }
    return BSTEventSource_RegisterSink((char*)source + 0x10, sink);
}
}   // namespace f4m_140a69f00

// @f4 0x140a69f90
// BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ShowingExperienceEvent> >   bstglobalevent.h:58
namespace f4m_140a69fa0 {
struct Manager140a69fa0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a69fa0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a69fa0* DAT_145a64c10;
extern Source140a69fa0* DAT_1458cec18;
extern char DAT_145a64e80[];
Manager140a69fa0* BSTGlobalEvent_EventSource_ctor_6(void* storage, void* source);
void BSTEventSource_RegisterSink_2(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_2(void* item)
{
    Manager140a69fa0* manager = DAT_145a64c10;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_6(DAT_145a64e80, DAT_1458cec18->data);
        DAT_145a64c10 = manager;
    }
    BSTEventSource_RegisterSink_2(manager->items, item);
}
}   // namespace f4m_140a69fa0

// @f4 0x140a6a1a0
// BSTArray<BSTEventSink<HUDNotificationEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDNotificationEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a1b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a1b0

// @f4 0x140a6a1c0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a1d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a1d0

// @f4 0x140a6a1e0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a1f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a1f0

// @f4 0x140a6a200
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a210 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a210

// @f4 0x140a6a220
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a230 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a230

// @f4 0x140a6a240
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a250 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a250

// @f4 0x140a6a260
// BSTArray<BSTEventSink<CanDisplayNextHUDObjective> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<CanDisplayNextHUDObjective> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a270 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a270

// @f4 0x140a6a280
// BSTArray<BSTEventSink<HUDExperienceUpdateEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDExperienceUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a290 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a290

// @f4 0x140a6a2a0
// BSTArray<BSTEventSink<HUDNotificationDisplayEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDNotificationDisplayEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a2b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_9(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a2b0

// @f4 0x140a6a2c0
// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a2d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a2d0

// @f4 0x140a6a2e0
// BSTArray<BSTEventSink<HUDTutorialTextEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDTutorialTextEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a2f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_11(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a2f0

// @f4 0x140a6a300
// BSTArray<BSTEventSink<ShowingExperienceEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ShowingExperienceEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a310 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_12(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a310

// @f4 0x140a6a320
// BSTArray<nsHUDTypes::NotificationInfo,BSTArrayHeapAllocator>::BSTArray<nsHUDTypes::NotificationInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a6a330 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_13(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a6a330

// @f4 0x140a6a480
// BSTCachedCalculation<<lambda_09310c68ef4a725a2fbc6ea3ea2375ae> >::BSTCachedCalculation<<lambda_09310c68ef4a725a2fbc6ea3ea2375ae> >   bstcachedcalculation.h:48
namespace f4m_140a6a490 {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_ctor(void* rcx, void* rdx)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(rdx);
    return rcx;
}
}   // namespace f4m_140a6a490

// @f4 0x140a6a490
// BSTCachedCalculation<<lambda_13219fb983a306ac794c58458e1c759f> >::BSTCachedCalculation<<lambda_13219fb983a306ac794c58458e1c759f> >   bstcachedcalculation.h:48
namespace f4m_140a6a4a0 {
// src: reasoned name. A value with a cleared byte at +0x4 and a pointer at +0x8.
struct FlaggedPointer_4_8 {
    char unk00[0x4];
    bool flag;      // 4
    char unk5[0x3];
    void* pointer;  // 8
};

// src: reasoned name (one instance of a constructor, written out as a free function). Clears the flag, takes the
// pointer the handle holds and returns the value.
FlaggedPointer_4_8* BSTCachedCalculation_ctor_2(FlaggedPointer_4_8* value, void* const* pointer)
{
    value->flag = false;
    value->pointer = *pointer;
    return value;
}
}   // namespace f4m_140a6a4a0

// @f4 0x140a6a4a0
// BSTCachedCalculation<<lambda_139ac0baa99409d8b5838386e700df57> >::BSTCachedCalculation<<lambda_139ac0baa99409d8b5838386e700df57> >   bstcachedcalculation.h:48
namespace f4m_140a6a4b0 {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_ctor_3(void* rcx, void* rdx)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(rdx);
    return rcx;
}
}   // namespace f4m_140a6a4b0

// @f4 0x140a6a4b0
// BSTCachedCalculation<<lambda_1beeb77a8f08ad88852ac5bdc70d1e9a> >::BSTCachedCalculation<<lambda_1beeb77a8f08ad88852ac5bdc70d1e9a> >   bstcachedcalculation.h:48
namespace f4m_140a6a4c0 {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_ctor_4(void* rcx, void* rdx)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(rdx);
    return rcx;
}
}   // namespace f4m_140a6a4c0

// @f4 0x140a6a4c0
// BSTCachedCalculation<<lambda_3d999affbd9235e74a929e678753b667> >::BSTCachedCalculation<<lambda_3d999affbd9235e74a929e678753b667> >   bstcachedcalculation.h:48
namespace f4m_140a6a4d0 {
// src: reasoned name. A 32-byte value of four pointer-sized fields.
struct FourWordValue {
    void* word0;
    void* word1;
    void* word2;
    void* word3;
};

// src: reasoned name. A value with a cleared byte at +1 and the four words at +8.
struct FlaggedFourWords {
    uint8_t unk00;       // 00
    bool flag;           // 01
    char unk02[6];       // 02
    FourWordValue value; // 08
};

// src: reasoned name (one instance of a constructor, written out as a free function). Clears the flag, copies the
// four words field by field and returns the value.
FlaggedFourWords* BSTCachedCalculation_ctor_5(FlaggedFourWords* value, const FourWordValue* source)
{
    value->flag = false;
    value->value.word0 = source->word0;
    value->value.word1 = source->word1;
    value->value.word2 = source->word2;
    value->value.word3 = source->word3;
    return value;
}
}   // namespace f4m_140a6a4d0

// @f4 0x140a6a4f0
// BSTCachedCalculation<<lambda_410980877c50950f9b86af02562499bc> >::BSTCachedCalculation<<lambda_410980877c50950f9b86af02562499bc> >   bstcachedcalculation.h:48
namespace f4m_140a6a500 {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_ctor_6(void* rcx, void* rdx)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(rdx);
    return rcx;
}
}   // namespace f4m_140a6a500

// @f4 0x140a6a500
// BSTCachedCalculation<<lambda_5a4d9b6998c55d50b8bbb597146f5757> >::BSTCachedCalculation<<lambda_5a4d9b6998c55d50b8bbb597146f5757> >   bstcachedcalculation.h:48
namespace f4m_140a6a510 {
struct TargetStruct
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint64_t unk08;
    uint64_t unk10;
};

struct SourceStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTCachedCalculation_ctor_7(TargetStruct* self, SourceStruct* source)
{
    self->unk01 = 0;
    self->unk08 = source->unk00;
    self->unk10 = source->unk08;

    return self;
}
}   // namespace f4m_140a6a510

// @f4 0x140a6a520
// BSTCachedCalculation<<lambda_7adbdffeb03902e068ce22a37f5ed184> >::BSTCachedCalculation<<lambda_7adbdffeb03902e068ce22a37f5ed184> >   bstcachedcalculation.h:48
namespace f4m_140a6a530 {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_ctor_8(void* rcx, void* rdx)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(rdx);
    return rcx;
}
}   // namespace f4m_140a6a530

// @f4 0x140a6a530
// BSTCachedCalculation<<lambda_7e4df549f1fe3a668cbc69fb44eb09da> >::BSTCachedCalculation<<lambda_7e4df549f1fe3a668cbc69fb44eb09da> >   bstcachedcalculation.h:48
namespace f4m_140a6a540 {
// src: reasoned name. A 32-byte value of four pointer-sized fields.
struct FourWordValue {
    void* word0;
    void* word1;
    void* word2;
    void* word3;
};

// src: reasoned name. A value with a cleared byte at +1 and the four words at +8.
struct FlaggedFourWords {
    uint8_t unk00;       // 00
    bool flag;           // 01
    char unk02[6];       // 02
    FourWordValue value; // 08
};

// src: reasoned name (one instance of a constructor, written out as a free function). Clears the flag, copies the
// four words field by field and returns the value.
FlaggedFourWords* BSTCachedCalculation_ctor_9(FlaggedFourWords* value, const FourWordValue* source)
{
    value->flag = false;
    value->value.word0 = source->word0;
    value->value.word1 = source->word1;
    value->value.word2 = source->word2;
    value->value.word3 = source->word3;
    return value;
}
}   // namespace f4m_140a6a540

// @f4 0x140a6a560
// BSTCachedCalculation<<lambda_8228188a208cfa56238c454f2b1538a0> >::BSTCachedCalculation<<lambda_8228188a208cfa56238c454f2b1538a0> >   bstcachedcalculation.h:48
namespace f4m_140a6a570 {
struct TargetStruct
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint64_t unk08;
    uint64_t unk10;
};

struct SourceStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTCachedCalculation_ctor_10(TargetStruct* self, SourceStruct* source)
{
    self->unk01 = 0;
    self->unk08 = source->unk00;
    self->unk10 = source->unk08;

    return self;
}
}   // namespace f4m_140a6a570

// @f4 0x140a6a580
// BSTCachedCalculation<<lambda_9191157dd4f3ad666996003561b94448> >::BSTCachedCalculation<<lambda_9191157dd4f3ad666996003561b94448> >   bstcachedcalculation.h:48
namespace f4m_140a6a590 {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_ctor_11(void* rcx, void* rdx)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(rdx);
    return rcx;
}
}   // namespace f4m_140a6a590

// @f4 0x140a6a590
// BSTCachedCalculation<<lambda_a798ac73dd199e8f73b89c7c69881aa7> >::BSTCachedCalculation<<lambda_a798ac73dd199e8f73b89c7c69881aa7> >   bstcachedcalculation.h:48
namespace f4m_140a6a5a0 {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_ctor_12(void* rcx, void* rdx)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(rdx);
    return rcx;
}
}   // namespace f4m_140a6a5a0

// @f4 0x140a6a5a0
// BSTCachedCalculation<<lambda_ac7b54eca7608b00ba48ee7ac6682a08> >::BSTCachedCalculation<<lambda_ac7b54eca7608b00ba48ee7ac6682a08> >   bstcachedcalculation.h:48
namespace f4m_140a6a5b0 {
// src: reasoned name. A value with a cleared byte at +0x8 and a pointer at +0x10.
struct FlaggedPointer_8_10 {
    char unk00[0x8];
    bool flag;      // 8
    char unk9[0x7];
    void* pointer;  // 10
};

// src: reasoned name (one instance of a constructor, written out as a free function). Clears the flag, takes the
// pointer the handle holds and returns the value.
FlaggedPointer_8_10* BSTCachedCalculation_ctor_13(FlaggedPointer_8_10* value, void* const* pointer)
{
    value->flag = false;
    value->pointer = *pointer;
    return value;
}
}   // namespace f4m_140a6a5b0

// @f4 0x140a6a5b0
// BSTCachedCalculation<<lambda_b38698cca22570e7bfbdf721b21db120> >::BSTCachedCalculation<<lambda_b38698cca22570e7bfbdf721b21db120> >   bstcachedcalculation.h:48
namespace f4m_140a6a5c0 {
struct TargetStruct
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint64_t unk08;
    uint64_t unk10;
};

struct SourceStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTCachedCalculation_ctor_14(TargetStruct* self, SourceStruct* source)
{
    self->unk01 = 0;
    self->unk08 = source->unk00;
    self->unk10 = source->unk08;

    return self;
}
}   // namespace f4m_140a6a5c0

// @f4 0x140a6a5d0
// BSTCachedCalculation<<lambda_b9739edbbcacb21d4f157b1bd6ee8941> >::BSTCachedCalculation<<lambda_b9739edbbcacb21d4f157b1bd6ee8941> >   bstcachedcalculation.h:48
namespace f4m_140a6a5e0 {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_ctor_15(void* rcx, void* rdx)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(rdx);
    return rcx;
}
}   // namespace f4m_140a6a5e0

// @f4 0x140a6a5e0
// BSTCachedCalculation<<lambda_bd77612a7df7828624678aba0c9ffc5b> >::BSTCachedCalculation<<lambda_bd77612a7df7828624678aba0c9ffc5b> >   bstcachedcalculation.h:48
namespace f4m_140a6a5f0 {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_ctor_16(void* rcx, void* rdx)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(rdx);
    return rcx;
}
}   // namespace f4m_140a6a5f0

// @f4 0x140a6a5f0
// BSTCachedCalculation<<lambda_dcc96a88bbcb56e67f120458106ee951> >::BSTCachedCalculation<<lambda_dcc96a88bbcb56e67f120458106ee951> >   bstcachedcalculation.h:48
namespace f4m_140a6a600 {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_ctor_17(void* rcx, void* rdx)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(rdx);
    return rcx;
}
}   // namespace f4m_140a6a600

// @f4 0x140a6a600
// BSTCachedCalculation<<lambda_e1192457b1dfb72cbbede24aeed85ccc> >::BSTCachedCalculation<<lambda_e1192457b1dfb72cbbede24aeed85ccc> >   bstcachedcalculation.h:48
namespace f4m_140a6a610 {
struct Binding;
struct BindingContext;

struct BindingPayload
{
    Binding* binding;
    BindingContext* context;
};

struct PendingBinding
{
    bool enabled;
    bool complete;
    BindingPayload payload;

    PendingBinding* BSTCachedCalculation_ctor_18(const BindingPayload& source);
};

PendingBinding* PendingBinding::BSTCachedCalculation_ctor_18(const BindingPayload& source)
{
    complete = false;
    payload.binding = source.binding;
    payload.context = source.context;
    return this;
}
}   // namespace f4m_140a6a610

// @f4 0x140a6a620
// BSTCachedCalculation<<lambda_f313a7d94a8e69c7603a027283ca3c4a> >::BSTCachedCalculation<<lambda_f313a7d94a8e69c7603a027283ca3c4a> >   bstcachedcalculation.h:48
namespace f4m_140a6a630 {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_ctor_19(void* rcx, void* rdx)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(rdx);
    return rcx;
}
}   // namespace f4m_140a6a630

// @f4 0x140a6a630
// BSTCachedCalculation<<lambda_f9bdea5afe0439879a1da2862c6abb1f> >::BSTCachedCalculation<<lambda_f9bdea5afe0439879a1da2862c6abb1f> >   bstcachedcalculation.h:48
namespace f4m_140a6a640 {
class StandIn {
public:
    uint8_t pad0[0x1];
    uint8_t flag;
    uint8_t pad2[0x6];
    void* ptr;
};

void* BSTCachedCalculation_ctor_20(void* rcx, void* rdx)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->flag = 0;
    obj->ptr = *static_cast<void**>(rdx);
    return rcx;
}
}   // namespace f4m_140a6a640

// @f4 0x140a6a640
// BSTEventSink<HUDNotificationEvent>::BSTEventSink<HUDNotificationEvent>
namespace f4m_140a6a650 {
struct DispatchObject140a6a650 { const void* dispatch; };
extern const char DAT_142d17670[];

DispatchObject140a6a650* BSTEventSink_ctor(DispatchObject140a6a650* self)
{
    self->dispatch = DAT_142d17670;
    return self;
}
}   // namespace f4m_140a6a650

// @f4 0x140a6a650
// BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >::BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >
namespace f4m_140a6a660 {
struct DispatchObject140a6a660 { const void* dispatch; };
extern const char DAT_142d177a8[];

DispatchObject140a6a660* BSTEventSink_ctor_2(DispatchObject140a6a660* self)
{
    self->dispatch = DAT_142d177a8;
    return self;
}
}   // namespace f4m_140a6a660

// @f4 0x140a6a660
// BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> >
namespace f4m_140a6a670 {
struct DispatchObject140a6a670 { const void* dispatch; };
extern const char DAT_142d17718[];

DispatchObject140a6a670* BSTEventSink_ctor_3(DispatchObject140a6a670* self)
{
    self->dispatch = DAT_142d17718;
    return self;
}
}   // namespace f4m_140a6a670

// @f4 0x140a6a670
// BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >
namespace f4m_140a6a680 {
struct DispatchObject140a6a680 { const void* dispatch; };
extern const char DAT_142d176b8[];

DispatchObject140a6a680* BSTEventSink_ctor_4(DispatchObject140a6a680* self)
{
    self->dispatch = DAT_142d176b8;
    return self;
}
}   // namespace f4m_140a6a680

// @f4 0x140a6a680
// BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >
namespace f4m_140a6a690 {
struct DispatchObject140a6a690 { const void* dispatch; };
extern const char DAT_142d176e8[];

DispatchObject140a6a690* BSTEventSink_ctor_5(DispatchObject140a6a690* self)
{
    self->dispatch = DAT_142d176e8;
    return self;
}
}   // namespace f4m_140a6a690

// @f4 0x140a6a690
// BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> >::BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> >
namespace f4m_140a6a6a0 {
struct DispatchObject140a6a6a0 { const void* dispatch; };
extern const char DAT_142d17688[];

DispatchObject140a6a6a0* BSTEventSink_ctor_6(DispatchObject140a6a6a0* self)
{
    self->dispatch = DAT_142d17688;
    return self;
}
}   // namespace f4m_140a6a6a0

// @f4 0x140a6a6a0
// BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> >::BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> >
namespace f4m_140a6a6b0 {
struct DispatchObject140a6a6b0 { const void* dispatch; };
extern const char DAT_142d17748[];

DispatchObject140a6a6b0* BSTEventSink_ctor_7(DispatchObject140a6a6b0* self)
{
    self->dispatch = DAT_142d17748;
    return self;
}
}   // namespace f4m_140a6a6b0

// @f4 0x140a6a6b0
// BSTEventSink<CanDisplayNextHUDObjective>::BSTEventSink<CanDisplayNextHUDObjective>
namespace f4m_140a6a6c0 {
struct DispatchObject140a6a6c0 { const void* dispatch; };
extern const char DAT_142d17778[];

DispatchObject140a6a6c0* BSTEventSink_ctor_8(DispatchObject140a6a6c0* self)
{
    self->dispatch = DAT_142d17778;
    return self;
}
}   // namespace f4m_140a6a6c0

// @f4 0x140a6a6c0
// BSTEventSink<HUDExperienceUpdateEvent>::BSTEventSink<HUDExperienceUpdateEvent>
namespace f4m_140a6a6d0 {
struct DispatchObject140a6a6d0 { const void* dispatch; };
extern const char DAT_142d17658[];

DispatchObject140a6a6d0* BSTEventSink_ctor_9(DispatchObject140a6a6d0* self)
{
    self->dispatch = DAT_142d17658;
    return self;
}
}   // namespace f4m_140a6a6d0

// @f4 0x140a6a6d0
// BSTEventSource<HUDNotificationEvent>::BSTEventSource<HUDNotificationEvent>   bstevent.h:126
namespace f4m_140a6a6e0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6A6E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6A6E0();
};

// Starts unlocked with empty lists.
LockedLists140A6A6E0::LockedLists140A6A6E0() : flag(false)
{
}
}   // namespace f4m_140a6a6e0

// @f4 0x140a6a740
// BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >::BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >   bstevent.h:126
namespace f4m_140a6a750 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6A750 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6A750();
};

// Starts unlocked with empty lists.
LockedLists140A6A750::LockedLists140A6A750() : flag(false)
{
}
}   // namespace f4m_140a6a750

// @f4 0x140a6a7b0
// BSTEventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::BSTEventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >   bstevent.h:126
namespace f4m_140a6a7c0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6A7C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6A7C0();
};

// Starts unlocked with empty lists.
LockedLists140A6A7C0::LockedLists140A6A7C0() : flag(false)
{
}
}   // namespace f4m_140a6a7c0

// @f4 0x140a6a820
// BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >   bstevent.h:126
namespace f4m_140a6a830 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6A830 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6A830();
};

// Starts unlocked with empty lists.
LockedLists140A6A830::LockedLists140A6A830() : flag(false)
{
}
}   // namespace f4m_140a6a830

// @f4 0x140a6a890
// BSTEventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >::BSTEventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >   bstevent.h:126
namespace f4m_140a6a8a0 {
// BSTEventSource_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_140a6a8a0 {
    Array_140a6a8a0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array_140a6a8a0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_140a6a8a0 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_140a6a8a0 {
    Object_140a6a8a0* BSTEventSource_ctor();

    Lock_140a6a8a0  lock;    // 00
    Array_140a6a8a0 first;   // 08
    Array_140a6a8a0 second;  // 20
    Array_140a6a8a0 third;   // 38
    bool            flag;    // 50
};

Object_140a6a8a0* Object_140a6a8a0::BSTEventSource_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_140a6a8a0::Array_140a6a8a0();
    second.Array_140a6a8a0::Array_140a6a8a0();
    third.Array_140a6a8a0::Array_140a6a8a0();
    flag = false;
    return this;
}
}   // namespace f4m_140a6a8a0

// @f4 0x140a6a900
// BSTEventSource<BSTValueRequestEvent<ShowingExperienceEvent> >::BSTEventSource<BSTValueRequestEvent<ShowingExperienceEvent> >   bstevent.h:126
namespace f4m_140a6a910 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6A910 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6A910();
};

// Starts unlocked with empty lists.
LockedLists140A6A910::LockedLists140A6A910() : flag(false)
{
}
}   // namespace f4m_140a6a910

// @f4 0x140a6a970
// BSTEventSource<CanDisplayNextHUDObjective>::BSTEventSource<CanDisplayNextHUDObjective>   bstevent.h:126
namespace f4m_140a6a980 {
struct DispatchLock
{
    union
    {
        struct
        {
            volatile uint32_t owner;
            volatile uint32_t depth;
        };
        volatile uint64_t state;
    };

    void Reset()
    {
        owner = 0;
        depth = 0;
        (void)state;
    }
};

struct ListenerStorage
{
    void* entries;
    uint32_t capacity;
};

struct ListenerArray
{
    ListenerStorage storage;
    uint32_t count;
};

struct EventSource
{
    DispatchLock lock;
    ListenerArray listeners;
    ListenerArray pendingAdds;
    ListenerArray pendingRemoves;
    bool dispatching;
};

void BSTArrayHeapAllocator_ctor(ListenerStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);

inline void InitializeListeners(ListenerArray& listeners)
{
    BSTArrayHeapAllocator_ctor(&listeners.storage);
    BSTArrayBase_ctor(&listeners.count);
}

EventSource* BSTEventSource_ctor_2(EventSource* source)
{
    source->lock.Reset();
    InitializeListeners(source->listeners);
    InitializeListeners(source->pendingAdds);
    InitializeListeners(source->pendingRemoves);
    source->dispatching = false;
    return source;
}
}   // namespace f4m_140a6a980

// @f4 0x140a6a9e0
// BSTEventSource<HUDExperienceUpdateEvent>::BSTEventSource<HUDExperienceUpdateEvent>   bstevent.h:126
namespace f4m_140a6a9f0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6A9F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6A9F0();
};

// Starts unlocked with empty lists.
LockedLists140A6A9F0::LockedLists140A6A9F0() : flag(false)
{
}
}   // namespace f4m_140a6a9f0

// @f4 0x140a6aa50
// BSTEventSource<HUDNotificationDisplayEvent>::BSTEventSource<HUDNotificationDisplayEvent>   bstevent.h:126
namespace f4m_140a6aa60 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6AA60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6AA60();
};

// Starts unlocked with empty lists.
LockedLists140A6AA60::LockedLists140A6AA60() : flag(false)
{
}
}   // namespace f4m_140a6aa60

// @f4 0x140a6aac0
// BSTEventSource<HUDObjectiveDisplayEvent>::BSTEventSource<HUDObjectiveDisplayEvent>   bstevent.h:126
namespace f4m_140a6aad0 {
// One sink list of an event source.  src: PDB 1.10.155
struct ObjectiveSinkArray {
    BSTArrayHeapAllocator allocator;  // +0x00 (16 bytes)
    BSTArrayBase base;                // +0x10 (8 bytes)
};

// BSTEventSource<HUDObjectiveDisplayEvent>  // src: PDB 1.10.155
struct BSTEventSource_HUDObjectiveDisplayEvent {
    union {
        BSSpinLock mLock;
        struct {
            uint32_t owningThread;
            volatile uint32_t lockCount;
        };
        volatile uint64_t mLockPair;
    };                                    // +0x00 (8 bytes)
    ObjectiveSinkArray pSinksA;           // +0x08 (24 bytes)
    ObjectiveSinkArray pPendingRegistersA;// +0x20 (24 bytes)
    ObjectiveSinkArray pPendingUnregistersA; // +0x38 (24 bytes)
    uint8_t cNotifying;                   // +0x50
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* a);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);

BSTEventSource_HUDObjectiveDisplayEvent* BSTEventSource_ctor_3(BSTEventSource_HUDObjectiveDisplayEvent* self)
{
    ObjectiveSinkArray* pSinks = &self->pSinksA;
    self->owningThread = 0;
    self->lockCount = 0;
    (void)self->mLockPair;
    BSTArrayHeapAllocator_ctor(&pSinks->allocator);
    BSTArrayBase_ctor(&pSinks->base);
    BSTArrayHeapAllocator_ctor(&self->pPendingRegistersA.allocator);
    BSTArrayBase_ctor(&self->pPendingRegistersA.base);
    BSTArrayHeapAllocator_ctor(&self->pPendingUnregistersA.allocator);
    BSTArrayBase_ctor(&self->pPendingUnregistersA.base);
    self->cNotifying = 0;
    return self;
}
}   // namespace f4m_140a6aad0

// @f4 0x140a6ab30
// BSTEventSource<HUDTutorialTextEvent>::BSTEventSource<HUDTutorialTextEvent>   bstevent.h:126
namespace f4m_140a6ab40 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6AB40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6AB40();
};

// Starts unlocked with empty lists.
LockedLists140A6AB40::LockedLists140A6AB40() : flag(false)
{
}
}   // namespace f4m_140a6ab40

// @f4 0x140a6aba0
// BSTEventSource<ShowingExperienceEvent>::BSTEventSource<ShowingExperienceEvent>   bstevent.h:126
namespace f4m_140a6abb0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A6ABB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A6ABB0();
};

// Starts unlocked with empty lists.
LockedLists140A6ABB0::LockedLists140A6ABB0() : flag(false)
{
}
}   // namespace f4m_140a6abb0

// @f4 0x140a6ac50
// BSTOptional<HUDNotificationDisplayData>::BSTOptional<HUDNotificationDisplayData>   bstoptional.h:155
namespace f4m_140a6ac60 {
extern "C" void BSFixedStringCS_ctor(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* BSTOptional_ctor(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor(self, other);
    BSFixedStringCS_ctor(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140a6ac60

// @f4 0x140a6acd0
// BSTOptional<BSFixedString>::BSTOptional<BSFixedString>   bstoptional.h:155
namespace f4m_140a6ace0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalInPlaceF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_ctor(OptionalInPlaceF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF8* BSTOptional_ctor_2(OptionalInPlaceF8* optional)
{
    optional->present = false;
    BSFixedString_ctor(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a6ace0

// @f4 0x140a6acf0
// BSTOptional<nsHUDTypes::ObjectiveData>::BSTOptional<nsHUDTypes::ObjectiveData>   bstoptional.h:155
namespace f4m_140a6ad00 {
extern "C" void BSFixedStringCS_ctor(void* self);

struct FUN_140a6ad00_Struct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
};

extern "C" FUN_140a6ad00_Struct* BSTOptional_ctor_3(FUN_140a6ad00_Struct* self, FUN_140a6ad00_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor(self);
    self->unk08 = other->unk08;
    self->unk09 = other->unk09;
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140a6ad00

// @f4 0x140a6b2b0
// BSTValueEvent<HUDNotificationDisplayData>::BSTValueEvent<HUDNotificationDisplayData>   bstvalueevent.h:133
namespace f4m_140a6b2c0 {
extern "C" void BSFixedStringCS_ctor(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* BSTValueEvent_ctor(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor(self, other);
    BSFixedStringCS_ctor(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140a6b2c0

// @f4 0x140a6b300
// BSTValueEvent<BSFixedString>::BSTValueEvent<BSFixedString>   bstvalueevent.h:133
namespace f4m_140a6b310 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalInPlaceF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_ctor(OptionalInPlaceF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF8* BSTValueEvent_ctor_2(OptionalInPlaceF8* optional)
{
    optional->present = false;
    BSFixedString_ctor(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a6b310

// @f4 0x140a6b330
// BSTValueEvent<nsHUDTypes::ObjectiveData>::BSTValueEvent<nsHUDTypes::ObjectiveData>   bstvalueevent.h:133
namespace f4m_140a6b340 {
extern "C" void BSFixedStringCS_ctor(void* self);

struct FUN_140a6ad00_Struct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
};

extern "C" FUN_140a6ad00_Struct* BSTValueEvent_ctor_3(FUN_140a6ad00_Struct* self, FUN_140a6ad00_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor(self);
    self->unk08 = other->unk08;
    self->unk09 = other->unk09;
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140a6b340

// @f4 0x140a6b380
// BSTValueEventSink<CanDisplayNextHUDObjective>::BSTValueEventSink<CanDisplayNextHUDObjective>   bstvalueevent.h:192
namespace f4m_140a6b390 {
// Value event CanDisplayNextHUDObjective.  src: RTTI
class CanDisplayNextHUDObjective {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a64c18;
extern GlobalEventSourceHolder* DAT_145a64c20;
extern char DAT_145a64ef0[];
extern char DAT_145a64f60[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_7(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_2(void* buffer, void* manager);
void BSTEventSource_RegisterSink_3(void* source, BSTEventSink<CanDisplayNextHUDObjective>* sink);
void BSTEventSource_Notify(void* source, BSTValueRequestEvent<CanDisplayNextHUDObjective>* event);

template <>
BSTValueEventSink<CanDisplayNextHUDObjective>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a64c18;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_7(DAT_145a64ef0, DAT_1458cec18 + 0x10);
        DAT_145a64c18 = holder;
    }
    BSTEventSource_RegisterSink_3(holder->source, this);

    BSTValueRequestEvent<CanDisplayNextHUDObjective> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a64c20;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_2(DAT_145a64f60, DAT_1458cec18 + 0x10);
        DAT_145a64c20 = requestHolder;
    }
    BSTEventSource_Notify(requestHolder->source, &request);
}
}   // namespace f4m_140a6b390

// @f4 0x140a6b430
// BSTValueEventSource<ExperienceMeterDisplayEvent>::BSTValueEventSource<ExperienceMeterDisplayEvent>   bstvalueevent.h:323
namespace f4m_140a6b440 {
// Payload of the experience meter display event: three 32-bit fields.
// src: RTTI (?$BSTValueEventSource@VExperienceMeterDisplayEvent@@)
class ExperienceMeterDisplayEvent
{
public:
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

// The spin lock's inline constructor.  The shared spin-lock header gives the two state
// words as plain fields and declares no constructor; in the engine both words are
// volatile, so construction clears them with two stores and returns the cleared value.
// src: reasoned from the constructor's code, which every value event source shares.
struct BSSpinLockInit
{
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    BSSpinLockInit() : owningThread(0), lockCount(0) {}
};

// The source's has-value flag, cleared when the source is constructed.
// src: reasoned name (the notify path tests it before dispatching).
struct ValueFlag
{
    bool value;
    ValueFlag() : value(false) {}
};

// Distributes the last value of an event to the sinks registered with it.
// src: RTTI (?$BSTValueEventSource@VExperienceMeterDisplayEvent@@)
template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    BSTValueEventSource();

    T value;              // 0x08
    ValueFlag hasValue;   // 0x14
    BSSpinLockInit lock;  // 0x18
};

// The static buffer and the pointer of the global event source this source registers
// itself with, and the pointer to that source once it exists.
extern char DAT_145a61190;
extern char* DAT_1458cec18;
extern void* DAT_145a61118;

extern void* BSTGlobalEvent_EventSource_ctor_16(void* storage, char* owner);
extern void BSTEventSource_RegisterSink_4(char* source, void* sink);
extern void BSTValueEventSource_BroadcastEvent(void* source);

// Clears the flag and the lock, registers the source with the global experience meter
// event source (creating that source on first use), then publishes the current value.
template <class T>
BSTValueEventSource<T>::BSTValueEventSource() : lock()
{
    void* source = DAT_145a61118;
    if (!source)
    {
        source = BSTGlobalEvent_EventSource_ctor_16(&DAT_145a61190, DAT_1458cec18 + 0x10);
        DAT_145a61118 = source;
    }
    BSTEventSource_RegisterSink_4((char*)source + 0x10, this);
    BSTValueEventSource_BroadcastEvent(this);
}

template BSTValueEventSource<ExperienceMeterDisplayEvent>::BSTValueEventSource();
}   // namespace f4m_140a6b440

// @f4 0x140a6b4a0
// BSTValueEventSource<HUDNotificationDisplayEvent>::BSTValueEventSource<HUDNotificationDisplayEvent>   bstvalueevent.h:323
namespace f4m_140a6b4b0 {
extern "C" void* DAT_142d17730[];
extern "C" uint8_t* DAT_145a64c08;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a64e10[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_3(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_5(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent_2(void* self);

struct LockFields_140a6b4b0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a6b4b0() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a6b4b0 {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase_140a6b4b0() { flag = 0; }
};

struct EventSink_140a6b4b0 {
    void* vtbl;
    EventSink_140a6b4b0() { vtbl = DAT_142d17730; }
};

struct EventSource_140a6b4b0 : EventSink_140a6b4b0, PadBase_140a6b4b0 {
    uint8_t pad_mid[0x7];
    LockFields_140a6b4b0 lock;
    EventSource_140a6b4b0();
};

// Constructs the 7_BSTValueEventSource_VHUDNotificationDisplayEve value event source and registers it with its manager.
// src: reasoned name
EventSource_140a6b4b0::EventSource_140a6b4b0()
{
    if (!DAT_145a64c08) {
        DAT_145a64c08 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a64e10, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink_5(DAT_145a64c08 + 0x10, this);
    BSTValueEventSource_BroadcastEvent_2(this);
}
}   // namespace f4m_140a6b4b0

// @f4 0x140a6b510
// BSTValueEventSource<HUDObjectiveDisplayEvent>::BSTValueEventSource<HUDObjectiveDisplayEvent>   bstvalueevent.h:323
namespace f4m_140a6b520 {
extern "C" void* DAT_142d176d0[];
extern "C" uint8_t* DAT_145a64c00;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a64da0[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_4(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_6(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent_3(void* self);

struct LockFields_140a6b520 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a6b520() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a6b520 {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase_140a6b520() { flag = 0; }
};

struct EventSink_140a6b520 {
    void* vtbl;
    EventSink_140a6b520() { vtbl = DAT_142d176d0; }
};

struct EventSource_140a6b520 : EventSink_140a6b520, PadBase_140a6b520 {
    uint8_t pad_mid[0x7];
    LockFields_140a6b520 lock;
    EventSource_140a6b520();
};

// Constructs the 7_BSTValueEventSource_VHUDObjectiveDisplayEvent_ value event source and registers it with its manager.
// src: reasoned name
EventSource_140a6b520::EventSource_140a6b520()
{
    if (!DAT_145a64c00) {
        DAT_145a64c00 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a64da0, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink_6(DAT_145a64c00 + 0x10, this);
    BSTValueEventSource_BroadcastEvent_3(this);
}
}   // namespace f4m_140a6b520

// @f4 0x140a6b580
// BSTValueEventSource<HUDQuestVaultBoySwfName>::BSTValueEventSource<HUDQuestVaultBoySwfName>   bstvalueevent.h:323
namespace f4m_140a6b590 {
// The event source vtable.  src: RTTI
// (??_7?$BSTValueEventSource@VHUDQuestVaultBoySwfName@@@@6B@)
extern "C" char DAT_142d17700[];

// The lazily created global dispatcher and its source object.
// src: reasoned names
extern "C" void* DAT_145a61b88;
extern "C" char* DAT_1458cec18;
extern "C" char DAT_145a61d80[];

// Creates the dispatcher.  src: traced callee
extern "C" void* BSTGlobalEvent_EventSource_ctor_15(void* a, void* b);

// Registers the sink with the dispatcher.  src: traced callee
extern "C" void BSTEventSource_RegisterSink(void* a, void* self);

// Finishes construction.  src: traced callee
extern "C" void BSTValueEventSource_BroadcastEvent_4(void* self);

// The value event source.  src: RTTI name
struct HUDQuestVaultBoySwfNameSource {
    void* vtable;         // 0x00
    uint8_t pad08[8];     // 0x08
    volatile uint8_t field10;  // 0x10
    uint8_t pad11[7];     // 0x11
    union {
        struct {
            volatile uint32_t field18;  // 0x18
            volatile uint32_t field1c;  // 0x1c
        };
        volatile uint64_t qword18;      // 0x18
    };
};

// Constructs the event source and registers it with the dispatcher.
// src: reasoned name
HUDQuestVaultBoySwfNameSource* BSTValueEventSource_ctor(HUDQuestVaultBoySwfNameSource* self)
{
    self->vtable = DAT_142d17700;
    self->field10 = 0;
    self->field18 = 0;
    self->field1c = 0;
    (void)self->qword18;

    void*& dispatcher = DAT_145a61b88;
    if (dispatcher == NULL)
        dispatcher = BSTGlobalEvent_EventSource_ctor_15(DAT_145a61d80, DAT_1458cec18 + 0x10);

    BSTEventSource_RegisterSink((char*)dispatcher + 0x10, self);
    BSTValueEventSource_BroadcastEvent_4(self);
    return self;
}
}   // namespace f4m_140a6b590

// @f4 0x140a6b5f0
// BSTValueEventSource<HUDTutorialTextEvent>::BSTValueEventSource<HUDTutorialTextEvent>   bstvalueevent.h:323
namespace f4m_140a6b600 {
extern "C" void* DAT_142d176a0[];
extern "C" uint8_t* DAT_145a64bf8;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a64d30[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_5(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_7(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent_5(void* self);

struct LockFields_140a6b600 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a6b600() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a6b600 {
    uint8_t pad00[0x8];
    uint8_t flag;
    PadBase_140a6b600() { flag = 0; }
};

struct EventSink_140a6b600 {
    void* vtbl;
    EventSink_140a6b600() { vtbl = DAT_142d176a0; }
};

struct EventSource_140a6b600 : EventSink_140a6b600, PadBase_140a6b600 {
    uint8_t pad_mid[0x7];
    LockFields_140a6b600 lock;
    EventSource_140a6b600();
};

// Constructs the 7_BSTValueEventSource_VHUDTutorialTextEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_140a6b600::EventSource_140a6b600()
{
    if (!DAT_145a64bf8) {
        DAT_145a64bf8 = BSTGlobalEvent_EventSource_ctor_5(DAT_145a64d30, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink_7(DAT_145a64bf8 + 0x10, this);
    BSTValueEventSource_BroadcastEvent_5(this);
}
}   // namespace f4m_140a6b600

// @f4 0x140a6b660
// BSTValueEventSource<ShowingExperienceEvent>::BSTValueEventSource<ShowingExperienceEvent>   bstvalueevent.h:323
namespace f4m_140a6b670 {
extern "C" void* DAT_142d17760[];
extern "C" uint8_t* DAT_145a64c10;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a64e80[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_6(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_2(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent_6(void* self);

struct LockFields_140a6b670 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a6b670() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a6b670 {
    uint8_t pad00[0x1];
    uint8_t flag;
    PadBase_140a6b670() { flag = 0; }
};

struct EventSink_140a6b670 {
    void* vtbl;
    EventSink_140a6b670() { vtbl = DAT_142d17760; }
};

struct EventSource_140a6b670 : EventSink_140a6b670, PadBase_140a6b670 {
    uint8_t pad_mid[0x2];
    LockFields_140a6b670 lock;
    EventSource_140a6b670();
};

// Constructs the 7_BSTValueEventSource_VShowingExperienceEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_140a6b670::EventSource_140a6b670()
{
    if (!DAT_145a64c10) {
        DAT_145a64c10 = BSTGlobalEvent_EventSource_ctor_6(DAT_145a64e80, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink_2(DAT_145a64c10 + 0x10, this);
    BSTValueEventSource_BroadcastEvent_6(this);
}
}   // namespace f4m_140a6b670

// @f4 0x140a6bf60
// HUDNotificationDisplayData::HUDNotificationDisplayData
namespace f4m_140a6bf70 {
void BSFixedStringCS_ctor(NiObject* object1, NiObject* object2);

NiObject* HUDNotificationDisplayData_ctor(NiObject* object1, NiObject* object2)
{
    BSFixedStringCS_ctor(object1, object2);
    BSFixedStringCS_ctor(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_140a6bf70

// @f4 0x140a6bf90
// HUDNotificationDisplayData::HUDNotificationDisplayData
namespace f4m_140a6bfa0 {
// HUDNotificationDisplayData_ctor_2: runs BSFixedStringCS_ctor_2 on itself and BSFixedStringCS_ctor_2 on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_140a6bfa0 {
    uint64_t unk00;  // 00

    void BSFixedStringCS_ctor_2();
};

struct Object_140a6bfa0 {
    uint64_t unk00;  // 00
    Part_140a6bfa0 part;  // 08

    void BSFixedStringCS_ctor_2();
    Object_140a6bfa0* HUDNotificationDisplayData_ctor_2();
};

Object_140a6bfa0* Object_140a6bfa0::HUDNotificationDisplayData_ctor_2()
{
    BSFixedStringCS_ctor_2();
    part.BSFixedStringCS_ctor_2();
    return this;
}
}   // namespace f4m_140a6bfa0

// @f4 0x140a6bfb0
// HUDNotificationDisplayEvent::HUDNotificationDisplayEvent   hudevents.h:154
namespace f4m_140a6bfc0 {
extern "C" void BSFixedStringCS_ctor(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* HUDNotificationDisplayEvent_ctor(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor(self, other);
    BSFixedStringCS_ctor(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140a6bfc0

// @f4 0x140a6c000
// HUDNotificationEvent::HUDNotificationEvent
namespace f4m_140a6c010 {
struct Entry;
struct Key;

struct CopyTarget_140a6c010
{
    BSFixedString name;      
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint32_t unk28;          
    uint32_t unk2c;          
    uint32_t unk30;          
    uint32_t unk34;          
    bool hasExtra;           
    uint8_t unk39;           
    uint8_t unk3a;           
    uint8_t unk3b;           
    uint8_t unk3c;           
};
void BSFixedString_ctor(Entry*,Key*);
void BSFixedStringCS_ctor(uint64_t* dest, uint64_t* src);

CopyTarget_140a6c010* HUDNotificationEvent_ctor(CopyTarget_140a6c010* dest, const CopyTarget_140a6c010* src)
{
    uint8_t* out = (uint8_t*)dest;
    const uint8_t* in = (const uint8_t*)src;

    BSFixedString_ctor((Entry*)&dest->name, (Key*)&src->name);

    uint64_t* dstTail = (uint64_t*)(out + 8);
    uint64_t* srcTail = (uint64_t*)(in + 8);
    BSFixedStringCS_ctor(dstTail, srcTail);

    *(uint64_t*)(out + 0x10) = *(const uint64_t*)(in + 0x10);
    *(uint64_t*)(out + 0x18) = *(const uint64_t*)(in + 0x18);
    *(uint64_t*)(out + 0x20) = *(const uint64_t*)(in + 0x20);
    out[0x38] = 0;
    if (in[0x38])
    {
        *(uint32_t*)(out + 0x28) = *(const uint32_t*)(in + 0x28);
        *(uint32_t*)(out + 0x2c) = *(const uint32_t*)(in + 0x2c);
        *(uint32_t*)(out + 0x30) = *(const uint32_t*)(in + 0x30);
        *(uint32_t*)(out + 0x34) = *(const uint32_t*)(in + 0x34);
        out[0x38] = 1;
    }
    out[0x3c] = in[0x3c];
    return dest;
}
}   // namespace f4m_140a6c010

// @f4 0x140a6c080
// HUDObjectiveDisplayEvent::HUDObjectiveDisplayEvent   hudevents.h:147
namespace f4m_140a6c090 {
extern "C" void BSFixedStringCS_ctor(void* self);

struct FUN_140a6ad00_Struct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
};

extern "C" FUN_140a6ad00_Struct* HUDObjectiveDisplayEvent_ctor(FUN_140a6ad00_Struct* self, FUN_140a6ad00_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor(self);
    self->unk08 = other->unk08;
    self->unk09 = other->unk09;
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140a6c090

// @f4 0x140a6c0d0
// HUDQuestVaultBoySwfName::HUDQuestVaultBoySwfName   hudevents.h:220
namespace f4m_140a6c0e0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalInPlaceF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_ctor(OptionalInPlaceF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF8* HUDQuestVaultBoySwfName_ctor(OptionalInPlaceF8* optional)
{
    optional->present = false;
    BSFixedString_ctor(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a6c0e0

// @f4 0x140a6c100
// HUDTutorialTextEvent::HUDTutorialTextEvent   hudevents.h:406
namespace f4m_140a6c110 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalInPlaceF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_ctor(OptionalInPlaceF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF8* HUDTutorialTextEvent_ctor(OptionalInPlaceF8* optional)
{
    optional->present = false;
    BSFixedString_ctor(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a6c110

// @f4 0x140a6c140
// nsHUDTypes::ObjectiveData::ObjectiveData
namespace f4m_140a6c150 {
// src: reasoned name. A string followed by two bytes.
struct StringWithTwoBytes {
    void* string;   // 00
    uint8_t first;  // 08
    uint8_t second; // 09
};

void BSFixedStringCS_ctor(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string and
// both bytes and returns the copy.
StringWithTwoBytes* nsHUDTypes_ObjectiveData_ctor_2(StringWithTwoBytes* value, const StringWithTwoBytes* other)
{
    BSFixedStringCS_ctor(&value->string, &other->string);
    value->first = other->first;
    value->second = other->second;
    return value;
}
}   // namespace f4m_140a6c150

// @f4 0x140a6c1c0
// BSTArray<BSTEventSink<HUDNotificationEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDNotificationEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c1d0 {
struct BSTEventSinkHUDNotificationEvent;  // BSTEventSink<HUDNotificationEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDNotificationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDNotificationEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a6c1d0

// @f4 0x140a6c200
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c210 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a6c210

// @f4 0x140a6c240
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c250 {
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a6c250

// @f4 0x140a6c280
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c290 {
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a6c290

// @f4 0x140a6c2c0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c2d0 {
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent;  // BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a6c2d0

// @f4 0x140a6c300
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c310 {
struct BSTEventSinkBSTValueRequestEventShowingExperienceEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a6c310

// @f4 0x140a6c340
// BSTArray<BSTEventSink<CanDisplayNextHUDObjective> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<CanDisplayNextHUDObjective> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c350 {
struct BSTEventSinkCanDisplayNextHUDObjective;  // BSTEventSink<CanDisplayNextHUDObjective>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CanDisplayNextHUDObjective>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCanDisplayNextHUDObjectivePtrArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a6c350

// @f4 0x140a6c380
// BSTArray<BSTEventSink<HUDExperienceUpdateEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDExperienceUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c390 {
struct BSTEventSinkHUDExperienceUpdateEvent;  // BSTEventSink<HUDExperienceUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDExperienceUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExperienceUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDExperienceUpdateEventPtrArray::BSTArray_dtor_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a6c390

// @f4 0x140a6c3c0
// BSTArray<BSTEventSink<HUDNotificationDisplayEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDNotificationDisplayEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c3d0 {
struct BSTEventSinkHUDNotificationDisplayEvent;  // BSTEventSink<HUDNotificationDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDNotificationDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_9();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDNotificationDisplayEventPtrArray::BSTArray_dtor_9()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a6c3d0

// @f4 0x140a6c400
// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c410 {
struct BSTEventSinkHUDObjectiveDisplayEvent;  // BSTEventSink<HUDObjectiveDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDObjectiveDisplayEventPtrArray::BSTArray_dtor_10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a6c410

// @f4 0x140a6c440
// BSTArray<BSTEventSink<HUDTutorialTextEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDTutorialTextEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c450 {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_11();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDTutorialTextEventPtrArray::BSTArray_dtor_11()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a6c450

// @f4 0x140a6c480
// BSTArray<BSTEventSink<ShowingExperienceEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ShowingExperienceEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c490 {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_12();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingExperienceEventPtrArray::BSTArray_dtor_12()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a6c490

// @f4 0x140a6c4c0
// BSTArray<nsHUDTypes::NotificationInfo,BSTArrayHeapAllocator>::~BSTArray<nsHUDTypes::NotificationInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c4d0 {
extern void nsHUDTypes_NotificationInfo_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_13(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                nsHUDTypes_NotificationInfo_dtor(data);
                data += 0x70;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140a6c4d0

// @f4 0x140a6c530
// BSTArray<nsHUDTypes::ObjectiveData,BSTArrayHeapAllocator>::~BSTArray<nsHUDTypes::ObjectiveData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a6c540 {
extern void BSFixedStringCS_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_14(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedStringCS_dtor(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140a6c540

// @f4 0x140a6c770
// BSTCachedCalculation<<lambda_ac7b54eca7608b00ba48ee7ac6682a08> >::~BSTCachedCalculation<<lambda_ac7b54eca7608b00ba48ee7ac6682a08> >
namespace f4m_140a6c780 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTCachedCalculation_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a6c780

// @f4 0x140a6c890
// BSTEventSource<HUDNotificationEvent>::~BSTEventSource<HUDNotificationEvent>
namespace f4m_140a6c8a0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6c8a0

// @f4 0x140a6c930
// BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >::~BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >
namespace f4m_140a6c940 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_2();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_2()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6c940

// @f4 0x140a6c9d0
// BSTEventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::~BSTEventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >
namespace f4m_140a6c9e0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_3();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_3()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6c9e0

// @f4 0x140a6ca70
// BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::~BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >
namespace f4m_140a6ca80 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_4();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_4()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6ca80

// @f4 0x140a6cb10
// BSTEventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >::~BSTEventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >
namespace f4m_140a6cb20 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_5();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_5()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cb20

// @f4 0x140a6cbb0
// BSTEventSource<BSTValueRequestEvent<ShowingExperienceEvent> >::~BSTEventSource<BSTValueRequestEvent<ShowingExperienceEvent> >
namespace f4m_140a6cbc0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_6();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_6()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cbc0

// @f4 0x140a6cc50
// BSTEventSource<CanDisplayNextHUDObjective>::~BSTEventSource<CanDisplayNextHUDObjective>
namespace f4m_140a6cc60 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_7();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_7()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cc60

// @f4 0x140a6ccf0
// BSTEventSource<HUDExperienceUpdateEvent>::~BSTEventSource<HUDExperienceUpdateEvent>
namespace f4m_140a6cd00 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_8();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_8()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cd00

// @f4 0x140a6cd90
// BSTEventSource<HUDNotificationDisplayEvent>::~BSTEventSource<HUDNotificationDisplayEvent>
namespace f4m_140a6cda0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_9();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_9()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cda0

// @f4 0x140a6ce30
// BSTEventSource<HUDObjectiveDisplayEvent>::~BSTEventSource<HUDObjectiveDisplayEvent>
namespace f4m_140a6ce40 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_10();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_10()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6ce40

// @f4 0x140a6ced0
// BSTEventSource<HUDTutorialTextEvent>::~BSTEventSource<HUDTutorialTextEvent>
namespace f4m_140a6cee0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_11();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_11()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cee0

// @f4 0x140a6cf70
// BSTEventSource<ShowingExperienceEvent>::~BSTEventSource<ShowingExperienceEvent>
namespace f4m_140a6cf80 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_12();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_12()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a6cf80

// @f4 0x140a6d010
// BSTObjectArena<ExperienceModelData,BSTObjectArenaHeapAlloc,32>::~BSTObjectArena<ExperienceModelData,BSTObjectArenaHeapAlloc,32>   bstobjectarena.h:149
namespace f4m_140a6d020 {
// Block allocator release (MemoryManager free of one block).
void BSTObjectArenaHeapAlloc_Deallocate(void* allocator, void* block);

// One queued entry: 0x28 bytes, contents not touched here.
struct QueueEntry
{
    void* data[5];
};

// Entries live in fixed blocks of 32, chained through 'next'.
struct QueueBlock
{
    QueueEntry entries[32];
    QueueBlock* next;
};

// src: reasoned name (FIFO of fixed-size blocks; Clear pops every entry,
// then frees the remaining used and spare blocks)
class BlockQueue
{
public:
    void Clear();

private:
    void ReleaseHead(QueueBlock* block, QueueBlock* next)
    {
        if (block == tail)
        {
            writePos = 0;
            readPos = 0;
            tailLink = &head;
            tail = 0;
        }
        else
        {
            readPos = next->entries;
        }
        BSTObjectArenaHeapAlloc_Deallocate(this, block);
        head = next;
    }

    QueueBlock* head;        // 00
    QueueBlock** tailLink;   // 08
    QueueBlock* tail;        // 10
    QueueBlock* spareBlocks; // 18
    QueueEntry* writePos;    // 20
    QueueEntry* readPos;     // 28
    uint32_t count;          // 30
};

void BlockQueue::Clear()
{
    while (count)
    {
        QueueBlock* block = head;
        ++readPos;
        if (readPos >= block->entries + 32)
        {
            ReleaseHead(block, block->next);
        }
        --count;
    }
    while (head)
    {
        ReleaseHead(head, head->next);
    }
    tail = 0;
    writePos = 0;
    readPos = 0;
    tailLink = &head;
    while (spareBlocks)
    {
        QueueBlock* next = spareBlocks->next;
        BSTObjectArenaHeapAlloc_Deallocate(this, spareBlocks);
        spareBlocks = next;
    }
}
}   // namespace f4m_140a6d020

// @f4 0x140a6d110
// BSTOptional<HUDNotificationDisplayData>::~BSTOptional<HUDNotificationDisplayData>   bstoptional.h:178
namespace f4m_140a6d120 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTOptional_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140a6d120

// @f4 0x140a6d140
// BSTOptional<nsHUDTypes::ObjectiveData>::~BSTOptional<nsHUDTypes::ObjectiveData>   bstoptional.h:178
namespace f4m_140a6d150 {
extern "C" void BSFixedStringCS_dtor(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void BSTOptional_dtor_2(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor(self);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140a6d150

// @f4 0x140a6d3b0
// BSTValueEvent<HUDNotificationDisplayData>::~BSTValueEvent<HUDNotificationDisplayData>
namespace f4m_140a6d3c0 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTValueEvent_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140a6d3c0

// @f4 0x140a6d3e0
// BSTValueEvent<BSFixedString>::~BSTValueEvent<BSFixedString>
namespace f4m_140a6d3f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTValueEvent_dtor_2(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a6d3f0

// @f4 0x140a6d400
// BSTValueEvent<nsHUDTypes::ObjectiveData>::~BSTValueEvent<nsHUDTypes::ObjectiveData>
namespace f4m_140a6d410 {
extern "C" void BSFixedStringCS_dtor(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void BSTValueEvent_dtor_3(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor(self);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140a6d410

// @f4 0x140a6d420
// BSTValueEventSink<CanDisplayNextHUDObjective>::~BSTValueEventSink<CanDisplayNextHUDObjective>   bstvalueevent.h:201
namespace f4m_140a6d430 {
// BSTValueEventSink<CanDisplayNextHUDObjective>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CanDisplayNextHUDObjective {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CanDisplayNextHUDObjective> and of its base BSTEventSink<CanDisplayNextHUDObjective> (src: RTTI)
extern const void* const DAT_142d17790[];
extern const void* const DAT_142d17778[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a64c18;
// BSTEventSource<CanDisplayNextHUDObjective>::UnregisterSink
void BSTEventSource_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CanDisplayNextHUDObjective> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CanDisplayNextHUDObjective(BSTValueEventSink_CanDisplayNextHUDObjective* sink)
{
    sink->vtable = DAT_142d17790;
    if (DAT_145a64c18) {
        BSTEventSource_UnregisterSink(DAT_145a64c18 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d17778;
}
}   // namespace f4m_140a6d430

// @f4 0x140a6d470
// BSTValueEventSource<ExperienceMeterDisplayEvent>::~BSTValueEventSource<ExperienceMeterDisplayEvent>   bstvalueevent.h:343
namespace f4m_140a6d480 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ExperienceMeterDisplayEvent): the event; its value is 12 bytes.
class ExperienceMeterDisplayEvent {
public:
    uint8_t value[12];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>* DAT_145a61118;  // where requests come from

void BSTEventSource_UnregisterSink_2(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent(BSTValueEventSource<ExperienceMeterDisplayEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ExperienceMeterDisplayEvent>::~BSTValueEventSource()
{
    if (DAT_145a61118) {
        BSTEventSource_UnregisterSink_2(DAT_145a61118->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<ExperienceMeterDisplayEvent>'s destructor, written out as a free function).
void BSTValueEventSource_dtor(BSTValueEventSource<ExperienceMeterDisplayEvent>* source)
{
    source->BSTValueEventSource<ExperienceMeterDisplayEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140a6d480

// @f4 0x140a6d5d0
// BSTValueEventSource<HUDQuestVaultBoySwfName>::~BSTValueEventSource<HUDQuestVaultBoySwfName>   bstvalueevent.h:343
namespace f4m_140a6d5e0 {
// The global event source holder; its sink array starts at +0x10.
// src: reasoned name
extern "C" uint8_t* DAT_145a61b88;

// The derived source vtable installed first.  src: RTTI
extern "C" char DAT_142d17700[];
// The base sink vtable installed last.  src: RTTI
extern "C" char DAT_142d176e8[];

// Unregisters the sink from the source's array.  src: traced callee
extern "C" void BSTEventSource_UnregisterSink_3(void* pSinkArray, void* pSink);
// Releases the source's own members.  src: traced callee
extern "C" void BSTValueEventSource_ClearValue_2(void* pSelf);

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The value event source: the vtable, the name string and the "name set" flag.
// src: RTTI (BSTValueEventSource<HUDQuestVaultBoySwfName>)
struct ValueEventSource {
    void* m_pVtable;      // +0x00
    void* m_pName8;       // +0x08
    uint8_t m_uc10;       // +0x10
};

// Destroys the event source.  src: RTTI
void BSTValueEventSource_dtor_2(ValueEventSource* self)
{
    BSFixedString* pName = (BSFixedString*)&self->m_pName8;

    self->m_pVtable = DAT_142d17700;

    if (DAT_145a61b88 != NULL)
        BSTEventSource_UnregisterSink_3(DAT_145a61b88 + 0x10, self);

    BSTValueEventSource_ClearValue_2(self);

    if (self->m_uc10 != 0)
    {
        pName->~BSFixedString();
        self->m_uc10 = 0;
    }

    self->m_pVtable = DAT_142d176e8;
}
}   // namespace f4m_140a6d5e0

// @f4 0x140a6d630
// BSTValueEventSource<HUDTutorialTextEvent>::~BSTValueEventSource<HUDTutorialTextEvent>   bstvalueevent.h:343
namespace f4m_140a6d640 {
// src: RTTI (BSTValueEventSource<HUDTutorialTextEvent>, BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>)
// Destructor: stops listening to the global request source (DAT_145a64bf8, sink list at +0x10, BSTEventSource_UnregisterSink_4),
// shuts the source down (BSTValueEventSource_ClearValue) and drops the stored value.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (HUDTutorialTextEvent)
class HUDTutorialTextEvent
{
public:
    BSFixedString text;   // 00
};

// src: RTTI (BSTValueRequestEvent<T>)
template <class T>
class BSTValueRequestEvent
{
};

struct RequestSource140a6d640
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern RequestSource140a6d640* DAT_145a64bf8;   // the BSTValueRequestEvent<HUDTutorialTextEvent> source
void BSTEventSource_UnregisterSink_4(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    ~BSTOptional()
    {
        if (hasValue) {
            ((T*)storage)->~T();
            hasValue = false;
        }
    }

    union
    {
        char storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: RTTI (BSTValueEventSource<T>)
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    virtual ~BSTValueEventSource()
    {
        RequestSource140a6d640* source = DAT_145a64bf8;
        if (source)
            BSTEventSource_UnregisterSink_4(source->sinks, this);
        BSTValueEventSource_ClearValue();
    }
    virtual int ProcessEvent(const BSTValueRequestEvent<T>& event, void* source);

    void BSTValueEventSource_ClearValue() throw();

    BSTOptional<T> optionalValue;   // 08
};

template BSTValueEventSource<HUDTutorialTextEvent>::~BSTValueEventSource();
}   // namespace f4m_140a6d640

// @f4 0x140a6d690
// BSTValueEventSource<ShowingExperienceEvent>::~BSTValueEventSource<ShowingExperienceEvent>   bstvalueevent.h:343
namespace f4m_140a6d6a0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingExperienceEvent): the event; its value is one byte.
class ShowingExperienceEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ShowingExperienceEvent>>* DAT_145a64c10;  // where requests come from

void BSTEventSource_UnregisterSink_5(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent_6(BSTValueEventSource<ShowingExperienceEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ShowingExperienceEvent>::~BSTValueEventSource()
{
    if (DAT_145a64c10) {
        BSTEventSource_UnregisterSink_5(DAT_145a64c10->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent_6(this);
    }
}

// src: RTTI (BSTValueEventSource<ShowingExperienceEvent>'s destructor, written out as a free function).
void BSTValueEventSource_dtor_3(BSTValueEventSource<ShowingExperienceEvent>* source)
{
    source->BSTValueEventSource<ShowingExperienceEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140a6d6a0

// @f4 0x140a6d720
// BSTGlobalEvent::EventSource<HUDNotificationEvent>::~EventSource<HUDNotificationEvent>
namespace f4m_140a6d730 {
namespace BSTGlobalEvent
{
    struct KillSDMEvent;
}

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

struct Member_140a6d730
{
    void BSTEventSource_dtor(); // destructor

    uint8_t unk00[8];
};

struct Manager_140a6d730;

extern Manager_140a6d730* DAT_145a64bf0; // the singleton

// The singleton that sinks the KillSDM event.
struct Manager_140a6d730 : BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
    void BSTGlobalEvent_EventSource_dtor();

    uint64_t         unk08;
    Member_140a6d730 member; // 0x10
};

// Destructor: destroys the member, runs the sink destructor and clears the singleton.
void Manager_140a6d730::BSTGlobalEvent_EventSource_dtor()
{
    member.BSTEventSource_dtor();
    this->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink();
    DAT_145a64bf0 = NULL;
}
}   // namespace f4m_140a6d730

// @f4 0x140a6d750
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >::~EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >
namespace f4m_140a6d760 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64c20;

struct EventSource140a6d760 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_2();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a6d760::BSTGlobalEvent_EventSource_dtor_2()
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_145a64c20 = NULL;
}
}   // namespace f4m_140a6d760

// @f4 0x140a6d780
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::~EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >
namespace f4m_140a6d790 {
struct RegisteredObject140a6d790 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_3(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a64c08;

void BSTGlobalEvent_EventSource_dtor_3(RegisteredObject140a6d790* self)
{
    BSTEventSource_dtor_3(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a64c08 = nullptr;
}
}   // namespace f4m_140a6d790

// @f4 0x140a6d7b0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::~EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >
namespace f4m_140a6d7c0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64c00;

struct EventSource140a6d7c0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_4();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_4(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a6d7c0::BSTGlobalEvent_EventSource_dtor_4()
{
    BSTEventSource_dtor_4(source);
    vftable = DAT_142c4b900;
    DAT_145a64c00 = NULL;
}
}   // namespace f4m_140a6d7c0

// @f4 0x140a6d7e0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >::~EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >
namespace f4m_140a6d7f0 {
struct RegisteredObject140a6d7f0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_5(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a64bf8;

void BSTGlobalEvent_EventSource_dtor_5(RegisteredObject140a6d7f0* self)
{
    BSTEventSource_dtor_5(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a64bf8 = nullptr;
}
}   // namespace f4m_140a6d7f0

// @f4 0x140a6d810
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >::~EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >
namespace f4m_140a6d820 {
struct RegisteredObject140a6d820 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_6(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a64c10;

void BSTGlobalEvent_EventSource_dtor_6(RegisteredObject140a6d820* self)
{
    BSTEventSource_dtor_6(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a64c10 = nullptr;
}
}   // namespace f4m_140a6d820

// @f4 0x140a6d840
// BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>::~EventSource<CanDisplayNextHUDObjective>
namespace f4m_140a6d850 {
struct RegisteredObject140a6d850 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_7(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a64c18;

void BSTGlobalEvent_EventSource_dtor_7(RegisteredObject140a6d850* self)
{
    BSTEventSource_dtor_7(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a64c18 = nullptr;
}
}   // namespace f4m_140a6d850

// @f4 0x140a6d870
// BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>::~EventSource<HUDExperienceUpdateEvent>
namespace f4m_140a6d880 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64be8;

struct EventSource140a6d880 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_8();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_8(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a6d880::BSTGlobalEvent_EventSource_dtor_8()
{
    BSTEventSource_dtor_8(source);
    vftable = DAT_142c4b900;
    DAT_145a64be8 = NULL;
}
}   // namespace f4m_140a6d880

// @f4 0x140a6d8a0
// BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>::~EventSource<HUDNotificationDisplayEvent>
namespace f4m_140a6d8b0 {
struct RegisteredObject140a6d8b0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_9(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a64c38;

void BSTGlobalEvent_EventSource_dtor_9(RegisteredObject140a6d8b0* self)
{
    BSTEventSource_dtor_9(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a64c38 = nullptr;
}
}   // namespace f4m_140a6d8b0

// @f4 0x140a6d8d0
// BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>::~EventSource<HUDObjectiveDisplayEvent>
namespace f4m_140a6d8e0 {
struct RegisteredObject140a6d8e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_10(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a64c30;

void BSTGlobalEvent_EventSource_dtor_10(RegisteredObject140a6d8e0* self)
{
    BSTEventSource_dtor_10(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a64c30 = nullptr;
}
}   // namespace f4m_140a6d8e0

// @f4 0x140a6d900
// BSTGlobalEvent::EventSource<HUDTutorialTextEvent>::~EventSource<HUDTutorialTextEvent>
namespace f4m_140a6d910 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64c28;

struct EventSource140a6d910 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_11();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_11(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a6d910::BSTGlobalEvent_EventSource_dtor_11()
{
    BSTEventSource_dtor_11(source);
    vftable = DAT_142c4b900;
    DAT_145a64c28 = NULL;
}
}   // namespace f4m_140a6d910

// @f4 0x140a6d930
// BSTGlobalEvent::EventSource<ShowingExperienceEvent>::~EventSource<ShowingExperienceEvent>
namespace f4m_140a6d940 {
// The object being initialised: a vtable, then the sink base at 0x10.
// src: RTTI (BSTEventSink<KillSDMEvent>)
struct SinkBase {
    unsigned char unknown00[0x38];  // 0x00
};

struct SinkObject {
    void* vtbl;                     // 0x00
    unsigned char unknown08[8];     // 0x08
    SinkBase base;                  // 0x10
};

extern "C" void BSTEventSource_dtor_12(SinkBase* base);
extern "C" void* DAT_142c4b900;  // ??_7BSTEventSink<KillSDMEvent>
extern "C" void* DAT_145a64c40;

// Initialises the sink: builds its base, installs the vtable and clears the
// registered sink.  src: reasoned name
void InitSink(SinkObject* self)
{
    BSTEventSource_dtor_12(&self->base);
    self->vtbl = &DAT_142c4b900;
    DAT_145a64c40 = 0;
}
}   // namespace f4m_140a6d940

// @f4 0x140a6d980
// HUDNotificationDisplayData::~HUDNotificationDisplayData
namespace f4m_140a6d990 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedStringCS_dtor(Object* obj);

void HUDNotificationDisplayData_dtor(Object* obj)
{
    BSFixedStringCS_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedStringCS_dtor(obj);
}
}   // namespace f4m_140a6d990

// @f4 0x140a6d9a0
// HUDNotificationDisplayEvent::~HUDNotificationDisplayEvent
namespace f4m_140a6d9b0 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HUDNotificationDisplayEvent_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140a6d9b0

// @f4 0x140a6d9d0
// HUDNotificationEvent::~HUDNotificationEvent
namespace f4m_140a6d9e0 {
uint64_t BSFixedStringCS_dtor(uint64_t);
uint64_t BSFixedString_dtor(uint64_t);

uint64_t HUDNotificationEvent_dtor(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x38);
    if (value1 == 0) {
        const uint64_t callResult1 = BSFixedStringCS_dtor((arg1 + 8));
        return BSFixedString_dtor(arg1);
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x38) = 0;
    const uint64_t callResult1 = BSFixedStringCS_dtor((arg1 + 8));
    return BSFixedString_dtor(arg1);
}
}   // namespace f4m_140a6d9e0

// @f4 0x140a6da00
// HUDObjectiveDisplayEvent::~HUDObjectiveDisplayEvent
namespace f4m_140a6da10 {
extern "C" void BSFixedStringCS_dtor(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void HUDObjectiveDisplayEvent_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor(self);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140a6da10

// @f4 0x140a6da20
// HUDQuestVaultBoySwfName::~HUDQuestVaultBoySwfName
namespace f4m_140a6da30 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void HUDQuestVaultBoySwfName_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a6da30

// @f4 0x140a6da40
// HUDTutorialTextEvent::~HUDTutorialTextEvent
namespace f4m_140a6da50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void HUDTutorialTextEvent_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a6da50

// @f4 0x140a6db30
// HUDNotificationDisplayData::operator=
namespace f4m_140a6db40 {
void BSFixedStringCS_op_assign(NiObject* object1, NiObject* object2);

NiObject* HUDNotificationDisplayData_op_assign(NiObject* object1, NiObject* object2)
{
    BSFixedStringCS_op_assign(object1, object2);
    BSFixedStringCS_op_assign(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_140a6db40

// @f4 0x140a6db60
// nsHUDTypes::ObjectiveData::operator=
namespace f4m_140a6db70 {
// src: reasoned name. A string followed by two bytes.
struct StringWithTwoBytes {
    void* string;   // 00
    uint8_t first;  // 08
    uint8_t second; // 09
};

void BSFixedStringCS_op_assign(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string and
// both bytes and returns the copy.
StringWithTwoBytes* nsHUDTypes_ObjectiveData_op_assign(StringWithTwoBytes* value, const StringWithTwoBytes* other)
{
    BSFixedStringCS_op_assign(&value->string, &other->string);
    value->first = other->first;
    value->second = other->second;
    return value;
}
}   // namespace f4m_140a6db70

// @f4 0x140a6dec0
// BSTCachedCalculation<<lambda_00dd95b4c8ca7c0a63aa535d2008ac6e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a6ded0 {
uint8_t lambda_00dd95b4_op_call(uint8_t* context);

struct CachedValue
{
    uint8_t value;
    bool ready;
    uint8_t unknown002[0x6];
    uint8_t context[1];
};

CachedValue* BSTCachedCalculation_op_call(CachedValue* object)
{
    if (!object->ready)
    {
        uint8_t computed = lambda_00dd95b4_op_call(object->context);
        bool stillNotReady = !object->ready;
        object->value = computed;
        if (stillNotReady)
            object->ready = true;
    }
    return object;
}
}   // namespace f4m_140a6ded0

// @f4 0x140a6df40
// BSTCachedCalculation<<lambda_1beeb77a8f08ad88852ac5bdc70d1e9a> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a6df50 {
// _lambda_1beeb77a8f08ad88852ac5bdc70d1e9a_: computes the value (its type has no name in C++).
struct Calculation1beeb77a8f08ad88852ac5bdc70d1e9a {
    void* owner;  // the captured object

    // _lambda_1beeb77a8f08ad88852ac5bdc70d1e9a_::operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_1beeb77a_op_call();
};

// BSTCachedCalculation<_lambda_1beeb77a8f08ad88852ac5bdc70d1e9a_>: a value computed on first use.
struct CachedCalculation1beeb77a8f08ad88852ac5bdc70d1e9a {
    bool value;
    bool cached;
    Calculation1beeb77a8f08ad88852ac5bdc70d1e9a calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_op_call_2();
};

// Computes the value the first time and returns it.
bool& CachedCalculation1beeb77a8f08ad88852ac5bdc70d1e9a::BSTCachedCalculation_op_call_2()
{
    if (!cached) {
        value = calculation.lambda_1beeb77a_op_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6df50

// @f4 0x140a6df80
// BSTCachedCalculation<<lambda_3d999affbd9235e74a929e678753b667> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a6df90 {
// _lambda_3d999affbd9235e74a929e678753b667_: computes the value (its type has no name in C++).
struct Calculation3d999affbd9235e74a929e678753b667 {
    void* owner;  // the captured object

    // _lambda_3d999affbd9235e74a929e678753b667_::operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_3d999aff_op_call();
};

// BSTCachedCalculation<_lambda_3d999affbd9235e74a929e678753b667_>: a value computed on first use.
struct CachedCalculation3d999affbd9235e74a929e678753b667 {
    bool value;
    bool cached;
    Calculation3d999affbd9235e74a929e678753b667 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_op_call_3();
};

// Computes the value the first time and returns it.
bool& CachedCalculation3d999affbd9235e74a929e678753b667::BSTCachedCalculation_op_call_3()
{
    if (!cached) {
        value = calculation.lambda_3d999aff_op_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6df90

// @f4 0x140a6dfe0
// BSTCachedCalculation<<lambda_7e4df549f1fe3a668cbc69fb44eb09da> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a6dff0 {
unsigned char lambda_7e4df549_op_call(void* object);

struct FlaggedValue {
    uint8_t value;
    uint8_t initialized;
    uint16_t field_2;
    uint32_t field_4;
    uint64_t field_8;
};

FlaggedValue* BSTCachedCalculation_op_call_4(FlaggedValue* object)
{
    if (object->initialized == 0) {
        object->value = lambda_7e4df549_op_call(&object->field_8);
        if (object->initialized == 0) {
            object->initialized = 1;
        }
    }
    return object;
}
}   // namespace f4m_140a6dff0

// @f4 0x140a6e020
// BSTCachedCalculation<<lambda_8228188a208cfa56238c454f2b1538a0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a6e030 {
// _lambda_8228188a208cfa56238c454f2b1538a0_: computes the value (its type has no name in C++).
struct Calculation8228188a208cfa56238c454f2b1538a0 {
    void* owner;  // the captured object

    // _lambda_8228188a208cfa56238c454f2b1538a0_::operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_8228188a_op_call();
};

// BSTCachedCalculation<_lambda_8228188a208cfa56238c454f2b1538a0_>: a value computed on first use.
struct CachedCalculation8228188a208cfa56238c454f2b1538a0 {
    bool value;
    bool cached;
    Calculation8228188a208cfa56238c454f2b1538a0 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_op_call_5();
};

// Computes the value the first time and returns it.
bool& CachedCalculation8228188a208cfa56238c454f2b1538a0::BSTCachedCalculation_op_call_5()
{
    if (!cached) {
        value = calculation.lambda_8228188a_op_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6e030

// @f4 0x140a6e0a0
// BSTCachedCalculation<<lambda_a798ac73dd199e8f73b89c7c69881aa7> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a6e0b0 {
// _lambda_a798ac73dd199e8f73b89c7c69881aa7_: computes the value (its type has no name in C++).
struct Calculationa798ac73dd199e8f73b89c7c69881aa7 {
    void* owner;  // the captured object

    // _lambda_a798ac73dd199e8f73b89c7c69881aa7_::operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_a798ac73_op_call();
};

// BSTCachedCalculation<_lambda_a798ac73dd199e8f73b89c7c69881aa7_>: a value computed on first use.
struct CachedCalculationa798ac73dd199e8f73b89c7c69881aa7 {
    bool value;
    bool cached;
    Calculationa798ac73dd199e8f73b89c7c69881aa7 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_op_call_6();
};

// Computes the value the first time and returns it.
bool& CachedCalculationa798ac73dd199e8f73b89c7c69881aa7::BSTCachedCalculation_op_call_6()
{
    if (!cached) {
        value = calculation.lambda_a798ac73_op_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6e0b0

// @f4 0x140a6e0e0
// BSTCachedCalculation<<lambda_ac7b54eca7608b00ba48ee7ac6682a08> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a6e0f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

void BSFixedString_ctor(void*, void*);
void BSFixedString_ctor_2(Object*, void*);
void BSFixedString_dtor(void*);
void BSFixedString_op_assign(Object*, void*);

Object* BSTCachedCalculation_op_call_7(Object* apArg1)
{
    __int64 tmp;
    if (apArg1->m8 == 0)
    {
        BSFixedString_ctor(&tmp, apArg1->m10);
        if (apArg1->m8 != 0)
        {
            BSFixedString_op_assign(apArg1, &tmp);
            BSFixedString_dtor(&tmp);
            return apArg1;
        }
        BSFixedString_ctor_2(apArg1, &tmp);
        apArg1->m8 = 1;
        BSFixedString_dtor(&tmp);
    }
    return apArg1;
}
}   // namespace f4m_140a6e0f0

// @f4 0x140a6e1a0
// BSTCachedCalculation<<lambda_e1192457b1dfb72cbbede24aeed85ccc> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a6e1b0 {
// _lambda_e1192457b1dfb72cbbede24aeed85ccc_: computes the value (its type has no name in C++).
struct Calculatione1192457b1dfb72cbbede24aeed85ccc {
    void* owner;  // the captured object

    // _lambda_e1192457b1dfb72cbbede24aeed85ccc_::operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_e1192457_op_call();
};

// BSTCachedCalculation<_lambda_e1192457b1dfb72cbbede24aeed85ccc_>: a value computed on first use.
struct CachedCalculatione1192457b1dfb72cbbede24aeed85ccc {
    bool value;
    bool cached;
    Calculatione1192457b1dfb72cbbede24aeed85ccc calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_op_call_8();
};

// Computes the value the first time and returns it.
bool& CachedCalculatione1192457b1dfb72cbbede24aeed85ccc::BSTCachedCalculation_op_call_8()
{
    if (!cached) {
        value = calculation.lambda_e1192457_op_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6e1b0

// @f4 0x140a6e1e0
// BSTCachedCalculation<<lambda_f313a7d94a8e69c7603a027283ca3c4a> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a6e1f0 {
// _lambda_f313a7d94a8e69c7603a027283ca3c4a_: computes the value (its type has no name in C++).
struct Calculationf313a7d94a8e69c7603a027283ca3c4a {
    void* owner;  // the captured object

    // _lambda_f313a7d94a8e69c7603a027283ca3c4a_::operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_f313a7d9_op_call();
};

// BSTCachedCalculation<_lambda_f313a7d94a8e69c7603a027283ca3c4a_>: a value computed on first use.
struct CachedCalculationf313a7d94a8e69c7603a027283ca3c4a {
    bool value;
    bool cached;
    Calculationf313a7d94a8e69c7603a027283ca3c4a calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_op_call_9();
};

// Computes the value the first time and returns it.
bool& CachedCalculationf313a7d94a8e69c7603a027283ca3c4a::BSTCachedCalculation_op_call_9()
{
    if (!cached) {
        value = calculation.lambda_f313a7d9_op_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6e1f0

// @f4 0x140a6e220
// BSTCachedCalculation<<lambda_f9bdea5afe0439879a1da2862c6abb1f> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a6e230 {
// _lambda_f9bdea5afe0439879a1da2862c6abb1f_: computes the value (its type has no name in C++).
struct Calculationf9bdea5afe0439879a1da2862c6abb1f {
    void* owner;  // the captured object

    // _lambda_f9bdea5afe0439879a1da2862c6abb1f_::operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_f9bdea5a_op_call();
};

// BSTCachedCalculation<_lambda_f9bdea5afe0439879a1da2862c6abb1f_>: a value computed on first use.
struct CachedCalculationf9bdea5afe0439879a1da2862c6abb1f {
    bool value;
    bool cached;
    Calculationf9bdea5afe0439879a1da2862c6abb1f calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_op_call_10();
};

// Computes the value the first time and returns it.
bool& CachedCalculationf9bdea5afe0439879a1da2862c6abb1f::BSTCachedCalculation_op_call_10()
{
    if (!cached) {
        value = calculation.lambda_f9bdea5a_op_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6e230

// @f4 0x140a6e270
// BSTEventSink<HUDNotificationEvent>::`scalar deleting destructor'
namespace f4m_140a6e280 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HUDNotificationEvent;

// src: RTTI (BSTEventSink<HUDNotificationEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDNotificationEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a6e280

// @f4 0x140a6e2c0
// BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140a6e2d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d177a8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d177a8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a6e2d0

// @f4 0x140a6e310
// BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140a6e320 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d17718[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_142d17718;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a6e320

// @f4 0x140a6e360
// BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140a6e370 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d176b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_142d176b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a6e370

// @f4 0x140a6e3b0
// BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::`scalar deleting destructor'
namespace f4m_140a6e3c0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d176e8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140a6e3c0 {
    const void* const* vftable;

    EventSink140a6e3c0* BSTEventSink_scalar_deleting_destructor_5(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140a6e3c0* EventSink140a6e3c0::BSTEventSink_scalar_deleting_destructor_5(uint32_t flags)
{
    vftable = DAT_142d176e8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a6e3c0

// @f4 0x140a6e400
// BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> >::`scalar deleting destructor'
namespace f4m_140a6e410 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d17688[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    *self = DAT_142d17688;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a6e410

// @f4 0x140a6e450
// BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> >::`scalar deleting destructor'
namespace f4m_140a6e460 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d17748[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_7(void** self, uint32_t flags) {
    *self = DAT_142d17748;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a6e460

// @f4 0x140a6e4a0
// BSTEventSink<CanDisplayNextHUDObjective>::`scalar deleting destructor'
namespace f4m_140a6e4b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CanDisplayNextHUDObjective;

// src: RTTI (BSTEventSink<CanDisplayNextHUDObjective>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_8(unsigned int flags);
};

template <>
void* BSTEventSink<CanDisplayNextHUDObjective>::BSTEventSink_scalar_deleting_destructor_8(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a6e4b0

// @f4 0x140a6e4f0
// BSTEventSink<HUDExperienceUpdateEvent>::`scalar deleting destructor'
namespace f4m_140a6e500 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDExperienceUpdateEvent;

// src: RTTI (BSTEventSink<HUDExperienceUpdateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_9(unsigned int flags);
};

template <>
void* BSTEventSink<HUDExperienceUpdateEvent>::BSTEventSink_scalar_deleting_destructor_9(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a6e500

// @f4 0x140a6e540
// BSTValueEventSink<CanDisplayNextHUDObjective>::`scalar deleting destructor'
namespace f4m_140a6e550 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (CanDisplayNextHUDObjective): the event; its value is one byte.
class CanDisplayNextHUDObjective {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<CanDisplayNextHUDObjective>* DAT_145a64c18;  // the event's value source

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<CanDisplayNextHUDObjective>::~BSTValueEventSink()
{
    if (DAT_145a64c18) {
        BSTEventSource_UnregisterSink(DAT_145a64c18->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<CanDisplayNextHUDObjective>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<CanDisplayNextHUDObjective>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<CanDisplayNextHUDObjective>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<CanDisplayNextHUDObjective>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a6e550

// @f4 0x140a6e5d0
// BSTValueEventSource<ExperienceMeterDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a6e5e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a6e5e0

// @f4 0x140a6e630
// BSTValueEventSource<HUDNotificationDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a6e640 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor_4(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor_4(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a6e640

// @f4 0x140a6e8a0
// BSTValueEventSource<ShowingExperienceEvent>::`scalar deleting destructor'
namespace f4m_140a6e8b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor_3(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor_3(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a6e8b0

// @f4 0x140a6e900
// BSTGlobalEvent::EventSource<HUDNotificationEvent>::`scalar deleting destructor'
namespace f4m_140a6e910 {
extern void* DAT_145a64bf0;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDNotificationEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDNotificationEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64bf0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6e910

// @f4 0x140a6e970
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >::`scalar deleting destructor'
namespace f4m_140a6e980 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a64c20;

struct EventSource140a6e980 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a6e980* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a6e980* EventSource140a6e980::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_145a64c20 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a6e980

// @f4 0x140a6e9e0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140a6e9f0 {
extern void* DAT_145a64c08;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_3(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDNotificationDisplayEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDNotificationDisplayEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_3(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64c08 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6e9f0

// @f4 0x140a6ea50
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140a6ea60 {
extern void* DAT_145a64c00;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_4(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDObjectiveDisplayEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDObjectiveDisplayEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_4(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64c00 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6ea60

// @f4 0x140a6eac0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >::`scalar deleting destructor'
namespace f4m_140a6ead0 {
extern void* DAT_145a64bf8;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_5(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDTutorialTextEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDTutorialTextEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_5(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64bf8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6ead0

// @f4 0x140a6eb30
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >::`scalar deleting destructor'
namespace f4m_140a6eb40 {
extern void* DAT_145a64c10;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_6(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingExperienceEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingExperienceEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_6(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64c10 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6eb40

// @f4 0x140a6eba0
// BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>::`scalar deleting destructor'
namespace f4m_140a6ebb0 {
extern void* DAT_145a64c18;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_7(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfCanDisplayNextHUDObjective; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfCanDisplayNextHUDObjective(void* object, uint32_t flags) {
    BSTEventSource_dtor_7(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64c18 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6ebb0

// @f4 0x140a6ec10
// BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>::`scalar deleting destructor'
namespace f4m_140a6ec20 {
extern void* DAT_145a64be8;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_8(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDExperienceUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDExperienceUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_8(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64be8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6ec20

// @f4 0x140a6ec80
// BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a6ec90 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a64c38;

struct EventSource140a6ec90 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a6ec90* BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_9(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a6ec90* EventSource140a6ec90::BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(uint32_t flags)
{
    BSTEventSource_dtor_9(source);
    vftable = DAT_142c4b900;
    DAT_145a64c38 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a6ec90

// @f4 0x140a6ecf0
// BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a6ed00 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a64c30;

struct EventSource140a6ed00 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a6ed00* BSTGlobalEvent_EventSource_scalar_deleting_destructor_3(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_10(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a6ed00* EventSource140a6ed00::BSTGlobalEvent_EventSource_scalar_deleting_destructor_3(uint32_t flags)
{
    BSTEventSource_dtor_10(source);
    vftable = DAT_142c4b900;
    DAT_145a64c30 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a6ed00

// @f4 0x140a6ed60
// BSTGlobalEvent::EventSource<HUDTutorialTextEvent>::`scalar deleting destructor'
namespace f4m_140a6ed70 {
extern void* DAT_145a64c28;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_11(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDTutorialTextEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDTutorialTextEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_11(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64c28 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6ed70

// @f4 0x140a6edd0
// BSTGlobalEvent::EventSource<ShowingExperienceEvent>::`scalar deleting destructor'
namespace f4m_140a6ede0 {
extern void* DAT_145a64c40;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_12(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingExperienceEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingExperienceEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_12(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64c40 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6ede0

// @f4 0x140a6ee40
// HUDNotificationDisplayData::`scalar deleting destructor'
namespace f4m_140a6ee50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedStringCS_dtor(void* ptr);
void BSFixedStringCS_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* HUDNotificationDisplayData_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedStringCS_dtor(self + 8);
    BSFixedStringCS_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a6ee50

// @f4 0x140a6eeb0
// HUDNotificationsModel::`scalar deleting destructor'
namespace f4m_140a6eec0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDNotificationsModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDNotificationsModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDNotificationsModel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a6eec0

// @f4 0x140a6ef10
// nsHUDTypes::NotificationInfo::`scalar deleting destructor'
namespace f4m_140a6ef20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void nsHUDTypes_NotificationInfo_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* nsHUDTypes_NotificationInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    nsHUDTypes_NotificationInfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a6ef20

// @f4 0x140a6ef70
// nsHUDTypes::ObjectiveData::`scalar deleting destructor'
namespace f4m_140a6ef80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* nsHUDTypes_ObjectiveData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedStringCS_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a6ef80

// @f4 0x140a6efd0
// BSTArray<BSTEventSink<HUDNotificationEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a6efe0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a6efe0

// @f4 0x140a6f030
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a6f040 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a6f040

// @f4 0x140a6f090
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a6f0a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a6f0a0

// @f4 0x140a6f0f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a6f100 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a6f100

// @f4 0x140a6f150
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a6f160 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a6f160

// @f4 0x140a6f1b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a6f1c0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_7(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a6f1c0

// @f4 0x140a6f210
// BSTArray<BSTEventSink<CanDisplayNextHUDObjective> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a6f220 {
struct ArrayEntry;

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ArrayEntry** Slot(uint32_t index) const
    {
        return static_cast<ArrayEntry**>(allocator.data) + index;
    }
};

template <class Item>
inline void CopyConstructEntry(Item* destination, const Item& source)
{
    new (destination) Item(source);
}

uint32_t BSTArray_Add_8(EntryArray* array, ArrayEntry* const& value)
{
    const uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(value));
    if (index != UINT32_MAX)
        CopyConstructEntry(array->Slot(index), value);
    return index;
}
}   // namespace f4m_140a6f220

// @f4 0x140a6f270
// BSTArray<BSTEventSink<HUDExperienceUpdateEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a6f280 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_9(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a6f280

// @f4 0x140a6f2d0
// BSTArray<BSTEventSink<HUDNotificationDisplayEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a6f2e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_10(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a6f2e0

// @f4 0x140a6f330
// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a6f340 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_11(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a6f340

// @f4 0x140a6f390
// BSTArray<BSTEventSink<HUDTutorialTextEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a6f3a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_12(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a6f3a0

// @f4 0x140a6f3f0
// BSTArray<BSTEventSink<ShowingExperienceEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a6f400 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_13(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a6f400

// @f4 0x140a6f450
// BSTArray<BSTEventSink<HUDNotificationEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f460 {
struct BSTEventSinkHUDNotificationEvent;  // BSTEventSink<HUDNotificationEvent>

// BSTArray<BSTEventSink<HUDNotificationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDNotificationEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDNotificationEvent*));
}
}   // namespace f4m_140a6f460

// @f4 0x140a6f490
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f4a0 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective*));
}
}   // namespace f4m_140a6f4a0

// @f4 0x140a6f4d0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f4e0 {
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent*));
}
}   // namespace f4m_140a6f4e0

// @f4 0x140a6f510
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f520 {
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent*));
}
}   // namespace f4m_140a6f520

// @f4 0x140a6f550
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f560 {
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent;  // BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent*));
}
}   // namespace f4m_140a6f560

// @f4 0x140a6f590
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f5a0 {
struct BSTEventSinkBSTValueRequestEventShowingExperienceEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingExperienceEvent*));
}
}   // namespace f4m_140a6f5a0

// @f4 0x140a6f5d0
// BSTArray<BSTEventSink<CanDisplayNextHUDObjective> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f5e0 {
struct BSTEventSinkCanDisplayNextHUDObjective;  // BSTEventSink<CanDisplayNextHUDObjective>

// BSTArray<BSTEventSink<CanDisplayNextHUDObjective>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCanDisplayNextHUDObjectivePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCanDisplayNextHUDObjective*));
}
}   // namespace f4m_140a6f5e0

// @f4 0x140a6f610
// BSTArray<BSTEventSink<HUDExperienceUpdateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f620 {
struct BSTEventSinkHUDExperienceUpdateEvent;  // BSTEventSink<HUDExperienceUpdateEvent>

// BSTArray<BSTEventSink<HUDExperienceUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExperienceUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDExperienceUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDExperienceUpdateEvent*));
}
}   // namespace f4m_140a6f620

// @f4 0x140a6f650
// BSTArray<BSTEventSink<HUDNotificationDisplayEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f660 {
struct BSTEventSinkHUDNotificationDisplayEvent;  // BSTEventSink<HUDNotificationDisplayEvent>

// BSTArray<BSTEventSink<HUDNotificationDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDNotificationDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDNotificationDisplayEvent*));
}
}   // namespace f4m_140a6f660

// @f4 0x140a6f690
// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f6a0 {
struct BSTEventSinkHUDObjectiveDisplayEvent;  // BSTEventSink<HUDObjectiveDisplayEvent>

// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDObjectiveDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDObjectiveDisplayEvent*));
}
}   // namespace f4m_140a6f6a0

// @f4 0x140a6f6d0
// BSTArray<BSTEventSink<HUDTutorialTextEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f6e0 {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDTutorialTextEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDTutorialTextEvent*));
}
}   // namespace f4m_140a6f6e0

// @f4 0x140a6f710
// BSTArray<BSTEventSink<ShowingExperienceEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f720 {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingExperienceEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingExperienceEvent*));
}
}   // namespace f4m_140a6f720

// @f4 0x140a6f750
// BSTArray<nsHUDTypes::NotificationInfo,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f760 {
// A BSTArray of 0x70-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray70 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x70-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(HeapArray70* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x70);
}
}   // namespace f4m_140a6f760

// @f4 0x140a6f790
// BSTArray<nsHUDTypes::ObjectiveData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a6f7a0 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_140a6f7a0

// @f4 0x140a6f8b0
// BSTValueEventSource<HUDNotificationDisplayEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a6f8c0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Opt_a6f8c0 {
    uint64_t s1;
    uint64_t s2;
    uint8_t has;
    uint8_t unk11[7];
};

struct Mgr_a6f8c0 {
    uint8_t unk00[0x10];
    uint8_t sub10[8];
};

struct Obj_a6f8c0 {
    uint8_t unk00[8];
    uint64_t s1;
    uint64_t s2;
    uint8_t has;
    uint8_t unk19[7];
    BSSpinLock lock;
};

extern Mgr_a6f8c0* DAT_145a64c38;
extern uint8_t DAT_145a650b0;
extern uint8_t* DAT_1458cec18;

extern "C" void __fastcall BSFixedStringCS_ctor(uint64_t* dst, uint64_t* src);
extern "C" void __fastcall BSFixedStringCS_dtor(uint64_t* s);
extern "C" Mgr_a6f8c0* __fastcall BSTGlobalEvent_EventSource_ctor_9(void* p1, void* p2);
extern "C" void __fastcall BSTEventSource_Notify_3(void* sub, Opt_a6f8c0* opt);

void __fastcall target_140a6f8c0(Obj_a6f8c0* self) {
    LockGuard guard(&self->lock);
    if (self->has) {
        Opt_a6f8c0 opt;
        opt.has = 0;
        BSFixedStringCS_ctor(&opt.s1, &self->s1);
        BSFixedStringCS_ctor(&opt.s2, &self->s2);
        opt.has = 1;
        Mgr_a6f8c0* mgr = DAT_145a64c38;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_ctor_9(&DAT_145a650b0, DAT_1458cec18 + 0x10);
            DAT_145a64c38 = mgr;
        }
        BSTEventSource_Notify_3(mgr->sub10, &opt);
        if (opt.has) {
            BSFixedStringCS_dtor(&opt.s2);
            BSFixedStringCS_dtor(&opt.s1);
        }
    } else {
        Opt_a6f8c0 opt2;
        opt2.has = 0;
        Mgr_a6f8c0* mgr = DAT_145a64c38;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_ctor_9(&DAT_145a650b0, DAT_1458cec18 + 0x10);
            DAT_145a64c38 = mgr;
        }
        BSTEventSource_Notify_3(mgr->sub10, &opt2);
        if (opt2.has) {
            BSFixedStringCS_dtor(&opt2.s2);
            BSFixedStringCS_dtor(&opt2.s1);
        }
    }
}
}   // namespace f4m_140a6f8c0

// @f4 0x140a6f9e0
// BSTValueEventSource<HUDObjectiveDisplayEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a6f9f0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Opt_a6f9f0 {
    uint64_t str;
    uint8_t b0;
    uint8_t b1;
    uint8_t unk0a[6];
    uint8_t has;
    uint8_t unk11[7];
};

struct Mgr_a6f9f0 {
    uint8_t unk00[0x10];
    uint8_t sub10[8];
};

struct Obj_a6f9f0 {
    uint8_t unk00[8];
    uint64_t str;
    uint8_t b0;
    uint8_t b1;
    uint8_t unk12[6];
    uint8_t has;
    uint8_t unk19[7];
    BSSpinLock lock;
};

extern Mgr_a6f9f0* DAT_145a64c30;
extern uint8_t DAT_145a65040;
extern uint8_t* DAT_1458cec18;

extern "C" void __fastcall BSFixedStringCS_ctor(uint64_t* dst, uint64_t* src);
extern "C" void __fastcall BSFixedStringCS_dtor(uint64_t* s);
extern "C" Mgr_a6f9f0* __fastcall BSTGlobalEvent_EventSource_ctor_10(void* p1, void* p2);
extern "C" void __fastcall BSTEventSource_Notify_4(void* sub, Opt_a6f9f0* opt);

void __fastcall target_140a6f9f0(Obj_a6f9f0* self) {
    LockGuard guard(&self->lock);
    if (self->has) {
        Opt_a6f9f0 opt;
        opt.has = 0;
        BSFixedStringCS_ctor(&opt.str, &self->str);
        opt.has = 1;
        opt.b0 = self->b0;
        opt.b1 = self->b1;
        Mgr_a6f9f0* mgr = DAT_145a64c30;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_ctor_10(&DAT_145a65040, DAT_1458cec18 + 0x10);
            DAT_145a64c30 = mgr;
        }
        BSTEventSource_Notify_4(mgr->sub10, &opt);
        if (opt.has) {
            BSFixedStringCS_dtor(&opt.str);
        }
    } else {
        Opt_a6f9f0 opt2;
        opt2.has = 0;
        Mgr_a6f9f0* mgr = DAT_145a64c30;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_ctor_10(&DAT_145a65040, DAT_1458cec18 + 0x10);
            DAT_145a64c30 = mgr;
        }
        BSTEventSource_Notify_4(mgr->sub10, &opt2);
        if (opt2.has) {
            BSFixedStringCS_dtor(&opt2.str);
        }
    }
}
}   // namespace f4m_140a6f9f0

// @f4 0x140a6faf0
// BSTValueEventSource<HUDQuestVaultBoySwfName>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a6fb00 {
// Two-word key taken from the owner and handed to a work entry.
struct Key {
    uint32_t unk00;
    uint32_t unk04;
};

// Work entry: a payload pointer and a flag telling whether it was filled in.
struct Entry {
    Entry() : valid(false) {}

    void* payload;
    bool valid;
};

// Inner object of the manager that queues entries.
struct Sink {
    uint32_t unk00;
};

// Queues work entries; the sink sits at +0x10.
struct Manager {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Sink sink;
};

// The object this function runs on.
struct Owner {
    uint32_t unk00;
    uint32_t unk04;
    Key key;
    bool enabled;
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
void BSFixedString_ctor(Entry* entry, Key* key);
Manager* BSTGlobalEvent_EventSource_ctor_14(void* type, void* context);
void BSTEventSource_Notify_5(Sink* sink, Entry* entry);
void BSFixedString_dtor(Entry* entry);

extern char DAT_145a61d10;
extern uint8_t* DAT_1458cec18;
extern Manager* DAT_145a61b80;

// Queues one work entry built from the owner's key, then releases the lock.
void BSTValueEventSource_BroadcastEvent_4(Owner* self)
{
    BSSpinLock* held = &self->lock;
    BSSpinLock_Lock(held, 0);

    if (self->enabled) {
        Entry entry;
        BSFixedString_ctor(&entry, &self->key);
        entry.valid = true;
        Manager* manager = DAT_145a61b80;
        if (manager == 0) {
            manager = BSTGlobalEvent_EventSource_ctor_14(&DAT_145a61d10, DAT_1458cec18 + 0x10);
            DAT_145a61b80 = manager;
        }
        BSTEventSource_Notify_5(&manager->sink, &entry);
        if (entry.valid)
            BSFixedString_dtor(&entry);
    } else {
        Entry entry;
        Manager* manager = DAT_145a61b80;
        if (manager == 0) {
            manager = BSTGlobalEvent_EventSource_ctor_14(&DAT_145a61d10, DAT_1458cec18 + 0x10);
            DAT_145a61b80 = manager;
        }
        BSTEventSource_Notify_5(&manager->sink, &entry);
        if (entry.valid)
            BSFixedString_dtor(&entry);
    }

    if (held != 0) {
        uint32_t previous = held->lockCount;
        uint32_t remaining = previous - 1;
        if (remaining == 0) {
            held->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&held->lockCount, remaining, previous);
        } else {
            _InterlockedDecrement((long*)&held->lockCount);
        }
    }
}
}   // namespace f4m_140a6fb00

// @f4 0x140a6fbf0
// BSTValueEventSource<HUDTutorialTextEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a6fc00 {
// The unit already defines Blocker, Entry and Key for an earlier match in this file, so they stay
// incomplete here; this function only forwards pointers to them and converts at the call boundary.
struct Blocker;
struct Entry;
struct Key;

// Key read out of the publisher: two words.
struct RequestKey
{
    uint32_t unk00;
    uint32_t unk04;
};

// Work request built on the stack and handed to the manager.
struct Request
{
    Request() : valid(false) {}

    void* unk00;   // 00
    bool valid;    // 08
};

// Inner object of the manager that receives the requests.
struct TaskSink
{
    uint32_t unk00;
};

struct TaskManager
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    TaskSink sink;    // 10
};

// Word plus reference count kept at 0x18 of the publisher.
struct RefBlock
{
    uint32_t unk00;       // 00
    volatile long count;  // 04
};

// The object the entry point works on.
struct Publisher
{
    uint32_t unk00;
    uint32_t unk04;
    RequestKey key;    // 08
    bool enabled;      // 10
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
    RefBlock blocker;  // 18
};

void BSSpinLock_Lock(Blocker* blocker, int mode);
void BSFixedString_ctor(Entry* entry, Key* key);
void BSFixedString_dtor(Entry* entry);
TaskManager* BSTGlobalEvent_EventSource_ctor_11(void* type, void* context);
void BSTEventSource_Notify_6(void* target, Request* request);

extern char DAT_145a64fd0;
extern uint8_t* DAT_1458cec18;
extern TaskManager* DAT_145a64c28;

// Publishes a work request to the second manager, then drops the publisher's block reference.
void BSTValueEventSource_BroadcastEvent_5(Publisher* self)
{
    RefBlock* blocker = &self->blocker;
    BSSpinLock_Lock((Blocker*)blocker, 0);

    if (self->enabled) {
        Request request;
        BSFixedString_ctor((Entry*)&request, (Key*)&self->key);
        request.valid = true;
        TaskManager* manager = DAT_145a64c28;
        if (manager == 0) {
            manager = BSTGlobalEvent_EventSource_ctor_11(&DAT_145a64fd0, DAT_1458cec18 + 0x10);
            DAT_145a64c28 = manager;
        }
        BSTEventSource_Notify_6(&manager->sink, &request);
        if (request.valid)
            BSFixedString_dtor((Entry*)&request);
    } else {
        Request request;
        TaskManager* manager = DAT_145a64c28;
        if (manager == 0) {
            manager = BSTGlobalEvent_EventSource_ctor_11(&DAT_145a64fd0, DAT_1458cec18 + 0x10);
            DAT_145a64c28 = manager;
        }
        BSTEventSource_Notify_6(&manager->sink, &request);
        if (request.valid)
            BSFixedString_dtor((Entry*)&request);
    }

    if (blocker != 0) {
        long expected = blocker->count;
        long next = expected - 1;
        if (next == 0) {
            blocker->unk00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&blocker->count, next, expected);
        } else {
            _InterlockedDecrement(&blocker->count);
        }
    }
}
}   // namespace f4m_140a6fc00

// @f4 0x140a6fcf0
// BSTValueEventSource<ShowingExperienceEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a6fd00 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a64c40;
extern char DAT_145a65120;
extern char* DAT_1458cec18;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ctor_12(void* table, char* name);
void BSTEventSource_Notify_7(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BroadcastEvent_6(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a64c40)
            DAT_145a64c40 = BSTGlobalEvent_EventSource_ctor_12(&DAT_145a65120, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_7(&DAT_145a64c40->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a64c40)
            DAT_145a64c40 = BSTGlobalEvent_EventSource_ctor_12(&DAT_145a65120, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_7(&DAT_145a64c40->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140a6fd00

// @f4 0x140a6fdc0
// BSTArray<BSTEventSink<HUDNotificationEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a6fdd0 {
struct BSTEventSinkHUDNotificationEvent;  // BSTEventSink<HUDNotificationEvent>

// BSTArray<BSTEventSink<HUDNotificationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDNotificationEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fdd0

// @f4 0x140a6fdf0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a6fe00 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fe00

// @f4 0x140a6fe20
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a6fe30 {
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fe30

// @f4 0x140a6fe50
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a6fe60 {
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fe60

// @f4 0x140a6fe80
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a6fe90 {
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent;  // BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fe90

// @f4 0x140a6feb0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a6fec0 {
struct BSTEventSinkBSTValueRequestEventShowingExperienceEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fec0

// @f4 0x140a6fee0
// BSTArray<BSTEventSink<CanDisplayNextHUDObjective> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a6fef0 {
struct BSTEventSinkCanDisplayNextHUDObjective;  // BSTEventSink<CanDisplayNextHUDObjective>

// BSTArray<BSTEventSink<CanDisplayNextHUDObjective>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCanDisplayNextHUDObjectivePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6fef0

// @f4 0x140a6ff10
// BSTArray<BSTEventSink<HUDExperienceUpdateEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a6ff20 {
struct BSTEventSinkHUDExperienceUpdateEvent;  // BSTEventSink<HUDExperienceUpdateEvent>

// BSTArray<BSTEventSink<HUDExperienceUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExperienceUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDExperienceUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6ff20

// @f4 0x140a6ff40
// BSTArray<BSTEventSink<HUDNotificationDisplayEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a6ff50 {
struct BSTEventSinkHUDNotificationDisplayEvent;  // BSTEventSink<HUDNotificationDisplayEvent>

// BSTArray<BSTEventSink<HUDNotificationDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDNotificationDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6ff50

// @f4 0x140a6ff70
// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a6ff80 {
struct BSTEventSinkHUDObjectiveDisplayEvent;  // BSTEventSink<HUDObjectiveDisplayEvent>

// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDObjectiveDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6ff80

// @f4 0x140a6ffa0
// BSTArray<BSTEventSink<HUDTutorialTextEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a6ffb0 {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDTutorialTextEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a6ffb0

// @f4 0x140a6ffd0
// BSTArray<BSTEventSink<ShowingExperienceEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a6ffe0 {
// A BSTArray with the heap allocator: the allocator's block followed by the element count.
struct BSTHeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name (BSTArray::clear: empties the array, optionally releasing its block)
void BSTHeapArray_Clear(BSTHeapArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140a6ffe0

// @f4 0x140a70000
// BSTArray<nsHUDTypes::NotificationInfo,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a70010 {
extern "C" void nsHUDTypes_NotificationInfo_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
    uint64_t v12;
    uint64_t v13;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                nsHUDTypes_NotificationInfo_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140a70010

// @f4 0x140a70070
// BSTArray<nsHUDTypes::ObjectiveData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a70080 {
extern "C" void BSFixedStringCS_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedStringCS_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140a70080

// @f4 0x140a700e0
// BSTObjectArena<ExperienceModelData,BSTObjectArenaHeapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140a700f0 {
struct QueueElem_140a700f0 {
    uint64_t payload[5];
};

struct QueuePage_140a700f0 {
    QueueElem_140a700f0 items[32];
    QueuePage_140a700f0* next;
};

struct PagedQueue_140a700f0 {
    QueuePage_140a700f0* headPage;
    QueuePage_140a700f0** tailNextPtr;
    QueuePage_140a700f0* tailPage;
    QueuePage_140a700f0* freePages;
    QueueElem_140a700f0* writePtr;
    QueueElem_140a700f0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140a700f0* queue, QueuePage_140a700f0* page);

inline void PagedQueue_140a700f0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a700f0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_140a700f0(PagedQueue_140a700f0* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140a700f0* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140a700f0

// @f4 0x140a70210
// BSTObjectArena<ExperienceModelData,BSTObjectArenaHeapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140a70220 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Item_140a70220 {
    char data[40];
};

struct Page_140a70220 {
    Item_140a70220 items[32];
    Page_140a70220* next;
};

struct ChunkQueue_140a70220 {
    Page_140a70220* head;
    Page_140a70220** tailNext;
    Page_140a70220* tail;
    Page_140a70220* freeList;
    Item_140a70220* headPtr;
    Item_140a70220* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140a70220(ChunkQueue_140a70220* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_140a70220* cur = q->head;
    Item_140a70220* pageEnd = cur->items + 32;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_140a70220* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_140a70220* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_140a70220

// @f4 0x140a702a0
// BSTOptional<HUDNotificationDisplayData>::ClearValue   bstoptional.h:187
namespace f4m_140a702b0 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTOptional_ClearValue(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140a702b0

// @f4 0x140a702d0
// BSTOptional<nsHUDTypes::ObjectiveData>::ClearValue   bstoptional.h:187
namespace f4m_140a702e0 {
extern "C" void BSFixedStringCS_dtor(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void BSTOptional_ClearValue_2(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor(self);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140a702e0

// @f4 0x140a702f0
// BSTValueEventSource<ExperienceMeterDisplayEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140a70300 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0xc-byte held value, its flag at
// +0x14 and the lock at +0x18.
struct ValueSourceFieldsF14L18 {
    void* vtable;            // 00
    char value[0xc];        // 08
    bool present;            // 14
    char pad15[0x3];     // 15
    BSSpinLock lock;         // 18
};

void BSTValueEventSource_BroadcastEvent(ValueSourceFieldsF14L18* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue_3(ValueSourceFieldsF14L18* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_140a70300

// @f4 0x140a703e0
// BSTValueEventSource<HUDObjectiveDisplayEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140a703f0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedStringCS_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x10 bytes): destroying it releases what it holds.
struct KeptSourceValue_10_141b427e0 {
    ~KeptSourceValue_10_141b427e0() { BSFixedStringCS_dtor(this); }

    char unk[0x10];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x18) under its spin lock at +0x20.
struct LockedValueSource_20_18 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_10_141b427e0> value;  // 8
    char unk019[0x7];
    BSSpinLock lock;  // 20
};

void BSTValueEventSource_BroadcastEvent_3(LockedValueSource_20_18* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void BSTValueEventSource_ClearValue_4(LockedValueSource_20_18* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    BSTValueEventSource_BroadcastEvent_3(source);
}
}   // namespace f4m_140a703f0

// @f4 0x140a70460
// BSTValueEventSource<HUDQuestVaultBoySwfName>::ClearValue   bstvalueevent.h:392
namespace f4m_140a70470 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedString_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x8 bytes): destroying it releases what it holds.
struct KeptSourceValue_8_141b41e60 {
    ~KeptSourceValue_8_141b41e60() { BSFixedString_dtor(this); }

    char unk[0x8];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x10) under its spin lock at +0x18.
struct LockedValueSource_18_10 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_8_141b41e60> value;  // 8
    char unk011[0x7];
    BSSpinLock lock;  // 18
};

void BSTValueEventSource_BroadcastEvent_4(LockedValueSource_18_10* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void BSTValueEventSource_ClearValue_2(LockedValueSource_18_10* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    BSTValueEventSource_BroadcastEvent_4(source);
}
}   // namespace f4m_140a70470

// @f4 0x140a704e0
// BSTValueEventSource<HUDTutorialTextEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140a704f0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedString_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x8 bytes): destroying it releases what it holds.
struct KeptSourceValue_8_141b41e60 {
    ~KeptSourceValue_8_141b41e60() { BSFixedString_dtor(this); }

    char unk[0x8];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x10) under its spin lock at +0x18.
struct LockedValueSource_18_10 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_8_141b41e60> value;  // 8
    char unk011[0x7];
    BSSpinLock lock;  // 18
};

void BSTValueEventSource_BroadcastEvent_5(LockedValueSource_18_10* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void BSTValueEventSource_ClearValue(LockedValueSource_18_10* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    BSTValueEventSource_BroadcastEvent_5(source);
}
}   // namespace f4m_140a704f0

// @f4 0x140a70560
// BSTValueEventSource<ShowingExperienceEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140a70570 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_BroadcastEvent_6(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue_5(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent_6(source);
}
}   // namespace f4m_140a70570

// @f4 0x140a705c0
// BSTValueEventSource<ExperienceMeterDisplayEvent>::ClearValueIfHasValue   bstvalueevent.h:400
namespace f4m_140a705d0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a pending flag at +0x14 kept under its spin lock at +0x18.
struct LockedPendingOwner_18_14 {
    char unk000[0x14];
    bool pending;  // 14
    char unk015[0x3];
    BSSpinLock lock;  // 18
};

void BSTValueEventSource_BroadcastEvent(LockedPendingOwner_18_14* owner) throw();  // handles the pending work

// src: reasoned name (one instance of a template). Under the object's lock, clears the pending flag and handles the
// work when it was set.
void BSTValueEventSource_ClearValueIfHasValue(LockedPendingOwner_18_14* owner)
{
    BSAutoSpinLock locker(&owner->lock);
    if (owner->pending) {
        owner->pending = false;
        BSTValueEventSource_BroadcastEvent(owner);
    }
}
}   // namespace f4m_140a705d0

// @f4 0x140a706a0
// BSTValueEventSource<HUDObjectiveDisplayEvent>::ClearValueIfHasValue   bstvalueevent.h:400
namespace f4m_140a706b0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedStringCS_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x10 bytes): destroying it releases what it holds.
struct KeptSourceValue_10_141b427e0 {
    ~KeptSourceValue_10_141b427e0() { BSFixedStringCS_dtor(this); }

    char unk[0x10];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x18) under its spin lock at +0x20.
struct LockedValueSource_20_18 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_10_141b427e0> value;  // 8
    char unk019[0x7];
    BSSpinLock lock;  // 20
};

void BSTValueEventSource_BroadcastEvent_3(LockedValueSource_20_18* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value and, when there was one, tells the sinks.
void BSTValueEventSource_ClearValueIfHasValue_2(LockedValueSource_20_18* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->value.present) {
        source->value.Reset();
        BSTValueEventSource_BroadcastEvent_3(source);
    }
}
}   // namespace f4m_140a706b0

// @f4 0x140a70710
// BSTValueEventSource<HUDQuestVaultBoySwfName>::ClearValueIfHasValue   bstvalueevent.h:400
namespace f4m_140a70720 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedString_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x8 bytes): destroying it releases what it holds.
struct KeptSourceValue_8_141b41e60 {
    ~KeptSourceValue_8_141b41e60() { BSFixedString_dtor(this); }

    char unk[0x8];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x10) under its spin lock at +0x18.
struct LockedValueSource_18_10 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_8_141b41e60> value;  // 8
    char unk011[0x7];
    BSSpinLock lock;  // 18
};

void BSTValueEventSource_BroadcastEvent_4(LockedValueSource_18_10* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value and, when there was one, tells the sinks.
void BSTValueEventSource_ClearValueIfHasValue_3(LockedValueSource_18_10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->value.present) {
        source->value.Reset();
        BSTValueEventSource_BroadcastEvent_4(source);
    }
}
}   // namespace f4m_140a70720

// @f4 0x140a70790
// BSTOptional<HUDNotificationDisplayData>::Create   bstoptional.h:348
namespace f4m_140a707a0 {
struct FixedString140a707a0 {
    const char* data;
};
// BSFixedString copy constructor.
void BSFixedStringCS_ctor(FixedString140a707a0* string, const FixedString140a707a0* source);

// A pair of names and a "set" flag.
struct NamePair140a707a0 {
    FixedString140a707a0 first;   // 00
    FixedString140a707a0 second;  // 08
    bool set;                     // 10
};

// Copy-construct the names of `source` into `pair` (when there is storage) and mark it set.
void BSTOptional_Create(NamePair140a707a0* pair, const NamePair140a707a0* source)
{
    if (pair != NULL)
    {
        BSFixedStringCS_ctor(&pair->first, &source->first);
        BSFixedStringCS_ctor(&pair->second, &source->second);
    }
    pair->set = true;
}
}   // namespace f4m_140a707a0

// @f4 0x140a707e0
// BSTOptional<BSFixedString>::Create   bstoptional.h:358
namespace f4m_140a707f0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_ctor_2(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_Create_2(OptionalPlacedF8* optional)
{
    if (optional) {
        BSFixedString_ctor_2(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140a707f0

// @f4 0x140a70810
// BSTOptional<nsHUDTypes::ObjectiveData>::Create   bstoptional.h:348
namespace f4m_140a70820 {
struct Optional_140a70820;
void BSFixedStringCS_ctor(Optional_140a70820* target, const Optional_140a70820* source); // copies the value's first member

// An optional value: two flag bytes after the value's first member, engaged flag at 0x10.
struct Optional_140a70820
{
    // The value.
    struct Value
    {
        void CopyFrom(const Value& other)
        {
            BSFixedStringCS_ctor((Optional_140a70820*)this, (const Optional_140a70820*)&other);
            a = other.a;
            b = other.b;
        }

        uint8_t unk00[8];
        uint8_t a; // 0x08
        uint8_t b; // 0x09
    } value;
    uint8_t unk0A[6];
    bool    engaged; // 0x10
};

// Constructs the value in place (null-safe) and marks it engaged.
void BSTOptional_Create_3(Optional_140a70820* target, const Optional_140a70820* source)
{
    if (target)
    {
        target->value.CopyFrom(source->value);
    }
    target->engaged = true;
}
}   // namespace f4m_140a70820

// @f4 0x140a709f0
// BSTArray<nsHUDTypes::NotificationInfo,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140a70a00 {
void nsHUDTypes_NotificationInfo_dtor(void* element);  // the element's destructor

// src: reasoned name. One 0x70-byte element.
struct Element70 {
    char unk[0x70];
};

// src: reasoned name. An array of elements.
struct Element70Array {
    Element70* data;  // 00
};

// src: reasoned name (one instance of an array template). Destroys count elements from the index.
void BSTArray_DestructItems(Element70Array* array, uint32_t index, uint32_t count)
{
    Element70* element = array->data + index;
    if (count) {
        uint64_t left = count;
        do {
            nsHUDTypes_NotificationInfo_dtor(element);
            ++element;
        } while (--left);
    }
}
}   // namespace f4m_140a70a00

// @f4 0x140a70a30
// BSTArray<nsHUDTypes::ObjectiveData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140a70a40 {
void BSFixedStringCS_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_DestructItems_2(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSFixedStringCS_dtor(entry);
        ++entry;
    }
}
}   // namespace f4m_140a70a40

// @f4 0x140a70a70
// BSTOptional<HUDNotificationDisplayData>::DestructValue   bstoptional.h:368
namespace f4m_140a70a80 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringValue {
    void* handle;  // 00
};

// src: reasoned name. An optional value made of two BSFixedStrings, and whether there is one.
struct OptionalPooledStringPair10 {
    PooledStringValue first;   // 00
    PooledStringValue second;  // 08
    bool present;              // 10
};

void BSFixedStringCS_dtor(PooledStringValue* string);  // BSFixedString's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases both
// strings (last first) and marks the optional empty.
void BSTOptional_DestructValue(OptionalPooledStringPair10* optional)
{
    BSFixedStringCS_dtor(&optional->second);
    BSFixedStringCS_dtor(&optional->first);
    optional->present = false;
}
}   // namespace f4m_140a70a80

// @f4 0x140a70aa0
// BSTOptional<nsHUDTypes::ObjectiveData>::DestructValue   bstoptional.h:368
namespace f4m_140a70ab0 {
// An object with a byte flag at +0x10.  src: reasoned name
struct Object {
    char unknown000[0x10];
    uint8_t flag;

    void BSTOptional_DestructValue_2();
};

void BSFixedStringCS_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::BSTOptional_DestructValue_2()
{
    BSFixedStringCS_dtor(this);
    flag = 0;
}
}   // namespace f4m_140a70ab0

// @f4 0x140a70af0
// BSTValueEventSink<CanDisplayNextHUDObjective>::HasValueAndValueIs   bstvalueevent.h:224
namespace f4m_140a70b00 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a70b00

// @f4 0x140a70b70
// BSTOptional<ExperienceMeterDisplayData>::IsEqualValue   bstoptional.h:306
namespace f4m_140a70b80 {
// src: reasoned name. An object with an enabled flag at +0xc.
struct EnabledAtc {
    char unk00[0xc];
    bool enabled;  // c
};

bool ExperienceMeterDisplayData_op_equals(EnabledAtc* object);  // the further test

// src: reasoned name (one instance of a test template). True when the object is enabled and passes 0x140a64350.
bool BSTOptional_IsEqualValue(EnabledAtc* object)
{
    if (object->enabled && ExperienceMeterDisplayData_op_equals(object)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a70b80

// @f4 0x140a70bc0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDNotificationEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a70bd0 {
// BSTGlobalEvent::EventSource<HUDNotificationEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDNotificationEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDNotificationEvent();
};

extern BSTGlobalEvent_EventSourceHUDNotificationEvent* g_145a64bf0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDNotificationEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDNotificationEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDNotificationEventSingleton::KillSDM()
{
    if (g_145a64bf0) {
        g_145a64bf0->~BSTGlobalEvent_EventSourceHUDNotificationEvent();
        g_145a64bf0 = nullptr;
    }
}
}   // namespace f4m_140a70bd0

// @f4 0x140a70bf0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a70c00 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective* g_145a64c20;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjectiveSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjectiveSingleton::KillSDM()
{
    if (g_145a64c20) {
        g_145a64c20->~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective();
        g_145a64c20 = nullptr;
    }
}
}   // namespace f4m_140a70c00

// @f4 0x140a70c20
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a70c30 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent* g_145a64c08;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEventSingleton::KillSDM()
{
    if (g_145a64c08) {
        g_145a64c08->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent();
        g_145a64c08 = nullptr;
    }
}
}   // namespace f4m_140a70c30

// @f4 0x140a70c50
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a70c60 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent* g_145a64c00;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEventSingleton::KillSDM()
{
    if (g_145a64c00) {
        g_145a64c00->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent();
        g_145a64c00 = nullptr;
    }
}
}   // namespace f4m_140a70c60

// @f4 0x140a70c80
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a70c90 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent* g_145a64bf8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEventSingleton::KillSDM()
{
    if (g_145a64bf8) {
        g_145a64bf8->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent();
        g_145a64bf8 = nullptr;
    }
}
}   // namespace f4m_140a70c90

// @f4 0x140a70cb0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a70cc0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent* g_145a64c10;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEventSingleton::KillSDM()
{
    if (g_145a64c10) {
        g_145a64c10->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent();
        g_145a64c10 = nullptr;
    }
}
}   // namespace f4m_140a70cc0

// @f4 0x140a70ce0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a70cf0 {
// BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective {
public:
    virtual ~BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective();
};

extern BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective* g_145a64c18;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCanDisplayNextHUDObjectiveSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCanDisplayNextHUDObjectiveSingleton::KillSDM()
{
    if (g_145a64c18) {
        g_145a64c18->~BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective();
        g_145a64c18 = nullptr;
    }
}
}   // namespace f4m_140a70cf0

// @f4 0x140a70d10
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a70d20 {
// BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent();
};

extern BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent* g_145a64be8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDExperienceUpdateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDExperienceUpdateEventSingleton::KillSDM()
{
    if (g_145a64be8) {
        g_145a64be8->~BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent();
        g_145a64be8 = nullptr;
    }
}
}   // namespace f4m_140a70d20

// @f4 0x140a70d40
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a70d50 {
// BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent* g_145a64c38;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDNotificationDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDNotificationDisplayEventSingleton::KillSDM()
{
    if (g_145a64c38) {
        g_145a64c38->~BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent();
        g_145a64c38 = nullptr;
    }
}
}   // namespace f4m_140a70d50

// @f4 0x140a70d70
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a70d80 {
// BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent* g_145a64c30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDObjectiveDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDObjectiveDisplayEventSingleton::KillSDM()
{
    if (g_145a64c30) {
        g_145a64c30->~BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent();
        g_145a64c30 = nullptr;
    }
}
}   // namespace f4m_140a70d80

// @f4 0x140a70da0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a70db0 {
// BSTGlobalEvent::EventSource<HUDTutorialTextEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDTutorialTextEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDTutorialTextEvent();
};

extern BSTGlobalEvent_EventSourceHUDTutorialTextEvent* g_145a64c28;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDTutorialTextEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDTutorialTextEventSingleton::KillSDM()
{
    if (g_145a64c28) {
        g_145a64c28->~BSTGlobalEvent_EventSourceHUDTutorialTextEvent();
        g_145a64c28 = nullptr;
    }
}
}   // namespace f4m_140a70db0

// @f4 0x140a70dd0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingExperienceEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a70de0 {
// BSTGlobalEvent::EventSource<ShowingExperienceEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingExperienceEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingExperienceEvent();
};

extern BSTGlobalEvent_EventSourceShowingExperienceEvent* g_145a64c40;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingExperienceEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingExperienceEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingExperienceEventSingleton::KillSDM()
{
    if (g_145a64c40) {
        g_145a64c40->~BSTGlobalEvent_EventSourceShowingExperienceEvent();
        g_145a64c40 = nullptr;
    }
}
}   // namespace f4m_140a70de0

// @f4 0x140a70e00
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDNotificationEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDNotificationEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a70e10 {
// BSTGlobalEvent::EventSource<HUDNotificationEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDNotificationEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDNotificationEvent();
};

extern BSTGlobalEvent_EventSourceHUDNotificationEvent* g_145a64bf0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDNotificationEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDNotificationEvent>>>>
struct BSTGlobalEvent_EventSourceHUDNotificationEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDNotificationEventSDMBase::KillSDM()
{
    if (g_145a64bf0) {
        g_145a64bf0->~BSTGlobalEvent_EventSourceHUDNotificationEvent();
        g_145a64bf0 = nullptr;
    }
}
}   // namespace f4m_140a70e10

// @f4 0x140a70e30
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDispla   bstsingleton.h:128
namespace f4m_140a70e40 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective* g_145a64c20;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjectiveSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjectiveSDMBase::KillSDM()
{
    if (g_145a64c20) {
        g_145a64c20->~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDObjective();
        g_145a64c20 = nullptr;
    }
}
}   // namespace f4m_140a70e40

// @f4 0x140a70e60
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotif   bstsingleton.h:128
namespace f4m_140a70e70 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent* g_145a64c08;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEventSDMBase::KillSDM()
{
    if (g_145a64c08) {
        g_145a64c08->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDNotificationDisplayEvent();
        g_145a64c08 = nullptr;
    }
}
}   // namespace f4m_140a70e70

// @f4 0x140a70e90
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiv   bstsingleton.h:128
namespace f4m_140a70ea0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent* g_145a64c00;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEventSDMBase::KillSDM()
{
    if (g_145a64c00) {
        g_145a64c00->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDObjectiveDisplayEvent();
        g_145a64c00 = nullptr;
    }
}
}   // namespace f4m_140a70ea0

// @f4 0x140a70ec0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialText   bstsingleton.h:128
namespace f4m_140a70ed0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent* g_145a64bf8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEventSDMBase::KillSDM()
{
    if (g_145a64bf8) {
        g_145a64bf8->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDTutorialTextEvent();
        g_145a64bf8 = nullptr;
    }
}
}   // namespace f4m_140a70ed0

// @f4 0x140a70ef0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperi   bstsingleton.h:128
namespace f4m_140a70f00 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent* g_145a64c10;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEventSDMBase::KillSDM()
{
    if (g_145a64c10) {
        g_145a64c10->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingExperienceEvent();
        g_145a64c10 = nullptr;
    }
}
}   // namespace f4m_140a70f00

// @f4 0x140a70f20
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a70f30 {
// BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective {
public:
    virtual ~BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective();
};

extern BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective* g_145a64c18;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>>>>
struct BSTGlobalEvent_EventSourceCanDisplayNextHUDObjectiveSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCanDisplayNextHUDObjectiveSDMBase::KillSDM()
{
    if (g_145a64c18) {
        g_145a64c18->~BSTGlobalEvent_EventSourceCanDisplayNextHUDObjective();
        g_145a64c18 = nullptr;
    }
}
}   // namespace f4m_140a70f30

// @f4 0x140a70f50
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a70f60 {
// BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent();
};

extern BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent* g_145a64be8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceHUDExperienceUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDExperienceUpdateEventSDMBase::KillSDM()
{
    if (g_145a64be8) {
        g_145a64be8->~BSTGlobalEvent_EventSourceHUDExperienceUpdateEvent();
        g_145a64be8 = nullptr;
    }
}
}   // namespace f4m_140a70f60

// @f4 0x140a70f80
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a70f90 {
// BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent* g_145a64c38;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDNotificationDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDNotificationDisplayEventSDMBase::KillSDM()
{
    if (g_145a64c38) {
        g_145a64c38->~BSTGlobalEvent_EventSourceHUDNotificationDisplayEvent();
        g_145a64c38 = nullptr;
    }
}
}   // namespace f4m_140a70f90

// @f4 0x140a70fb0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a70fc0 {
// BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent* g_145a64c30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDObjectiveDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDObjectiveDisplayEventSDMBase::KillSDM()
{
    if (g_145a64c30) {
        g_145a64c30->~BSTGlobalEvent_EventSourceHUDObjectiveDisplayEvent();
        g_145a64c30 = nullptr;
    }
}
}   // namespace f4m_140a70fc0

// @f4 0x140a70fe0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDTutorialTextEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a70ff0 {
// BSTGlobalEvent::EventSource<HUDTutorialTextEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDTutorialTextEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDTutorialTextEvent();
};

extern BSTGlobalEvent_EventSourceHUDTutorialTextEvent* g_145a64c28;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDTutorialTextEvent>>>>
struct BSTGlobalEvent_EventSourceHUDTutorialTextEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDTutorialTextEventSDMBase::KillSDM()
{
    if (g_145a64c28) {
        g_145a64c28->~BSTGlobalEvent_EventSourceHUDTutorialTextEvent();
        g_145a64c28 = nullptr;
    }
}
}   // namespace f4m_140a70ff0

// @f4 0x140a71010
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingExperienceEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingExperienceEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a71020 {
// BSTGlobalEvent::EventSource<ShowingExperienceEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingExperienceEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingExperienceEvent();
};

extern BSTGlobalEvent_EventSourceShowingExperienceEvent* g_145a64c40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingExperienceEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingExperienceEvent>>>>
struct BSTGlobalEvent_EventSourceShowingExperienceEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingExperienceEventSDMBase::KillSDM()
{
    if (g_145a64c40) {
        g_145a64c40->~BSTGlobalEvent_EventSourceShowingExperienceEvent();
        g_145a64c40 = nullptr;
    }
}
}   // namespace f4m_140a71020

// @f4 0x140a71040
// BSTArray<BSTEventSink<HUDNotificationEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a71050 {
struct BSTEventSinkHUDNotificationEvent;  // BSTEventSink<HUDNotificationEvent>

// BSTArray<BSTEventSink<HUDNotificationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDNotificationEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDNotificationEvent*));
}
}   // namespace f4m_140a71050

// @f4 0x140a71070
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a71080 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjectivePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventCanDisplayNextHUDObjective*));
}
}   // namespace f4m_140a71080

// @f4 0x140a710a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a710b0 {
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDNotificationDisplayEvent*));
}
}   // namespace f4m_140a710b0

// @f4 0x140a710d0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a710e0 {
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDObjectiveDisplayEvent*));
}
}   // namespace f4m_140a710e0

// @f4 0x140a71100
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a71110 {
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent;  // BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDTutorialTextEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDTutorialTextEvent*));
}
}   // namespace f4m_140a71110

// @f4 0x140a71130
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a71140 {
struct BSTEventSinkBSTValueRequestEventShowingExperienceEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingExperienceEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventShowingExperienceEvent*));
}
}   // namespace f4m_140a71140

// @f4 0x140a71160
// BSTArray<BSTEventSink<CanDisplayNextHUDObjective> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a71170 {
struct BSTEventSinkCanDisplayNextHUDObjective;  // BSTEventSink<CanDisplayNextHUDObjective>

// BSTArray<BSTEventSink<CanDisplayNextHUDObjective>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCanDisplayNextHUDObjectivePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkCanDisplayNextHUDObjective*));
}
}   // namespace f4m_140a71170

// @f4 0x140a71190
// BSTArray<BSTEventSink<HUDExperienceUpdateEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a711a0 {
struct BSTEventSinkHUDExperienceUpdateEvent;  // BSTEventSink<HUDExperienceUpdateEvent>

// BSTArray<BSTEventSink<HUDExperienceUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExperienceUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDExperienceUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDExperienceUpdateEvent*));
}
}   // namespace f4m_140a711a0

// @f4 0x140a711c0
// BSTArray<BSTEventSink<HUDNotificationDisplayEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a711d0 {
struct BSTEventSinkHUDNotificationDisplayEvent;  // BSTEventSink<HUDNotificationDisplayEvent>

// BSTArray<BSTEventSink<HUDNotificationDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDNotificationDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDNotificationDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDNotificationDisplayEvent*));
}
}   // namespace f4m_140a711d0

// @f4 0x140a711f0
// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a71200 {
struct BSTEventSinkHUDObjectiveDisplayEvent;  // BSTEventSink<HUDObjectiveDisplayEvent>

// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDObjectiveDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDObjectiveDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDObjectiveDisplayEvent*));
}
}   // namespace f4m_140a71200

// @f4 0x140a71220
// BSTArray<BSTEventSink<HUDTutorialTextEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a71230 {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDTutorialTextEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDTutorialTextEvent*));
}
}   // namespace f4m_140a71230

// @f4 0x140a71250
// BSTArray<BSTEventSink<ShowingExperienceEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a71260 {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingExperienceEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkShowingExperienceEvent*));
}
}   // namespace f4m_140a71260

// @f4 0x140a71280
// BSTArray<nsHUDTypes::NotificationInfo,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a71290 {
// A BSTArray of 0x70-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray70 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::MoveItems, one instance of the template). Moves count 0x70-byte items from
// srcIndex to destIndex inside the block.
void BSTArray_MoveItems(HeapArray70* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, 0x70);
}
}   // namespace f4m_140a71290

// @f4 0x140a712b0
// BSTArray<nsHUDTypes::ObjectiveData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a712c0 {
struct NsHUDTypes_ObjectiveData;  // nsHUDTypes::ObjectiveData

// BSTArray<nsHUDTypes::ObjectiveData, BSTArrayHeapAllocator>
struct NsHUDTypes_ObjectiveDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NsHUDTypes_ObjectiveDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(nsHUDTypes::ObjectiveData) */);
}
}   // namespace f4m_140a712c0

// @f4 0x140a712e0
// BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >::Notify   bstevent.h:207
namespace f4m_140a712f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a712f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a712f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a712f0;
class Unknown140a712f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a712f0 {
public:
    virtual ~UnknownSink140a712f0();
    virtual int ProcessEvent(const UnknownEvent140a712f0* event, Unknown140a712f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a712f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a712f0*> sinks;
    BSTArray<UnknownSink140a712f0*> pendingRegisters;
    BSTArray<UnknownSink140a712f0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a712f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a712f0::BSTEventSource_Notify(const UnknownEvent140a712f0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a712f0

// @f4 0x140a715e0
// BSTEventSource<ExperienceMeterDisplayEvent>::Notify   bstevent.h:207
namespace f4m_140a715f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a715f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a715f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a715f0;
class Unknown140a715f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a715f0 {
public:
    virtual ~UnknownSink140a715f0();
    virtual int ProcessEvent(const UnknownEvent140a715f0* event, Unknown140a715f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a715f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a715f0*> sinks;
    BSTArray<UnknownSink140a715f0*> pendingRegisters;
    BSTArray<UnknownSink140a715f0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140a715f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a715f0::BSTEventSource_Notify_2(const UnknownEvent140a715f0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a715f0

// @f4 0x140a718e0
// BSTEventSource<HUDNotificationDisplayEvent>::Notify   bstevent.h:207
namespace f4m_140a718f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a718f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a718f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a718f0;
class Unknown140a718f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a718f0 {
public:
    virtual ~UnknownSink140a718f0();
    virtual int ProcessEvent(const UnknownEvent140a718f0* event, Unknown140a718f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a718f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a718f0*> sinks;
    BSTArray<UnknownSink140a718f0*> pendingRegisters;
    BSTArray<UnknownSink140a718f0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140a718f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a718f0::BSTEventSource_Notify_3(const UnknownEvent140a718f0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a718f0

// @f4 0x140a71be0
// BSTEventSource<HUDObjectiveDisplayEvent>::Notify   bstevent.h:207
namespace f4m_140a71bf0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a71bf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a71bf0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a71bf0;
class Unknown140a71bf0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a71bf0 {
public:
    virtual ~UnknownSink140a71bf0();
    virtual int ProcessEvent(const UnknownEvent140a71bf0* event, Unknown140a71bf0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a71bf0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a71bf0*> sinks;
    BSTArray<UnknownSink140a71bf0*> pendingRegisters;
    BSTArray<UnknownSink140a71bf0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_4(const UnknownEvent140a71bf0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a71bf0::BSTEventSource_Notify_4(const UnknownEvent140a71bf0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a71bf0

// @f4 0x140a71ee0
// BSTEventSource<HUDQuestVaultBoySwfName>::Notify   bstevent.h:207
namespace f4m_140a71ef0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a71ef0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a71ef0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a71ef0;
class Unknown140a71ef0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a71ef0 {
public:
    virtual ~UnknownSink140a71ef0();
    virtual int ProcessEvent(const UnknownEvent140a71ef0* event, Unknown140a71ef0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a71ef0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a71ef0*> sinks;
    BSTArray<UnknownSink140a71ef0*> pendingRegisters;
    BSTArray<UnknownSink140a71ef0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_5(const UnknownEvent140a71ef0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a71ef0::BSTEventSource_Notify_5(const UnknownEvent140a71ef0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a71ef0

// @f4 0x140a721e0
// BSTEventSource<HUDTutorialTextEvent>::Notify   bstevent.h:207
namespace f4m_140a721f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a721f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a721f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a721f0;
class Unknown140a721f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a721f0 {
public:
    virtual ~UnknownSink140a721f0();
    virtual int ProcessEvent(const UnknownEvent140a721f0* event, Unknown140a721f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a721f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a721f0*> sinks;
    BSTArray<UnknownSink140a721f0*> pendingRegisters;
    BSTArray<UnknownSink140a721f0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_6(const UnknownEvent140a721f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a721f0::BSTEventSource_Notify_6(const UnknownEvent140a721f0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a721f0

// @f4 0x140a724e0
// BSTEventSource<ShowingExperienceEvent>::Notify   bstevent.h:207
namespace f4m_140a724f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a724f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a724f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a724f0;
class Unknown140a724f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a724f0 {
public:
    virtual ~UnknownSink140a724f0();
    virtual int ProcessEvent(const UnknownEvent140a724f0* event, Unknown140a724f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a724f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a724f0*> sinks;
    BSTArray<UnknownSink140a724f0*> pendingRegisters;
    BSTArray<UnknownSink140a724f0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_7(const UnknownEvent140a724f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a724f0::BSTEventSource_Notify_7(const UnknownEvent140a724f0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a724f0

// @f4 0x140a72820
// BSTValueEventSink<CanDisplayNextHUDObjective>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a72830 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (CanDisplayNextHUDObjective): the event; its value is one byte.
class CanDisplayNextHUDObjective {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<CanDisplayNextHUDObjective>, called from its ProcessEvent at 0x140a728e0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived(ValueEventSinkFields<CanDisplayNextHUDObjective>* sink, const OptionalEventValue<CanDisplayNextHUDObjective>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a72830

// @f4 0x140a728d0
// BSTValueEventSink<CanDisplayNextHUDObjective>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a728e0 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a728e0

// @f4 0x140a72d00
// BSTValueEventSource<ShowingExperienceEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140a72d10 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingExperienceEvent): the event; its value is one byte.
class ShowingExperienceEvent {
public:
    uint8_t value;
};

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<ShowingExperienceEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ProcessEvent(BSTValueEventSource<ShowingExperienceEvent>* source, const BSTValueRequestEvent<ShowingExperienceEvent>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<ShowingExperienceEvent>* requester = static_cast<ValueEventReceiver<ShowingExperienceEvent>*>(request->requester);
    if (source->value.present) {
        ValueEventReceiver<ShowingExperienceEvent>::Send(requester, BSTValueEvent<ShowingExperienceEvent>(source->value.value), 0);
    } else {
        ValueEventReceiver<ShowingExperienceEvent>::Send(requester, BSTValueEvent<ShowingExperienceEvent>(), 0);
    }
    return 0;
}
}   // namespace f4m_140a72d10

// @f4 0x140a72da0
// BSTGlobalEvent::EventSource<HUDNotificationEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a72db0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct HUDNotificationEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDNotificationEvent >* g_145a64bf0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDNotificationEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a64bf0) {
        g_145a64bf0->~EventSource();
        g_145a64bf0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a72db0

// @f4 0x140a72de0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a72df0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class CanDisplayNextHUDObjective;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective > >* g_145a64c20;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a64c20) {
        g_145a64c20->~EventSource();
        g_145a64c20 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a72df0

// @f4 0x140a72e20
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a72e30 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class HUDNotificationDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent > >* g_145a64c08;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a64c08) {
        g_145a64c08->~EventSource();
        g_145a64c08 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a72e30

// @f4 0x140a72e60
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a72e70 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class HUDObjectiveDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent > >* g_145a64c00;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a64c00) {
        g_145a64c00->~EventSource();
        g_145a64c00 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a72e70

// @f4 0x140a72ea0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a72eb0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class HUDTutorialTextEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent > >* g_145a64bf8;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDTutorialTextEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a64bf8) {
        g_145a64bf8->~EventSource();
        g_145a64bf8 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a72eb0

// @f4 0x140a72ee0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a72ef0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class ShowingExperienceEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent > >* g_145a64c10;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingExperienceEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a64c10) {
        g_145a64c10->~EventSource();
        g_145a64c10 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a72ef0

// @f4 0x140a72f20
// BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a72f30 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class CanDisplayNextHUDObjective;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective >* g_145a64c18;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a64c18) {
        g_145a64c18->~EventSource();
        g_145a64c18 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a72f30

// @f4 0x140a72f60
// BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a72f70 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDExperienceUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent >* g_145a64be8;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a64be8) {
        g_145a64be8->~EventSource();
        g_145a64be8 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a72f70

// @f4 0x140a72fa0
// BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a72fb0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDNotificationDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent >* g_145a64c38;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a64c38) {
        g_145a64c38->~EventSource();
        g_145a64c38 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a72fb0

// @f4 0x140a72fe0
// BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a72ff0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDObjectiveDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent >* g_145a64c30;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a64c30) {
        g_145a64c30->~EventSource();
        g_145a64c30 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a72ff0

// @f4 0x140a73020
// BSTGlobalEvent::EventSource<HUDTutorialTextEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a73030 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDTutorialTextEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDTutorialTextEvent >* g_145a64c28;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDTutorialTextEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a64c28) {
        g_145a64c28->~EventSource();
        g_145a64c28 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a73030

// @f4 0x140a73060
// BSTGlobalEvent::EventSource<ShowingExperienceEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a73070 {
class EventListener
{
public:
    virtual void Release(unsigned int flags);
};

extern EventListener *DAT_145a64c40;
void BSTEventSource_UnregisterSink_6(void *source, void *listener);

int BSTGlobalEvent_EventSource_ProcessEvent(void *listener, void *, void *source)
{
    BSTEventSource_UnregisterSink_6(source, listener);
    if (DAT_145a64c40) {
        DAT_145a64c40->Release(0);
        DAT_145a64c40 = 0;
    }
    return 0;
}
}   // namespace f4m_140a73070

// @f4 0x140a731f0
// BSTValueEventSource<ExperienceMeterDisplayEvent>::QHasValue   bstvalueevent.h:385
namespace f4m_140a73200 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x14 guarded by the lock at +0x18.
struct LockedFlagF14L18 {
    char unk00[0x14];
    bool flag;            // 14
    char pad[0x3];
    BSSpinLock lock;      // 18
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_QHasValue(LockedFlagF14L18* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140a73200

// @f4 0x140a73250
// BSTValueEventSource<HUDNotificationDisplayEvent>::QHasValue   bstvalueevent.h:385
namespace f4m_140a73260 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x18 guarded by the lock at +0x20.
struct LockedFlagF18L20 {
    char unk00[0x18];
    bool flag;            // 18
    char pad[0x7];
    BSSpinLock lock;      // 20
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_QHasValue_2(LockedFlagF18L20* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140a73260

// @f4 0x140a732b0
// BSTValueEventSource<HUDQuestVaultBoySwfName>::QHasValue   bstvalueevent.h:385
namespace f4m_140a732c0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x10 guarded by the lock at +0x18.
struct LockedFlagF10L18 {
    char unk00[0x10];
    bool flag;            // 10
    char pad[0x7];
    BSSpinLock lock;      // 18
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_QHasValue_3(LockedFlagF10L18* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140a732c0

// @f4 0x140a73310
// BSTValueEventSource<HUDTutorialTextEvent>::QHasValue   bstvalueevent.h:385
namespace f4m_140a73320 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x10 guarded by the lock at +0x18.
struct LockedFlagF10L18 {
    char unk00[0x10];
    bool flag;            // 10
    char pad[0x7];
    BSSpinLock lock;      // 18
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_QHasValue_4(LockedFlagF10L18* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140a73320

// @f4 0x140a73720
// BSTEventSource<HUDNotificationEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a73730 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_8(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a73730

// @f4 0x140a738d0
// BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140a738e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_4(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a738e0

// @f4 0x140a73a80
// BSTEventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140a73a90 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_5(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a73a90

// @f4 0x140a73c30
// BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140a73c40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_6(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a73c40

// @f4 0x140a73de0
// BSTEventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::RegisterSink   bstevent.h:131
namespace f4m_140a73df0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a73df0

// @f4 0x140a73f90
// BSTEventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140a73fa0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_7(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a73fa0

// @f4 0x140a74140
// BSTEventSource<BSTValueRequestEvent<ShowingExperienceEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140a74150 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140a74150

// @f4 0x140a742f0
// BSTEventSource<CanDisplayNextHUDObjective>::RegisterSink   bstevent.h:131
namespace f4m_140a74300 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_3(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140a74300

// @f4 0x140a744a0
// BSTEventSource<HUDExperienceUpdateEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a744b0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_9(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140a744b0

// @f4 0x140a74650
// BSTArray<nsHUDTypes::NotificationInfo,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140a74660 {
struct Elem_140a74660 {
    uint8_t unk00[0x70];
};

struct Arr_140a74660 {
    Elem_140a74660* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void nsHUDTypes_NotificationInfo_dtor(Elem_140a74660* elem);

void BSTArray_Remove_2(Arr_140a74660* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Elem_140a74660* p = arr->data;
        if (p) {
            if (size) {
                size_t i = size;
                do {
                    nsHUDTypes_NotificationInfo_dtor(p);
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        Elem_140a74660* p = arr->data + index;
        if (count) {
            size_t i = count;
            do {
                nsHUDTypes_NotificationInfo_dtor(p);
                ++p;
                --i;
            } while (i);
        }
        arr->base.MoveItems(arr->data, index, index + count, arr->base.size - index - count, sizeof(Elem_140a74660));
        arr->base.size -= count;
    }
}
}   // namespace f4m_140a74660

// @f4 0x140a74710
// BSTArray<nsHUDTypes::ObjectiveData,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140a74720 {
class Elem_FUN_141b427e0
{
public:
    ~Elem_FUN_141b427e0() throw();

    void* a;
    void* b;
};

class Array_140a74720
{
public:
    void BSTArray_Remove(uint32_t index, uint32_t count);

    Elem_FUN_141b427e0* data;   // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
};

void Array_140a74720::BSTArray_Remove(uint32_t index, uint32_t count)
{
    uint32_t size = base.size;
    if (count == size)
    {
        Elem_FUN_141b427e0* p = data;
        if (p)
        {
            for (uint32_t i = 0; i < size; ++i)
                p[i].~Elem_FUN_141b427e0();
            base.size = 0;
        }
        return;
    }
    Elem_FUN_141b427e0* it = data + index;
    for (uint32_t i = 0; i < count; ++i)
        it[i].~Elem_FUN_141b427e0();
    base.MoveItems(data, index, index + count, base.size - index - count, sizeof(Elem_FUN_141b427e0));
    base.size -= count;
}
}   // namespace f4m_140a74720

// @f4 0x140a747d0
// BSTArray<BSTEventSink<HUDNotificationEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a747e0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a747e0

// @f4 0x140a74830
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a74840 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a74840

// @f4 0x140a74890
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a748a0 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a748a0

// @f4 0x140a748f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a74900 {
void BSTArray_RemoveFast_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a74900

// @f4 0x140a74950
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a74960 {
void BSTArray_RemoveFast_5(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a74960

// @f4 0x140a749b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a749c0 {
void BSTArray_RemoveFast_6(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a749c0

// @f4 0x140a74a10
// BSTArray<BSTEventSink<CanDisplayNextHUDObjective> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a74a20 {
void BSTArray_RemoveFast_7(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a74a20

// @f4 0x140a74a70
// BSTArray<BSTEventSink<HUDExperienceUpdateEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a74a80 {
void BSTArray_RemoveFast_8(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a74a80

// @f4 0x140a74ad0
// BSTArray<BSTEventSink<HUDNotificationDisplayEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a74ae0 {
void BSTArray_RemoveFast_9(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a74ae0

// @f4 0x140a74b30
// BSTArray<BSTEventSink<HUDObjectiveDisplayEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a74b40 {
void BSTArray_RemoveFast_10(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a74b40

// @f4 0x140a74b90
// BSTArray<BSTEventSink<HUDTutorialTextEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a74ba0 {
void BSTArray_RemoveFast_11(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a74ba0

// @f4 0x140a74bf0
// BSTArray<BSTEventSink<ShowingExperienceEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a74c00 {
void BSTArray_RemoveFast_12(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a74c00

// @f4 0x140a74c50
// BSTObjectArena<ExperienceModelData,BSTObjectArenaHeapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140a74c60 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x500];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_140a74c60

// @f4 0x140a74cd0
// BSTObjectArena<ExperienceModelData,BSTObjectArenaHeapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140a74ce0 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x500];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x500) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x508);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x28;
    return slot;
}
}   // namespace f4m_140a74ce0

// @f4 0x140a74d60
// BSTOptional<HUDNotificationDisplayData>::SetValue   bstoptional.h:242
namespace f4m_140a74d70 {
void BSFixedStringCS_ctor(BSFixedString* string, const BSFixedString* other);  // copy-construct
void BSFixedStringCS_op_assign(BSFixedString* string, const BSFixedString* other);  // assign

// Two engine strings, such as a name and its value.
struct StringPair
{
    BSFixedString first;
    BSFixedString second;  // 0x08
};

// A string pair that may be absent.
struct OptionalStringPair
{
    StringPair pair;
    bool hasValue;  // 0x10

    void BSTOptional_SetValue(const StringPair& other);
};

// Assigns the pair, constructing it in place when there was no value yet.
void OptionalStringPair::BSTOptional_SetValue(const StringPair& other)
{
    if (hasValue)
    {
        BSFixedStringCS_op_assign(&pair.first, &other.first);
        BSFixedStringCS_op_assign(&pair.second, &other.second);
    }
    else
    {
        BSFixedStringCS_ctor(&pair.first, &other.first);
        BSFixedStringCS_ctor(&pair.second, &other.second);
        hasValue = true;
    }
}
}   // namespace f4m_140a74d70

// @f4 0x140a74df0
// BSTOptional<BSFixedString>::SetValue   bstoptional.h:258
namespace f4m_140a74e00 {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalAssignedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_op_assign(OptionalAssignedF8* optional, const void* value);  // assigns over the held value
void BSFixedString_ctor_2(OptionalAssignedF8* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_SetValue_2(OptionalAssignedF8* optional, const void* value)
{
    if (optional->present) {
        BSFixedString_op_assign(optional, value);
    } else {
        BSFixedString_ctor_2(optional, value);
        optional->present = true;
    }
}
}   // namespace f4m_140a74e00

// @f4 0x140a74e20
// BSTOptional<nsHUDTypes::ObjectiveData>::SetValue   bstoptional.h:242
namespace f4m_140a74e30 {
extern "C" void BSFixedStringCS_op_assign(void* self);
extern "C" void BSFixedStringCS_ctor(void* self);

struct Cls_140a74e30 {
    uint8_t unk00[8];
    uint8_t b08;
    uint8_t b09;
    uint8_t unk0a[6];
    uint8_t b10;
};

extern "C" void BSTOptional_SetValue_3(Cls_140a74e30* self, Cls_140a74e30* other)
{
    if (self->b10 != 0) {
        BSFixedStringCS_op_assign(self);
        self->b08 = other->b08;
        self->b09 = other->b09;
    } else {
        BSFixedStringCS_ctor(self);
        self->b08 = other->b08;
        self->b09 = other->b09;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->b10 = 1;
    }
}
}   // namespace f4m_140a74e30

// @f4 0x140a75050
// BSTOptional<ExperienceMeterDisplayData>::SetValueIfDifferent   bstoptional.h:275
namespace f4m_140a75060 {
struct Vec3_140a75060
{
    uint32_t x, y, z;
    Vec3_140a75060& operator=(const Vec3_140a75060& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct OptionalVec3_140a75060;
bool ExperienceMeterDisplayData_op_equals(OptionalVec3_140a75060* self) throw();

struct OptionalVec3_140a75060
{
    Vec3_140a75060 value;
    bool hasValue;

    bool BSTOptional_SetValueIfDifferent(const Vec3_140a75060* src);
    int IsSame() { return hasValue && ExperienceMeterDisplayData_op_equals(this); }
};


bool OptionalVec3_140a75060::BSTOptional_SetValueIfDifferent(const Vec3_140a75060* src)
{
    int s = IsSame();
    bool changed = (uint8_t)s == 0;
    if (changed)
    {
        if (hasValue)
        {
            value = *src;
            return changed;
        }
        value = *src;
        hasValue = true;
    }
    return changed;
}
}   // namespace f4m_140a75060

// @f4 0x140a750d0
// BSTOptional<BSFixedString>::SetValueIfDifferent   bstoptional.h:275
namespace f4m_140a750e0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();
    const char* text;
};

BSFixedString* BSFixedString_op_assign_2(BSFixedString* self, const BSFixedString* other) throw();

struct OptionalString_140a750e0
{
    BSFixedString value;    // 0x00
    bool hasValue;          // 0x08

    int Equals(const BSFixedString* other) const
    {
        if (hasValue && value.text == other->text)
            return 1;
        return 0;
    }
    bool BSTOptional_SetValueIfDifferent_2(const BSFixedString* other);
};

bool OptionalString_140a750e0::BSTOptional_SetValueIfDifferent_2(const BSFixedString* other)
{
    bool changed = (uint8_t)Equals(other) == 0;
    if (changed)
    {
        if (hasValue)
            BSFixedString_op_assign_2(&value, other);
        else
        {
            new (&value) BSFixedString(*other);
            hasValue = true;
        }
    }
    return changed;
}
}   // namespace f4m_140a750e0

// @f4 0x140a75130
// BSTValueEventSource<ExperienceMeterDisplayEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140a75140 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x18.
struct LockedValueOwner18 {
    void* vtable;          // 00
    char value[0x10];      // 08
    BSSpinLock lock;       // 18
};

bool BSTOptional_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_BroadcastEvent(LockedValueOwner18* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_SetValueIfDifferent(LockedValueOwner18* owner, const void* newValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_SetValueIfDifferent(owner->value, newValue);
    if (changed) {
        BSTValueEventSource_BroadcastEvent(owner);
    }
    return changed;
}
}   // namespace f4m_140a75140

// @f4 0x140a75350
// BSTEventSource<HUDNotificationEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a75360 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_7(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_7(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a75360

// @f4 0x140a754f0
// BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140a75500 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_13(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_13(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a75500

// @f4 0x140a75690
// BSTEventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140a756a0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_8(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_8(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a756a0

// @f4 0x140a75830
// BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140a75840 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_4(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_9(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_9(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_4(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a75840

// @f4 0x140a759d0
// BSTEventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::UnregisterSink   bstevent.h:166
namespace f4m_140a759e0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_14(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_14(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a759e0

// @f4 0x140a75b70
// BSTEventSource<BSTValueRequestEvent<HUDTutorialTextEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140a75b80 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_5(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_4(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_4(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_5(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a75b80

// @f4 0x140a75d10
// BSTEventSource<BSTValueRequestEvent<ShowingExperienceEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140a75d20 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_6(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_5(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_6(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140a75d20

// @f4 0x140a75eb0
// BSTEventSource<CanDisplayNextHUDObjective>::UnregisterSink   bstevent.h:166
namespace f4m_140a75ec0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_7(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_7(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a75ec0

// @f4 0x140a76050
// BSTEventSource<HUDExperienceUpdateEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a76060 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_8(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_10(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_10(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_8(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a76060

// @f4 0x142a7fd10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a7fd20 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a7fd20

// @f4 0x142a7fd40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a7fd50 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a7fd50

// @f4 0x142a7fd50
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a7fd60 {
union RotationPair
{
    uint64_t packed;
    float component[2];
};

struct RotationBasis
{
    RotationPair xx_xy;
    RotationPair xz_xw;
    RotationPair yx_yy;
    RotationPair yz_yw;
    RotationPair zx_zy;
    RotationPair zz_zw;
};

extern RotationBasis Render_Matrix3x4_Identity;

void init_Identity()
{
    RotationBasis& basis = Render_Matrix3x4_Identity;
    basis.xx_xy.packed = 0;
    basis.yx_yy.packed = 0;
    basis.zz_zw.packed = 0;
    basis.xx_xy.component[0] = 1.0f;
    basis.yx_yy.component[1] = 1.0f;
    basis.zz_zw.component[0] = 1.0f;
    basis.xz_xw.packed = 0;
    basis.yz_yw.packed = 0;
    basis.zx_zy.packed = 0;
}
}   // namespace f4m_142a7fd60

// @f4 0x142a7fda0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a7fdb0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a7fdb0

// @f4 0x142a7fdb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a7fdc0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a7fdc0

// @f4 0x142a7fdc0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a7fdd0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a7fdd0

// @f4 0x142bca2f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bca300 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bca300() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bca300

// @f4 0x142bca350
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bca360 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bca360

// @f4 0x142bca360
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bca370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bca370
