#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include <cstdint>
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x140f30ba0
// LoadedSetForHighActorDescription::LoadedSetForHighActorDescription   movementcontrollernpcsetdescriptions.cpp:63
namespace f4m_140f30bb0 {
class BSFixedString;
void BSTArrayBase_ctor(BSTArrayBase* count);

template<size_t Capacity>
struct MovementNameArray {
    uint32_t capacity;
    union {
        void* heap;
        uintptr_t local[Capacity];
    } storage;
    BSTArrayBase count;

    MovementNameArray() : capacity(0x80000000u)
    {
        BSTArrayBase_ctor(&count);
    }
};

struct MovementNameLists {
    MovementNameArray<8> arbiters;
    MovementNameArray<32> agents;
};

class MovementNameRegistry;
extern MovementNameRegistry* DAT_145ac6110;

struct MovementRegistrySingleton {
    MovementRegistrySingleton();
};

class MovementNameRegistry : public MovementNameLists, public MovementRegistrySingleton {
public:
    MovementNameRegistry();
};

inline MovementRegistrySingleton::MovementRegistrySingleton()
{
    DAT_145ac6110 = static_cast<MovementNameRegistry*>(this);
}

uint32_t BSTArray_Add(MovementNameArray<8>* names, const BSFixedString& name);
uint32_t BSTArray_Add_2(MovementNameArray<32>* names, const BSFixedString& name);
const BSFixedString& MovementPathManagerArbiter_QClassArbiterType();  // Path Manager Arbiter
const BSFixedString& MovementPlannerArbiter_QClassArbiterType();  // Planner Arbiter
const BSFixedString& MovementHandlerArbiter_QClassArbiterType();  // Handler Arbiter
const BSFixedString& MovementTweenerArbiter_QClassArbiterType();  // Tweener Arbiter
const BSFixedString& MovementPostUpdateArbiter_QClassArbiterType();  // Post Update Arbiter

const BSFixedString& MovementHandlerAgentSprintActionTrigger_QClassAgentType();  // Sprint Action Trigger
const BSFixedString& MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType();  // Player Controls Actions Trigger
const BSFixedString& MovementHandlerAgentAnglePassThrough_QClassAgentType();  // Angle Pass Through
const BSFixedString& MovementHandlerAgentSpeedPassThrough_QClassAgentType();  // Speed Pass Through
const BSFixedString& MovementHandlerAgentStrafing_QClassAgentType();  // Strafing Controller
const BSFixedString& MovementAgentPathFollowerStandard_QClassAgentType();  // Path Follower
const BSFixedString& MovementAgentActorState_QClassAgentType();  // Actor State
const BSFixedString& MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();  // Graph Driven Animation Driven Handler Agent
const BSFixedString& MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType();  // Loaded Area Monitor
const BSFixedString& MovementHandlerAgentPlayerControls_QClassAgentType();  // Player Controls
const BSFixedString& MovementPlannerAgentNavmeshBounds_QClassAgentType();  // NavMesh Bounds
const BSFixedString& MovementPathManagerAgentStaticAvoider_QClassAgentType();  // Static Avoider
const BSFixedString& MovementAgentActorAvoider_QClassAgentType();  // Actor Avoider
const BSFixedString& MovementPathManagerAgentAvoidBox_QClassAgentType();  // Avoid Box
const BSFixedString& MovementTweenerAgentFixedDelta_QClassAgentType();  // Fixed Delta
const BSFixedString& MovementTweenerAgentNodeFollower_QClassAgentType();  // Node Follower
const BSFixedString& MovementHandlerAgentDirectControl_QClassAgentType();  // Direct Control
const BSFixedString& MovementPlannerAgentDirectControl_QClassAgentType();  // Planner Direct Control
const BSFixedString& MovementStateTweener_QClassAgentType();  // Untweened Movement State
const BSFixedString& MovementStateFollowPath_QClassAgentType();  // Path Following Movement State
const BSFixedString& MovementHandlerAgentStairsHelper_QClassAgentType();  // Stairs Helper
const BSFixedString& MovementPlannerAgentWarp_QClassAgentType();  // FailSafe Warp
const BSFixedString& MovementTweenerAgentTargetPosAndVel_QClassAgentType();  // Target Pos and Vel
const BSFixedString& MovementHandlerAgentAnimationDriven_QClassAgentType();  // Animation Driven Handler Agent
const BSFixedString& MovementHandlerAgentStorePlannerOutput_QClassAgentType();  // Store Planner Output
const BSFixedString& MovementHandlerAgentStandard_QClassAgentType();  // Standard Handler Agent

// src: each accessor interns a movement component name, starting with "Path Manager Arbiter".
MovementNameRegistry::MovementNameRegistry()
{
    BSTArray_Add(&arbiters, MovementPathManagerArbiter_QClassArbiterType());
    BSTArray_Add(&arbiters, MovementPlannerArbiter_QClassArbiterType());
    BSTArray_Add(&arbiters, MovementHandlerArbiter_QClassArbiterType());
    BSTArray_Add(&arbiters, MovementTweenerArbiter_QClassArbiterType());
    BSTArray_Add(&arbiters, MovementPostUpdateArbiter_QClassArbiterType());

    BSTArray_Add_2(&agents, MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    BSTArray_Add_2(&agents, MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType());
    BSTArray_Add_2(&agents, MovementHandlerAgentAnglePassThrough_QClassAgentType());
    BSTArray_Add_2(&agents, MovementHandlerAgentSpeedPassThrough_QClassAgentType());
    BSTArray_Add_2(&agents, MovementHandlerAgentStrafing_QClassAgentType());
    BSTArray_Add_2(&agents, MovementAgentPathFollowerStandard_QClassAgentType());
    BSTArray_Add_2(&agents, MovementAgentActorState_QClassAgentType());
    BSTArray_Add_2(&agents, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    BSTArray_Add_2(&agents, MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType());
    BSTArray_Add_2(&agents, MovementHandlerAgentPlayerControls_QClassAgentType());
    BSTArray_Add_2(&agents, MovementPlannerAgentNavmeshBounds_QClassAgentType());
    BSTArray_Add_2(&agents, MovementPathManagerAgentStaticAvoider_QClassAgentType());
    BSTArray_Add_2(&agents, MovementAgentActorAvoider_QClassAgentType());
    BSTArray_Add_2(&agents, MovementPathManagerAgentAvoidBox_QClassAgentType());
    BSTArray_Add_2(&agents, MovementTweenerAgentFixedDelta_QClassAgentType());
    BSTArray_Add_2(&agents, MovementTweenerAgentNodeFollower_QClassAgentType());
    BSTArray_Add_2(&agents, MovementHandlerAgentDirectControl_QClassAgentType());
    BSTArray_Add_2(&agents, MovementPlannerAgentDirectControl_QClassAgentType());
    BSTArray_Add_2(&agents, MovementStateTweener_QClassAgentType());
    BSTArray_Add_2(&agents, MovementStateFollowPath_QClassAgentType());
    BSTArray_Add_2(&agents, MovementHandlerAgentStairsHelper_QClassAgentType());
    BSTArray_Add_2(&agents, MovementPlannerAgentWarp_QClassAgentType());
    BSTArray_Add_2(&agents, MovementTweenerAgentTargetPosAndVel_QClassAgentType());
    BSTArray_Add_2(&agents, MovementHandlerAgentAnimationDriven_QClassAgentType());
    BSTArray_Add_2(&agents, MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    BSTArray_Add_2(&agents, MovementHandlerAgentStandard_QClassAgentType());
}
}   // namespace f4m_140f30bb0

// @f4 0x140f30e20
// LoadedSetForHighActorWithFlightDescription::LoadedSetForHighActorWithFlightDescription   movementcontrollernpcsetdescriptions.cpp:102
namespace f4m_140f30e30 {
// Sets up the handler registry (two handler lists), makes it the global instance and registers every handler.

struct Handler_140f30e30;

void BSTArrayBase_ctor(void* list);

// The first handler list: a flag word and a list.
struct HandlerListA_140f30e30
{
    uint32_t flags;   // 00
    uint32_t unk04;   // 04
    void* unk08;      // 08
    void* unk10;      // 10
    void* unk18;      // 18
    void* unk20;      // 20
    void* unk28;      // 28
    void* unk30;      // 30
    void* unk38;      // 38
    void* unk40;      // 40
    void* list;       // 48
};

// The second handler list: a flag word, a table and a list.
struct HandlerListB_140f30e30
{
    uint32_t flags;      // 00
    uint32_t unk04;      // 04
    void* table[32];     // 08
    void* list;          // 108
};

struct Registry_140f30e30;

extern Registry_140f30e30* DAT_145ac6118;

// The base that makes a registry reachable as the global instance.
template <class T>
struct Singleton_140f30e30
{
};

struct Registry_140f30e30 : HandlerListA_140f30e30, HandlerListB_140f30e30, Singleton_140f30e30<Registry_140f30e30>
{
};

void BSTArray_Add(HandlerListA_140f30e30* list, Handler_140f30e30* handler);
void BSTArray_Add_2(HandlerListB_140f30e30* list, Handler_140f30e30* handler);
Handler_140f30e30* MovementHandlerAgentAnimationDriven_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentPlayerControls_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentDirectControl_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentStairsHelper_QClassAgentType();
Handler_140f30e30* MovementPlannerAgentDirectControl_QClassAgentType();
Handler_140f30e30* MovementPlannerAgentWarp_QClassAgentType();
Handler_140f30e30* MovementTweenerAgentNodeFollower_QClassAgentType();
Handler_140f30e30* MovementHandlerArbiter_QClassArbiterType();
Handler_140f30e30* MovementTweenerArbiter_QClassArbiterType();
Handler_140f30e30* MovementTweenerAgentFixedDelta_QClassAgentType();
Handler_140f30e30* MovementPathManagerArbiter_QClassArbiterType();
Handler_140f30e30* MovementAgentActorState_QClassAgentType();
Handler_140f30e30* MovementAgentPathFollowerStandard_QClassAgentType();
Handler_140f30e30* MovementPathManagerAgentStaticAvoider_QClassAgentType();
Handler_140f30e30* MovementPostUpdateArbiter_QClassArbiterType();
Handler_140f30e30* MovementPlannerArbiter_QClassArbiterType();
Handler_140f30e30* MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType();
Handler_140f30e30* MovementAgentPathFollowerFlight_QClassAgentType();
Handler_140f30e30* MovementAgentActorAvoider_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentAngleGain_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentSpeedPassThrough_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentAnglePassThrough_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentDirectionPassThrough_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentStrafing_QClassAgentType();
Handler_140f30e30* MovementPlannerAgentNavmeshBounds_QClassAgentType();
Handler_140f30e30* MovementPathManagerAgentAvoidBox_QClassAgentType();
Handler_140f30e30* MovementStateTweener_QClassAgentType();
Handler_140f30e30* MovementStateFollowPath_QClassAgentType();
Handler_140f30e30* MovementTweenerAgentTargetPosAndVel_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
Handler_140f30e30* MovementHandlerAgentStandard_QClassAgentType();

Registry_140f30e30* LoadedSetForHighActorWithFlightDescription_ctor(Registry_140f30e30* registry)
{
    registry->HandlerListA_140f30e30::flags = 0x80000000;
    BSTArrayBase_ctor(&registry->HandlerListA_140f30e30::list);
    registry->HandlerListB_140f30e30::flags = 0x80000000;
    BSTArrayBase_ctor(&registry->HandlerListB_140f30e30::list);
    Singleton_140f30e30<Registry_140f30e30>& singleton = *registry;
    DAT_145ac6118 = static_cast<Registry_140f30e30*>(&singleton);

    BSTArray_Add(registry, MovementPathManagerArbiter_QClassArbiterType());
    BSTArray_Add(registry, MovementPlannerArbiter_QClassArbiterType());
    BSTArray_Add(registry, MovementHandlerArbiter_QClassArbiterType());
    BSTArray_Add(registry, MovementTweenerArbiter_QClassArbiterType());
    BSTArray_Add(registry, MovementPostUpdateArbiter_QClassArbiterType());
    BSTArray_Add_2(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentDirectionPassThrough_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentAnglePassThrough_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentSpeedPassThrough_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentStrafing_QClassAgentType());
    BSTArray_Add_2(registry, MovementAgentPathFollowerStandard_QClassAgentType());
    BSTArray_Add_2(registry, MovementAgentActorState_QClassAgentType());
    BSTArray_Add_2(registry, MovementAgentPathFollowerFlight_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentAngleGain_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    BSTArray_Add_2(registry, MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentPlayerControls_QClassAgentType());
    BSTArray_Add_2(registry, MovementPlannerAgentNavmeshBounds_QClassAgentType());
    BSTArray_Add_2(registry, MovementPathManagerAgentStaticAvoider_QClassAgentType());
    BSTArray_Add_2(registry, MovementAgentActorAvoider_QClassAgentType());
    BSTArray_Add_2(registry, MovementPathManagerAgentAvoidBox_QClassAgentType());
    BSTArray_Add_2(registry, MovementTweenerAgentFixedDelta_QClassAgentType());
    BSTArray_Add_2(registry, MovementTweenerAgentNodeFollower_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentDirectControl_QClassAgentType());
    BSTArray_Add_2(registry, MovementPlannerAgentDirectControl_QClassAgentType());
    BSTArray_Add_2(registry, MovementStateTweener_QClassAgentType());
    BSTArray_Add_2(registry, MovementStateFollowPath_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentStairsHelper_QClassAgentType());
    BSTArray_Add_2(registry, MovementPlannerAgentWarp_QClassAgentType());
    BSTArray_Add_2(registry, MovementTweenerAgentTargetPosAndVel_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentAnimationDriven_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    BSTArray_Add_2(registry, MovementHandlerAgentStandard_QClassAgentType());
    return registry;
}
}   // namespace f4m_140f30e30

// @f4 0x140f310d0
// LoadedSetForLowActorDescription::LoadedSetForLowActorDescription   movementcontrollernpcsetdescriptions.cpp:145
namespace f4m_140f310e0 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void* MovementPathManagerArbiter_QClassArbiterType();
extern "C" void* MovementPlannerArbiter_QClassArbiterType();
extern "C" void* MovementAgentPathFollowerVirtual_QClassAgentType();
extern "C" void BSTArray_Add(void* self, void* arg);
extern "C" void BSTArray_Add_2(void* self, void* arg);
extern "C" void* DAT_145ac6120;

struct Cls_140f310e0 {
    uint32_t unk00;
    uint8_t unk04[0x44];
    uint32_t unk48;
    uint8_t unk4c[0x4];
    uint32_t unk50;
    uint8_t unk54[0x104];
    uint8_t unk158[0x8];
    uint8_t unk160[0x8];
};

extern "C" void* LoadedSetForLowActorDescription_ctor(Cls_140f310e0* self)
{
    self->unk00 = 0x80000000U;
    BSTArrayBase_ctor(&self->unk48);
    self->unk50 = 0x80000000U;
    BSTArrayBase_ctor(self->unk158);
    uint8_t* rax = self->unk160;
    if (rax != nullptr) {
        DAT_145ac6120 = rax - 0x160;
    } else {
        DAT_145ac6120 = nullptr;
    }
    BSTArray_Add(self, MovementPathManagerArbiter_QClassArbiterType());
    BSTArray_Add(self, MovementPlannerArbiter_QClassArbiterType());
    BSTArray_Add_2(&self->unk50, MovementAgentPathFollowerVirtual_QClassAgentType());
    return self;
}
}   // namespace f4m_140f310e0

// @f4 0x140f31170
// LoadedSetForLowActorWithFlightDescription::LoadedSetForLowActorWithFlightDescription   movementcontrollernpcsetdescriptions.cpp:157
namespace f4m_140f31180 {
// A part of a table that sets itself up out of line.  src: reasoned
struct TableTail;
void BSTArrayBase_ctor(TableTail* tail);

struct TableTail {
    TableTail() { BSTArrayBase_ctor(this); }

    void* data;
};

// A small table with an inline header.  src: reasoned
struct SmallTable {
    SmallTable() : head(0x80000000) {}

    uint32_t head;
    uint8_t storage[0x44];
    TableTail tail;
};

// A larger table with an inline header.  src: reasoned
struct LargeTable {
    LargeTable() : head(0x80000000) {}

    uint32_t head;
    uint8_t storage[0x104];
    TableTail tail;
};

struct Registry;
extern Registry* DAT_145ac6128;

// Records the one live registry when it is built.  src: reasoned
template <class T>
struct Singleton {
    Singleton() { DAT_145ac6128 = static_cast<T*>(this); }
};

void* MovementPathManagerArbiter_QClassArbiterType();
void* MovementPlannerArbiter_QClassArbiterType();
void* MovementAgentPathFollowerVirtual_QClassAgentType();
void* MovementAgentPathFollowerFlight_QClassAgentType();
void BSTArray_Add_2(LargeTable* table, void* entry);

// Owns two tables of entries and registers the built-in ones.  src: reasoned
struct RegistryBase {
    SmallTable first;
    LargeTable second;
};

struct Registry : RegistryBase, Singleton<Registry> {
    Registry();

    void BSTArray_Add(void* entry);
};

Registry::Registry()
{
    BSTArray_Add(MovementPathManagerArbiter_QClassArbiterType());
    BSTArray_Add(MovementPlannerArbiter_QClassArbiterType());
    BSTArray_Add_2(&second, MovementAgentPathFollowerVirtual_QClassAgentType());
    BSTArray_Add_2(&second, MovementAgentPathFollowerFlight_QClassAgentType());
}
}   // namespace f4m_140f31180

// @f4 0x140f31220
// ActiveSetForMotionDrivenActorDescription::ActiveSetForMotionDrivenActorDescription   movementcontrollernpcsetdescriptions.cpp:172
namespace f4m_140f31230 {
struct BSFixedString { const char* value; };
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<40> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c54408, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c54408), storage(target) {}
    void Finish() { methods = &DAT_142c496c8; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods DAT_142d47a48, DAT_142d479b8;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&DAT_142d47a48),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* DAT_145ac6130;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementHandlerAgentStairsHelper_QClassAgentType();
const BSFixedString* MovementPlannerAgentWarp_QClassAgentType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorState_QClassAgentType();
const BSFixedString* MovementAgentPathFollowerStandard_QClassAgentType();
const BSFixedString* MovementPathManagerAgentStaticAvoider_QClassAgentType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType();
const BSFixedString* MovementAgentActorAvoider_QClassAgentType();
const BSFixedString* MovementPlannerAgentNavmeshBounds_QClassAgentType();
const BSFixedString* MovementPathManagerAgentAvoidBox_QClassAgentType();
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
const BSFixedString* MovementHandlerAgentStandard_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* ActiveSetForMotionDrivenActorDescription_ctor(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6130 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    names.Append(MovementAgentPathFollowerStandard_QClassAgentType());
    names.Append(MovementHandlerAgentStairsHelper_QClassAgentType());
    names.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    names.Append(MovementHandlerAgentStandard_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = names.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(names.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(0);
    BufferWriter flagWriter(registry->secondValue, 8);
    flagWriter.WriteCount(0);
    flagWriter.WriteBool(true);
    BufferWriter(registry->thirdValue, 8).WriteCount(0);
    BufferWriter(registry->fourthValue, 8).WriteCount(0);
    void* flagData = StoreFlag(registry->flagValue, true);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_2(registry, MovementHandlerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, defaults->names);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->fourthValue);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentPathFollowerStandard_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->thirdValue);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentActorAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPlannerAgentNavmeshBounds_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPathManagerAgentStaticAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPathManagerAgentAvoidBox_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentActorState_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->secondValue);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentStairsHelper_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPlannerAgentWarp_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementHandlerAgentStandard_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, flagData);
    flagWriter.methods = &DAT_142d479b8;
    names.Clear();
    return registry;
}
}   // namespace f4m_140f31230

// @f4 0x140f31c20
// ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription::ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription   movementcontrollernpcsetdescriptions.cpp:237
namespace f4m_140f31c30 {
struct BSFixedString { const char* value; };
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<24> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c6ca70, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c6ca70), storage(target) {}
    void Finish() { methods = &DAT_142c496c8; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods DAT_142d47a48, DAT_142d479b8;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&DAT_142d47a48),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
static inline void* StoreCount(void* data, unsigned value) {
    BufferWriter writer(data, 8);
    writer.WriteCount(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* DAT_145ac6140;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementPlannerAgentWarp_QClassAgentType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorState_QClassAgentType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorAvoider_QClassAgentType();
const BSFixedString* MovementPathManagerAgentAvoidBox_QClassAgentType();
const BSFixedString* MovementStateTweener_QClassAgentType();
const BSFixedString* MovementTweenerAgentTargetPosAndVel_QClassAgentType();
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6140 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    names.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    names.Append(MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = names.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(names.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter flagWriter(registry->secondValue, 8);
    void* flagData = StoreFlag(registry->fourthValue, false);
    flagWriter.WriteCount(1);
    flagWriter.WriteBool(false);
    void* countData = StoreCount(registry->thirdValue, 1);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_2(registry, MovementHandlerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, defaults->names);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, countData);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentActorState_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->secondValue);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPathManagerAgentAvoidBox_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementTweenerAgentTargetPosAndVel_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, flagData);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentActorAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementStateTweener_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPlannerAgentWarp_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    flagWriter.methods = &DAT_142d479b8;
    names.Clear();
    return registry;
}
}   // namespace f4m_140f31c30

