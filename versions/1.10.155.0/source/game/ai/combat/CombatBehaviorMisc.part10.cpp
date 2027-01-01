#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <cstring>
#include <string.h>
#include "NiPoint3.h"
#include <new>
#include <atomic>
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x14116cd70
// CombatBehaviorMovementIdle::Enter   combatbehaviormisc.cpp:45
namespace f4m_14116cd80 {
// A per-thread engine block reached through the thread-local pointer at .tls + 0x8f0.
// src: reasoned name
struct ThreadBranch {
    char pad00[0x158];
    void* valueList;      // +0x158
};

// A list-like node holding the value handed to the target call.  src: reasoned name
struct ThreadLeaf {
    char pad00[0x68];
    void* value;          // +0x68
};

// The thread-local block pointer.  src: reasoned name
extern "C" __declspec(thread) ThreadBranch* CombatBehaviorController_pCurrentThread;

extern "C" void CombatController_UpdateStance(void* value);

// Forwards the value reached through the per-thread blocks.  src: reasoned name
void CombatBehaviorMovementIdle_Enter()
{
    ThreadBranch* branch = CombatBehaviorController_pCurrentThread;
    CombatController_UpdateStance(*(void**)((char*)branch->valueList + 0x68));
}
}   // namespace f4m_14116cd80

// @f4 0x14116cdb0
// CombatBehaviorTrackTarget::CombatBehaviorTrackTarget   combatbehaviormisc.cpp:60
namespace f4m_14116cdc0 {
class MemoryManager;
uint8_t * CombatBehaviorTrackTarget_ctor(uint8_t *self,float a1,bool a2);
class MemoryManager {
    friend uint8_t * CombatBehaviorTrackTarget_ctor(uint8_t *self,float a1,bool a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;
uint64_t CombatTrackTargetAimController_ctor(uint8_t *, uint8_t *, uint32_t, float, bool);

inline uint32_t decref_21(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v1 + 8))(v1);
    }
    return count;
}

inline uint8_t * acc_0x68_0(uint8_t *r) { return *(uint8_t * *)(r + 0x68); }

uint8_t * CombatBehaviorTrackTarget_ctor(uint8_t *self,float a1,bool a2)
{
    int64_t *v1;
    struct { uint8_t *v; } w_this_00;
    int64_t *v2;

    v2 = (int64_t *)0x0;
    *(uint64_t *)self = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    w_this_00.v = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x48, 0, false)));
    if (w_this_00.v != (uint8_t *)0x0) {
        v2 = (int64_t *) CombatTrackTargetAimController_ctor (w_this_00.v,acc_0x68_0((uint8_t *)(*(int64_t *)(CombatBehaviorController_pCurrentThread + 0x158))),2, a1,a2);
    }
    v1 = *(int64_t **)self;
    if (v1 != v2) {
        if (v2 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 1));
        }
        *(int64_t **)self = v2;
        if (v1 != (int64_t *)0x0) {
            v2 = v1 + 1;
            decref_21(v1, v2);
        }
    }
    return self;
}
}   // namespace f4m_14116cdc0

// @f4 0x14116ce90
// CombatBehaviorTrackTarget::~CombatBehaviorTrackTarget   combatbehaviormisc.cpp:66
namespace f4m_14116cea0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void CombatBehaviorTrackTarget_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_14116cea0

// @f4 0x14116cf20
// CombatBehaviorWatchTarget::CombatBehaviorWatchTarget   combatbehaviormisc.cpp:96
namespace f4m_14116cf30 {
class MemoryManager;
uint8_t * CombatBehaviorWatchTarget_ctor(uint8_t *self,float a1,float a2,bool a3);
class MemoryManager {
    friend uint8_t * CombatBehaviorWatchTarget_ctor(uint8_t *self,float a1,float a2,bool a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;
uint64_t CombatTrackTargetAimController_ctor(uint8_t *, uint8_t *, uint32_t, float, bool);
uint8_t CombatBehaviorIdle_ctor(uint8_t *, float);

inline uint32_t decref_22(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v1 + 8))(v1);
    }
    return count;
}

inline uint8_t * acc_0x68_0(uint8_t *r) { return *(uint8_t * *)(r + 0x68); }

