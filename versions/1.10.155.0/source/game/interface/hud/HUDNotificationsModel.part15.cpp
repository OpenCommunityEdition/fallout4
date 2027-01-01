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
