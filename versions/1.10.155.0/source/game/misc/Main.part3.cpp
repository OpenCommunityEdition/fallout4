#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140d359e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d359f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140d359f0

// @f4 0x140d35a30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d35a40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d35a40

// @f4 0x140d42840
// <lambda_7349a79bfbcd45c0f1ae0493e52c0df5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d42850 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_6(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7349a79b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_6(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d42850

// @f4 0x140d42c70
// <lambda_c3d5019208b773353995dcbe9e6c9842>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42c80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c3d50192(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42c80

// @f4 0x140d45130
// ActorEquipManager::ActorEquipManager
namespace f4m_140d45140 {
extern "C" {
    void BSTArrayBase_ctor(void*);
    void BSTArrayHeapAllocator_ctor(void*);
    extern void* DAT_1459d75c8;
}

struct BSTArrayItem {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayItem() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct EventLock : BSSpinLock {
    EventLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace ActorEquipManagerEvent { class Event {}; }

template <class Event>
class BSTEventSource {
public:
    EventLock lock;
    BSTArrayItem sinks;
    BSTArrayItem pendingRegisters;
    BSTArrayItem pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Alloc = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() {
        DAT_1459d75c8 = static_cast<T*>(this);
    }
};

// src: PC_PDB_2019 0x140d45140
class ActorEquipManager :
    public BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<ActorEquipManagerEvent::Event>
{
public:
    ActorEquipManager();
};

ActorEquipManager::ActorEquipManager() {}
}   // namespace f4m_140d45140

// @f4 0x140d453b0
// BGSSceneFillerSingleton::BGSSceneFillerSingleton
namespace f4m_140d453c0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class BGSSceneFillerSingleton;
// The one BGSSceneFillerSingleton.  src: reasoned (.data)
extern BGSSceneFillerSingleton* DAT_145a057e0;

// Keeps the actors chosen to fill scenes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSSceneFillerSingleton : public BSTSingletonSDM<BGSSceneFillerSingleton, &DAT_145a057e0> {
public:
    BGSSceneFillerSingleton();

    uint64_t unknown00;
    BSTArray fillers;
};

// src: modding community (Buffout 4 PDB)
BGSSceneFillerSingleton::BGSSceneFillerSingleton()
{
}
}   // namespace f4m_140d453c0

// @f4 0x140d457f0
// BGSImpactManager::ImpactDebugDataManager::ImpactDebugDataManager   bgsimpactmanager.h:193
namespace f4m_140d45800 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

namespace BGSImpactManager {
// Keeps impact data for debugging.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ImpactDebugDataManager {
public:
    ImpactDebugDataManager();

    BSTArray impacts;
    BSReadWriteLock lock;
    uint32_t count;
    uint32_t nextID;
    bool enabled;
    bool paused;
};

// src: modding community (Buffout 4 PDB)
ImpactDebugDataManager::ImpactDebugDataManager() : count(0), nextID(1), enabled(false), paused(false)
{
}
}
}   // namespace f4m_140d45800