uint8_t * CombatBehaviorWatchTarget_ctor(uint8_t *self,float a1,float a2,bool a3)
{
    int64_t *v1;
    struct { uint8_t *v; } w_this_00;
    int64_t *v2;

    CombatBehaviorIdle_ctor((uint8_t *)self,a1);
    v2 = (int64_t *)0x0;
    *(uint64_t *)(self + 8) = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    w_this_00.v = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x48, 0, false)));
    if (w_this_00.v != (uint8_t *)0x0) {
        v2 = (int64_t *) CombatTrackTargetAimController_ctor (w_this_00.v,acc_0x68_0((uint8_t *)(*(int64_t *)(CombatBehaviorController_pCurrentThread + 0x158))),2, a2,a3);
    }
    v1 = *(int64_t **)(self + 8);
    if (v1 != v2) {
        if (v2 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 1));
        }
        *(int64_t **)(self + 8) = v2;
        if (v1 != (int64_t *)0x0) {
            v2 = v1 + 1;
            decref_22(v1, v2);
        }
    }
    return self;
}
}   // namespace f4m_14116cf30

// @f4 0x14116d250
// CombatBehaviorFaceAngle::~CombatBehaviorFaceAngle   combatbehaviormisc.cpp:138
namespace f4m_14116d260 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void CombatBehaviorFaceAngle_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_14116d260

// @f4 0x14116d490
// CombatBehaviorDisableAim::CombatBehaviorDisableAim   combatbehaviormisc.cpp:184
namespace f4m_14116d4a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct ProcessLists
{
    uint8_t unk00[0x68];
    void* unk68;

    void* GetOwner() const { return unk68; }
};

struct ThreadData
{
    uint8_t unk000[0x158];
    ProcessLists* unk158;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct PackedArg
{
    uint16_t first;
    uint16_t second;

    PackedArg() : first(0), second(0) {}
};

class PackageObject
{
public:
    virtual ~PackageObject();
    virtual void DeleteThis();

    long refCount;

    PackageObject* CombatDisableAimController_ctor(void* owner, uint32_t value, PackedArg target);
};

template <class T>
class NiPointer
{
public:
    T* object;

    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

inline void* PoolAllocate(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct PackageHolder
{
    NiPointer<PackageObject> package;

    PackageHolder* CombatBehaviorDisableAim_ctor(uint32_t value);
};

PackageHolder* PackageHolder::CombatBehaviorDisableAim_ctor(uint32_t value)
{
    package.object = 0;
    void* memory = PoolAllocate(0x40);
    PackageObject* created = 0;
    if (memory)
        created = static_cast<PackageObject*>(memory)->CombatDisableAimController_ctor(CombatBehaviorController_pCurrentThread->unk158->GetOwner(), value, PackedArg());
    package = created;
    return this;
}
}   // namespace f4m_14116d4a0

// @f4 0x14116d600
// CombatBehaviorEnableBlackboardFlag::Enter   combatbehaviormisc.cpp:224
namespace f4m_14116d610 {
class CombatBlackboardFlag
{
public:
    uint64_t sName;
    uint32_t uiFlag;
};

class CombatBlackboard
{
public:
    uint8_t pad00[0x48];
    uint32_t uiFlags;
};

class CombatGroup
{
public:
    uint8_t pad00[0x58];
    CombatBlackboard* pBlackboard;
};

class CombatController
{
public:
    uint8_t pad00[0x68];
    CombatGroup* pCombatGroup;
};

class CombatBehaviorThread
{
public:
    void Descend(uint32_t auiChild);

    uint8_t pad00[0x158];
    CombatController* pCombatController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorBranch
{
};

class CombatBehaviorEnableBlackboardFlag : public CombatBehaviorBranch
{
public:
    void Enter();
    const CombatBlackboardFlag* pFlag;
};

// Sets or clears a blackboard flag.
inline void SetBlackboardFlag(const CombatBlackboardFlag& kFlag, CombatBlackboard* pBlackboard, bool abValue)
{
    if (abValue)
        pBlackboard->uiFlags |= kFlag.uiFlag;
    else
        pBlackboard->uiFlags &= ~kFlag.uiFlag;
}

// src: PC_PDB_2019 0x14116d610
void CombatBehaviorEnableBlackboardFlag::Enter()
{
    SetBlackboardFlag(*pFlag, CombatBehaviorController_pCurrentThread->pCombatController->pCombatGroup->pBlackboard, true);
    CombatBehaviorController_pCurrentThread->Descend(0);
}
}   // namespace f4m_14116d610

// @f4 0x14116d650
// CombatBehaviorEnableBlackboardFlag::Exit   combatbehaviormisc.cpp:231
namespace f4m_14116d660 {
extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

void CombatBehaviorEnableBlackboardFlag_Exit(uint64_t arg1)
{
    const uint64_t value251 = CombatBehaviorController_pCurrentThread;
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(value251 + 0x158);
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value291 + 0x68);
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value401 + 0x8);
    const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value361 + 0x58);
    *reinterpret_cast<uint32_t*>(value461 + 0x48) = (*reinterpret_cast<const uint32_t*>(value461 + 0x48) & (~value431));
}
}   // namespace f4m_14116d660

