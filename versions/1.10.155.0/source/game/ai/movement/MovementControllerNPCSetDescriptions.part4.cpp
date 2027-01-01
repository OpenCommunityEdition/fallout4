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