// @f4 0x140d45910
// LooksMenuEventHelper::LooksMenuEventHelper
namespace f4m_140d45920 {
extern "C" {
    void BSTArrayBase_ctor(void*);
    void BSTArrayHeapAllocator_ctor(void*);
    extern void* DAT_145a675a0;
}

struct BSTArrayItem {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayItem() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct EventLock : BSSpinLock {
    EventLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

class LooksMenuEvent {};

template <class Event>
class BSTEventSource {
public:
    EventLock lock;
    BSTArrayItem sinks;
    BSTArrayItem pendingRegisters;
    BSTArrayItem pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Alloc = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() {
        DAT_145a675a0 = static_cast<T*>(this);
    }
};

// src: PC_PDB_2019 0x140d45920
class LooksMenuEventHelper :
    public BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<LooksMenuEvent>
{
public:
    LooksMenuEventHelper();
};

LooksMenuEventHelper::LooksMenuEventHelper() {}
}   // namespace f4m_140d45920

// @f4 0x140d45ae0
// MovementControllerSetDescriptions::MovementControllerSetDescriptions
namespace f4m_140d45af0 {
void LoadedSetForHighActorDescription_ctor(char*);
void LoadedSetForHighActorWithFlightDescription_ctor(char*);
void LoadedSetForLowActorDescription_ctor(char*);
void LoadedSetForLowActorWithFlightDescription_ctor(char*);
void ActiveSetForMotionDrivenActorDescription_ctor(char*);
void ActiveSetForMotionDrivenFlightActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_ctor(char*);
void ActiveSetForNodeFollowingActorDescription_ctor(char*);
void ActiveSetForDirectControlActorDescription_ctor(char*);
void ActiveSetForPlannerDirectControlActorDescription_ctor(char*);
void ActiveSetForMotionDrivenControlsActorDescription_ctor(char*);
void ActiveSetForMotionDrivenControlsWithTweenerActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_ctor(char*);
void ActiveSetForMotionDrivenLandLowActorDescription_ctor(char*);
void ActiveSetForMotionDrivenFlightLowActorDescription_ctor(char*);
void ActiveSetForStaticPathDescription_ctor(char*);
extern char* DAT_145aa4728;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* MovementControllerSetDescriptions_ctor(char* arg0)
{
    DAT_145aa4728 = arg0;
    LoadedSetForHighActorDescription_ctor((arg0 + 0x8));
    LoadedSetForHighActorWithFlightDescription_ctor((arg0 + 0x168));
    LoadedSetForLowActorDescription_ctor((arg0 + 0x2C8));
    LoadedSetForLowActorWithFlightDescription_ctor((arg0 + 0x428));
    ActiveSetForMotionDrivenActorDescription_ctor((arg0 + 0x588));
    ActiveSetForMotionDrivenFlightActorDescription_ctor((arg0 + 0xBD0));
    ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor((arg0 + 0x11F0));
    ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor((arg0 + 0x1830));
    ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor((arg0 + 0x1E70));
    ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_ctor((arg0 + 0x24A8));
    ActiveSetForNodeFollowingActorDescription_ctor((arg0 + 0x2AD0));
    ActiveSetForDirectControlActorDescription_ctor((arg0 + 0x30F0));
    ActiveSetForPlannerDirectControlActorDescription_ctor((arg0 + 0x3710));
    ActiveSetForMotionDrivenControlsActorDescription_ctor((arg0 + 0x3D40));
    ActiveSetForMotionDrivenControlsWithTweenerActorDescription_ctor((arg0 + 0x4368));
    ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor((arg0 + 0x4990));
    ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor((arg0 + 0x4FD8));
    ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_ctor((arg0 + 0x5620));
    ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_ctor((arg0 + 0x5C48));
    ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_ctor((arg0 + 0x6270));
    ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_ctor((arg0 + 0x6890));
    ActiveSetForMotionDrivenLandLowActorDescription_ctor((arg0 + 0x6EB0));
    ActiveSetForMotionDrivenFlightLowActorDescription_ctor((arg0 + 0x73D0));
    ActiveSetForStaticPathDescription_ctor((arg0 + 0x78F0));
    return arg0;
}
}   // namespace f4m_140d45af0

// @f4 0x140d47970
// ActiveSetForAnimationDrivenAllowControlsRotationActorDescription::~ActiveSetForAnimationDrivenAllowControlsRotationActorDescription
namespace f4m_140d47980 {
extern void* DAT_145ac6198;

void BSTArray_dtor_22(uint8_t* field);
void BSTArray_dtor_23(void* object);

struct Object
{
    uint8_t unknown000[0x110];
    uint8_t unknown110;
};

void ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_dtor(Object* object)
{
    DAT_145ac6198 = 0;
    BSTArray_dtor_22(&object->unknown110);
    BSTArray_dtor_23(object);
}
}   // namespace f4m_140d47980

// @f4 0x140d479a0
// ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription::~ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription
namespace f4m_140d479b0 {
extern uint64_t DAT_145ac61a8;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61a8 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d479b0

// @f4 0x140d479d0
// ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription::~ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription
namespace f4m_140d479e0 {
extern uint64_t DAT_145ac6188;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6188 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d479e0

// @f4 0x140d47a00
// ActiveSetForDirectControlActorDescription::~ActiveSetForDirectControlActorDescription
namespace f4m_140d47a10 {
extern uint64_t DAT_145ac6168;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForDirectControlActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6168 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47a10

// @f4 0x140d47a30
// ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription::~ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription
namespace f4m_140d47a40 {
extern uint64_t DAT_145ac6158;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6158 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47a40

// @f4 0x140d47a60
// ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription::~ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription
namespace f4m_140d47a70 {
extern uint64_t DAT_145ac61a0;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61a0 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47a70

// @f4 0x140d47a90
// ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription::~ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription
namespace f4m_140d47aa0 {
extern uint64_t DAT_145ac61b0;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61b0 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47aa0

// @f4 0x140d47ac0
// ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription::~ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription
namespace f4m_140d47ad0 {
extern uint64_t DAT_145ac6190;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6190 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47ad0

// @f4 0x140d47af0
// ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription::~ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription
namespace f4m_140d47b00 {
extern uint64_t DAT_145ac6150;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6150 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47b00

// @f4 0x140d47b20
// ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription::~ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription
namespace f4m_140d47b30 {
extern uint64_t DAT_145ac6140;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6140 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47b30

// @f4 0x140d47b50
// ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription::~ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription
namespace f4m_140d47b60 {
struct RuntimeState {
    unsigned char ownerState[0x110];
    void* activeTask;
};

extern "C" {
    extern RuntimeState* DAT_145ac6148;
    void BSTArray_dtor_22(void**);
    void BSTArray_dtor_23(RuntimeState*);
}

void ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_dtor(RuntimeState* state)
{
    DAT_145ac6148 = 0;
    BSTArray_dtor_22(&state->activeTask);
    BSTArray_dtor_23(state);
}
}   // namespace f4m_140d47b60

// @f4 0x140d47b80
// ActiveSetForMotionDrivenActorDescription::~ActiveSetForMotionDrivenActorDescription
namespace f4m_140d47b90 {
extern uint64_t DAT_145ac6130;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6130 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47b90

// @f4 0x140d47bb0
// ActiveSetForMotionDrivenControlsActorDescription::~ActiveSetForMotionDrivenControlsActorDescription
namespace f4m_140d47bc0 {
extern uint64_t DAT_145ac6178;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenControlsActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6178 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47bc0

// @f4 0x140d47be0
// ActiveSetForMotionDrivenControlsWithTweenerActorDescription::~ActiveSetForMotionDrivenControlsWithTweenerActorDescription
namespace f4m_140d47bf0 {
extern uint64_t DAT_145ac6180;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenControlsWithTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6180 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47bf0

// @f4 0x140d47c10
// ActiveSetForMotionDrivenFlightActorDescription::~ActiveSetForMotionDrivenFlightActorDescription
namespace f4m_140d47c20 {
struct CachedRecord
{
    const char* name;
    const char* source;
    uint64_t payload[2];
};

template<size_t Capacity>
struct InlineRecordArray
{
    uint32_t capacityAndFlags;
    union
    {
        CachedRecord* heapRecords;
        CachedRecord inlineRecords[Capacity];
    };
    uint32_t count;
};

struct RecordCache
{
    InlineRecordArray<8> primaryRecords;
    InlineRecordArray<32> secondaryRecords;