// @f4 0x14116d690
// CombatBehaviorEnableBlackboardFlag::SaveGame   combatbehaviormisc.cpp:239
namespace f4m_14116d6a0 {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveData(const unsigned int* source, unsigned int size, unsigned int elementCount = 1)
    {
        if (size != sizeof(*source)) {
            SaveDataEndian(source, size, sizeof(*source), elementCount);
            return;
        }
        const unsigned int value = *source;
        const unsigned int end = position + size;
        if (end > capacity)
            ExpandBuffer(end);
        std::memcpy(buffer + position, &value, sizeof(value));
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize, unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    char* buffer;
    unsigned int capacity;
    unsigned int position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class CombatBlackboardFlag {
public:
    unsigned int GetMask() const { return mask; }

private:
    const char* name;
    unsigned int mask;
};

class CombatBehaviorEnableBlackboardFlag {
public:
    void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    const CombatBlackboardFlag* flag;
};

// src: PC_PDB_2019 0x14116d6a0
void CombatBehaviorEnableBlackboardFlag::SaveGame(BGSSaveFormBuffer* buffer) const
{
    const unsigned int mask = flag->GetMask();
    buffer->SaveData(&mask, sizeof(mask));
}
}   // namespace f4m_14116d6a0

// @f4 0x14116d6f0
// CombatBehaviorEnableBlackboardFlag::LoadGame   combatbehaviormisc.cpp:249
namespace f4m_14116d700 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, uint32_t* out, uint32_t a, uint32_t b);
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void* CombatBlackboardManager_GetFlag(void* self, uint32_t value);

extern "C" void CombatBehaviorEnableBlackboardFlag_LoadGame(void** out, void* self)
{
    uint32_t value = 0;
    BGSLoadGameBuffer_LoadDataEndian(self, &value, 4, 4);
    void* obj = BSTSingletonImplicit_QInstance();
    *out = CombatBlackboardManager_GetFlag(obj, value);
}
}   // namespace f4m_14116d700

// @f4 0x14116d740
// CombatBehaviorSetBlackboardFlag::CombatBehaviorSetBlackboardFlag   combatbehaviormisc.cpp:261
namespace f4m_14116d750 {
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorSetBlackboardFlag_ctor(uint64_t argument1,int64_t argument2,char argument3)

{
  uint32_t *destination1;
  int64_t value2;
  value2 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)
               (CombatBehaviorController_pCurrentThread + 0x158) + 0x68) + 0x58);
  if (argument3 != '\0') {
    destination1 = (uint32_t *)(value2 + 0x48);
    *destination1 = *destination1 | *(uint32_t *)(argument2 + 8);
    return argument1;
  }
  destination1 = (uint32_t *)(value2 + 0x48);
  *destination1 = *destination1 & ~*(uint32_t *)(argument2 + 8);
  return argument1;
}
}   // namespace f4m_14116d750

// @f4 0x14116d8e0
// CombatBehaviorCheckUnreachableTarget::Enter   combatbehaviormisc.cpp:302
namespace f4m_14116d8f0 {
class Actor;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern "C" const float AITimer_fTimer;

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int GetHashValue() const { return handle; }

private:
    unsigned int handle;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

class AITimeStamp {
public:
    explicit AITimeStamp(float value) : time(value) {}

private:
    float time;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
protected:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    unsigned char tableState[0x20];
    Entry* entries;

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* storage, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.GetHashValue(), 0);
        const unsigned int keyHash = hash;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->entries, keyHash, key, value, previousValue)) {
            Rehash();
        }
    }

private:
    void Rehash();
};

typedef BSTScatterTableEntry<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage> UnreachableTargetEntry;
typedef BSTScatterTableTraits<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<ActorHandle>,
                              BSTScatterTableHeapAllocator<UnreachableTargetEntry>, 8> UnreachableTargetTraits;

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
    unsigned int GetSize() const { return size; }
};

class CombatUnreachableTarget {
public:
    ActorHandle GetHandle() const { return handle; }

private:
    ActorHandle handle;
    unsigned char locationAndDistance[0x24];
};

class CombatState {
public:
    BSTArray<CombatUnreachableTarget> unreachableTargets;
};

class CombatController {
public:
    unsigned char precedingControllerData[0x48];
    CombatState* state;
};

class CombatBehaviorController {
public:
    unsigned char precedingControllerData[0x68];
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    unsigned char precedingThreadData[0x158];
    CombatBehaviorController* behaviorController;
};

extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorCheckUnreachableTarget {
public:
    void Enter();

private:
    unsigned char behaviorState[0x10];
    BSTScatterTableBase<UnreachableTargetTraits> UnreachableTargetMap;
};