// @f4 0x140f32100
// ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription::ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription   movementcontrollernpcsetdescriptions.cpp:271
namespace f4m_140f32110 {
struct BSFixedString { const char* value; };
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<24> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c6ca70, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c6ca70), storage(target) {}
    void Finish() { methods = &DAT_142c496c8; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods DAT_142d47a48, DAT_142d479b8;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&DAT_142d47a48),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
static inline void* StoreCount(void* data, unsigned value) {
    BufferWriter writer(data, 8);
    writer.WriteCount(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* DAT_145ac6148;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementPlannerAgentWarp_QClassAgentType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorState_QClassAgentType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorAvoider_QClassAgentType();
const BSFixedString* MovementPathManagerAgentAvoidBox_QClassAgentType();
const BSFixedString* MovementStateTweener_QClassAgentType();
const BSFixedString* MovementTweenerAgentTargetPosAndVel_QClassAgentType();
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6148 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    names.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    names.Append(MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = names.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(names.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter flagWriter(registry->secondValue, 8);
    void* flagData = StoreFlag(registry->fourthValue, true);
    flagWriter.WriteCount(1);
    flagWriter.WriteBool(false);
    void* countData = StoreCount(registry->thirdValue, 1);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_2(registry, MovementHandlerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, defaults->names);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, countData);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentActorState_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->secondValue);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPathManagerAgentAvoidBox_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementTweenerAgentTargetPosAndVel_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, flagData);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentActorAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementStateTweener_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPlannerAgentWarp_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    flagWriter.methods = &DAT_142d479b8;
    names.Clear();
    return registry;
}
}   // namespace f4m_140f32110