    void ActiveSetForMotionDrivenFlightActorDescription_dtor();
};

extern RecordCache* DAT_145ac6138;
void BSTArray_dtor_23(InlineRecordArray<8>* records);
void BSTArray_dtor_22(InlineRecordArray<32>* records);

void RecordCache::ActiveSetForMotionDrivenFlightActorDescription_dtor()
{
    DAT_145ac6138 = 0;
    BSTArray_dtor_22(&secondaryRecords);
    BSTArray_dtor_23(&primaryRecords);
}
}   // namespace f4m_140d47c20

// @f4 0x140d47c40
// ActiveSetForMotionDrivenFlightLowActorDescription::~ActiveSetForMotionDrivenFlightLowActorDescription
namespace f4m_140d47c50 {
extern uint64_t DAT_145ac61c0;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenFlightLowActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61c0 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47c50

// @f4 0x140d47c70
// ActiveSetForMotionDrivenLandLowActorDescription::~ActiveSetForMotionDrivenLandLowActorDescription
namespace f4m_140d47c80 {
extern uint64_t DAT_145ac61b8;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenLandLowActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61b8 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47c80

// @f4 0x140d47ca0
// ActiveSetForNodeFollowingActorDescription::~ActiveSetForNodeFollowingActorDescription
namespace f4m_140d47cb0 {
extern uint64_t DAT_145ac6160;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForNodeFollowingActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6160 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47cb0

// @f4 0x140d47cd0
// ActiveSetForPlannerDirectControlActorDescription::~ActiveSetForPlannerDirectControlActorDescription
namespace f4m_140d47ce0 {
extern uint64_t DAT_145ac6170;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForPlannerDirectControlActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6170 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47ce0

// @f4 0x140d47d00
// ActiveSetForStaticPathDescription::~ActiveSetForStaticPathDescription
namespace f4m_140d47d10 {
extern uint64_t DAT_145ac61c8;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForStaticPathDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61c8 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47d10

// @f4 0x140d47d30
// ActorEquipManager::~ActorEquipManager
namespace f4m_140d47d40 {
extern "C" void BSTEventSource_dtor_3(void* arg1);

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

extern "C" void ActorEquipManager_dtor(void* self)
{
    
    
    
    
    
    BSTEventSource_dtor_3((uint8_t*)self + 8);
    DAT_1459d75c8 = 0;
}
}   // namespace f4m_140d47d40

// @f4 0x140d47d70
// BGSImpactManager::~BGSImpactManager
namespace f4m_140d47d80 {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray_140d47d80 : BSTArrayHeapAllocator {
    BSTArrayBase items;           // 0x10

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct SoundSinks_140d47d80 {
    void* footstepVtable;         // 0x00
    void* combatImpactVtable;     // 0x08
    void* collisionSoundVtable;   // 0x10
    uint8_t unk18[8];
    void* unk20;                  // 0x20
    ItemArray_140d47d80 items;    // 0x28
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_1459da120;
extern void* DAT_142d3bb88[];
extern void* DAT_142d3bba0[];
extern void* DAT_142d3bbb8[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void BSTList_Clear(void** slot);

void BGSImpactManager_dtor(SoundSinks_140d47d80* sinks)
{
    sinks->items.Destroy();
    BSTList_Clear(&sinks->unk20);
    void* block = sinks->unk20;
    if (block) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
        sinks->unk20 = 0;
    }
    DAT_1459da120 = 0;
    sinks->collisionSoundVtable = DAT_142d3bbb8;
    sinks->combatImpactVtable = DAT_142d3bba0;
    sinks->footstepVtable = DAT_142d3bb88;
}
}   // namespace f4m_140d47d80

// @f4 0x140d47ed0
// BGSSceneFillerSingleton::~BGSSceneFillerSingleton
namespace f4m_140d47ee0 {
struct Array_140d47ee0
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

struct ArrayOwner_140d47ee0
{
    void* unknown00;                    // 0x00
    Array_140d47ee0 items;              // 0x08
};

extern void* DAT_145a057e0;

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (see BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (see BSTArray.h)

// Tears down the owner's array and clears the singleton pointer DAT_145a057e0.
void BGSSceneFillerSingleton_dtor(ArrayOwner_140d47ee0* owner)
{
    Array_140d47ee0* items = &owner->items;
    if (items->allocator.data)
    {
        items->allocator.Deallocate();
        items->base.size = 0;
    }
    BSTArrayBase_dtor(&items->base);
    BSTArrayHeapAllocator_dtor(&items->allocator);
    DAT_145a057e0 = 0;
}
}   // namespace f4m_140d47ee0

// @f4 0x140d47f50
// BSInputEnableManager::~BSInputEnableManager
namespace f4m_140d47f60 {
// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class FixedStringArray_140d47f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~FixedStringArray_140d47f60() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                BSFixedString* e = (BSFixedString*)data;
                uint64_t i = n;
                do {
                    e->~BSFixedString();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class PlainArray_140d47f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~PlainArray_140d47f60() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class CustomArray_140d47f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    void BSTArray_Clear(bool flag) throw();
    ~CustomArray_140d47f60() throw()
    {
        BSTArray_Clear(true);
    }
};

struct PartA_140d47f60 { ~PartA_140d47f60() throw(); };
struct PartB_140d47f60 { ~PartB_140d47f60() throw(); };
struct PartC_140d47f60 { ~PartC_140d47f60() throw(); };

extern void* DAT_1458d0780;

void BSTEventSource_dtor_7(void* p) throw();
void BSTEventSource_dtor_8(void* p) throw();
void BSTEventSource_dtor_9(void* p) throw();

struct Mgr_140d47f60
{
    char pad00[8];
    char partC[0x58];                       // 0x08
    char partB[0x58];                       // 0x60
    char partA[0x78];                       // 0xb8
    PlainArray_140d47f60 plain;             // 0x130
    CustomArray_140d47f60 custom;           // 0x148
    FixedStringArray_140d47f60 names;       // 0x160