// src: PC_PDB_2019 0x14116d8f0
void CombatBehaviorCheckUnreachableTarget::Enter()
{
    const CombatState* state = CombatBehaviorController_pCurrentThread->behaviorController->combatController->state;
    for (unsigned int index = 0; index < state->unreachableTargets.GetSize(); ++index) {
        const ActorHandle handle = state->unreachableTargets[index].GetHandle();
        const AITimeStamp stamp(AITimer_fTimer);
        UnreachableTargetMap.SetAt(handle, stamp);
    }
}
}   // namespace f4m_14116d8f0

// @f4 0x14116e340
// CombatBehaviorCheckUnreachableTarget::ProcessEvent   combatbehaviormisc.cpp:415
namespace f4m_14116e350 {
// src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int aData, unsigned int auiSeed);
}

// The bits of a handle.  src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

// A typed handle.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// An actor.  src: PC_PDB_2019 (Actor)
class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// The current AI time (AITimer::fTimer).
extern float AITimer_fTimer;

// A point of AI time.  src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp {
public:
    AITimeStamp() : fTimeStamp(AITimer_fTimer) {}

    float fTimeStamp;
};

struct NoOpPreviousValueFunctor {
};

struct Unknown14116e350Entry;
class Unknown14116e350Table;

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> and BSTScatterTableBase<...>::Rehash of the
// BSTHashMap<BSPointerHandle<Actor>, AITimeStamp> table.  src: f4decomp_symbols.json 0x1411725c0, 0x141181e00
bool BSTScatterTableKernel_SetAt(Unknown14116e350Table* table, Unknown14116e350Entry* apTable, unsigned int auiHashValue,
                   const BSPointerHandle<Actor>& aKey, const AITimeStamp& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
void BSTScatterTableBase_Rehash(Unknown14116e350Table* table);

// A BSTDefaultScatterTable<BSPointerHandle<Actor>, AITimeStamp>.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown14116e350Table {
public:
    void Insert(const BSPointerHandle<Actor>& aKey, const AITimeStamp& aValue, NoOpPreviousValueFunctor& handler)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, aKey.iBits, 0);
        unsigned int hash = crc;
        while (!BSTScatterTableKernel_SetAt(this, pTable, hash, aKey, aValue, handler)) {
            BSTScatterTableBase_Rehash(this);
        }
    }

    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t unk14;
    uint64_t unk18;
    Unknown14116e350Entry* pTable;
};

// A BSTHashMap<BSPointerHandle<Actor>, AITimeStamp>: its traits and its table.  src: PC_PDB_2019 (BSTHashMapBase layout)
struct Unknown14116e350Map {
    void SetAt(const BSPointerHandle<Actor>& aKey, const AITimeStamp& aValue)
    {
        NoOpPreviousValueFunctor handler;
        table.Insert(aKey, aValue, handler);
    }

    uint64_t traits;
    Unknown14116e350Table table;
};

class CombatPath;
class CombatAreaChangedEvent;

// Sent when a combat group finds a target it cannot reach.  src: PC_PDB_2019 (CombatUnreachableTargetAddedEvent)
class CombatUnreachableTargetAddedEvent {
public:
    Actor* pAttacker;
    Actor* pUnreachableTarget;
};

// The empty bases of a combat behavior.  src: PC_PDB_2019 (CombatBehaviorAction, CombatBehaviorEventSink)
class CombatBehaviorAction {
};

template <class T, class Event>
class CombatBehaviorEventSink {
};

// Holds a reference to a combat path.  src: PC_PDB_2019 NiPointer<CombatPath>
class Unknown14116e350PathPtr {
public:
    CombatPath* m_pObject;
};

// A timer of AI time.  src: PC_PDB_2019 (AITimer)
class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

// Waits while the combat target cannot be reached.  src: PC_PDB_2019 (CombatBehaviorCheckUnreachableTarget)
class CombatBehaviorCheckUnreachableTarget
    : public CombatBehaviorAction,
      public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget, const CombatUnreachableTargetAddedEvent>,
      public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget, const CombatAreaChangedEvent> {
public:
    void ProcessEvent(const CombatUnreachableTargetAddedEvent& arEvent);

    Unknown14116e350Map UnreachableTargetMap;
    Unknown14116e350PathPtr spPath;
    AITimer WaitTimer;
    BSPointerHandle<Actor> hCurrentTarget;
};

// Remembers when the target was found unreachable.  src: PC_PDB_2019 0x14116e350
void CombatBehaviorCheckUnreachableTarget::ProcessEvent(const CombatUnreachableTargetAddedEvent& arEvent)
{
    UnreachableTargetMap.SetAt(arEvent.pUnreachableTarget->GetActorHandle(), AITimeStamp());
}
}   // namespace f4m_14116e350