// @f4 0x140f325e0
// ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription::ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription   movementcontrollernpcsetdescriptions.cpp:305
namespace f4m_140f325f0 {
struct BSFixedString { const char* value; };
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<24> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c6ca70, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c6ca70), storage(target) {}
    void Finish() { methods = &DAT_142c496c8; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods DAT_142d47a48, DAT_142d479b8;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&DAT_142d47a48),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
static inline void* StoreCount(void* data, unsigned value) {
    BufferWriter writer(data, 8);
    writer.WriteCount(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* DAT_145ac6150;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementPlannerAgentWarp_QClassAgentType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerAgentFixedDelta_QClassAgentType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorState_QClassAgentType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorAvoider_QClassAgentType();
const BSFixedString* MovementPathManagerAgentAvoidBox_QClassAgentType();
const BSFixedString* MovementStateTweener_QClassAgentType();
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6150 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    names.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    names.Append(MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = names.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(names.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter flagWriter(registry->secondValue, 8);
    flagWriter.WriteCount(1);
    flagWriter.WriteBool(false);
    void* countData = StoreCount(registry->thirdValue, 1);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_2(registry, MovementHandlerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, defaults->names);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, countData);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentActorState_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->secondValue);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPathManagerAgentAvoidBox_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementTweenerAgentFixedDelta_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentActorAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementStateTweener_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPlannerAgentWarp_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    flagWriter.methods = &DAT_142d479b8;
    names.Clear();
    return registry;
}
}   // namespace f4m_140f325f0