    void BSInputEnableManager_dtor();
};

void Mgr_140d47f60::BSInputEnableManager_dtor()
{
    names.~FixedStringArray_140d47f60();
    custom.~CustomArray_140d47f60();
    plain.~PlainArray_140d47f60();
    BSTEventSource_dtor_7(partA);
    BSTEventSource_dtor_8(partB);
    BSTEventSource_dtor_9(partC);
    DAT_1458d0780 = 0;
}
}   // namespace f4m_140d47f60

// @f4 0x140d480c0
// ConsoleLog::~ConsoleLog
namespace f4m_140d480d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char* DAT_1458e0ae0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ConsoleLog_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
        DAT_1458e0ae0 = 0;
        return;
    }
    DAT_1458e0ae0 = 0;
}
}   // namespace f4m_140d480d0

// @f4 0x140d48130
// HelpMessageManager::Data::~Data
namespace f4m_140d48140 {
void BSFixedString_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HelpMessageManager_Data_dtor(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x18));
    BSFixedString_dtor((arg0 + 0x10));
    BSFixedString_dtor((arg0 + 0x8));
}
}   // namespace f4m_140d48140

// @f4 0x140d48160
// MovementControllerActiveSetDescription::Description::~Description
namespace f4m_140d48170 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void MovementControllerActiveSetDescription_Description_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_140d48170

// @f4 0x140d481a0
// HUDSubtitleDisplayEvent::~HUDSubtitleDisplayEvent
namespace f4m_140d481b0 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HUDSubtitleDisplayEvent_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140d481b0

// @f4 0x140d481d0
// HelpMessageManager::~HelpMessageManager
namespace f4m_140d481e0 {
void BSTArray_dtor_20(char*);
extern char DAT_142d18578[];
extern char* DAT_1459da118;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HelpMessageManager_dtor(char* arg0)
{
    BSTArray_dtor_20((arg0 + 0x20));
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d18578;
    DAT_1459da118 = 0;
}
}   // namespace f4m_140d481e0

// @f4 0x140d48210
// BGSImpactManager::ImpactDebugDataManager::~ImpactDebugDataManager
namespace f4m_140d48220 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BGSImpactManager_ImpactDebugDataManager_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140d48220

// @f4 0x140d48270
// LoadedSetForHighActorDescription::~LoadedSetForHighActorDescription
namespace f4m_140d48280 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

extern "C" uint64_t DAT_145ac6110;

void LoadedSetForHighActorDescription_dtor(void* param) {
    DAT_145ac6110 = 0;
    BSTArray_dtor_25((uint8_t*)param + 0x50);
    BSTArray_dtor_19(param);
}
}   // namespace f4m_140d48280

// @f4 0x140d482a0
// LoadedSetForHighActorWithFlightDescription::~LoadedSetForHighActorWithFlightDescription
namespace f4m_140d482b0 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

extern "C" uint64_t DAT_145ac6118;

void LoadedSetForHighActorWithFlightDescription_dtor(void* param) {
    DAT_145ac6118 = 0;
    BSTArray_dtor_25((uint8_t*)param + 0x50);
    BSTArray_dtor_19(param);
}
}   // namespace f4m_140d482b0

// @f4 0x140d482d0
// LoadedSetForLowActorDescription::~LoadedSetForLowActorDescription
namespace f4m_140d482e0 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

extern "C" uint64_t DAT_145ac6120;

void LoadedSetForLowActorDescription_dtor(void* param) {
    DAT_145ac6120 = 0;
    BSTArray_dtor_25((uint8_t*)param + 0x50);
    BSTArray_dtor_19(param);
}
}   // namespace f4m_140d482e0

// @f4 0x140d48300
// LoadedSetForLowActorWithFlightDescription::~LoadedSetForLowActorWithFlightDescription
namespace f4m_140d48310 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

extern "C" uint64_t DAT_145ac6128;

void LoadedSetForLowActorWithFlightDescription_dtor(void* param) {
    DAT_145ac6128 = 0;
    BSTArray_dtor_25((uint8_t*)param + 0x50);
    BSTArray_dtor_19(param);
}
}   // namespace f4m_140d48310

// @f4 0x140d48330
// LooksMenuEventHelper::~LooksMenuEventHelper
namespace f4m_140d48340 {
extern "C" void BSTEventSource_dtor(void* arg1);

extern "C" {
    extern uint64_t DAT_145a675a0;
}

extern "C" void LooksMenuEventHelper_dtor(void* self)
{
    
    
    
    
    
    BSTEventSource_dtor((uint8_t*)self + 8);
    DAT_145a675a0 = 0;
}
}   // namespace f4m_140d48340

// @f4 0x140d484b0
// MovementControllerActiveSetDescription::~MovementControllerActiveSetDescription
namespace f4m_140d484c0 {
// MovementControllerActiveSetDescription_dtor: runs BSTArray_dtor_22 on its part at +0x110, then BSTArray_dtor_23 on itself.
// src: reasoned (name unknown)
struct Inner_140d484c0 {
    uint64_t unk00;  // 00