// @f4 0x14116e4d0
// CombatBehaviorCheckUnreachableTarget::LoadGame   combatbehaviormisc.cpp:448
namespace f4m_14116e4e0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }

    Handle m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

typedef BSPointerHandle<Actor> ActorHandle;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);

    // src: symbol map (body reconstructed from its out-of-line copy)
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle)
    {
        uint32_t uiformID = 0;
        const bool bresult = LoadFormID(uiformID);
        T* pform = dynamic_cast<T*>(TESForm::GetFormByNumericID(uiformID));
        arHandle = BSPointerHandleManagerInterface<T, HandleManager>::GetHandle(pform);
        return bresult;
    }
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(-3.402823466e+38f) {}

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;           // 00
};

// src: PC_PDB_2019
class AITimer
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (NiRefObject part of CombatObject; vtable slots from the code)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();      // slot 1

    volatile long m_uiRefCount;     // 08
};

// src: PC_PDB_2019
class CombatPath : public CombatObject
{
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;

// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static T* Load(LoadBuffer* apLoadGameBuffer);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }

    T* m_pObject;
};

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 04
    BSTScatterTableEntry* next;     // 08
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey.m_handle.m_handle, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<ActorHandle>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<ActorHandle, AITimeStamp,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    UnreachableTargetTraits;

// src: PC_PDB_2019 (BSTHashMap<ActorHandle, AITimeStamp, BSTDefaultScatterTable>)
struct UnreachableTargetHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<UnreachableTargetTraits> m_table;   // 08
};

// src: PC_PDB_2019
class CombatBehaviorAction
{
public:
    void* pad00;
};

// src: PC_PDB_2019
class CombatBehaviorCheckUnreachableTarget : public CombatBehaviorAction
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    UnreachableTargetHashMap UnreachableTargetMap;  // 08
    NiPointer<CombatPath> spPath;                   // 38
    AITimer WaitTimer;                              // 40
    ActorHandle hCurrentTarget;                     // 48
};

// src: PC_PDB_2019 0x14116e4e0
void CombatBehaviorCheckUnreachableTarget::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        AITimeStamp fupdateTimeStamp;
        ActorHandle htarget;
        apLoadGameBuffer->LoadFormID(htarget);
        fupdateTimeStamp.LoadGame(apLoadGameBuffer);
        UnreachableTargetMap.m_table.SetAt(htarget, fupdateTimeStamp);
    }
    WaitTimer.LoadGame(apLoadGameBuffer);
    spPath = static_cast<CombatPath*>(CombatObjectSaved::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hCurrentTarget);
}
}   // namespace f4m_14116e4e0

// @f4 0x14116e6b0
// CombatBehaviorFollowPath::CombatBehaviorFollowPath   combatbehaviormisc.cpp:489
namespace f4m_14116e6c0 {
struct FUN_14116e6c0_Object
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

// Reasoned: a counted pointer; the copy constructor.
struct FUN_14116e6c0_Ptr
{
    FUN_14116e6c0_Ptr* CombatBehaviorFollowPath_ctor_2(const FUN_14116e6c0_Ptr& other);
    FUN_14116e6c0_Object* object;
};

FUN_14116e6c0_Ptr* FUN_14116e6c0_Ptr::CombatBehaviorFollowPath_ctor_2(const FUN_14116e6c0_Ptr& other)
{
    object = other.object;
    FUN_14116e6c0_Object* p = other.object;
    if (p)
        _InterlockedIncrement(&p->refCount);
    object = p;
    return this;
}
}   // namespace f4m_14116e6c0

// @f4 0x14116e6d0
// CombatBehaviorFollowPath::~CombatBehaviorFollowPath   combatbehaviormisc.cpp:494
namespace f4m_14116e6e0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void CombatBehaviorFollowPath_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_14116e6e0