// @f4 0x140f332f0
// ActiveSetForPlannerDirectControlActorDescription::ActiveSetForPlannerDirectControlActorDescription   movementcontrollernpcsetdescriptions.cpp:400
namespace f4m_140f33300 {
struct BSFixedString { const char* value; };
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<32> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c62ea8, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c62ea8), storage(target) {}
    void Finish() { methods = &DAT_142c496c8; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods DAT_142d47a48, DAT_142d479b8;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&DAT_142d47a48),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
static inline void* StoreCount(void* data, unsigned value) {
    BufferWriter writer(data, 8);
    writer.WriteCount(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* DAT_145ac6170;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementHandlerAgentStairsHelper_QClassAgentType();
const BSFixedString* MovementPlannerAgentDirectControl_QClassAgentType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
const BSFixedString* MovementHandlerAgentStandard_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* ActiveSetForPlannerDirectControlActorDescription_ctor(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6170 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    names.Append(MovementHandlerAgentStairsHelper_QClassAgentType());
    names.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    names.Append(MovementHandlerAgentStandard_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = names.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(names.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(0);
    void* flagData = StoreFlag(registry->secondValue, true);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_2(registry, MovementHandlerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, defaults->names);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPlannerAgentDirectControl_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentStairsHelper_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementHandlerAgentStandard_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, flagData);
    names.Clear();
    return registry;
}
}   // namespace f4m_140f33300

// @f4 0x140f33d80
// ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription::ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription   movementcontrollernpcsetdescriptions.cpp:473
namespace f4m_140f33d90 {
struct BSFixedString { const char* value; };
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<40> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c54408, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c54408), storage(target) {}
    void Finish() { methods = &DAT_142c496c8; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods DAT_142d47a48, DAT_142d479b8;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&DAT_142d47a48),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* DAT_145ac6188;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
const BSFixedString* MovementAgentPathFollowerStandard_QClassAgentType();
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();
const BSFixedString* MovementHandlerAgentStandard_QClassAgentType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementStateFollowPath_QClassAgentType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorState_QClassAgentType();
const BSFixedString* MovementAgentActorAvoider_QClassAgentType();
const BSFixedString* MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType();
const BSFixedString* MovementPathManagerAgentAvoidBox_QClassAgentType();
const BSFixedString* MovementStateTweener_QClassAgentType();
const BSFixedString* MovementPlannerAgentWarp_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6188 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    names.Append(MovementAgentPathFollowerStandard_QClassAgentType());
    names.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    names.Append(MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    names.Append(MovementHandlerAgentStandard_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = names.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(names.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter flagWriter(registry->secondValue, 8);
    flagWriter.WriteCount(1);
    flagWriter.WriteBool(true);
    BufferWriter(registry->thirdValue, 8).WriteCount(1);
    BufferWriter(registry->fourthValue, 8).WriteCount(1);
    void* flagData = StoreFlag(registry->flagValue, false);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPlannerArbiter_QClassArbiterType(), MovementStateFollowPath_QClassAgentType(), EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_2(registry, MovementHandlerArbiter_QClassArbiterType(), MovementStateFollowPath_QClassAgentType(), defaults->names);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->fourthValue);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentPathFollowerStandard_QClassAgentType(), MovementStateFollowPath_QClassAgentType(), registry->thirdValue);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentActorState_QClassAgentType(), MovementStateFollowPath_QClassAgentType(), registry->secondValue);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentActorAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPathManagerAgentAvoidBox_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementStateFollowPath_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementStateTweener_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPlannerAgentWarp_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementHandlerAgentStandard_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, flagData);
    flagWriter.methods = &DAT_142d479b8;
    names.Clear();
    return registry;
}
}   // namespace f4m_140f33d90

// @f4 0x140f343b0
// ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription::ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription   movementcontrollernpcsetdescriptions.cpp:513
namespace f4m_140f343c0 {
struct BSFixedString { const char* value; };
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<40> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c54408, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c54408), storage(target) {}
    void Finish() { methods = &DAT_142c496c8; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods DAT_142d47a48, DAT_142d479b8;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&DAT_142d47a48),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* DAT_145ac6190;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
const BSFixedString* MovementAgentPathFollowerStandard_QClassAgentType();
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();
const BSFixedString* MovementHandlerAgentStandard_QClassAgentType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementStateFollowPath_QClassAgentType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorState_QClassAgentType();
const BSFixedString* MovementAgentActorAvoider_QClassAgentType();
const BSFixedString* MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType();
const BSFixedString* MovementPathManagerAgentAvoidBox_QClassAgentType();
const BSFixedString* MovementStateTweener_QClassAgentType();
const BSFixedString* MovementPlannerAgentWarp_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_2(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6190 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    names.Append(MovementAgentPathFollowerStandard_QClassAgentType());
    names.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    names.Append(MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    names.Append(MovementHandlerAgentStandard_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = names.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(names.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter flagWriter(registry->secondValue, 8);
    flagWriter.WriteCount(1);
    flagWriter.WriteBool(true);
    BufferWriter(registry->thirdValue, 8).WriteCount(1);
    BufferWriter(registry->fourthValue, 8).WriteCount(1);
    void* flagData = StoreFlag(registry->flagValue, false);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPlannerArbiter_QClassArbiterType(), MovementStateFollowPath_QClassAgentType(), EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_2(registry, MovementHandlerArbiter_QClassArbiterType(), MovementStateFollowPath_QClassAgentType(), defaults->names);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->fourthValue);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentPathFollowerStandard_QClassAgentType(), MovementStateFollowPath_QClassAgentType(), registry->thirdValue);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentActorState_QClassAgentType(), MovementStateFollowPath_QClassAgentType(), registry->secondValue);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementAgentActorAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPathManagerAgentAvoidBox_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementStateFollowPath_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementStateTweener_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementPlannerAgentWarp_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_2(registry, MovementHandlerAgentStandard_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, flagData);
    flagWriter.methods = &DAT_142d479b8;
    names.Clear();
    return registry;
}
}   // namespace f4m_140f343c0

// @f4 0x140f35760
// ActiveSetForMotionDrivenLandLowActorDescription::ActiveSetForMotionDrivenLandLowActorDescription   movementcontrollernpcsetdescriptions.cpp:642
namespace f4m_140f35770 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void* MovementPathManagerArbiter_QClassArbiterType();
extern "C" void* MovementPlannerArbiter_QClassArbiterType();
extern "C" void* MovementAgentPathFollowerVirtual_QClassAgentType();
extern "C" void MovementControllerActiveSetDescription_AddArbiter(void* self, void* a, void* b, void* c);
extern "C" void MovementControllerActiveSetDescription_AddAgent(void* self, void* a, void* b, void* c);
extern "C" void* DAT_145ac61b8;
extern "C" void* EmptyInitBuffer;
extern "C" void* MovementManager_CurrentMovementStateInterfaceName;

struct Cls_140f35770 {
    uint32_t unk00;
    uint8_t unk04[0x104];
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
    uint8_t unk114[0x404];
    uint8_t unk518;
};

extern "C" Cls_140f35770* ActiveSetForMotionDrivenLandLowActorDescription_ctor(Cls_140f35770* self)
{
    self->unk00 = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x108);
    self->unk110 = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x518);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x520;
    if (p != nullptr) {
        DAT_145ac61b8 = p - 0x520;
    } else {
        DAT_145ac61b8 = nullptr;
    }
    MovementControllerActiveSetDescription_AddArbiter(self, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, &EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(self, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, &EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(self, MovementAgentPathFollowerVirtual_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, &EmptyInitBuffer);
    return self;
}
}   // namespace f4m_140f35770

// @f4 0x140f35820
// ActiveSetForMotionDrivenFlightLowActorDescription::ActiveSetForMotionDrivenFlightLowActorDescription   movementcontrollernpcsetdescriptions.cpp:652
namespace f4m_140f35830 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void* MovementPathManagerArbiter_QClassArbiterType();
extern "C" void* MovementPlannerArbiter_QClassArbiterType();
extern "C" void* MovementAgentPathFollowerFlight_QClassAgentType();
extern "C" void MovementControllerActiveSetDescription_AddArbiter(void* self, void* a, void* b, void* c);
extern "C" void MovementControllerActiveSetDescription_AddAgent(void* self, void* a, void* b, void* c);
extern "C" void* DAT_145ac61c0;
extern "C" void* EmptyInitBuffer;
extern "C" void* MovementManager_CurrentMovementStateInterfaceName;

