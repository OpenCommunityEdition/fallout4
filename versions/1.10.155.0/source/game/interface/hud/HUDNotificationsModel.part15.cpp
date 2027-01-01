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