// @f4 0x14116e700
// CombatBehaviorFollowPath::Update   combatbehaviormisc.cpp:506
namespace f4m_14116e710 {
// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatContext* context, bool flag);
void CombatBehaviorThread_Ascend(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatTask {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Update();

    char unknown008[0xc];
    int32_t state;

    bool IsDone() const { return state == 6; }
    bool IsRunning() const { return state >= 1 && state <= 4; }
};

// src: reasoned name
struct CombatTaskOwner14116e710 {
    CombatTask* task;

    void CombatBehaviorFollowPath_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatTaskOwner14116e710::CombatBehaviorFollowPath_Update()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(context, true);
        CombatBehaviorThread_Ascend(context);
    } else if (!task->IsRunning()) {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace f4m_14116e710

// @f4 0x14116ef30
// CombatBehaviorReturnToCombatArea::Update   combatbehaviormisc.cpp:682
namespace f4m_14116ef40 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14116ef40 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(uint8_t*);
void CombatBehaviorThread_SetFailed(uint8_t*, bool);

struct Vol14116ef40_14_uint32_t
{
    uint8_t pad0[0x14];
    uint32_t volatile f;
};

void CombatBehaviorReturnToCombatArea_Update(uint8_t* self)
{
    uint64_t t0;
    uint64_t t1;
    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self)) + 0x28))(*(uint64_t*)(self));
    t0 = *(uint64_t*)(self);
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x14) == 6)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x28) != 5)) {
            *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x2c) = (uint8_t)0x0;
        }
        t1 = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed((uint8_t*)t1, true);
        CombatBehaviorThread_Ascend((uint8_t*)t1);
        return;
    } else {
        if (((((Vol14116ef40_14_uint32_t*)((uint8_t*)(uint8_t*)t0))->f - 1) > 3)) {
            CombatBehaviorThread_Ascend((uint8_t*)CombatBehaviorController_pCurrentThread);
            return;
        } else {
            return;
        }
    }
}
}   // namespace f4m_14116ef40

// @f4 0x14116f2a0
// CombatBehaviorFindValidLocation::Update   combatbehaviormisc.cpp:838
namespace f4m_14116f2b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatContext* context, bool flag);
void CombatBehaviorThread_Ascend(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatTask {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Update();

    char unknown008[0xc];
    int32_t state;

    bool IsDone() const { return state == 6; }
    bool IsRunning() const { return state >= 1 && state <= 4; }
};

// src: reasoned name
struct CombatTaskOwner {
    CombatTask* task;

    void CombatBehaviorFindValidLocation_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
// CombatBehaviorFindValidLocation::Update in the 2019 PC symbols; placeholder name kept (member without a this parameter in the source)
void CombatTaskOwner::CombatBehaviorFindValidLocation_Update()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(context, true);
        CombatBehaviorThread_Ascend(context);
    } else if (!task->IsRunning()) {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace f4m_14116f2b0

// @f4 0x14116f980
// CombatDisableActionController::CombatDisableActionController   combatbehaviormisc.cpp:956
namespace f4m_14116f990 {
extern "C" void* DAT_142c4cc38;
extern "C" void* DAT_142d71c60;
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" void Actor_GetActorHandle(void* self, void* ptr);

struct CombatDisableActionController_14116f990 {
    void* vtable;
    uint32_t refCount;
    uint32_t pad0c;
    uint64_t unk10;
};

extern "C" CombatDisableActionController_14116f990* CombatDisableActionController_ctor(CombatDisableActionController_14116f990* self, void* arg)
{
    self->vtable = &DAT_142c4cc38;
    self->refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    self->vtable = &DAT_142d71c60;
    Actor_GetActorHandle(arg, &self->unk10);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x43C) |= 0x300000U;
    return self;
}
}   // namespace f4m_14116f990

// @f4 0x14116f9e0
// CombatDisableActionController::~CombatDisableActionController   combatbehaviormisc.cpp:964
namespace f4m_14116f9f0 {
struct RefCounted_14116f9f0 {
    void** vtbl;
    long refCount;
};

struct Actor_14116f9f0 {
    char pad00[0x20];
    RefCounted_14116f9f0 refObj;        // 0x20
    char pad30[0x43c - 0x30];
    uint32_t flags;                     // 0x43c
};

struct Handle_14116f9f0 {
    uint32_t handle;
};

void BSPointerHandleManagerInterface_GetSmartPointer(Handle_14116f9f0* handle, Actor_14116f9f0** out);

class CombatBase_FUN_14108a530
{
public:
    virtual ~CombatBase_FUN_14108a530() throw();
};

// src: RTTI (class name)
class CombatDisableActionController : public CombatBase_FUN_14108a530
{
public:
    virtual ~CombatDisableActionController() throw();

    char pad08[8];
    Handle_14116f9f0 handle;            // 0x10
};

struct ActorPtr_14116f9f0
{
    Actor_14116f9f0* value;
    void* extra;
    ActorPtr_14116f9f0() : value(0) {}
};

void BSPointerHandleManagerInterface_GetSmartPointer(Handle_14116f9f0* handle, ActorPtr_14116f9f0* out);

CombatDisableActionController::~CombatDisableActionController() throw()
{
    Handle_14116f9f0 h = handle;
    ActorPtr_14116f9f0 actor;
    BSPointerHandleManagerInterface_GetSmartPointer(&h, &actor);
    Actor_14116f9f0* a = actor.value;
    if (a) {
        a->flags &= 0xffcfffff;
        RefCounted_14116f9f0* obj = &a->refObj;
        if ((_InterlockedDecrement(&obj->refCount) & 0x3ff) == 0) {
            typedef void (__fastcall *Fn)(void*);
            (*(Fn**)obj)[1](obj);
        }
    }
}
}   // namespace f4m_14116f9f0

// @f4 0x14116fb20
// CombatDisableActionController::GetObjectType   combatbehaviormisc.cpp:37
namespace f4m_14116fb30 {
extern uint32_t DAT_145ad9b94, DAT_145ad9b90;
extern const char DAT_142d71c88[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatDisableActionController; caches the registered type ID.
uint32_t CombatDisableActionController_GetObjectType() {
    if (!(DAT_145ad9b94 & 1)) {
        DAT_145ad9b94 |= 1;
        return DAT_145ad9b90 = CombatObjectBase_GenerateClassType(DAT_142d71c88);
    }
    return DAT_145ad9b90;
}
}   // namespace f4m_14116fb30

// @f4 0x14116fcf0
// <lambda_22b4460330db9b0fa76196f0e02b73c8>::operator()   combatbehaviormisc.cpp:438
namespace f4m_14116fd00 {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    uint8_t formHeader[0x20];
    ReferenceCount count;
};

struct SaveWriter;
struct SavedTransform;

struct SaveContext
{
    SaveWriter* writer;
};

struct ParentWriter
{
    SaveContext* context;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, Reference** reference);
void BGSSaveGameBuffer_SaveFormID(SaveWriter* writer, Reference* parent, bool force);
void AITimeStamp_SaveGame(SavedTransform* transform, SaveWriter* writer);

struct ParentReference
{
    Reference* pointer;
    ParentReference() : pointer(0) {}

    void Release()
    {
        if (pointer)
            pointer->count.Release();
    }
};

inline void WriteParent(SaveWriter* writer, uint32_t handle)
{
    ParentReference resolved;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &resolved.pointer);
    ParentReference parent = resolved;
    BGSSaveGameBuffer_SaveFormID(writer, parent.pointer, false);
    parent.Release();
}

uint32_t lambda_22b44603_op_call(ParentWriter* visitor, const uint32_t& parentHandle, SavedTransform* transform)
{
    WriteParent(visitor->context->writer, parentHandle);
    AITimeStamp_SaveGame(transform, visitor->context->writer);
    return 1;
}
}   // namespace f4m_14116fd00