struct Cls_140f35770 {
    uint32_t unk00;
    uint8_t unk04[0x104];
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
    uint8_t unk114[0x404];
    uint8_t unk518;
};

extern "C" Cls_140f35770* ActiveSetForMotionDrivenFlightLowActorDescription_ctor(Cls_140f35770* self)
{
    self->unk00 = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x108);
    self->unk110 = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x518);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x520;
    if (p != nullptr) {
        DAT_145ac61c0 = p - 0x520;
    } else {
        DAT_145ac61c0 = nullptr;
    }
    MovementControllerActiveSetDescription_AddArbiter(self, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, &EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter(self, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, &EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent(self, MovementAgentPathFollowerFlight_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, &EmptyInitBuffer);
    return self;
}
}   // namespace f4m_140f35830

// @f4 0x140f35c90
// MovementControllerActiveSetDescription::Description::Description<4>   movementcontrollerdescription.h:84
namespace f4m_140f35ca0 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_140f35ca0 {
    void* data;
};

struct Result_140f35ca0 {
    BSFixedString_140f35ca0 str0;
    BSFixedString_140f35ca0 str1;
    void* unk10;
    uint32_t unk18;
};

extern "C" Result_140f35ca0* MovementControllerActiveSetDescription_Description_ctor(Result_140f35ca0* self, const BSFixedString_140f35ca0* a, const BSFixedString_140f35ca0* b, void* ptr)
{
    BSFixedString_ctor(&self->str0, a);
    BSFixedString_ctor(&self->str1, b);
    self->unk10 = ptr;
    self->unk18 = 4;
    return self;
}
}   // namespace f4m_140f35ca0

// @f4 0x140f35d00
// MovementControllerActiveSetDescription::Description::Description<8>   movementcontrollerdescription.h:84
namespace f4m_140f35d10 {
// MovementControllerActiveSetDescription_Description_ctor_2: initialises a record from two names, a value and a fixed kind of 8.

struct RecordName
{
    void* data;
};

void BSFixedString_ctor(RecordName* a_name, const char* a_text);

struct NamedRecord
{
    NamedRecord* MovementControllerActiveSetDescription_Description_ctor_2(const char* a_first, const char* a_second, void* a_value);

    RecordName first;
    RecordName second;
    void* value;
    unsigned int kind;
};

NamedRecord* NamedRecord::MovementControllerActiveSetDescription_Description_ctor_2(const char* a_first, const char* a_second, void* a_value)
{
    BSFixedString_ctor(&first, a_first);
    BSFixedString_ctor(&second, a_second);
    value = a_value;
    kind = 8;
    return this;
}
}   // namespace f4m_140f35d10

// @f4 0x140f35d70
// MovementControllerActiveSetDescription::Description::Description<256>   movementcontrollerdescription.h:84
namespace f4m_140f35d80 {
extern "C" void BSFixedString_ctor(void* self, void* src);

struct Cls_140f35d80 {
    uint64_t unk00;
    uint64_t unk08;
    void* ptr10;
    uint32_t unk18;
};

extern "C" Cls_140f35d80* MovementControllerActiveSetDescription_Description_ctor_3(Cls_140f35d80* self, void* a, void* b, void* c)
{
    BSFixedString_ctor(self, a);
    BSFixedString_ctor(&self->unk08, b);
    self->ptr10 = c;
    self->unk18 = 0x100;
    return self;
}
}   // namespace f4m_140f35d80

// @f4 0x140f36180
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<16> >::ConstructItems<BSFixedString const &>   bstarray.inl:1352
namespace f4m_140f36190 {
void BSFixedString_ctor(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor(current, argument);
        ++current;
    }
}
}   // namespace f4m_140f36190

// @f4 0x140f361e0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >::ConstructItems<BSFixedString const &>   bstarray.inl:1352
namespace f4m_140f361f0 {
void BSFixedString_ctor(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems_2(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor(current, argument);
        ++current;
    }
}
}   // namespace f4m_140f361f0

// @f4 0x140f36240
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<24> >::ConstructItems<BSFixedString const &>   bstarray.inl:1352
namespace f4m_140f36250 {
// An interned, reference-counted string; the object is one pointer to the string pool entry.  src: CommonLibF4
class BSFixedString
{
public:
    const void* _data;
};

// The callee: BSFixedString's copy constructor (keeps the shared string pool entry alive).  src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* pThis, const BSFixedString* aOther);

// The buffer of a small array (BSTSmallArrayHeapAllocatorCore, 24 in-object bytes here):
// while uiUsingInternalBuffer is set the elements live in Buffer's own storage, otherwise
// Buffer.pExternal is the heap block.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    union Buffer
    {
        BSFixedString* pExternal;
        BSFixedString internalBuffer[3];
    };

    unsigned int uiCapacity : 31;            // elements the current buffer holds
    unsigned int uiUsingInternalBuffer : 1;  // set: the elements are in Buffer's own storage
    Buffer Buffer;
};

// BSTSmallArrayHeapAllocator<24>  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocator24
{
    BSTSmallArrayHeapAllocatorCore Core;
};

// BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>  src: PDB 1.10.155
struct BSTArray24
{
    BSTSmallArrayHeapAllocator24 ExtendedBuffer;

    // ConstructItems<const BSFixedString&>: copy-constructs aiCount strings into the buffer
    // starting at element aiStartIndex.  src: PDB 1.10.155
    void BSTArray_ConstructItems_3(unsigned int aiStartIndex, unsigned int aiCount, const BSFixedString* aP0);
};

void BSTArray24::BSTArray_ConstructItems_3(unsigned int aiStartIndex, unsigned int aiCount, const BSFixedString* aP0)
{
    BSFixedString* pItems;
    if (this->ExtendedBuffer.Core.uiUsingInternalBuffer != 0)
        pItems = this->ExtendedBuffer.Core.Buffer.internalBuffer;
    else
        pItems = this->ExtendedBuffer.Core.Buffer.pExternal;

    BSFixedString* pDest = pItems + aiStartIndex;
    if (aiCount != 0)
    {
        __int64 i = aiCount;
        do
        {
            if (pDest != nullptr)
                BSFixedString_ctor(pDest, aP0);
            ++pDest;
            --i;
        } while (i != 0);
    }
}
}   // namespace f4m_140f36250

// @f4 0x140f362a0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<40> >::ConstructItems<BSFixedString const &>   bstarray.inl:1352
namespace f4m_140f362b0 {
void BSFixedString_ctor(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems_4(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor(current, argument);
        ++current;
    }
}
}   // namespace f4m_140f362b0

// @f4 0x140f36300
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >::ConstructItems<BSFixedString const &>   bstarray.inl:1352
namespace f4m_140f36310 {
void BSFixedString_ctor(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems_5(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor(current, argument);
        ++current;
    }
}
}   // namespace f4m_140f36310

// @f4 0x140f36400
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<256> >::BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<256> >   bstarray.inl:43
namespace f4m_140f36410 {
void BSTArrayBase_ctor(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x104];
    uint8_t unknown108;
};

Object* BSTArray_ctor(Object* object)
{
    object->unknown000 = 0x80000000;
    BSTArrayBase_ctor(&object->unknown108);
    return object;
}
}   // namespace f4m_140f36410

