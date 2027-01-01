#include "f4_common.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include <windows.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>


// 1.10.163: 0x140c3e95c
namespace f4m_140c3e95c {
struct PipboyPlayerInfoDataPrimaryBase_140c3e95c {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e95c();
    char pad[0x90];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e95c {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e95c();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e95c, public PipboyPlayerInfoDataSecondaryBase_140c3e95c {
public:
    // src: RTTI 0x140c3e95c
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e95c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e95c<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e95c

// 1.10.163: 0x140c3e968
namespace f4m_140c3e968 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e968 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e968();
    char pad[0x98];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e968 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e968();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e968, public PipboyPlayerInfoDataSecondaryBase_140c3e968 {
public:
    // src: RTTI 0x140c3e968
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e968() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e968<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e968

// 1.10.163: 0x140c3e974
namespace f4m_140c3e974 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e974 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e974();
    char pad[0xa0];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e974 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e974();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e974, public PipboyPlayerInfoDataSecondaryBase_140c3e974 {
public:
    // src: RTTI 0x140c3e974
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e974() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e974<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e974

// 1.10.163: 0x140c3e980
namespace f4m_140c3e980 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e980 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e980();
    char pad[0xa8];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e980 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e980();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e980, public PipboyPlayerInfoDataSecondaryBase_140c3e980 {
public:
    // src: RTTI 0x140c3e980
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e980() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e980<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e980

// 1.10.163: 0x140c3e98c
namespace f4m_140c3e98c {
struct PipboyPlayerInfoDataPrimaryBase_140c3e98c {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e98c();
    char pad[0xb0];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e98c {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e98c();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e98c, public PipboyPlayerInfoDataSecondaryBase_140c3e98c {
public:
    // src: RTTI 0x140c3e98c
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e98c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e98c<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e98c

// 1.10.163: 0x140c3e998
namespace f4m_140c3e998 {
// src: RTTI PipboyPlayerInfoData base classes in virtual table order
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
struct PerkPointIncreaseEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace HourPassed { struct Event; }

class PipboyThrottleManager;
class PipboyValue {};
class PipboyObject : public PipboyValue {};
struct PipboyValueChangedEvent;

// src: reasoned layout of the data group and the six sinks preceding HourPassed.
// Only the sink whose destructor adjusts the object pointer needs a separate base.
class PlayerInfoPrefix
{
public:
    virtual ~PlayerInfoPrefix();

    BSTEventSource<PipboyValueChangedEvent> valueChanges;
    PipboyThrottleManager* throttleManager;
    PipboyValue* root;
    BSSpinLock lock;
    BSTArray<PipboyValue*, BSTArrayHeapAllocator> changedValues;

    BSTEventSink<ActorValueEvents::ActorValueChangedEvent> actorValueSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
    BSTEventSink<ActorEquipManagerEvent::Event> equipSink;
    BSTEventSink<LevelIncrease::Event> levelSink;
    BSTEventSink<PerkPointIncreaseEvent> perkPointSink;
    BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> perkEntrySink;
};

// src: PC_PDB_2019 0x140c3e998
// RTTI and the deleting destructor identify the HourPassed base adjustment.
class PipboyPlayerInfoData : public PlayerInfoPrefix, public BSTEventSink<HourPassed::Event>
{
public:
    PipboyPlayerInfoData(PipboyThrottleManager& manager, PipboyObject& object);
    virtual ~PipboyPlayerInfoData();
};

PipboyPlayerInfoData::PipboyPlayerInfoData(PipboyThrottleManager& manager, PipboyObject& object)
{
    throttleManager = &manager;
    root = &object;
}
}   // namespace f4m_140c3e998

// 1.10.163: 0x140c3e9a4
namespace f4m_140c3e9a4 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e9a4 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e9a4();
    char pad[0xc0];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e9a4 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e9a4();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e9a4, public PipboyPlayerInfoDataSecondaryBase_140c3e9a4 {
public:
    // src: RTTI 0x140c3e9a4
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e9a4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e9a4<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e9a4

// 1.10.163: 0x140c3e9b0
namespace f4m_140c3e9b0 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e9b0 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e9b0();
    char pad[0xc8];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e9b0 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e9b0();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e9b0, public PipboyPlayerInfoDataSecondaryBase_140c3e9b0 {
public:
    // src: RTTI 0x140c3e9b0
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e9b0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e9b0<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e9b0

// 1.10.163: 0x140c3e9bc
namespace f4m_140c3e9bc {
struct PipboyPlayerInfoDataPrimaryBase_140c3e9bc {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e9bc();
    char pad[0xd0];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e9bc {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e9bc();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e9bc, public PipboyPlayerInfoDataSecondaryBase_140c3e9bc {
public:
    // src: RTTI 0x140c3e9bc
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e9bc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e9bc<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e9bc

// 1.10.163: 0x140c3e9c8
namespace f4m_140c3e9c8 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e9c8 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e9c8();
    char pad[0xd8];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e9c8 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e9c8();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e9c8, public PipboyPlayerInfoDataSecondaryBase_140c3e9c8 {
public:
    // src: RTTI 0x140c3e9c8
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e9c8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e9c8<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e9c8

// 1.10.163: 0x140c3e9d4
namespace f4m_140c3e9d4 {
// src: RTTI for the event sinks in PipboyPlayerInfoData
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
struct PerkPointIncreaseEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace HourPassed { struct Event; }
namespace SPECIALMenuEvent { struct NameChangedEvent; }
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
struct PipboyValueChangedEvent;
class PipboyThrottleManager;
class PipboyValue;

// src: reasoned layout of the primary group and preceding sink subobjects
class PipboyPlayerInfoPrefix
{
public:
    virtual ~PipboyPlayerInfoPrefix();

    CRITICAL_SECTION lock;
    PipboyThrottleManager* throttleManager;
    PipboyValue* root;
    BSTEventSource<PipboyValueChangedEvent> valueChanged;
    BSTEventSink<ActorValueEvents::ActorValueChangedEvent> actorValue;
    BSTEventSink<BGSInventoryListEvent::Event> inventoryList;
    BSTEventSink<ActorEquipManagerEvent::Event> equipment;
    BSTEventSink<LevelIncrease::Event> level;
    BSTEventSink<PerkPointIncreaseEvent> perkPoints;
    BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> perkEntry;
    BSTEventSink<HourPassed::Event> hour;
    BSTEventSink<SPECIALMenuEvent::NameChangedEvent> name;
    BSTEventSink<PlayerUpdateEvent> playerUpdate;
    BSTEventSink<BGSInventoryItemEvent::Event> inventoryItem;
};

// src: RTTI, PC_PDB_2019 0x140c3e9d4 (singleton attribution unverified)
class PipboyPlayerInfoData : public PipboyPlayerInfoPrefix,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>
{
public:
    virtual ~PipboyPlayerInfoData();
};

PipboyPlayerInfoData::~PipboyPlayerInfoData()
{
}
}   // namespace f4m_140c3e9d4

// 1.10.163: 0x140c3e9e0
namespace f4m_140c3e9e0 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e9e0 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e9e0();
    char pad[0xe8];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e9e0 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e9e0();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e9e0, public PipboyPlayerInfoDataSecondaryBase_140c3e9e0 {
public:
    // src: RTTI 0x140c3e9e0
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e9e0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e9e0<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e9e0

// 1.10.163: 0x140c3e9ec
namespace f4m_140c3e9ec {
struct PipboyPlayerInfoDataPrimaryBase_140c3e9ec {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e9ec();
    char pad[0xf0];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e9ec {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e9ec();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e9ec, public PipboyPlayerInfoDataSecondaryBase_140c3e9ec {
public:
    // src: RTTI 0x140c3e9ec
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e9ec() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e9ec<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e9ec