// @f4 0x14116fd80
// CombatPathingGoalPolicyReturnToCombatArea::IsGoal   combatbehaviormisc.cpp:622
namespace f4m_14116fd90 {
// src: PC_PDB_2019 0x14116fd90 (declaration types; members are read and written at byte offsets)

bool CombatUtilities_FindValidNavmeshLocation(uint8_t*, float, uint8_t, uint8_t*);
void BSPathingLocation_ctor(uint8_t*, uint8_t*);
void BSPathingLocation_dtor(uint8_t*);

bool CombatPathingGoalPolicyReturnToCombatArea_IsGoal(uint8_t* self, uint8_t* a1)
{
    uint64_t l38[6];
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    uint8_t t5;
    float t6;
    bool r7;
    uint64_t t8;
    uint64_t t9;
    uint64_t r10;
    uint8_t* t11;
    float t12;
    float t13;
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint64_t, float))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x38))(t0, ((uint64_t)a1 + (uint64_t)0x10), 0.0f);
    if (((uint8_t)r2 != (uint8_t)0x0)) {
        *(uint32_t*)(self + 0x30) = *(uint32_t*)(a1 + 0x10);
        *(uint32_t*)(self + 0x34) = *(uint32_t*)(a1 + 0x14);
        *(uint32_t*)(self + 0x38) = *(uint32_t*)(a1 + 0x18);
        BSPathingLocation_ctor(((uint8_t*)l38), a1);
        t3 = *(uint64_t*)(self);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x170);
        t5 = *(uint8_t*)((uint8_t*)(uint8_t*)t4 + 0xdc);
        t6 = *(float*)((uint8_t*)(uint8_t*)t4 + 0xc0);
        r7 = CombatUtilities_FindValidNavmeshLocation(((uint8_t*)l38), t6, (uint8_t)t5, ((uint8_t*)l38));
        if (((uint8_t)r7 != (uint8_t)0x0)) {
            t8 = *(uint64_t*)(self + 0x28);
            t9 = *(uint64_t*)((uint8_t*)(uint8_t*)t8);
            r10 = ((uint64_t (*)(uint64_t, uint8_t*, float))*(uint8_t**)((uint8_t*)(uint8_t*)t9 + 0x38))(t8, ((uint8_t*)l38), 0.0f);
            t11 = *(uint8_t**)((uint8_t*)(uint8_t*)t9 + 0x38);
            if (((uint8_t)r10 != (uint8_t)0x0)) {
                t12 = *(float*)((uint8_t*)l38 + 0x4);
                *(float*)(self + 0x30) = *(float*)((uint8_t*)l38);
                t13 = *(float*)((uint8_t*)l38 + 0x8);
                *(float*)(self + 0x34) = t12;
                *(float*)(self + 0x38) = t13;
                v0 = r10;
            } else {
                v0 = (uint64_t)0;
            }
            v1 = v0;
        } else {
            v1 = 0;
        }
        BSPathingLocation_dtor(((uint8_t*)l38));
        return true;
    } else {
        if ((*(uint64_t*)(a1) == *(uint64_t*)(self + 0x8))) {
            if ((*(uint16_t*)(a1 + 0x8) == (uint16_t)*(uint16_t*)(self + 0x10))) {
                *(uint32_t*)(self + 0x30) = *(uint32_t*)(self + 0x18);
                *(uint32_t*)(self + 0x34) = *(uint32_t*)(self + 0x1c);
                *(uint32_t*)(self + 0x38) = *(uint32_t*)(self + 0x20);
                return true;
            } else {
                return false;
            }
        } else {
            return false;
        }
    }
}
}   // namespace f4m_14116fd90