// @f4 0x140f36430
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<1024> >::BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<1024> >   bstarray.inl:43
namespace f4m_140f36440 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_2(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_140f36440

// @f4 0x140f36460
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<16> >::BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:43
namespace f4m_140f36470 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_3(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140f36470

// @f4 0x140f36490
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >::BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >   bstarray.inl:43
namespace f4m_140f364a0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_4(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_140f364a0

// @f4 0x140f364c0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<24> >::BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:43
namespace f4m_140f364d0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_5(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_140f364d0

// @f4 0x140f364f0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<40> >::BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<40> >   bstarray.inl:43
namespace f4m_140f36500 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTArray_ctor_6(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_140f36500

// @f4 0x140f36520
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >::BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >   bstarray.inl:43
namespace f4m_140f36530 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_7(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140f36530

// @f4 0x140f369f0
// BSTSmallArray<MovementControllerActiveSetDescription::Description,8>::BSTSmallArray<MovementControllerActiveSetDescription::Description,8>   bstsmallarray.inl:129
namespace f4m_140f36a00 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_140f36a00

// @f4 0x140f36a20
// BSTSmallArray<MovementControllerActiveSetDescription::Description,32>::BSTSmallArray<MovementControllerActiveSetDescription::Description,32>   bstsmallarray.inl:129
namespace f4m_140f36a30 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_2(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_140f36a30

// @f4 0x140f36a50
// BSTSmallArray<BSFixedString,2>::BSTSmallArray<BSFixedString,2>   bstsmallarray.inl:129
namespace f4m_140f36a60 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_3(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140f36a60

// @f4 0x140f36a80
// BSTSmallArray<BSFixedString,3>::BSTSmallArray<BSFixedString,3>   bstsmallarray.inl:129
namespace f4m_140f36a90 {
// BSTArrayBase constructor (not declared in BSTArray.h yet).
void BSTArrayBase_ctor(BSTArrayBase* base);

// A BSTSmallArray with 0x18 bytes of inline storage: capacity (top bit = inline storage in use), storage, size.
struct SmallArray140f36a90 {
    uint32_t capacity;   // 00
    char pad04[4];
    char local[0x18];    // 08
    BSTArrayBase base;   // 20

    SmallArray140f36a90* BSTSmallArray_ctor_4();
};

// Constructor: start empty, using the inline storage.
SmallArray140f36a90* SmallArray140f36a90::BSTSmallArray_ctor_4()
{
    capacity = 0x80000000;
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace f4m_140f36a90

// @f4 0x140f36ab0
// BSTSmallArray<BSFixedString,5>::BSTSmallArray<BSFixedString,5>   bstsmallarray.inl:129
namespace f4m_140f36ac0 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTSmallArray_ctor_5(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_140f36ac0

// @f4 0x140f36ae0
// BSTSmallArray<BSFixedString,8>::BSTSmallArray<BSFixedString,8>   bstsmallarray.inl:129
namespace f4m_140f36af0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_6(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140f36af0

// @f4 0x140f36b10
// BSTSmallArray<BSFixedString,32>::BSTSmallArray<BSFixedString,32>   bstsmallarray.inl:129
namespace f4m_140f36b20 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_7(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_140f36b20

// @f4 0x140f36b60
// MovementControllerActiveSetDescription::Description::Description   movementcontrollerdescription.h:93
namespace f4m_140f36b70 {
struct Part_141b41d70
{
    void* a;
};

Part_141b41d70* BSFixedString_ctor(Part_141b41d70* self, const Part_141b41d70* src);

struct Pair_140f36b70
{
    Part_141b41d70 first;   // 0x00
    Part_141b41d70 second;  // 0x08
    void* field10;          // 0x10
    uint32_t field18;       // 0x18
};

Pair_140f36b70* MovementControllerActiveSetDescription_Description_ctor_4(Pair_140f36b70* self, const Pair_140f36b70* src)
{
    BSFixedString_ctor(&self->first, &src->first);
    BSFixedString_ctor(&self->second, &src->second);
    self->field10 = src->field10;
    self->field18 = src->field18;
    return self;
}
}   // namespace f4m_140f36b70

// @f4 0x140f36ba0
// MovementControllerActiveSetDescription::MovementControllerActiveSetDescription
namespace f4m_140f36bb0 {
// Container whose two array members are constructed in place by the ctor below.
struct ArraySlot {
    uint64_t storage;
};

// Object built by MovementControllerActiveSetDescription_ctor; stand-in fields are named at their byte offsets.
struct TargetObject {
    uint32_t indexA;   // +0x000
    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;  // +0x008..+0x0ff
    uint64_t unk100;   // +0x100
    ArraySlot slotA;   // +0x108
    uint32_t indexB;   // +0x110
    uint64_t unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190;
    uint64_t unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210;
    uint64_t unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290;
    uint64_t unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310;
    uint64_t unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380, unk388, unk390;
    uint64_t unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410;
    uint64_t unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488, unk490;
    uint64_t unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510;
    ArraySlot slotB;   // +0x518
};

void BSTArrayBase_ctor(ArraySlot* slot);

TargetObject* MovementControllerActiveSetDescription_ctor(TargetObject* self) {
    self->indexA = 0x80000000u;
    BSTArrayBase_ctor(&self->slotA);
    self->indexB = 0x80000000u;
    BSTArrayBase_ctor(&self->slotB);
    return self;
}
}   // namespace f4m_140f36bb0

// @f4 0x140f36be0
// MovementControllerLoadedSetDescription::MovementControllerLoadedSetDescription
namespace f4m_140f36bf0 {
struct Member48
{
	char data[0x8];
};

struct Member158
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x44];
	Member48 k48;
	unsigned int u50;
	char pad54[0x104];
	Member158 k158;
};
void BSTArrayBase_ctor(void* apThis);

Object* MovementControllerLoadedSetDescription_ctor(Object* apThis)
{
	apThis->u0 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k48);
	apThis->u50 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k158);
	return apThis;
}
}   // namespace f4m_140f36bf0

// @f4 0x140f36c20
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<16> >::~BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:155
namespace f4m_140f36c30 {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct _140f36c30_Elem {
    uint8_t bytes[8];
};

struct _SmallArr_140f36c30 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[16];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_140f36c30();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_140f36c30::Clear_140f36c30() {
    if (Data()) {
        uint32_t n = size;
        _140f36c30_Elem* p = (_140f36c30_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_140f36c30

// @f4 0x140f36ca0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<24> >::~BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:155
namespace f4m_140f36cb0 {
// Interned engine string.
struct BSFixedString
{
    const char* data;

    ~BSFixedString() { BSFixedString_dtor(this); }
    static void BSFixedString_dtor(BSFixedString* string);
};

// Small-buffer allocator: inline storage while the top bit of the capacity word is set.
struct SmallArrayAllocator
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        void* heap;
        uint8_t local[0x18];
    };  // 0x08

    void* GetData() { return (capacity >> 31) ? local : heap; }
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSTSmallArray<BSFixedString>.
struct SmallStringArray : SmallArrayAllocator, BSTArrayBase
{
    void BSTArray_dtor();
};

// Destroys the array: releases every string, frees the block, then destroys the base.
void SmallStringArray::BSTArray_dtor()
{
    if (GetData())
    {
        uint32_t count = size;
        BSFixedString* string = static_cast<BSFixedString*>(GetData());
        for (uint32_t i = 0; i < count; ++i, ++string)
            string->~BSFixedString();
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140f36cb0

// @f4 0x140f36d20
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<40> >::~BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<40> >   bstarray.inl:155
namespace f4m_140f36d30 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

// The trailing array header (size field) with its own destructor BSTArrayBase_dtor.
struct ArrayHeader_140f36d30
{
    uint32_t size;
    void BSTArrayBase_dtor() throw();
};

struct SmallArray_140f36d30
{
    uint32_t flags;                 // 0x00: bit 31 = elements are stored inline
    uint32_t pad04;
    BSFixedString_FUN_141b41e60* storage;   // 0x08: pointer, or the inline elements
    char pad10[0x30 - 0x10];
    ArrayHeader_140f36d30 header;   // 0x30

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
    void BSTArray_dtor_2() throw();
};

void SmallArray_140f36d30::BSTArray_dtor_2() throw()
{
    uint32_t local = flags >> 31;
    BSFixedString_FUN_141b41e60* first = local ? (BSFixedString_FUN_141b41e60*)&storage : storage;
    if (first)
    {
        uint32_t count = header.size;
        BSFixedString_FUN_141b41e60* it = local ? (BSFixedString_FUN_141b41e60*)&storage : storage;
        for (uint32_t i = 0; i < count; ++i)
            it[i].~BSFixedString_FUN_141b41e60();
        BSTSmallArrayHeapAllocatorCore_Deallocate();
        header.size = 0;
    }
    header.BSTArrayBase_dtor();
}
}   // namespace f4m_140f36d30

// @f4 0x140f36e80
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> >::`scalar deleting destructor'
namespace f4m_140f36e90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f36e90

// @f4 0x140f36ed0
// BSPathingStreamSimpleBufferWrite::`scalar deleting destructor'
namespace f4m_140f36ee0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamWrite, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamWrite
{
public:
	virtual ~BSPathingStreamWrite() {}

	void* BSPathingStreamSimpleBufferWrite_scalar_deleting_destructor(unsigned int flags);
};

void* BSPathingStreamWrite::BSPathingStreamSimpleBufferWrite_scalar_deleting_destructor(unsigned int flags)
{
	this->BSPathingStreamWrite::~BSPathingStreamWrite();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f36ee0

// @f4 0x140f36f20
// BSPathingStreamWrite::`scalar deleting destructor'
namespace f4m_140f36f30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamWrite, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamWrite
{
public:
	virtual ~BSPathingStreamWrite() {}

	void* BSPathingStreamWrite_scalar_deleting_destructor(unsigned int flags);
};

void* BSPathingStreamWrite::BSPathingStreamWrite_scalar_deleting_destructor(unsigned int flags)
{
	this->BSPathingStreamWrite::~BSPathingStreamWrite();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f36f30

// @f4 0x140f37160
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >::Add   bstarray.inl:584
namespace f4m_140f37170 {
extern void* DAT_142d47ad8;
extern void* DAT_142c496c8;
extern unsigned int BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, unsigned int uiCapacity, unsigned int uiElementSize);
extern void BSFixedString_ctor(void* pDst, void* pSrc);

struct Struct_140f37170 {
    unsigned int m_o00;
    unsigned int m_o04;
    void* m_o08;
};

struct Functor_140f37170 {
    void* vftable;
    void* m_o08;
};

unsigned int BSTArray_Add_2(Struct_140f37170* pThis, void* pSrc) {
    Functor_140f37170 functor;
    functor.vftable = &DAT_142d47ad8;
    functor.m_o08 = pThis;
    unsigned int idx = BSTArrayBase_AddUninitialized((char*)pThis + 0x108, &functor, pThis->m_o00 & 0x7FFFFFFF, 8);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        unsigned long long* arr = (pThis->m_o00 & 0x80000000) ? (unsigned long long*)&pThis->m_o08 : (unsigned long long*)pThis->m_o08;
        unsigned long long* elem = arr + idx;
        if (elem) {
            BSFixedString_ctor(elem, pSrc);
        }
    }
    return idx;
}
}   // namespace f4m_140f37170

// @f4 0x140f371f0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<24> >::Add   bstarray.inl:584
namespace f4m_140f37200 {
extern const void* DAT_142c6ca70;
extern const void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BSFixedString_ctor(void* a1, const void* a2);

struct Functor_140f37200 {
    const void* vftable;
    void* allocator;
};

uint32_t BSTArray_Add_3(void* a1, const void* a2) {
    Functor_140f37200 functor;
    functor.vftable = &DAT_142c6ca70;
    functor.allocator = a1;
    uint32_t cap = *reinterpret_cast<uint32_t*>(a1) & 0x7FFFFFFF;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<char*>(a1) + 0x20, &functor, cap, 8);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* base = (*reinterpret_cast<uint32_t*>(a1) & 0x80000000) ? (static_cast<char*>(a1) + 8) : *reinterpret_cast<char**>(static_cast<char*>(a1) + 8);
        char* elem = base + static_cast<uint64_t>(idx) * 8;
        if (elem) {
            BSFixedString_ctor(elem, a2);
        }
    }
    return idx;
}
}   // namespace f4m_140f37200

// @f4 0x140f37280
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<40> >::Add   bstarray.inl:584
namespace f4m_140f37290 {
extern void* DAT_142c54408;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uSize, uint32_t uElemSize);
extern void BSFixedString_ctor(void* pDst, const void* pSrc);

struct AllocatorFunctor_140f37290 {
    void* m_o0;
    void* m_o8;
};

uint32_t BSTArray_Add_4(void* pThis, const void* pSrc) {
    uint32_t uSize = *(uint32_t*)pThis & 0x7FFFFFFF;
    AllocatorFunctor_140f37290 functor;
    functor.m_o0 = &DAT_142c54408;
    functor.m_o8 = pThis;

    uint32_t uIdx = BSTArrayBase_AddUninitialized((char*)pThis + 0x30, &functor, uSize, 8);
    functor.m_o0 = &DAT_142c496c8;

    if (uIdx != 0xFFFFFFFF) {
        void* pData = (*(uint32_t*)pThis & 0x80000000) ? (void*)((char*)pThis + 8) : *(void**)((char*)pThis + 8);
        void* pElem = (char*)pData + (uint64_t)uIdx * 8;
        if (pElem) {
            BSFixedString_ctor(pElem, pSrc);
        }
    }
    return uIdx;
}
}   // namespace f4m_140f37290

// @f4 0x140f373a0
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<256> >::AddUninitialized   bstarray.inl:731
namespace f4m_140f373b0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x100>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace f4m_140f373b0

// @f4 0x140f373e0
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<1024> >::AddUninitialized   bstarray.inl:731
namespace f4m_140f373f0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_2();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_2()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400> > functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace f4m_140f373f0

// @f4 0x140f37420
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<16> >::AddUninitialized   bstarray.inl:731
namespace f4m_140f37430 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_3();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_3()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140f37430

// @f4 0x140f37460
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >::AddUninitialized   bstarray.inl:731
namespace f4m_140f37470 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x100>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_4();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_4()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140f37470

// @f4 0x140f374a0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<24> >::AddUninitialized   bstarray.inl:731
namespace f4m_140f374b0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_5();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_5()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140f374b0

// @f4 0x140f374e0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<40> >::AddUninitialized   bstarray.inl:731
namespace f4m_140f374f0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x28>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_6();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_6()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x28> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140f374f0

// @f4 0x140f37520
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >::AddUninitialized   bstarray.inl:731
namespace f4m_140f37530 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_7();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_7()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140f37530

// @f4 0x140f37560
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> >::Allocate   bstarray.h:838
namespace f4m_140f37570 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 256); }
}   // namespace f4m_140f37570

// @f4 0x140f37570
// BSTSmallArrayHeapAllocator<256>::Allocate   bstsmallarray.inl:36
namespace f4m_140f37580 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x100);
}
}   // namespace f4m_140f37580

// @f4 0x140f37580
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<16> >::Clear   bstarray.inl:1188
namespace f4m_140f37590 {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct _Elem_140f37590 {
    uint8_t raw[0x8];
    ~_Elem_140f37590() { BSFixedString_dtor(this); }
};

struct _SmallArr_140f37590 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x10];
    };
    uint32_t size;

    _Elem_140f37590* Data() {
        return local ? (_Elem_140f37590*)inlineBuf : (_Elem_140f37590*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140f37590* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140f37590();
            ++p;
        }
    }

    void ClearElements_140f37590(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140f37590::ClearElements_140f37590(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140f37590* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140f37590

// @f4 0x140f37600
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<24> >::Clear   bstarray.inl:1188
namespace f4m_140f37610 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

void BSFixedString_dtor(FixedString* string);

// Small array of strings: up to three inline (top bit of the first word set), otherwise on the heap.
struct FixedStringSmallArray
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        FixedString* heapItems;
        FixedString localItems[3];
    };              // 0x08
    uint32_t size;  // 0x20

    uint32_t IsLocal() const { return capacityAndFlags >> 31; }
    FixedString* data() { return IsLocal() ? localItems : heapItems; }

    void BSTArray_Clear(bool freeMemory);
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(FixedStringSmallArray* array);

// Releases every string, optionally frees the heap block, and empties the array.
void FixedStringSmallArray::BSTArray_Clear(bool freeMemory)
{
    if (data())
    {
        uint32_t count = size;
        FixedString* items = data();
        for (uint32_t i = 0; i < count; ++i)
            BSFixedString_dtor(&items[i]);
        if (freeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
}
}   // namespace f4m_140f37610

// @f4 0x140f37680
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<40> >::Clear   bstarray.inl:1188
namespace f4m_140f37690 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

void BSFixedString_dtor(FixedString* string);

// Small array of strings: up to five inline (flag bit 31 set), otherwise on the heap.
struct StringSmallArray
{
    uint32_t capacityAndFlags;  // 0x00
    uint32_t pad04;
    union
    {
        FixedString* heapItems;
        FixedString localItems[5];
    };                          // 0x08
    uint32_t size;              // 0x30

    uint32_t IsLocal() const { return capacityAndFlags >> 31; }
    FixedString* data() { return IsLocal() ? localItems : heapItems; }

    void BSTArray_Clear_2(bool freeMemory);
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(StringSmallArray* array);

// Releases every string; frees the heap block too when asked, and empties the array.
void StringSmallArray::BSTArray_Clear_2(bool freeMemory)
{
    if (data())
    {
        uint32_t count = size;
        FixedString* items = data();
        for (uint32_t i = 0; i < count; ++i)
            BSFixedString_dtor(&items[i]);
        if (freeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
}
}   // namespace f4m_140f37690

// @f4 0x140f37700
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> >::Deallocate   bstarray.h:847
namespace f4m_140f37710 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_140f37710

// @f4 0x140f37710
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<16> >::DestructItems   bstarray.inl:1452
namespace f4m_140f37720 {
// Destroy the elements [index, index + count) of a small-buffer array.
// The high bit of the array's first word marks data stored inline at +8;
// otherwise +8 holds a pointer to the heap block.
// src: reasoned - destroys a range of elements in a small-buffer array
struct SmallBufferArray {
    uint32_t flags;
    uint32_t reserved;
    void* storage;
};

void BSFixedString_dtor(void* element);

void DestroySmallArrayElements(SmallBufferArray* array, uint32_t index, uint32_t count) {
    unsigned char* data;
    if (array->flags & 0x80000000u)
        data = reinterpret_cast<unsigned char*>(&array->storage);
    else
        data = static_cast<unsigned char*>(array->storage);

    unsigned char* item = data + (size_t)index * 8;
    if (count != 0) {
        for (size_t n = count; n != 0; --n) {
            BSFixedString_dtor(item);
            item += 8;
        }
    }
}
}   // namespace f4m_140f37720

// @f4 0x140f37760
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<24> >::DestructItems   bstarray.inl:1452
namespace f4m_140f37770 {
void BSFixedString_dtor(BSFixedString* item);

class BSFixedStringArray {
public:
    void BSTArray_DestructItems(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::BSTArray_DestructItems(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140f37770

// @f4 0x140f377b0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<40> >::DestructItems   bstarray.inl:1452
namespace f4m_140f377c0 {
void BSFixedString_dtor(BSFixedString* item);

class BSFixedStringArray {
public:
    void BSTArray_DestructItems_2(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::BSTArray_DestructItems_2(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140f377c0

// @f4 0x140f37860
// BSTSmallArrayHeapAllocator<256>::Reallocate   bstsmallarray.inl:50
namespace f4m_140f37870 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<256>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 256);
}
}   // namespace f4m_140f37870

// @f4 0x140f37890
// BSPathingStream::Trait<BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> > >::Write   bspathingstreamhelper.h:226
namespace f4m_140f378a0 {
struct Object_140f378a0 {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint8_t inlineData[8];
        uint8_t* heapData;
    };
};

struct Source_140f378a0 {
    uint32_t count;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Writer_140f378a0 {
    virtual void unk00(void* data) = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint32_t count) = 0;
};

bool BSPathingStream_Trait_Write(Writer_140f378a0* writer, Source_140f378a0* source)
{
    uint32_t count = source->unk10;
    writer->unk20(count);
    for (uint32_t i = 0; i < count; i++)
    {
        Object_140f378a0* buffer = (Object_140f378a0*)source;
        uint8_t* data = (buffer->flags & 0x80000000) ? buffer->inlineData : buffer->heapData;
        writer->unk00(data + i * 8);
    }
    return true;
}
}   // namespace f4m_140f378a0

// @f4 0x140f37920
// BSPathingStream::Trait<BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<16> > >::Write   bspathingstreamhelper.h:226
namespace f4m_140f37930 {
// A small array of 8-byte items (two stored inline, flagged by the capacity's high bit).
struct ItemArray_140f37930
{
    uint32_t capacity;          // 0x00
    union
    {
        uint64_t* heap;
        uint64_t local[2];
    };                          // 0x08
    uint32_t size;              // 0x18
};

// Serialization stream.
class SaveStream_140f37930
{
public:
    virtual void WriteItem(const uint64_t* item);     // 0x00
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);          // 0x20
};

// Writes the item count, then every item.
bool BSPathingStream_Trait_Write_2(SaveStream_140f37930* stream, ItemArray_140f37930* items)
{
    uint32_t count = items->size;
    stream->WriteCount(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint64_t* data = (items->capacity & 0x80000000) ? items->local : items->heap;
        stream->WriteItem(&data[i]);
    }
    return true;
}
}   // namespace f4m_140f37930

// @f4 0x140f379b0
// BSPathingStream::Trait<BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<24> > >::Write   bspathingstreamhelper.h:226
namespace f4m_140f379c0 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;      // 0x00, top bit set while the elements are stored inline
    uint32_t pad04;
    union
    {
        void* heap;
        char local[N];
    };                      // 0x08

    void* Data() const { return (capacity & 0x80000000) ? (void*)&heap : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* Elements() const { return (T*)this->Data(); }
};

class BSPathingStreamWrite
{
public:
    virtual void WriteElement(const void* element);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void WriteCount(uint32_t count);
};

struct BSPathingStream
{
    template <class T> struct Trait;
};

template <>
struct BSPathingStream::Trait<BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24> > >
{
    static bool Write(BSPathingStreamWrite& arStream, const BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24> >& arVal);
};

// src: PC_PDB_2019 0x140f379c0
bool BSPathingStream::Trait<BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24> > >::Write(BSPathingStreamWrite& arStream, const BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24> >& arVal)
{
    uint32_t count = arVal.size;
    arStream.WriteCount(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        const BSFixedString* data = (arVal.capacity & 0x80000000) ? (const BSFixedString*)&arVal.heap : (const BSFixedString*)arVal.heap;
        arStream.WriteElement(&data[i]);
    }
    return true;
}
}   // namespace f4m_140f379c0

// @f4 0x140f37a40
// BSPathingStream::Trait<BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<32> > >::Write   bspathingstreamhelper.h:226
namespace f4m_140f37a50 {
// addr: 0x140f37a50
// src: public symbol name, PC_PDB_2019 0x140f37a50

class BSFixedString_140f37a50
{
public:
    void* data;
};

class BSPathingStream_140f37a50
{
public:
    virtual bool Write(const BSFixedString_140f37a50& arVal);
    virtual void F1();
    virtual void F2();
    virtual void F3();
    virtual bool WriteCount(unsigned int auiCount);
};

class SmallArray_140f37a50
{
public:
    unsigned int uiCapacity;
    union
    {
        BSFixedString_140f37a50* pHeap;
        char local[32];
    };
    unsigned int uiSize;
};

bool BSPathingStream_Trait_Write_3(BSPathingStream_140f37a50& arStream, const SmallArray_140f37a50& arVal)
{
    unsigned int uiCount = arVal.uiSize;
    arStream.WriteCount(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        BSFixedString_140f37a50* pData = (arVal.uiCapacity & 0x80000000) ? (BSFixedString_140f37a50*)arVal.local : arVal.pHeap;
        arStream.Write(pData[i]);
    }
    return true;
}
}   // namespace f4m_140f37a50

// @f4 0x140f37ad0
// BSPathingStream::Trait<BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<40> > >::Write   bspathingstreamhelper.h:226
namespace f4m_140f37ae0 {
// src: reasoned name unknown; kept as the placeholder.
// Hands every element of a small array to a visitor, after telling it how many there are.

class Visitor140f37ae0
{
public:
    virtual void Visit(void* element);
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void Begin(uint32_t count);
};

// A small array of 8-byte elements: stored inline while the high bit of the first word is set.
struct SmallArray140f37ae0
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t* heapData;
    uint8_t unk10[0x30 - 0x10];
    uint32_t size;

    uint64_t* Data() { return (flags & 0x80000000) ? (uint64_t*)&heapData : heapData; }
};

bool BSPathingStream_Trait_Write_4(Visitor140f37ae0* visitor, SmallArray140f37ae0* array)
{
    uint32_t count = array->size;
    visitor->Begin(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint64_t* data = (array->flags & 0x80000000) ? (uint64_t*)&array->heapData : array->heapData;
        visitor->Visit(&data[i]);
    }
    return true;
}
}   // namespace f4m_140f37ae0

// @f4 0x142aae9f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aaea00 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aaea00

// @f4 0x142aaea10
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aaea20 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aaea20

// @f4 0x142aaea30
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aaea40 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aaea40

// @f4 0x142aaea50
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aaea60 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aaea60

// @f4 0x142aaea70
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aaea80 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aaea80