    void BSTArray_dtor_22();
};

struct Object_140d484c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    Inner_140d484c0 part;  // 110

    void BSTArray_dtor_23();
    void MovementControllerActiveSetDescription_dtor();
};

void Object_140d484c0::MovementControllerActiveSetDescription_dtor()
{
    part.BSTArray_dtor_22();
    BSTArray_dtor_23();
}
}   // namespace f4m_140d484c0

// @f4 0x140d484e0
// MovementControllerLoadedSetDescription::~MovementControllerLoadedSetDescription
namespace f4m_140d484f0 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

void MovementControllerLoadedSetDescription_dtor(void* self) {
    BSTArray_dtor_25((uint8_t*)self + 0x50);
    BSTArray_dtor_19(self);
}
}   // namespace f4m_140d484f0

// @f4 0x140d48f40
// BSScrapHeapQueueElem<BSPackedTask>::`scalar deleting destructor'
namespace f4m_140d48f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScrapHeapQueueElem_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140d48f50

// @f4 0x140d48f90
// BSTCommonMessageQueue<BSPackedTask>::`scalar deleting destructor'
namespace f4m_140d48fa0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSPackedTask;

// src: RTTI (BSTMessageQueue<BSPackedTask>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue() {}

	void* BSTCommonMessageQueue_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTMessageQueue<BSPackedTask>::BSTCommonMessageQueue_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTMessageQueue::~BSTMessageQueue();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d48fa0

// @f4 0x140d48fe0
// BSTCommonScrapHeapMessageQueue<BSPackedTask>::`scalar deleting destructor'
namespace f4m_140d48ff0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTCommonScrapHeapMessageQueue_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTCommonScrapHeapMessageQueue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTCommonScrapHeapMessageQueue_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d48ff0

// @f4 0x140d49040
// BSTEventSink<BGSCollisionSoundEvent>::`scalar deleting destructor'
namespace f4m_140d49050 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSCollisionSoundEvent;

// src: RTTI (BSTEventSink<BGSCollisionSoundEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSCollisionSoundEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49050

// @f4 0x140d49090
// BSTEventSink<BGSCombatImpactEvent>::`scalar deleting destructor'
namespace f4m_140d490a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSCombatImpactEvent;

// src: RTTI (BSTEventSink<BGSCombatImpactEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<BGSCombatImpactEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d490a0

// @f4 0x140d490e0
// BSTEventSink<BGSFootstepEvent>::`scalar deleting destructor'
namespace f4m_140d490f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSFootstepEvent;

// src: RTTI (BSTEventSink<BGSFootstepEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<BGSFootstepEvent>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d490f0

// @f4 0x140d49270
// BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140d49280 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class HUDSubtitleDisplayEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VHUDSubtitleDisplayEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d49280

// @f4 0x140d492c0
// BSTMessageQueue<BSPackedTask>::`scalar deleting destructor'
namespace f4m_140d492d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSPackedTask;

// src: RTTI (BSTMessageQueue<BSPackedTask>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue() {}