// @f4 0x141174360
// CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea,Comb   combatpathbuilder.inl:203
namespace f4m_141174370 {
extern "C" void CombatNavmeshSearch_ctor(void* self);
extern "C" void CombatPathingGoalPolicyLocation_SetupGoal(void* self, void* arg);
extern "C" void CombatPathingSearchPolicyStandard_Setup(void* self, void* arg);
extern "C" float CombatTunnelPathController_CalculateTunnelCost(void* self);
extern "C" void* DAT_142d735b8;

struct Cls_141174370 {
    void* vtable;
    uint8_t unk08[0x168];
    void* unk170;
    uint8_t unk178[0x50];
    uint32_t unk1c8;
    void* unk1d0;
    uint8_t unk1d8[0x20];
    void* unk1f8;
    uint8_t unk200[0x10];
    void* unk210;
    void* unk218;
    uint32_t unk220;
    uint8_t unk224;
    uint8_t unk225[3];
    uint32_t unk228;
    uint8_t unk22c;
    uint8_t unk22d[3];
};

struct Sub_141174370 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15[3];
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" Cls_141174370* CombatNavmeshSearchT_ctor_2(Cls_141174370* self)
{
    CombatNavmeshSearch_ctor(self);
    self->unk1d0 = nullptr;
    self->unk1f8 = nullptr;
    Sub_141174370* rdi = reinterpret_cast<Sub_141174370*>(reinterpret_cast<uint8_t*>(self) + 0x210);
    rdi->unk00 = nullptr;
    rdi->unk08 = nullptr;
    rdi->unk14 = 0;
    rdi->unk18 = 0;
    rdi->unk1c = 0;
    rdi->unk10 = 0x10000;
    void* p170 = self->unk170;
    self->vtable = &DAT_142d735b8;
    void** vtbl = *reinterpret_cast<void***>(p170);
    bool ok = reinterpret_cast<bool(*)(void*, void*)>(vtbl[8])(p170, self);
    if (!ok) {
        self->unk1c8 = 2;
    }
    self->unk1d0 = self;
    void* p170b = self->unk170;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    CombatPathingGoalPolicyLocation_SetupGoal(&self->unk1d0, p170b);
    void* p = self->unk1d0;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x168);
    void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x10);
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0xad) = 1;
    CombatPathingSearchPolicyStandard_Setup(rdi, self);
    void* s = rdi->unk00;
    void* t = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(s) + 0x170);
    float f = CombatTunnelPathController_CalculateTunnelCost(t);
    rdi->unk1c = 0;
    *reinterpret_cast<float*>(&rdi->unk18) = f;
    return self;
}
}   // namespace f4m_141174370

// @f4 0x141183bf0
// CombatPathingGoalPolicyReturnToCombatArea::Setup   combatbehaviormisc.cpp:605
namespace f4m_141183c00 {
uint64_t CombatPathingGoalPolicyLocation_SetupGoal(uint64_t, uint64_t);

uint64_t CombatPathingGoalPolicyReturnToCombatArea_Setup(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x170);
    CombatPathingGoalPolicyLocation_SetupGoal(arg1, value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x168);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
    *reinterpret_cast<uint8_t*>(value6 + 0xad) = 1;
    return value6;
}
}   // namespace f4m_141183c00
