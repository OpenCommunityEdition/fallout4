#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x140c44360
// PipboyStatusData::PipboyStatusData   pipboystatusdata.cpp:52
namespace f4m_140c44370 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* HeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct PipboyObject;
// Pipboy value base (constructor not named in the symbols).
class PipboyValue_FUN_140c47ac0 {
public:
    PipboyValue_FUN_140c47ac0(PipboyObject* parent);
    virtual ~PipboyValue_FUN_140c47ac0();
    static void* operator new(size_t size) throw() { return HeapAllocate(size); }
    static void operator delete(void*) {}
    uint32_t id;
    uint16_t flags;
    PipboyObject* parentObject;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue_FUN_140c47ac0 {
public:
    PipboyPrimitiveValue(PipboyObject* parent, T initial) : PipboyValue_FUN_140c47ac0(parent), value(initial) {}
    virtual ~PipboyPrimitiveValue();
    T value;
};

// Pipboy array (constructor not named in the symbols).
class PipboyArray_FUN_140c04160 {
public:
    PipboyArray_FUN_140c04160(PipboyObject* parent);
    static void* operator new(size_t size) throw() { return HeapAllocate(size); }
    static void operator delete(void*) {}
    char data[0x80];
};
void PipboyArray_CreateElement(PipboyArray_FUN_140c04160* array, float value);
void PipboyObject_AddMember(PipboyObject* object, const BSFixedString& name, void* value);

struct PipboyDataGroupArg_FUN_140c05010;
class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent);
    virtual ~PipboyDataGroup();
    char groupData[0x90];
};

template <class Event> struct BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source);
};

struct PlayerLifeStateChanged { struct Event; };
struct PlayerInDialogueChanged { struct Event; };
class MenuOpenCloseEvent;
struct BGSInventoryListEvent { struct Event; };
struct LoadingStatusChanged { struct Event; };
struct VATSEvents { struct ModeChange; };
class UserEventEnabledEvent;

extern BSFixedString PipboyStatusData_IsDataUnavailableKeySC, PipboyStatusData_IsPlayerDeadKeySC, PipboyStatusData_IsPlayerInDialogueKeySC, PipboyStatusData_IsMenuOpenKeySC, PipboyStatusData_IsPipboyNotEquippedKeySC, PipboyStatusData_IsLoadingKeySC,
    PipboyStatusData_IsInAnimationKeySC, PipboyStatusData_IsInVatsKeySC, PipboyStatusData_IsInVatsPlaybackKeySC, PipboyStatusData_IsInAutoVanityKeySC, PipboyStatusData_IsPlayerMovementLockedSC, PipboyStatusData_IsPlayerPipboyLockedSC, PipboyStatusData_PipboyEffectColorKeySC;
extern float DAT_1438ca440, DAT_1438ca458, DAT_1438ca470;

// src: RTTI (PipboyStatusData and its event sink vtables)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
public:
    PipboyStatusData(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent);
    virtual ~PipboyStatusData();
    PipboyObject* statusObject;
    PipboyArray_FUN_140c04160* colorArray;
};

PipboyStatusData::PipboyStatusData(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent)
    : PipboyDataGroup(manager, parent), statusObject(parent)
{
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsDataUnavailableKeySC, new PipboyPrimitiveValue<bool>(object, true));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPlayerDeadKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPlayerInDialogueKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsMenuOpenKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPipboyNotEquippedKeySC, new PipboyPrimitiveValue<bool>(object, true));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsLoadingKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsInAnimationKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsInVatsKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsInVatsPlaybackKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsInAutoVanityKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPlayerMovementLockedSC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPlayerPipboyLockedSC, new PipboyPrimitiveValue<bool>(object, false));
    }
    PipboyObject* object = statusObject;
    PipboyArray_FUN_140c04160* color = new PipboyArray_FUN_140c04160(object);
    PipboyObject_AddMember(object, PipboyStatusData_PipboyEffectColorKeySC, color);
    colorArray = color;
    PipboyArray_CreateElement(colorArray, DAT_1438ca440);
    PipboyArray_CreateElement(colorArray, DAT_1438ca458);
    PipboyArray_CreateElement(colorArray, DAT_1438ca470);
}
}   // namespace f4m_140c44370

// @f4 0x140c468b0
// TESObjectREFR::ForEachInventoryItem<<lambda_bf5eea742c0d2f1d211cbbb6ee370963> >   tesobjectrefr.h:1031
namespace f4m_140c468c0 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject(manager, &pair);
        }
    }
}
}   // namespace f4m_140c468c0