	void* BSTMessageQueue_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTMessageQueue<BSPackedTask>::BSTMessageQueue_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTMessageQueue::~BSTMessageQueue();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d492d0

// @f4 0x140d49310
// BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140d49320 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
int BSInputEnableLayer_DecRef(void*, int);

Object* BSTSmartPointer_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m0;
    if (apArg1->m0 != 0 && (BSInputEnableLayer_DecRef(apArg1->m0, apArg2)) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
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
}   // namespace f4m_140d49320

// @f4 0x140d493b0
// BSTValueEventSource<HUDSubtitleDisplayEvent>::`scalar deleting destructor'
namespace f4m_140d493c0 {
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
}   // namespace f4m_140d493c0

// @f4 0x140d49490
// ActorEquipManager::`scalar deleting destructor'
namespace f4m_140d494a0 {
extern "C" void BSTEventSource_dtor_3(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint64_t DAT_1459d75c8;

extern "C" void* ActorEquipManager_scalar_deleting_destructor(void* self, uint32_t flags)
{
    BSTEventSource_dtor_3(static_cast<uint8_t*>(self) + 8);
    DAT_1459d75c8 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140d494a0

// @f4 0x140d49560
// AttractionObjectLOSManager::`scalar deleting destructor'
namespace f4m_140d49570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AttractionObjectLOSManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AttractionObjectLOSManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AttractionObjectLOSManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49570

// @f4 0x140d495c0
// BGSAIOperationsMeter::`scalar deleting destructor'
namespace f4m_140d495d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a01710;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSAIOperationsMeter_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    DAT_145a01710 = 0;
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
}   // namespace f4m_140d495d0

// @f4 0x140d49670
// BGSDismembermentManager::`scalar deleting destructor'
namespace f4m_140d49680 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSDismembermentManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDismembermentManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSDismembermentManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49680

// @f4 0x140d496d0
// BGSGrassManager::`scalar deleting destructor'
namespace f4m_140d496e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSGrassManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSGrassManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSGrassManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d496e0

// @f4 0x140d49730
// BGSImpactManager::`scalar deleting destructor'
namespace f4m_140d49740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSImpactManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSImpactManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSImpactManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49740

// @f4 0x140d49860
// BGSSceneFillerSingleton::`scalar deleting destructor'
namespace f4m_140d49870 {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray_140d49870 : BSTArrayHeapAllocator {
    BSTArrayBase items;               

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct TargetObject_140d49870 {
    void* unk00;                      
    ItemArray_140d49870 items;        
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint64_t DAT_145a057e0;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

TargetObject_140d49870* BGSSceneFillerSingleton_scalar_deleting_destructor(TargetObject_140d49870* object, int flags)
{
    object->items.Destroy();
    DAT_145a057e0 = 0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140d49870

// @f4 0x140d498f0
// BSFaceGenManager::`scalar deleting destructor'
namespace f4m_140d49900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSFaceGenManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSFaceGenManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFaceGenManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49900

// @f4 0x140d49950
// BSGFxEventBuffer::`scalar deleting destructor'
namespace f4m_140d49960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145aa46f8;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSGFxEventBuffer_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    DAT_145aa46f8 = 0;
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
}   // namespace f4m_140d49960

// @f4 0x140d499a0
// BSInputDeviceManager::`scalar deleting destructor'
namespace f4m_140d499b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSInputDeviceManager_dtor(void*, int);

void* BSInputDeviceManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSInputDeviceManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d499b0

// @f4 0x140d49a00
// BSInputEnableManager::`scalar deleting destructor'
namespace f4m_140d49a10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSInputEnableManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSInputEnableManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSInputEnableManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49a10

// @f4 0x140d49a60
// BSMaterialManager::`scalar deleting destructor'
namespace f4m_140d49a70 {
struct MemoryManager;
struct PhysicsObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSMaterialManager_dtor(PhysicsObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct PhysicsObject
{
    PhysicsObject* BSMaterialManager_scalar_deleting_destructor(uint32_t flags);
};

PhysicsObject* PhysicsObject::BSMaterialManager_scalar_deleting_destructor(uint32_t flags)
{
    BSMaterialManager_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140d49a70

// @f4 0x140d49ac0
// BSResourceReloadManager::`scalar deleting destructor'
namespace f4m_140d49ad0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResourceReloadManager_dtor(void*, int);

void* BSResourceReloadManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSResourceReloadManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49ad0

// @f4 0x140d49b20
// BSThreadStagesManager::`scalar deleting destructor'
namespace f4m_140d49b30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSThreadStagesManager_dtor(void*, int);

void* BSThreadStagesManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSThreadStagesManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49b30

// @f4 0x140d49b80
// BSTreeManager::`scalar deleting destructor'
namespace f4m_140d49b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTreeManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTreeManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTreeManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49b90

// @f4 0x140d49be0
// BackgroundScreenModel::`scalar deleting destructor'
namespace f4m_140d49bf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BackgroundScreenModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BackgroundScreenModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BackgroundScreenModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49bf0

// @f4 0x140d49c40
// Calendar::`scalar deleting destructor'
namespace f4m_140d49c50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Calendar_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Calendar_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Calendar_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49c50

// @f4 0x140d49cf0
// CombatManager::`scalar deleting destructor'
namespace f4m_140d49d00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49d00

// @f4 0x140d49d50
// ConsoleLog::`scalar deleting destructor'
namespace f4m_140d49d60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ConsoleLog_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ConsoleLog_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ConsoleLog_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49d60

// @f4 0x140d49db0
// ControlMap::`scalar deleting destructor'
namespace f4m_140d49dc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ControlMap_dtor(void*, int);

void* ControlMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ControlMap_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49dc0

// @f4 0x140d49e10
// HelpMessageManager::Data::`scalar deleting destructor'
namespace f4m_140d49e20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* HelpMessageManager_Data_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace f4m_140d49e20

// @f4 0x140d49e80
// MovementControllerActiveSetDescription::Description::`scalar deleting destructor'
namespace f4m_140d49e90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementControllerActiveSetDescription_Description_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d49e90

// @f4 0x140d49f40
// DynamicNavmesh::`scalar deleting destructor'
namespace f4m_140d49f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DynamicNavmesh_dtor(void*, int);

void* DynamicNavmesh_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DynamicNavmesh_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49f50

// @f4 0x140d4a000
// HelpMessageManager::`scalar deleting destructor'
namespace f4m_140d4a010 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d18578[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459da118;
void* BSTArray_dtor_20(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* HelpMessageManager_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTArray_dtor_20(&apArg1->m20, apArg2);
    apArg1->m10 = DAT_142d18578;
    DAT_1459da118 = 0;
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
}   // namespace f4m_140d4a010

// @f4 0x140d4a190
// LooksMenuEventHelper::`scalar deleting destructor'
namespace f4m_140d4a1a0 {
extern "C" void BSTEventSource_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint64_t DAT_145a675a0;

extern "C" void* LooksMenuEventHelper_scalar_deleting_destructor(void* self, uint32_t flags)
{
    BSTEventSource_dtor(static_cast<uint8_t*>(self) + 8);
    DAT_145a675a0 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140d4a1a0

// @f4 0x140d4a4a0
// MenuControls::`scalar deleting destructor'
namespace f4m_140d4a4b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MenuControls_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MenuControls_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MenuControls_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4a4b0

// @f4 0x140d4a550
// MessageMenuManager::`scalar deleting destructor'
namespace f4m_140d4a560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MessageMenuManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MessageMenuManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MessageMenuManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4a560

// @f4 0x140d4a600
// MovementAvoidBoxManager::`scalar deleting destructor'
namespace f4m_140d4a610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementAvoidBoxManager_dtor(void*, int);

void* MovementAvoidBoxManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementAvoidBoxManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4a610

// @f4 0x140d4a660
// MovementControllerSetDescriptions::`scalar deleting destructor'
namespace f4m_140d4a670 {
extern void MovementControllerSetDescriptions_dtor(void *thisPtr);                          // MovementControllerSetDescriptions::~MovementControllerSetDescriptions  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero);     // MemoryManager::Deallocate  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];   // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;      // MemoryManager initFence

// MovementControllerSetDescriptions::`scalar deleting destructor'  // src: PDB 1.10.155
void *MovementControllerSetDescriptions_scalar_deleting_destructor(void *thisPtr, int shouldDeallocate)
{
    MovementControllerSetDescriptions_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }

    return thisPtr;
}
}   // namespace f4m_140d4a670

// @f4 0x140d4a720
// NavMeshObstacleManager::`scalar deleting destructor'
namespace f4m_140d4a730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void NavMeshObstacleManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshObstacleManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NavMeshObstacleManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4a730

// @f4 0x140d4a940
// SubtitleInfo::`scalar deleting destructor'
namespace f4m_140d4a950 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* SubtitleInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140d4a950

// @f4 0x140d4a9a0
// SubtitleManager::`scalar deleting destructor'
namespace f4m_140d4a9b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x1f];
    unsigned char m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0ae0;
void* BSTArray_dtor(void*);
void* BSTValueEventSource_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SubtitleManager_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(&apArg1->m28, apArg2);
    BSTArray_dtor(&apArg1->m8);
    DAT_1458d0ae0 = 0;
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
}   // namespace f4m_140d4a9b0

// @f4 0x140d4aad0
// UI3DSceneManager::`scalar deleting destructor'
namespace f4m_140d4aae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void UI3DSceneManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* UI3DSceneManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    UI3DSceneManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4aae0

// @f4 0x140d4ab30
// UIMessageQueue::`scalar deleting destructor'
namespace f4m_140d4ab40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UIMessageQueue_dtor(void*, int);

void* UIMessageQueue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    UIMessageQueue_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4ab40

// @f4 0x140d4de80
// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4de90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cee98;
extern SingletonSource DAT_145ab3bf0;
Singleton* ProcessLists_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_59()
{
    if (!DAT_1458cee98)
        DAT_1458cee98 = ProcessLists_ctor(&DAT_145ab3bf0);
}
}   // namespace f4m_140d4de90

// @f4 0x140d4eb10
// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4eb20 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cee98;
extern SingletonSource DAT_145ab3bf0;
Singleton* ProcessLists_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_60()
{
    if (!DAT_1458cee98)
        DAT_1458cee98 = ProcessLists_ctor(&DAT_145ab3bf0);
}
}   // namespace f4m_140d4eb20

// @f4 0x140d4f950
// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f960 {
// ProcessLists: the singleton object (destroyed through its virtual destructor).
class ProcessLists {
public:
    virtual ~ProcessLists();
};

extern ProcessLists* g_1458cee98;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>
struct ProcessListsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ProcessListsSDM::KillSDM()
{
    if (g_1458cee98) {
        g_1458cee98->~ProcessLists();
        g_1458cee98 = nullptr;
    }
}
}   // namespace f4m_140d4f960

// @f4 0x140d506b0
// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d506c0 {
// ProcessLists: the singleton object (destroyed through its virtual destructor).
class ProcessLists {
public:
    virtual ~ProcessLists();
};

extern ProcessLists* g_1458cee98;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists>>>
struct ProcessListsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ProcessListsSDMBase::KillSDM()
{
    if (g_1458cee98) {
        g_1458cee98->~ProcessLists();
        g_1458cee98 = nullptr;
    }
}
}   // namespace f4m_140d506c0

// @f4 0x142a9f210
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9f220 {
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
}   // namespace f4m_142a9f220

// @f4 0x142a9f2a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9f2b0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9f2b0

// @f4 0x142a9f2b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9f2c0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9f2c0

// @f4 0x142bd96a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd96b0 {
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
void DestroyNiPtrArray_142bd96b0() {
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
}   // namespace f4m_142bd96b0

// @f4 0x142bd9700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd9710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd9710

// @f4 0x142bd9710
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::
namespace f4m_142bd9720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd9720
