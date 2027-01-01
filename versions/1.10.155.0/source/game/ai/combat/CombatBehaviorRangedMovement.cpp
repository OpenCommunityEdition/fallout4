#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <cstdint>
#include "ActorState.h"
#include "NiObject.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x14118b010
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14118b020 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14118b020

// @f4 0x14118b030
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14118b040 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14118b040

// @f4 0x14118b070
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14118b080 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14118b080

// @f4 0x14118b080
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14118b090 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14118b090

// @f4 0x14118b0d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14118b0e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14118b0e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14118b0e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14118b0e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14118b0e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry14118b0e0** item)
{
    EntryManager14118b0e0* manager = DAT_1458cd0a0;
    Entry14118b0e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14118b0e0

// @f4 0x14118b120
// CombatBehaviorContextRangedMovement::CombatBehaviorContextRangedMovement   combatbehaviorrangedmovement.cpp:159
namespace f4m_14118b130 {
struct Object
{
	unsigned __int64 u0;
};
void CombatStaticBlackboard_ctor(Object* apThis);

Object* CombatBehaviorContextRangedMovement_ctor(Object* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	apThis->u0 = 0;
	return apThis;
}
}   // namespace f4m_14118b130

// @f4 0x14118b150
// CombatBehaviorContextRangedMovement::~CombatBehaviorContextRangedMovement   combatbehaviorrangedmovement.cpp:164
namespace f4m_14118b160 {
class Counted {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t refCount;
};

class Listener {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void Apply(void* target);

    uint64_t unk08;
    uint32_t offset;
};

struct SingletonArray_141195790 {
    Listener** data;
    uint64_t capacity;
    uint32_t size;
};

SingletonArray_141195790* GetSingletonArray_141195790();

class CombatBehaviorContextRangedMovement {
public:
    Counted* owner;
    ~CombatBehaviorContextRangedMovement();
};

// src: PC_PDB_2019 0x14118b160
CombatBehaviorContextRangedMovement::~CombatBehaviorContextRangedMovement()
{
    CombatBehaviorContextRangedMovement* self = this;
    Counted* old = self->owner;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
        if (remaining == 0)
            old->DeleteThis();
    }
    SingletonArray_141195790* array = GetSingletonArray_141195790();
    uint32_t count = array->size;
    if (count) {
        uint32_t i = 0;
        while (i < array->size) {
            {
                Listener* l = array->data[i];
                l->Apply((uint8_t*)self + l->offset);
                ++i;
            }
        }
    }
}
}   // namespace f4m_14118b160

// @f4 0x14118b500
// CombatBehaviorContextRangedMovement::SaveGame   combatbehaviorrangedmovement.cpp:209
namespace f4m_14118b510 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void CombatStaticBlackboard_SaveGame();
void CombatObjectT_Save(unsigned __int64, unsigned __int64);

void CombatBehaviorContextRangedMovement_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatStaticBlackboard_SaveGame();
	CombatObjectT_Save(auiArg1, apThis->u0);
}
}   // namespace f4m_14118b510

// @f4 0x14118b530
// CombatBehaviorContextRangedMovement::LoadGame   combatbehaviorrangedmovement.cpp:219
namespace f4m_14118b540 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* CombatObjectT_Load(LoadSource* a_source);

class LoadedObject_14118b540;

void CombatStaticBlackboard_LoadGame(LoadedObject_14118b540* a_object, LoadSource* a_source);

// Loads the first part through CombatStaticBlackboard_LoadGame, then the object pointer at +0 from the source.
class LoadedObject_14118b540
{
public:
	void CombatBehaviorContextRangedMovement_LoadGame(LoadSource* a_source);

	NiPointer<NiRefObject> m_object;  // 00
};

void LoadedObject_14118b540::CombatBehaviorContextRangedMovement_LoadGame(LoadSource* a_source)
{
	CombatStaticBlackboard_LoadGame(this, a_source);
	m_object = CombatObjectT_Load(a_source);
}
}   // namespace f4m_14118b540

// @f4 0x14118be00
// CombatBehaviorStrafe::Update   combatbehaviorrangedmovement.cpp:303
namespace f4m_14118be10 {
// Updates the node (virtual slot 5), then, unless its state (+0x14) is one of 1..4 and CombatBehavior_CheckTargetChanged disagrees,
// signals the thread's current context (thread-local at +0x8f0, CombatBehaviorThread_Ascend). Real names unknown.

struct ThreadContext14118be10;
void CombatBehaviorThread_Ascend(ThreadContext14118be10* context);

// The thread's current context object (a field of the thread-local block).
extern __declspec(thread) ThreadContext14118be10* CombatBehaviorController_pCurrentThread;

class Node14118be10
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Update();   // slot 5

    char unk08[0x14 - 0x08];
    uint32_t state;   // 14
};

struct Runner14118be10
{
    void Step();
    bool CombatBehavior_CheckTargetChanged();

    Node14118be10* node;   // 00
};

void Runner14118be10::Step()
{
    node->Update();
    if (node->state - 1 > 3 || CombatBehavior_CheckTargetChanged())
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14118be10

// @f4 0x14118be60
// CombatBehaviorStrafe::Exit   combatbehaviorrangedmovement.cpp:312
namespace f4m_14118be70 {
extern "C" unsigned tls_index;  // _tls_index

struct Actor;
struct CombatPath;

// A pointer handle: its 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The handle plus its cached smart pointer and the original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern "C" unsigned char BSUntypedPointerHandle_hNull[];  // hNull handle bits  // src: PDB 1.10.155

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle* handle, CombatHandlePtr* result);
extern "C" void CombatController_ClearStance(void* controller);
extern "C" float CombatAIFormulas_CalcStrafeDelayTime(Actor* actor);
extern "C" float AITimer_fTimer;
extern "C" unsigned DAT_145ad9e28;

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;
};

// src: PDB 1.10.155
struct CombatContact
{
    char pad0[0x68];
    unsigned contactBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct CombatBehaviorController
{
    char pad0[0x68];
    CombatContact* pContact;
};

// src: PDB 1.10.155
struct CombatTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

union EntryStorage
{
    CombatTimerEntry* external;
    CombatTimerEntry inlineEntries[1];
};

// src: PDB 1.10.155
struct CombatTimerArray
{
    void* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    EntryStorage storage;
};

// src: PDB 1.10.155
struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    unsigned timerIndex;
    char pad134[0x14];
    unsigned stateFlag;
    char pad14C[0xC];
    CombatBehaviorController* pController;
};

extern "C" __declspec(thread) ThreadCombatState* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (AITimer value written to the restriction timer)
struct TimerValue
{
    float fTimer;
    float fTargetTime;
};

// CombatBehaviorStrafe::Exit  // src: PC_PDB_2019 0x14118be70
struct CombatBehaviorStrafe
{
    void Exit();
};

void CombatBehaviorStrafe::Exit()
{
    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->pController->pContact);

    CombatContact* contact = CombatBehaviorController_pCurrentThread->pController->pContact;
    unsigned rawBits = contact->contactBits;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->attacker;

    ActorHandle* selected = (ActorHandle*)BSUntypedPointerHandle_hNull;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr attackerPtr;
    attackerPtr.savedAttacker = attacker;
    attackerPtr.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&attackerPtr.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(handle, &attackerPtr);
        heldActor = attackerPtr.spObject;
        current = heldActor;
        attackerPtr.pObject = heldActor;
    }
    else
    {
        attackerPtr.pObject = current;
    }

    if (current != nullptr && CombatBehaviorController_pCurrentThread->stateFlag != 1)
    {
        float delay = CombatAIFormulas_CalcStrafeDelayTime(current);
        ThreadCombatState* state = CombatBehaviorController_pCurrentThread;
        CombatTimerArray* timers = state->timerArray;

        CombatTimerEntry* entries;
        if (timers->flags & 0x80000000u)
            entries = timers->storage.inlineEntries;
        else
            entries = timers->storage.external;

        unsigned targetOffset = entries[state->timerIndex].offset;

        TimerValue value;
        value.fTimer = AITimer_fTimer;
        value.fTargetTime = delay;
        unsigned char* destination = (unsigned char*)timers->base + DAT_145ad9e28 + targetOffset;
        *(__int64*)destination = *(__int64*)&value;
    }

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14118be70

// @f4 0x14118bfd0
// CombatBehaviorStrafe::LoadGame   combatbehaviorrangedmovement.cpp:334
namespace f4m_14118bfe0 {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct ObjectHolder
{
    RefCounted* object;
};

RefCounted* CombatObjectT_Load(void* source);

void CombatBehaviorStrafe_LoadGame(ObjectHolder* holder, void* source)
{
    RefCounted* newObject = CombatObjectT_Load(source);
    RefCounted* oldObject = holder->object;
    if (oldObject == newObject)
        return;
    if (newObject != NULL)
        _InterlockedIncrement(&newObject->refCount);
    holder->object = newObject;
    if (oldObject != NULL)
    {
        if (_InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->unknown008();
    }
}
}   // namespace f4m_14118bfe0

// @f4 0x14118c690
// CombatBehaviorMaintainOptimalRange::Enter   combatbehaviorrangedmovement.cpp:490
namespace f4m_14118c6a0 {
// One entry of the thread's context stack (names are guesses).
struct CombatBehaviorContextEntry
{
    void* pNode;          // +00 meaning unknown
    uint32_t uiOffset;    // +08 offset of the context in the stack buffer
};

// The thread's context stack: one buffer that holds the contexts, and the entries that locate them.
// Names are guesses; the entry array keeps a small local buffer (flag in the top bit of its capacity).
class CombatBehaviorContextStack
{
public:
    char* pBuffer;                       // +00
    uint64_t uiUnknown08;                // meaning unknown
    uint32_t uiEntryCapacity;            // +10 top bit set: entries are in the local buffer
    uint32_t uiUnknown14;                // meaning unknown
    union
    {
        CombatBehaviorContextEntry* pHeapEntries;      // +18
        CombatBehaviorContextEntry kLocalEntries[1];   // +18
    };

    const CombatBehaviorContextEntry* GetEntries() const
    {
        return (uiEntryCapacity & 0x80000000) ? kLocalEntries : pHeapEntries;
    }

    template <class T>
    T* GetAt(uint32_t auiIndex) const
    {
        return (T*)(pBuffer + GetEntries()[auiIndex].uiOffset);
    }
};

// The current context: the stack that holds it and its entry index (names are guesses).
struct CombatBehaviorContextRef
{
    CombatBehaviorContextStack* pStack;  // +00
    uint32_t uiIndex;                    // +08

    template <class T>
    T* Get() const
    {
        return pStack->GetAt<T>(uiIndex);
    }
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown0;  // meaning unknown
    uint64_t uiUnknown8;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    CombatBehaviorContextRef kContext;              // +128

    void Ascend();
    void SetFailed(bool abValue);

    template <class T>
    T* GetCurrentContext() const
    {
        CombatBehaviorContextRef kRef = kContext;
        return kRef.Get<T>();
    }
};

// The behavior thread that is updating on this thread (name is a guess).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Current AI time in seconds (name is a guess).
extern float AITimer_fTimer;

// Offset of the path timer inside the ranged movement context (name is a guess).
extern uint32_t DAT_145ad9e60;

// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04

    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }

    void Stop()
    {
        fStartTime = -FLT_MAX;
        fDuration = -FLT_MAX;
    }

    bool IsStarted() const
    {
        return fDuration > -FLT_MAX;
    }

    bool IsExpired() const
    {
        return AITimer_fTimer - fStartTime >= fDuration;
    }
};

class CombatBehaviorContextRangedMovement
{
};

class CombatBehaviorAction
{
};

template <class Context, class Action>
class CombatBehaviorContextChild
{
public:
    Context* GetContext() const
    {
        return CombatBehaviorController_pCurrentThread->GetCurrentContext<Context>();
    }
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatPath;
struct NiPoint3 { float fX; float fY; float fZ; };
template <class T> class NiPointer { public: T* m_pObject; };

class CombatBehaviorMaintainOptimalRange : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement>
{
public:
    NiPointer<CombatPath> spPath;  // +00
    AITimer CheckPathTimer;        // +08
    NiPoint3 TargetLocation;       // +10

    void Enter();

protected:
    bool CreatePath();
};

// src: PC_PDB_2019 0x14118c6a0
void CombatBehaviorMaintainOptimalRange::Enter()
{
    const AITimer* pTimer = (const AITimer*)((char*)GetContext() + DAT_145ad9e60);
    if (pTimer->IsExpired() && CreatePath())
        return;

    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_14118c6a0

// @f4 0x14118cc30
// CombatBehaviorMaintainOptimalRange::SaveGame   combatbehaviorrangedmovement.cpp:755
namespace f4m_14118cc40 {
uint64_t AITimer_SaveGame(uint64_t);
uint64_t CombatObjectT_Save(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorMaintainOptimalRange_SaveGame(uint64_t arg1, uint64_t arg2)
{
    AITimer_SaveGame((arg1 + 8));
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg1);
    CombatObjectT_Save(arg2, value411);
    const float value521 = *reinterpret_cast<const float*>(arg1 + 0x10);
    const float value571 = *reinterpret_cast<const float*>(arg1 + 0x14);
    const float value621 = *reinterpret_cast<const float*>(arg1 + 0x18);
    const uint32_t value681 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value741 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value681 + 12) <= value741)) {
        BGSSaveGameBuffer_ExpandBuffer(arg2, (value681 + 12));
    }
    const uint32_t value891 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<float*>((static_cast<uint64_t>(value891) + value921)) = value521;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value891) + value921) + 0x4) = value571;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value891) + value921) + 0x8) = value621;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value681 + 12);
    return (static_cast<uint64_t>(value891) + value921);
}
}   // namespace f4m_14118cc40

// @f4 0x14118ccd0
// CombatBehaviorMaintainOptimalRange::LoadGame   combatbehaviorrangedmovement.cpp:767
namespace f4m_14118cce0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};


struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load(void* a_source);
void AITimer_LoadGame(Member08* a_member, void* a_source);
void BGSLoadGameBuffer_LoadDataEndian(void* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// A reference-counted pointer at +0, a member at +8 and a point at +0x10, all set from one source by CombatBehaviorMaintainOptimalRange_LoadGame.
struct PointerMemberPoint_14118cce0
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08
	NiPoint3               m_point;    // 10

	void CombatBehaviorMaintainOptimalRange_LoadGame(void* a_source);
};

void PointerMemberPoint_14118cce0::CombatBehaviorMaintainOptimalRange_LoadGame(void* a_source)
{
	AITimer_LoadGame(&m_member, a_source);
	m_pointer = CombatObjectT_Load(a_source);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_point, 12, 4);
}
}   // namespace f4m_14118cce0

// @f4 0x14118e3e0
// CombatBehaviorAcquireOptimalRange::SaveGame   combatbehaviorrangedmovement.cpp:856
namespace f4m_14118e3f0 {
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save(void*, void*);

void CombatBehaviorAcquireOptimalRange_SaveGame(void* apArg1, void* apArg2)
{
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_14118e3f0

// @f4 0x14118e420
// CombatBehaviorAcquireOptimalRange::LoadGame   combatbehaviorrangedmovement.cpp:866
namespace f4m_14118e430 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load(void* a_source);
void AITimer_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by CombatBehaviorAcquireOptimalRange_LoadGame.
struct PointerAndMember_14118e430
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void CombatBehaviorAcquireOptimalRange_LoadGame(void* a_source);
};

void PointerAndMember_14118e430::CombatBehaviorAcquireOptimalRange_LoadGame(void* a_source)
{
	NiRefObject* object = CombatObjectT_Load(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	AITimer_LoadGame(&m_member, a_source);
}
}   // namespace f4m_14118e430

// @f4 0x14118ecc0
// CombatBehaviorAdjustRange::Update   combatbehaviorrangedmovement.cpp:962
namespace f4m_14118ecd0 {
// Notifies the object, then, unless its state (1-4) is rejected by the per-state check, has the thread's current context handle
// the update.

class StatefulObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Notify();  // slot 5

	uint64_t unk08;   // 08
	uint32_t unk10;   // 10
	uint32_t state;   // 14
};

struct ThreadContext
{
	void CombatBehaviorThread_Ascend();
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;  // the thread's context

struct StateUpdater
{
	bool CombatBehavior_CheckTargetChanged(uint32_t a_index);  // checks state index 0-3
	void CombatBehaviorAdjustRange_Update();

	StatefulObject* object;  // 00
};

void StateUpdater::CombatBehaviorAdjustRange_Update()
{
	object->Notify();
	uint32_t index = object->state - 1;
	if (index > 3 || CombatBehavior_CheckTargetChanged(index))
		CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Ascend();
}
}   // namespace f4m_14118ecd0

// @f4 0x14118ed20
// CombatBehaviorAdjustRange::Exit   combatbehaviorrangedmovement.cpp:971
namespace f4m_14118ed30 {
extern "C" unsigned tls_index;  // _tls_index

struct Actor;
struct CombatPath;

// A pointer handle: its 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The handle plus its cached smart pointer and the original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern "C" unsigned char BSUntypedPointerHandle_hNull[];  // hNull handle bits  // src: PDB 1.10.155

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle* handle, CombatHandlePtr* result);
extern "C" void CombatController_ClearStance(void* controller);
extern "C" float CombatAIFormulas_CalcAdjustRangeDelayTime(Actor* actor);
extern "C" float AITimer_fTimer;
extern "C" unsigned DAT_145ad9e60;

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;
};

// src: PDB 1.10.155
struct CombatContact
{
    char pad0[0x68];
    unsigned contactBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct CombatBehaviorController
{
    char pad0[0x68];
    CombatContact* pContact;
};

// src: PDB 1.10.155
struct CombatTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

union EntryStorage
{
    CombatTimerEntry* external;
    CombatTimerEntry inlineEntries[1];
};

// src: PDB 1.10.155
struct CombatTimerArray
{
    void* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    EntryStorage storage;
};

// src: PDB 1.10.155
struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    unsigned timerIndex;
    char pad134[0x14];
    unsigned stateFlag;
    char pad14C[0xC];
    CombatBehaviorController* pController;
};

extern "C" __declspec(thread) ThreadCombatState* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (AITimer value written to the restriction timer)
struct TimerValue
{
    float fTimer;
    float fTargetTime;
};

// CombatBehaviorAdjustRange::Exit  // src: PC_PDB_2019 0x14118ed30
struct CombatBehaviorAdjustRange
{
    void Exit();
};

void CombatBehaviorAdjustRange::Exit()
{
    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->pController->pContact);

    CombatContact* contact = CombatBehaviorController_pCurrentThread->pController->pContact;
    unsigned rawBits = contact->contactBits;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->attacker;

    ActorHandle* selected = (ActorHandle*)BSUntypedPointerHandle_hNull;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr attackerPtr;
    attackerPtr.savedAttacker = attacker;
    attackerPtr.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&attackerPtr.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(handle, &attackerPtr);
        heldActor = attackerPtr.spObject;
        current = heldActor;
        attackerPtr.pObject = heldActor;
    }
    else
    {
        attackerPtr.pObject = current;
    }

    if (current != nullptr && CombatBehaviorController_pCurrentThread->stateFlag != 1)
    {
        float delay = CombatAIFormulas_CalcAdjustRangeDelayTime(current);
        ThreadCombatState* state = CombatBehaviorController_pCurrentThread;
        CombatTimerArray* timers = state->timerArray;

        CombatTimerEntry* entries;
        if (timers->flags & 0x80000000u)
            entries = timers->storage.inlineEntries;
        else
            entries = timers->storage.external;

        unsigned targetOffset = entries[state->timerIndex].offset;

        TimerValue value;
        value.fTimer = AITimer_fTimer;
        value.fTargetTime = delay;
        unsigned char* destination = (unsigned char*)timers->base + DAT_145ad9e60 + targetOffset;
        *(__int64*)destination = *(__int64*)&value;
    }

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14118ed30

// @f4 0x14118ee90
// CombatBehaviorAdjustRange::LoadGame   combatbehaviorrangedmovement.cpp:993
namespace f4m_14118eea0 {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct ObjectHolder
{
    RefCounted* object;
};

RefCounted* CombatObjectT_Load(void* source);

void CombatBehaviorAdjustRange_LoadGame(ObjectHolder* holder, void* source)
{
    RefCounted* newObject = CombatObjectT_Load(source);
    RefCounted* oldObject = holder->object;
    if (oldObject == newObject)
        return;
    if (newObject != NULL)
        _InterlockedIncrement(&newObject->refCount);
    holder->object = newObject;
    if (oldObject != NULL)
    {
        if (_InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->unknown008();
    }
}
}   // namespace f4m_14118eea0

// @f4 0x14118ef20
// <lambda_d2b1512f9c373f8495789fe81798445d>::operator()   combatpathingrequest.h:70
namespace f4m_14118ef30 {
struct Node_14118ef30
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14118ef30* a_node, Node_14118ef30* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_14118ef30
{
    Node_14118ef30* node;
};

uint32_t lambda_d2b1512f_op_call(NodeRef_14118ef30* a_this, Node_14118ef30* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14118ef30

// @f4 0x14118ef90
// <lambda_e522cdb21286caab6799c0acc8f085f8>::operator()   combatpathingrequest.h:71
namespace f4m_14118efa0 {
struct Node_14118efa0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14118efa0* a_node, Node_14118efa0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_14118efa0
{
    Node_14118efa0* node;
};

uint32_t lambda_e522cdb2_op_call(NodeRef_14118efa0* a_this, Node_14118efa0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14118efa0

// @f4 0x14118f000
// <lambda_3290223cd5ff946312795df45d89ae39>::operator()   combatpathingrequest.h:72
namespace f4m_14118f010 {

typedef bool (*FUN_14118f010_Test)(unsigned char* item, unsigned char* other);

extern FUN_14118f010_Test** CombatMathUtilities_pCheckIntersectionFunctionArray;

int lambda_3290223c_op_call(unsigned char** owner, unsigned char* item)
{
    if (item[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[item[2]][other[2]](item, other);
        if (result != (unsigned char)(item[3] & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_14118f010

// @f4 0x141190160
// <lambda_9990e42730212ec05e8be4b4fea9c77f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141190170 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_9990e427_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141190170

// @f4 0x1411901e0
// <lambda_dc7de07a0477077ed4e87e7307029813>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411901f0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_dc7de07a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411901f0

// @f4 0x141190270
// <lambda_0625b9c9c5cc16e8b2c76c961255316f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141190280 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0625b9c9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141190280

// @f4 0x141190290
// <lambda_0625b9c9c5cc16e8b2c76c961255316f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411902a0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_0625b9c9(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1411902a0

// @f4 0x1411902e0
// <lambda_36dc13d7072fb7594d18b50d7a5c7ca2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411902f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_36dc13d7_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1411902f0

// @f4 0x141190330
// <lambda_36dc13d7072fb7594d18b50d7a5c7ca2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141190340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_36dc13d7(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141190340

// @f4 0x1411903d0
// <lambda_07bf5ba0794bde6196870bfcf34f90d1>::operator()   combatsharedpath.inl:260
namespace f4m_1411903e0 {
struct Reference_140853bf0;

struct Object_1411903e0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1411903e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1411903e0 handleRef;
};

struct PathSource_1411903e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1411903e0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1411903e0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1411903e0 {
    Params_1411903e0* params;
};

struct __declspec(align(16)) ReferenceHolder_1411903e0 {
    Reference_1411903e0* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t*,Reference_140853bf0**);
float CombatUtilities_CalculateDistanceSquared(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_1411903e0(const PathSource_1411903e0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1411903e0(const Filter_1411903e0* self, Reference_1411903e0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_140853bf0*)reference, PointsOrNull_1411903e0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411903e0
int lambda_07bf5ba0_op_call(Filter_1411903e0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1411903e0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_1411903e0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1411903e0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1411903e0

// @f4 0x1411904a0
// <lambda_2614a4ee5f8c1b6a2f8e016ba4f34b84>::operator()   combatsharedpath.inl:260
namespace f4m_1411904b0 {
struct Reference_140853bf0;

struct Object_1411904b0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1411904b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1411904b0 handleRef;
};

struct PathSource_1411904b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1411904b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1411904b0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1411904b0 {
    Params_1411904b0* params;
};

struct __declspec(align(16)) ReferenceHolder_1411904b0 {
    Reference_1411904b0* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t*,Reference_140853bf0**);
float CombatUtilities_CalculateDistanceSquared(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_1411904b0(const PathSource_1411904b0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1411904b0(const Filter_1411904b0* self, Reference_1411904b0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_140853bf0*)reference, PointsOrNull_1411904b0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411904b0
int lambda_2614a4ee_op_call(Filter_1411904b0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1411904b0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_1411904b0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1411904b0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1411904b0

// @f4 0x141190590
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>::CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget><CombatBehaviorExpression<Combat   combatbehavior.h:113
namespace f4m_1411905a0 {
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* self);
extern "C" void CombatBehaviorIdle_ctor(void* self, float value);

struct Cls_1411905a0 {
    uint8_t unk00[8];
    float unk08;
    float unk0c;
};

extern "C" Cls_1411905a0* CombatBehaviorComposite_ctor(Cls_1411905a0* self, void** obj)
{
    void* r = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(reinterpret_cast<uint8_t*>(obj) + 8);
    float value = reinterpret_cast<float (*)(void*)>(*obj)(r);
    CombatBehaviorIdle_ctor(self, value);
    self->unk08 = -3.4028234663852886e38f;
    self->unk0c = -3.4028234663852886e38f;
    return self;
}
}   // namespace f4m_1411905a0

// @f4 0x1411905e0
// CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const>,OpNot> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_1411905f0 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: an object holding a test callback first
struct PartNegatedOwner {
    bool (*test)(void* part);   // 00
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartNegatedOwner* owner);   // finds the object

// src: the function's name is not known. Returns 1 when the owner's callback fails for the found object's +0x128
// part (or null), else 0.
uint32_t CombatBehaviorExpression_op_lessunsigned(PartNegatedOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->test(object ? object->part : 0) ? 0 : 1;
}
}   // namespace f4m_1411905f0

// @f4 0x141190620
// CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const>,OpNot>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:50
namespace f4m_141190630 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: an object holding a test callback first
struct PartNegatedOwner {
    bool (*test)(void* part);   // 00
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartNegatedOwner* owner);   // finds the object

// src: the function's name is not known. Returns 1 when the owner's callback fails for the found object's +0x128
// part (or null), else 0.
uint32_t CombatBehaviorUnaryExpression_op_lessunsigned(PartNegatedOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->test(object ? object->part : 0) ? 0 : 1;
}
}   // namespace f4m_141190630

// @f4 0x141190700
// BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>::Add<CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextB   bstarray.inl:629
namespace f4m_141190710 {
// BSTArray<void*, BSTArrayHeapAllocator>.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void** items() const { return static_cast<void**>(data); }

    uint32_t BSTArray_Add(void* item);
};

// push_back: grows the array by one slot and stores the pointer in it; returns the index or 0xffffffff.
uint32_t PointerArray::BSTArray_Add(void* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != (uint32_t)-1)
        new (&items()[index]) void*(item);
    return index;
}
}   // namespace f4m_141190710

// @f4 0x141190760
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::Add<NiPoint3,float>   bstarray.inl:641
namespace f4m_141190770 {
// src: PC_PDB_2019 0x141190770

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};

template <class T, class U>
struct BSTTuple
{
    BSTTuple(T aFirst, U aSecond) : first(aFirst), second(aSecond) {}

    T first;
    U second;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;    // 0x00
    uint32_t local : 1;        // 0x00

    union
    {
        void* heap;            // 0x08
        char stack[N];         // 0x08
    };

    uint32_t GetCapacity() const { return capacity; }
    void* GetData() { return local ? stack : heap; }
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U, class V>
    unsigned int Add(U aFirst, V aSecond)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T value(aFirst, aSecond);
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(value);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x58
};

typedef BSTTuple<NiPoint3, float> PointFloatPair;
typedef BSTArray<PointFloatPair, BSTSmallArrayHeapAllocator<80>> PointFloatArray;

template unsigned int PointFloatArray::Add<NiPoint3, float>(NiPoint3 aFirst, float aSecond);
}   // namespace f4m_141190770

// @f4 0x1411908b0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase>::AddMember<AITimer>   combatblackboard.inl:725
namespace f4m_1411908c0 {
void CombatStaticBlackboardMemberArray_AddMember(void*, void*, uint32_t);
void* BSTSingletonImplicit_QInstance(void*);

void CombatBehaviorStaticBlackboardBase_AddMember(void* object)
{
    CombatStaticBlackboardMemberArray_AddMember(BSTSingletonImplicit_QInstance(object), object, 8);
}
}   // namespace f4m_1411908c0

// @f4 0x1411908e0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase> >::AddMember<AITimer>   combatblackboard.inl:541
namespace f4m_1411908f0 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
	char pad14[0x4];
	unsigned int u18;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Elem2_0
{
	Arg1* p0;
};



void CombatStaticBlackboardMemberArray_AddMember(Object* apThis, Arg1* apArg1, unsigned int auiArg2)
{
	unsigned int v0 = apThis->u18 + (unsigned int)auiArg2;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	apArg1->u10 = (v0 + 3) & 0xfffffffc;
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, apThis->k0.capacity, 8);
	Elem2_0* v3;
	v3 = (Elem2_0*)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)((Elem2_0*)apThis->k0.data);
	Elem2_0* v2 = (Elem2_0*)&v1[(unsigned __int64)((unsigned int)r0)];
	if (v2)
	{
	v2->p0 = apArg1;
	}
	v3 = (Elem2_0*)v1;
	}
	apThis->u18 = apThis->u18 + ((((v0 + 3) & 0xfffffffc) - v0) + 8);
}
}   // namespace f4m_1411908f0

// @f4 0x141190970
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const>,OpNot> > >   combatbehaviortree.h:72
namespace f4m_141190980 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_141190980

// @f4 0x141190990
// CombatBehaviorTree::AddValueNodeF<CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget> >    combatbehaviortree.h:75
namespace f4m_1411909a0 {
void CombatBehaviorTree_AddValueNodeT_2(void* apThis);

void* CombatBehaviorTree_AddValueNodeF(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_2(apThis);
	return apThis;
}
}   // namespace f4m_1411909a0

// @f4 0x1411909b0
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const>,OpNot> > >   combatbehaviortree.inl:86
namespace f4m_1411909c0 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d74b48;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &DAT_142d74b48;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_op_assign(&owner->field_08, BSFixedString_ctor(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace f4m_1411909c0

// @f4 0x141190ba0
// CombatBehaviorStack::Allocate<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >   combatbehaviorstack.inl:74
namespace f4m_141190bb0 {
struct CombatBehaviorStack;

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);

// Four running maxima, starting at the lowest float.
struct MaxValues
{
    float values[4];

    MaxValues()
    {
        values[0] = -FLT_MAX;
        values[1] = -FLT_MAX;
        values[2] = -FLT_MAX;
        values[3] = -FLT_MAX;
    }
};

// Where a value lives on the stack.
struct StackRef
{
    CombatBehaviorStack* stack;
    uint32_t offset;

    StackRef(CombatBehaviorStack* stack, uint32_t offset) : stack(stack), offset(offset) {}
};

// Byte stack the behavior tree keeps its values on.
struct CombatBehaviorStack
{
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t top;       // 0x0c

    StackRef CombatBehaviorStack_Allocate();
};

// Pushes a fresh set of maxima and returns where it lives.
StackRef CombatBehaviorStack::CombatBehaviorStack_Allocate()
{
    uint32_t newTop = top + sizeof(MaxValues);
    CombatBehaviorStack_CheckBuffer(this, newTop);
    uint32_t offset = top;
    StackRef ref(this, offset);
    top = newTop;
    new (data + offset) MaxValues();
    return ref;
}
}   // namespace f4m_141190bb0

// @f4 0x141190c10
// CombatBehaviorStack::Allocate<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget> >   combatbehaviorstack.inl:74
namespace f4m_141190c20 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorIdle_ctor(uint64_t, float);

extern float DAT_142c5fdb0;

uint64_t CombatBehaviorStack_Allocate_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 16));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 16);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    const float value8 = DAT_142c5fdb0;
    CombatBehaviorIdle_ctor((static_cast<uint64_t>(value3) + value7), value8);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0xc) = 0xff7fffffu;
    return arg2;
}
}   // namespace f4m_141190c20

// @f4 0x141190c80
// CombatBehaviorStack::Allocate<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorT   combatbehaviorstack.inl:86
namespace f4m_141190c90 {
// Appends a 16-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place from the getter's current value (the getter's function applied to its
// argument's CombatBehaviorTree_CombatBehaviorAttacker_op_convert result; CombatBehaviorIdle_ctor initialises the record from it) with both limits at the lowest
// float. Real names unknown.

struct GetterArgument141190c90
{
    void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert() const;
};

struct Getter141190c90
{
    float operator()() const { return function(argument.CombatBehaviorTree_CombatBehaviorAttacker_op_convert()); }

    float (*function)(void* object);   // 00
    GetterArgument141190c90 argument;  // 08
};

struct Record141190c90
{
    void Init(const Getter141190c90& getter)
    {
        CombatBehaviorIdle_ctor(getter());
        lower = -3.402823466e+38f;
        upper = -3.402823466e+38f;
    }

    void CombatBehaviorIdle_ctor(float value);

    void* unk00;   // 00
    float lower;   // 08
    float upper;   // 0c
};

struct ByteBuffer141190c90;

struct RecordRef141190c90
{
    ByteBuffer141190c90* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer141190c90
{
    RecordRef141190c90 Append(const Getter141190c90& getter);
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef141190c90 ByteBuffer141190c90::Append(const Getter141190c90& getter)
{
    uint32_t newSize = size + sizeof(Record141190c90);
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = size;
    size = newSize;
    RecordRef141190c90 ref;
    ref.buffer = this;
    ref.offset = offset;
    Record141190c90* record = (Record141190c90*)(data + offset);
    if (record)
        record->Init(getter);
    return ref;
}
}   // namespace f4m_141190c90

// @f4 0x141190d00
// CombatBehaviorStack::Allocate<CombatBehaviorAcquireOptimalRange>   combatbehaviorstack.inl:74
namespace f4m_141190d10 {
// A 16-byte record: a pointer, then two floats that start at the lowest float.
struct RangeRecord
{
	void* unk00;
	float unk08;
	float unk0C;

	RangeRecord() : unk00(0), unk08(-3.402823466e+38F), unk0C(-3.402823466e+38F) {}
};

struct RecordBuffer;

// Where a record lies in a buffer: the buffer and the byte offset.
struct RecordHandle
{
	RecordBuffer* buffer;
	uint32_t offset;
};

// A growable byte buffer.
struct RecordBuffer
{
	char* data;      // 00
	uint32_t unk08;
	uint32_t size;   // 0C

	RecordHandle CombatBehaviorStack_Allocate_3();
};

void CombatBehaviorStack_CheckBuffer(RecordBuffer* a_buffer, uint32_t a_size);

// Adds a record at the end of the buffer (grown first) and returns where it lies.
RecordHandle RecordBuffer::CombatBehaviorStack_Allocate_3()
{
	uint32_t newSize = size + sizeof(RangeRecord);
	CombatBehaviorStack_CheckBuffer(this, newSize);
	RecordHandle handle;
	handle.buffer = this;
	handle.offset = size;
	size = newSize;
	new (data + handle.offset) RangeRecord();
	return handle;
}
}   // namespace f4m_141190d10

// @f4 0x141190d60
// CombatBehaviorStack::Allocate<CombatBehaviorAdjustRange>   combatbehaviorstack.inl:74
namespace f4m_141190d70 {
struct CommandBuffer;
void CombatBehaviorStack_CheckBuffer(CommandBuffer* buffer, uint32_t required);

struct CommandReference
{
    void* object;

    CommandReference() : object(0) {}
};

struct CommandOffset
{
    CommandBuffer* buffer;
    uint32_t offset;

    CommandOffset(CommandBuffer* owner, uint32_t start) : buffer(owner), offset(start) {}
};

struct CommandBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;

    CommandOffset CombatBehaviorStack_Allocate_4();
};

CommandOffset CommandBuffer::CombatBehaviorStack_Allocate_4()
{
    const uint32_t newSize = used + sizeof(CommandReference);
    CombatBehaviorStack_CheckBuffer(this, newSize);
    const uint32_t offset = used;
    CommandOffset command(this, offset);
    const size_t start = offset;
    used = newSize;
    new (data + start) CommandReference();
    return command;
}
}   // namespace f4m_141190d70

// @f4 0x141190db0
// CombatBehaviorStack::Allocate<CombatBehaviorChangeResourcePriority>   combatbehaviorstack.inl:74
namespace f4m_141190dc0 {
struct BufferEntry
{
    void* unk00;
    uint64_t unk08;

    BufferEntry() : unk00(0) {}
};

struct ByteBuffer;

struct BufferRef
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    void CombatBehaviorStack_CheckBuffer(uint32_t required);
    BufferRef CombatBehaviorStack_Allocate_5();
};

// Appends an empty entry to the buffer and returns its location.
BufferRef ByteBuffer::CombatBehaviorStack_Allocate_5()
{
    uint32_t newSize = size + static_cast<uint32_t>(sizeof(BufferEntry));
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferRef ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) BufferEntry();
    return ref;
}
}   // namespace f4m_141190dc0

// @f4 0x141190e00
// CombatBehaviorStack::Allocate<CombatBehaviorChangeResourcePriority,BSFixedString,enum CombatBehaviorResource::PRIORITY>   combatbehaviorstack.inl:99
namespace f4m_141190e10 {
// Appends a 16-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place from `source` and `value` (CombatBehaviorChangeResourcePriority_ctor, skipped for a null address
// like a placement new). Real names unknown.

struct Source141190e10;

struct Record141190e10
{
    void CombatBehaviorChangeResourcePriority_ctor(Source141190e10* source, uint32_t value);   // constructor

    char data[0x10];
};

struct ByteBuffer141190e10;

struct RecordRef141190e10
{
    ByteBuffer141190e10* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer141190e10
{
    RecordRef141190e10 Append(Source141190e10* source, const uint32_t& value);
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef141190e10 ByteBuffer141190e10::Append(Source141190e10* source, const uint32_t& value)
{
    uint32_t newSize = size + sizeof(Record141190e10);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef141190e10 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record141190e10* record = (Record141190e10*)(data + ref.offset);
    if (record)
        record->CombatBehaviorChangeResourcePriority_ctor(source, value);
    return ref;
}
}   // namespace f4m_141190e10

// @f4 0x141190e70
// CombatBehaviorStack::Allocate<CombatBehaviorContextRangedMovement>   combatbehaviorstack.inl:74
namespace f4m_141190e80 {
uint64_t BSTSingletonImplicit_QInstance();
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatStaticBlackboard_ctor(uint64_t);

uint64_t CombatBehaviorStack_Allocate_6(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    CombatStaticBlackboard_ctor((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    return arg2;
}
}   // namespace f4m_141190e80

// @f4 0x141190ee0
// CombatBehaviorStack::Allocate<CombatBehaviorMaintainOptimalRange>   combatbehaviorstack.inl:74
namespace f4m_141190ef0 {
struct RecordBuffer;

// Where a record lies in a buffer: the buffer and the byte offset.
struct RecordHandle
{
	RecordBuffer* buffer;
	uint32_t offset;
};

// A growable byte buffer.
struct RecordBuffer
{
	char* data;      // 00
	uint32_t unk08;
	uint32_t size;   // 0C

	RecordHandle CombatBehaviorStack_Allocate_3();
};

void CombatBehaviorStack_CheckBuffer(RecordBuffer* a_buffer, uint32_t a_size);

// A 32-byte record: a pointer and two floats that start at the lowest float, then two words the constructor leaves.
struct WideRangeRecord
{
	void* unk00;
	float unk08;
	float unk0C;
	uint64_t unk10;
	uint64_t unk18;

	WideRangeRecord() : unk00(0), unk08(-3.402823466e+38F), unk0C(-3.402823466e+38F) {}
};

// The buffer as this routine uses it: the shared RecordBuffer with the routine that adds a 32-byte record.
struct RecordBuffer_141190ef0 : RecordBuffer
{
	RecordHandle CombatBehaviorStack_Allocate_7();
};

// Adds a 32-byte record at the end of the buffer (grown first) and returns where it lies.
RecordHandle RecordBuffer_141190ef0::CombatBehaviorStack_Allocate_7()
{
	uint32_t newSize = size + sizeof(WideRangeRecord);
	CombatBehaviorStack_CheckBuffer(this, newSize);
	RecordHandle handle;
	handle.buffer = this;
	handle.offset = size;
	size = newSize;
	new (data + handle.offset) WideRangeRecord();
	return handle;
}
}   // namespace f4m_141190ef0

// @f4 0x141190f40
// CombatBehaviorStack::Allocate<CombatBehaviorStrafe>   combatbehaviorstack.inl:74
namespace f4m_141190f50 {
struct Elem8_141190f50 { uint64_t unk00_64; };

struct Iter_141190f50 {
    void* arr;
    uint32_t off;
    Iter_141190f50(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_141190f50 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter_141190f50 CombatBehaviorStack_Allocate_8();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_141190f50 Arr_141190f50::CombatBehaviorStack_Allocate_8() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_141190f50 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_141190f50* p = reinterpret_cast<Elem8_141190f50*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_141190f50

// @f4 0x141190f90
// ArrayPartitionRecursive<BSTTuple<NiPoint3,float>,TupleUtils::SecondObjectSortingFunctor<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >   bstarrayalg.inl:49
namespace f4m_141190fa0 {
// src: PC_PDB_2019 0x141190fa0

class NiPoint3 {
public:
	float x;
	float y;
	float z;
};

template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

// The heap block of a small array: up to N bytes are kept inside the object (the top bit of the capacity word says so),
// more go to the heap.  src: RTTI (class key); the layout is the one of the matched 0x14124fd50
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
	uint32_t capacity : 31;
	uint32_t local : 1;
	union {
		void* heap;
		char inlineData[N];
	} data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex)
	{
		T* pData = Allocator::local ? reinterpret_cast<T*>(Allocator::data.inlineData) : static_cast<T*>(Allocator::data.heap);
		return pData[aiIndex];
	}
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

namespace TupleUtils {
	template <class T1, class T2>
	struct SecondObjectSortingFunctor {
		int operator()(const BSTTuple<T1, T2>& arLeft, const BSTTuple<T1, T2>& arRight) const
		{
			if (arLeft.second <= arRight.second)
				return 0;
			return 1;
		}
	};
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSTSmallArrayHeapAllocator<80> >(BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80> >&, const TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>&, unsigned int, unsigned int);
}   // namespace f4m_141190fa0

// @f4 0x141191150
// ArrayQuickSortRecursive<BSTTuple<NiPoint3,float>,TupleUtils::SecondObjectSortingFunctor<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >   bstarrayalg.inl:75
namespace f4m_141191160 {
class SortCompareA;

// src: reasoned name. A sorted array whose 32-bit count is at +0x58.
struct SortedArray70 {
    char unk00[0x58];
    uint32_t count;  // 58
};

uint32_t ArrayPartitionRecursive_f(SortedArray70* array, SortCompareA* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void ArrayQuickSortRecursive_f(SortedArray70* array, SortCompareA* compare, uint32_t low, uint32_t high)
{
    while (low < high) {
        uint32_t pivot = ArrayPartitionRecursive_f(array, compare, low, high);
        if (pivot > 0) {
            ArrayQuickSortRecursive_f(array, compare, low, pivot - 1);
        }
        if (pivot >= array->count - 1) {
            break;
        }
        low = pivot + 1;
    }
}
}   // namespace f4m_141191160

// @f4 0x1411911e0
// CombatUtilities::CheckDistance<CombatHandlePtrProxy<Actor>,CombatHandlePtrProxy<Actor> >   combatutilities.h:209
namespace f4m_1411911f0 {
// Handle-counted object base found inside every reference.
class BSHandleRefObject {
public:
	virtual void Unused();
	virtual void DeleteThis();
	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
			DeleteThis();
	}
};

class TESObjectREFR {
public:
	void* vftable;
	void* field08;
	void* field10;
	void* field18;
	BSHandleRefObject handleRef;
};

class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
	T* m_pObject;
	operator T*() const { return m_pObject; }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
	unsigned int handle;
};

template <class T, class U> class BSPointerHandle {
public:
	unsigned int handle;
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface {
public:
	static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ah, NiPointer<T>& aOut) throw();
};

template <class T> class CombatHandlePtrProxy {
public:
	T* pObject;
	BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;

	struct Slot {
		NiPointer<T> held;
		T* ptr;
	};
	void Resolve(Slot& slot) const
	{
		slot.held.m_pObject = 0;
		if (hObject.handle) {
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, slot.held);
			slot.ptr = slot.held.m_pObject;
			if (slot.held.m_pObject)
				slot.held.m_pObject->handleRef.DecRef();
		} else {
			slot.ptr = pObject;
		}
	}
	T* ResolveScratch(Slot& slot) const
	{
		T* result;
		slot.held.m_pObject = 0;
		if (hObject.handle) {
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, slot.held);
			slot.ptr = slot.held.m_pObject;
			result = slot.held.m_pObject;
			if (result) {
				result->handleRef.DecRef();
				result = slot.ptr;
			}
		} else {
			result = pObject;
		}
		return result;
	}
};

class CombatUtilities {
public:
	struct CheckDistanceProxy {
		float distanceSquared;
		int flags;
	};
	static float CalculateDistanceSquared(const TESObjectREFR* a, const TESObjectREFR* b);
	template <class A, class B> static CheckDistanceProxy CheckDistance(const A& arArg1, const B& arArg2);
};

// src: PC_PDB_2019 0x1411911f0
template <>
CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<CombatHandlePtrProxy<Actor>, CombatHandlePtrProxy<Actor> >(
	const CombatHandlePtrProxy<Actor>& arArg1, const CombatHandlePtrProxy<Actor>& arArg2)
{
	struct {
		CombatHandlePtrProxy<Actor>::Slot first;
		CombatHandlePtrProxy<Actor>::Slot second;
	} slots;
	arArg2.Resolve(slots.second);
	Actor* first = arArg1.ResolveScratch(slots.first);
	CheckDistanceProxy result;
	result.distanceSquared = CalculateDistanceSquared(first, slots.second.ptr);
	result.flags = 0;
	return result;
}
}   // namespace f4m_1411911f0

// @f4 0x1411912c0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_07bf5ba0794bde6196870bfcf34f90d1> >   bstarray.h:614
namespace f4m_1411912d0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x78];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1411912d0

// @f4 0x1411914d0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_2614a4ee5f8c1b6a2f8e016ba4f34b84> >   bstarray.h:614
namespace f4m_1411914e0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x40];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1411914e0

// @f4 0x1411916e0
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::ConstructItems<NiPoint3 const &>   bstarray.inl:1352
namespace f4m_1411916f0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* QBuffer() {
        return (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x1411916f0
void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::ConstructItems<const NiPoint3&>(unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(QBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace f4m_1411916f0

// @f4 0x141191810
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::ConstructItems<NiPoint3,float>   bstarray.inl:1366
namespace f4m_141191820 {
template<unsigned N> class BSTSmallArrayHeapAllocator {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned char local[N];
    } Buffer;
public:
    void* GetBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

template<class A, class B> struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1);
};

template<class T, class Allocator>
template<class A, class B>
// src: PC_PDB_2019 0x141191820
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1)
{
    T* next = static_cast<T*>(this->GetBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1);
}

template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::ConstructItems(
    unsigned, unsigned, NiPoint3, float);
}   // namespace f4m_141191820

// @f4 0x141191940
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement,bool (__cdecl CombatBehaviorContextRangedMovement::*)(void)> > >   combatbehaviortree.inl:178
namespace f4m_141191950 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d74ba8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d74ba8;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_141191950

// @f4 0x1411919d0
// CombatBehaviorTree::CreateContext<CombatBehaviorContextRangedMovement>   combatbehaviortree.inl:186
namespace f4m_1411919e0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextRangedMovement;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::Create();
}   // namespace f4m_1411919e0

// @f4 0x141191a50
// CombatBehaviorTree::CreateObject<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >   combatbehaviortree.inl:100
namespace f4m_141191a60 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

// src: RTTI
class CombatBehaviorCrouch;
// src: RTTI
class CombatBehaviorCheckRangedTarget;
// src: RTTI
template <class First, class Second>
class CombatBehaviorComposite;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget> >::Create();
}   // namespace f4m_141191a60

// @f4 0x141191ac0
// CombatBehaviorTree::CreateObject<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehavi   combatbehaviortree.inl:109
namespace f4m_141191ad0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};


class Actor;
class CombatBehaviorMovementIdle;
class CombatBehaviorCheckRangedTarget;
namespace CombatBehaviorTree { class CombatBehaviorAttacker; }

template <class A, class B> class CombatBehaviorComposite;
template <class F, class C> class CombatBehaviorFunc1 { public: F function; uint64_t extra; };
template <class E> class CombatBehaviorExpression { public: E expression; };

template <class Composite, class Expression>
class CombatBehaviorTreeNodeObject1 : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeNodeObject1(const Expression& e) : expression(e) {}
    virtual ~CombatBehaviorTreeNodeObject1();
    Expression expression;
};

typedef CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget> Comp_141191ad0;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> > Expr_141191ad0;

CombatBehaviorTreeNodeObject1<Comp_141191ad0, Expr_141191ad0>* CombatBehaviorTree_CreateObject(const Expr_141191ad0* expression)
{
    return new CombatBehaviorTreeNodeObject1<Comp_141191ad0, Expr_141191ad0>(*expression);
}
}   // namespace f4m_141191ad0

// @f4 0x141191b50
// CombatBehaviorTree::CreateObject<CombatBehaviorAcquireOptimalRange>   combatbehaviortree.inl:100
namespace f4m_141191b60 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorAcquireOptimalRange;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>::Create();
}   // namespace f4m_141191b60

// @f4 0x141191bc0
// CombatBehaviorTree::CreateObject<CombatBehaviorAdjustRange>   combatbehaviortree.inl:100
namespace f4m_141191bd0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorAdjustRange;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>::Create();
}   // namespace f4m_141191bd0

// @f4 0x141191c30
// CombatBehaviorTree::CreateObject<CombatBehaviorChangeResourcePriority,BSFixedString,enum CombatBehaviorResource::PRIORITY>   combatbehaviortree.inl:119
namespace f4m_141191c40 {
extern uint8_t DAT_142d74968[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void CombatBehaviorTreeNode_ctor(uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint32_t, uint64_t, uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t * CombatBehaviorTree_CreateObject_2(uint64_t arg1,uint32_t *arg2)
{
  uint64_t *value1;
  
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)((uint64_t)&DAT_1438cce00));
  }
  value1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(DAT_1438cc980), (uint32_t)(0x38), (uint64_t)(0), (uint64_t)(0));
  if (value1 != (uint64_t *)0x0) {
    CombatBehaviorTreeNode_ctor((uint64_t)(value1));
    *value1 = (uint64_t)DAT_142d74968;
    BSFixedString_ctor_2((uint64_t)(value1 + 5), (uint64_t)(arg1));
    *(uint32_t *)(value1 + 6) = *arg2;
    return value1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_141191c40

// @f4 0x141191cd0
// CombatBehaviorTree::CreateObject<CombatBehaviorMaintainOptimalRange>   combatbehaviortree.inl:100
namespace f4m_141191ce0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorMaintainOptimalRange;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>::Create();
}   // namespace f4m_141191ce0

// @f4 0x141191d40
// CombatBehaviorTree::CreateObject<CombatBehaviorStrafe>   combatbehaviortree.inl:100
namespace f4m_141191d50 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorStrafe;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>::Create();
}   // namespace f4m_141191d50

// @f4 0x141191dd0
// CombatBehaviorStack::Deallocate<CombatBehaviorAcquireOptimalRange>   combatbehaviorstack.inl:138
namespace f4m_141191de0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_141191de0

// @f4 0x141191e00
// CombatBehaviorStack::Deallocate<CombatBehaviorAdjustRange>   combatbehaviorstack.inl:138
namespace f4m_141191e10 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_2(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_141191e10

// @f4 0x141191e30
// CombatBehaviorStack::Deallocate<CombatBehaviorChangeResourcePriority>   combatbehaviorstack.inl:138
namespace f4m_141191e40 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_3(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_141191e40

// @f4 0x141191e60
// CombatBehaviorStack::Deallocate<CombatBehaviorContextRangedMovement>   combatbehaviorstack.inl:138
namespace f4m_141191e70 {
struct StackEntry
{
	uint8_t  unk00[0x18];
	uint32_t dataSize;  // 18
};

struct StackRecord
{
	void CombatBehaviorContextRangedMovement_dtor();  // destroy the record in place
};

// src: reasoned - pops the top record off a byte stack (records are 8-byte headers plus 4-aligned data).
struct RecordStack
{
	StackEntry* BSTSingletonImplicit_QInstance();  // top entry
	void CombatBehaviorStack_Deallocate_4();

	uint8_t* data;    // 00
	uint32_t unk08;   // 08
	uint32_t offset;  // 0C
};

void RecordStack::CombatBehaviorStack_Deallocate_4()
{
	uint32_t size = ((BSTSingletonImplicit_QInstance()->dataSize + 3) & ~3u) + 8;
	reinterpret_cast<StackRecord*>(data + (offset - size))->CombatBehaviorContextRangedMovement_dtor();
	offset -= (size + 3) & ~3u;
}
}   // namespace f4m_141191e70

// @f4 0x141191ea0
// CombatBehaviorStack::Deallocate<CombatBehaviorMaintainOptimalRange>   combatbehaviorstack.inl:138
namespace f4m_141191eb0 {
class RefObject_141191eb0
{
public:
    virtual void v00();
    virtual void DeleteThis();          // 0x08

    volatile long refCount;             // 0x08 (overlapping: the second field after the vptr)
};

struct Item_141191eb0
{
    ~Item_141191eb0()
    {
        RefObject_141191eb0* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    RefObject_141191eb0* object;        // 0x00
    char pad08[0x18];
};

struct Stack_141191eb0
{
    char* data;                         // 0x00
    char pad08[4];
    uint32_t used;                      // 0x0c

    void CombatBehaviorStack_Deallocate_5();
};

void Stack_141191eb0::CombatBehaviorStack_Deallocate_5()
{
    Item_141191eb0* item = (Item_141191eb0*)(data + (used - 0x20));
    item->~Item_141191eb0();
    used -= 0x20;
}
}   // namespace f4m_141191eb0

// @f4 0x141191ed0
// CombatBehaviorStack::Deallocate<CombatBehaviorStrafe>   combatbehaviorstack.inl:138
namespace f4m_141191ee0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_6(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_141191ee0

// @f4 0x141191f00
// Find<BSFastNavmeshEdgeHandle,<lambda_3e86c160dd19a935438987056db3cb29>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_141191f10 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_141191f10(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_141191f10

// @f4 0x141191f50
// Find<BSFastNavmeshEdgeHandle,<lambda_900d899ad130e8b9e725ab634e7ee389>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_141191f60 {
// Element of the lookup array: a 16-bit key at 0x08 in a 24-byte record.
struct LookupEntry
{
    uint64_t unk00;
    uint16_t key;
    uint64_t unk10;
};

// Dynamic array of LookupEntry: heap block at 0x00, element count at 0x10.
class LookupEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// Returns the index of the first element at or after start whose key equals
// *value, or -1 when no element matches.
int Find_f(LookupEntryArray* array, const uint16_t* value, uint32_t start)
{
    int found = -1;
    for (uint32_t i = start; i < array->size; ++i)
    {
        if (found != -1)
            break;
        if (static_cast<LookupEntry*>(array->data)[i].key == *value)
            found = static_cast<int>(i);
    }
    return found;
}
}   // namespace f4m_141191f60

// @f4 0x141191fa0
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_3290223cd5ff946312795df45d89ae39> >   bstarray.h:712
namespace f4m_141191fb0 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_3290223cd5ff946312795df45d89ae39_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest3290223cd5ff946312795df45d89ae39 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_3290223cd5ff946312795df45d89ae39_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach<ShapeTest3290223cd5ff946312795df45d89ae39>(ShapeTest3290223cd5ff946312795df45d89ae39& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141191fb0

// @f4 0x141192070
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_e522cdb21286caab6799c0acc8f085f8> >   bstarray.h:712
namespace f4m_141192080 {
struct ConditionTarget
{
    uint16_t unk00;
    uint8_t kind;
};

struct ConditionEntry
{
    uint16_t unk00;
    uint8_t kind;
    uint8_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
};

typedef bool (*ConditionTest)(const ConditionEntry* entry, const ConditionTarget* target);

extern ConditionTest** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct ConditionList
{
    uint32_t capacity;
    uint32_t unk04;
    union
    {
        ConditionEntry* heap;
        ConditionEntry local[2];
    };
    uint32_t size;

    ConditionEntry* GetData() { return (capacity & 0x80000000) ? local : heap; }
    ConditionEntry* begin() { return size == 0 ? 0 : GetData(); }
    ConditionEntry* end() { return size == 0 ? 0 : GetData() + size; }

    int BSTArray_ForEach_2(const ConditionTarget* const* target);
};

int ConditionList::BSTArray_ForEach_2(const ConditionTarget* const* target)
{
    int result = 1;
    for (ConditionEntry& entry : *this)
    {
        if (!(entry.flags & 0x80))
        {
            const ConditionTarget* current = *target;
            uint32_t passed = CombatMathUtilities_pCheckIntersectionFunctionArray[entry.kind][current->kind](&entry, current);
            if (static_cast<uint8_t>(passed) == static_cast<uint8_t>(entry.flags & 1))
            {
                result = 0;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_141192080

// @f4 0x141192330
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextRangedMovement>   combatbehaviorstack.h:97
namespace f4m_141192340 {
struct UnkStruct_140886900 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140886900* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize()
{
    UnkStruct_140886900* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 8;
    return val;
}
}   // namespace f4m_141192340

// @f4 0x141192350
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextRangedMovement>   combatbehaviorstack.h:50
namespace f4m_141192360 {
struct UnkStruct_140886900 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140886900* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize()
{
    UnkStruct_140886900* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 8;
    return val;
}
}   // namespace f4m_141192360

// @f4 0x1411923b0
// QuickSort<BSTTuple<NiPoint3,float>,TupleUtils::SecondObjectSortingFunctor<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >   bstarrayalg.inl:99
namespace f4m_1411923c0 {
extern "C" uint32_t ArrayPartitionRecursive_f(void* self, void* a, uint32_t b, uint32_t c);
extern "C" void ArrayQuickSortRecursive_f(void* self, void* a, uint32_t b, uint32_t c);

struct Cls_1411923c0 {
    uint8_t unk00[0x58];
    uint32_t unk58;
};

extern "C" void QuickSort_f(Cls_1411923c0* self, void* a)
{
    uint32_t esi = self->unk58;
    if (esi <= 1) {
        return;
    }
    uint32_t esi2 = esi - 1;
    if (esi2 == 0) {
        return;
    }
    uint32_t edi = ArrayPartitionRecursive_f(self, a, 0, esi2);
    if (edi != 0) {
        ArrayQuickSortRecursive_f(self, a, 0, edi - 1);
    }
    if (edi < self->unk58 - 1) {
        ArrayQuickSortRecursive_f(self, a, edi + 1, esi2);
    }
}
}   // namespace f4m_1411923c0

// @f4 0x141192470
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >   bstarray.inl:43
namespace f4m_141192480 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x58.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x54];
    Member member;

    Holder* BSTArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTArray_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_141192480

// @f4 0x1411924a0
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >   bstarray.inl:43
namespace f4m_1411924b0 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint32_t unk_field_8;
    uint32_t unk_field_9;
};

void* BSTArray_ctor_2(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x68);
    return self;
}
}   // namespace f4m_1411924b0

// @f4 0x141192500
// BSTSmallArray<BSTTuple<NiPoint3,float>,5>::BSTSmallArray<BSTTuple<NiPoint3,float>,5>   bstsmallarray.inl:129
namespace f4m_141192510 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x58.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x54];
    Member member;

    Holder* BSTSmallArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTSmallArray_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_141192510

// @f4 0x141192530
// BSTSmallArray<NiPoint3,8>::BSTSmallArray<NiPoint3,8>   bstsmallarray.inl:129
namespace f4m_141192540 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint32_t unk_field_8;
    uint32_t unk_field_9;
};

void* BSTSmallArray_ctor_2(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x68);
    return self;
}
}   // namespace f4m_141192540

// @f4 0x141192590
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>::CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>   combatbehavior.h:112
namespace f4m_1411925a0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
};

void CombatBehaviorIdle_ctor(Object*, float);

Object* CombatBehaviorComposite_ctor_2(Object* apThis)
{
	CombatBehaviorIdle_ctor(apThis, 0.25f);
	apThis->u8 = 0xff7fffff;
	apThis->uc = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_1411925a0

// @f4 0x1411925c0
// CombatBehaviorContext<CombatBehaviorContextRangedMovement>::CombatBehaviorContext<CombatBehaviorContextRangedMovement>
namespace f4m_1411925d0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1411925d0

// @f4 0x141192610
// CombatBehaviorStaticBlackboard<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase>
namespace f4m_141192620 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141192620

// @f4 0x141192630
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement,bool (__cdecl CombatBehaviorContextRangedMovement::*)(void)> > >::CombatBehavior   combatbehaviortreenode.h:224
namespace f4m_141192640 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* DAT_142d74ba8[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = DAT_142d74ba8;
	apThis->u28 = apArg1->u0;
	apThis->u30 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_141192640

// @f4 0x141192680
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>
namespace f4m_141192690 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d745a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeCreateContextNode_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeCreateContextNode_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d745a8;
    return this;
}
}   // namespace f4m_141192690

// @f4 0x1411926b0
// CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorT   combatbehaviortreenode.h:110
namespace f4m_1411926c0 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Source
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void CombatBehaviorTreeNode_ctor(Object* apThis, Source* apOther);
extern void* DAT_142d74ae8[];

Object* CombatBehaviorTreeNodeObject1_ctor(Object* apThis, Source* apOther)
{
	CombatBehaviorTreeNode_ctor(apThis, apOther);
	apThis->pVtable = DAT_142d74ae8;
	apThis->u28 = apOther->u0;
	apThis->u30 = apOther->u8;
	return apThis;
}
}   // namespace f4m_1411926c0

// @f4 0x1411926f0
// CombatBehaviorTreeNodeObject2<CombatBehaviorChangeResourcePriority,BSFixedString,enum CombatBehaviorResource::PRIORITY>::CombatBehaviorTreeNodeObject2<CombatBehaviorChangeResourcePriority,BSFixedStrin   combatbehaviortreenode.h:122
namespace f4m_141192700 {
uint64_t CombatBehaviorTreeNode_ctor();
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

extern unsigned char DAT_142d74968[];

uint64_t CombatBehaviorTreeNodeObject2_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    CombatBehaviorTreeNode_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d74968);
    BSFixedString_ctor_2(arg1 + 0x28, arg2);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value4;
    return arg1;
}
}   // namespace f4m_141192700

// @f4 0x141192740
// CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCh
namespace f4m_141192750 {
struct DispatchObject141192750 { const void* dispatch; };
extern const char DAT_142d74a28[];
void CombatBehaviorTreeNode_ctor(DispatchObject141192750* self);

DispatchObject141192750* CombatBehaviorTreeNodeObject_ctor(DispatchObject141192750* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d74a28;
    return self;
}
}   // namespace f4m_141192750

// @f4 0x141192770
// CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>::CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>
namespace f4m_141192780 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d74728[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_2();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_2()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d74728;
    return this;
}
}   // namespace f4m_141192780

// @f4 0x1411927a0
// CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>::CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>
namespace f4m_1411927b0 {
struct DispatchObject1411927b0 { const void* dispatch; };
extern const char DAT_142d748a8[];
void CombatBehaviorTreeNode_ctor(DispatchObject1411927b0* self);

DispatchObject1411927b0* CombatBehaviorTreeNodeObject_ctor_3(DispatchObject1411927b0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d748a8;
    return self;
}
}   // namespace f4m_1411927b0

// @f4 0x1411927d0
// CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>::CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>
namespace f4m_1411927e0 {
struct DispatchObject1411927e0 { const void* dispatch; };
extern const char DAT_142d74668[];
void CombatBehaviorTreeNode_ctor(DispatchObject1411927e0* self);

DispatchObject1411927e0* CombatBehaviorTreeNodeObject_ctor_4(DispatchObject1411927e0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d74668;
    return self;
}
}   // namespace f4m_1411927e0

// @f4 0x141192800
// CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>::CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>
namespace f4m_141192810 {
struct DispatchObject141192810 { const void* dispatch; };
extern const char DAT_142d747e8[];
void CombatBehaviorTreeNode_ctor(DispatchObject141192810* self);

DispatchObject141192810* CombatBehaviorTreeNodeObject_ctor_5(DispatchObject141192810* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d747e8;
    return self;
}
}   // namespace f4m_141192810

// @f4 0x141192830
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBe
namespace f4m_141192840 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d749c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d749c8;
    return this;
}
}   // namespace f4m_141192840

// @f4 0x141192860
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget> >::CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementI
namespace f4m_141192870 {
struct DispatchObject141192870 { const void* dispatch; };
extern const char DAT_142d74a88[];
void CombatBehaviorTreeNode_ctor(DispatchObject141192870* self);

DispatchObject141192870* CombatBehaviorTreeNodeObjectBase_ctor_2(DispatchObject141192870* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d74a88;
    return self;
}
}   // namespace f4m_141192870

// @f4 0x141192890
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>
namespace f4m_1411928a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d746c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_3();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_3()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d746c8;
    return this;
}
}   // namespace f4m_1411928a0

// @f4 0x1411928c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>
namespace f4m_1411928d0 {
struct DispatchObject1411928d0 { const void* dispatch; };
extern const char DAT_142d74848[];
void CombatBehaviorTreeNode_ctor(DispatchObject1411928d0* self);

DispatchObject1411928d0* CombatBehaviorTreeNodeObjectBase_ctor_4(DispatchObject1411928d0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d74848;
    return self;
}
}   // namespace f4m_1411928d0

// @f4 0x1411928f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>
namespace f4m_141192900 {
struct DispatchObject141192900 { const void* dispatch; };
extern const char DAT_142d74908[];
void CombatBehaviorTreeNode_ctor(DispatchObject141192900* self);

DispatchObject141192900* CombatBehaviorTreeNodeObjectBase_ctor_5(DispatchObject141192900* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d74908;
    return self;
}
}   // namespace f4m_141192900

// @f4 0x141192920
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>
namespace f4m_141192930 {
struct DispatchObject141192930 { const void* dispatch; };
extern const char DAT_142d74608[];
void CombatBehaviorTreeNode_ctor(DispatchObject141192930* self);

DispatchObject141192930* CombatBehaviorTreeNodeObjectBase_ctor_6(DispatchObject141192930* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d74608;
    return self;
}
}   // namespace f4m_141192930

// @f4 0x141192950
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>
namespace f4m_141192960 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d74788[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_7();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_7()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d74788;
    return this;
}
}   // namespace f4m_141192960

// @f4 0x141192980
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const>,OpNot> > >::CombatBehaviorTreeV   combatbehaviortreenode.h:281
namespace f4m_141192990 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_141192990 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d74b48[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA_NXZ@@UOpNot@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_141192990* ConstructCombatBehaviorTreeValueNodeT_141192990(CombatBehaviorTreeValueNodeT_141192990* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d74b48;
    object->expression = expression;
    return object;
}
}   // namespace f4m_141192990

// @f4 0x1411929d0
// CombatBehaviorTreeValueNodeT<float,CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget> >   combatbehaviortreenode.h:281
namespace f4m_1411929e0 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_1411929e0 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d74c08[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@MV?$CombatBehaviorExpression@V?$CombatBehaviorFunc2@P6AMPEAVActor@@0@ZVCombatBehaviorAttacker@CombatBehaviorTree@@VCombatBehaviorTarget@3@@@@@@@6B@
CombatBehaviorTreeValueNodeT_1411929e0* ConstructCombatBehaviorTreeValueNodeT_1411929e0(CombatBehaviorTreeValueNodeT_1411929e0* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d74c08;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1411929e0

// @f4 0x141192a30
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorCont   combatblackboard.inl:580
namespace f4m_141192a40 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x8 is described by a layout.
struct LayoutData8 {
    char unk00[0x8];
    char block[1];  // 8
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData8* CombatStaticBlackboard_ctor(LayoutData8* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_141192a40

// @f4 0x141192ab0
// CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase>,AITimer>::CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase   combatblackboard.inl:526
namespace f4m_141192ac0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
};

extern void* DAT_142d74508[];
void CombatBlackboardMemberBase_ctor();
unsigned __int64 BSTSingletonImplicit_QInstance();
void CombatStaticBlackboardMemberArray_AddMember(unsigned __int64, Object*, unsigned int);

Object* CombatStaticBlackboardMember_ctor(Object* apThis)
{
	CombatBlackboardMemberBase_ctor();
	apThis->pVtable = DAT_142d74508;
	apThis->u10 = 0;
	unsigned __int64 r1 = BSTSingletonImplicit_QInstance();
	CombatStaticBlackboardMemberArray_AddMember(r1, apThis, 8);
	return apThis;
}
}   // namespace f4m_141192ac0

// @f4 0x141192af0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardB
namespace f4m_141192b00 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* CombatStaticBlackboardMemberArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141192b00

// @f4 0x141192bf0
// CombatBehaviorTreeRangedMovement::CombatBehaviorTreeRangedMovement   combatbehaviorrangedmovement.cpp:104
namespace f4m_141192c00 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeRangedMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeRangedMovement (src: RTTI)
extern const void* const DAT_142d74320[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "RangedMovement": constructor of CombatBehaviorTreeRangedMovement
CombatBehaviorTreeRangedMovement* ConstructCombatBehaviorTreeRangedMovement(CombatBehaviorTreeRangedMovement* tree)
{
    CombatBehaviorTree_ctor(tree, "RangedMovement");
    tree->vtable = DAT_142d74320;
    return tree;
}
}   // namespace f4m_141192c00

// @f4 0x141192c20
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::~BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >   bstarray.inl:155
namespace f4m_141192c30 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141192c30 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141192c30 {
    void BSTArray_dtor();

    SmallArrayAllocator_141192c30 allocator;  // 00
    BSTArrayBase              base;       // 58
};

void SmallArray_141192c30::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141192c30

// @f4 0x141192c60
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::~BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >   bstarray.inl:155
namespace f4m_141192c70 {
// The count and storage core of a small-array allocator with an inline buffer.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore {
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        NiPoint3 InternalBuffer[8];
        void* pExternal;
    } Buffer;
};

// A small array: the allocator followed by the element count.  src: PDB 1.10.155
struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayHeapAllocatorCore Core;
    BSTArrayBase Base;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* pCore);
void BSTArrayBase_dtor(BSTArrayBase* pBase);

// BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96> >::~BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96> >  // src: PDB 1.10.155
void BSTArray_dtor_2(BSTSmallArrayExtendedBuffer* pThis)
{
    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer)
        pBuffer = pThis->Core.Buffer.InternalBuffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&pThis->Core);
        pThis->Base.size = 0;
    }
    BSTArrayBase_dtor(&pThis->Base);
}
}   // namespace f4m_141192c70

// @f4 0x141192cc0
// BSTSmallArray<BSTTuple<NiPoint3,float>,5>::~BSTSmallArray<BSTTuple<NiPoint3,float>,5>
namespace f4m_141192cd0 {
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern void BSTArrayBase_dtor(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls141192cd0 {
public:
    uint32_t f00;           // +0x00 tag bits
    char pad1[4];           // Q4 debt (0x04-0x07)
    void* f08;              // +0x08 link
    char pad2[0x48];        // Q4 debt (0x10-0x57)
    uint32_t f58;           // +0x58

    void BSTSmallArray_dtor();
};

void Cls141192cd0::BSTSmallArray_dtor()
{
    void* p = (f00 & 0x80000000u) ? (void*)&f08 : f08;
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        f58 = 0;
    }
    BSTArrayBase_dtor(&f58);
}
}   // namespace f4m_141192cd0

// @f4 0x141192d00
// BSTSmallArray<NiPoint3,8>::~BSTSmallArray<NiPoint3,8>
namespace f4m_141192d10 {
// BSTSmallArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141192d10 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141192d10 {
    void BSTSmallArray_dtor_2();

    SmallArrayAllocator_141192d10 allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray_141192d10::BSTSmallArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141192d10

// @f4 0x141192d40
// CombatBehaviorContext<CombatBehaviorContextRangedMovement>::~CombatBehaviorContext<CombatBehaviorContextRangedMovement>
namespace f4m_141192d50 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorContext_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141192d50

// @f4 0x141192da0
// CombatBehaviorStaticBlackboard<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase>
namespace f4m_141192db0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141192db0

// @f4 0x141192e30
// CombatBehaviorTreeNodeObject2<CombatBehaviorChangeResourcePriority,BSFixedString,enum CombatBehaviorResource::PRIORITY>::~CombatBehaviorTreeNodeObject2<CombatBehaviorChangeResourcePriority,BSFixedStri
namespace f4m_141192e40 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void CombatBehaviorTreeNode_dtor(Object* obj);

void CombatBehaviorTreeNodeObject2_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    CombatBehaviorTreeNode_dtor(obj);
}
}   // namespace f4m_141192e40

// @f4 0x141192f30
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorCon   combatblackboard.inl:601
namespace f4m_141192f40 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141192f40

// @f4 0x141192fa0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboard
namespace f4m_141192fb0 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void CombatStaticBlackboardMemberArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::CombatStaticBlackboardMemberArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141192fb0

// @f4 0x141193120
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80> >::`scalar deleting destructor'
namespace f4m_141193130 {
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
}   // namespace f4m_141193130

// @f4 0x141193170
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement,bool (__cdecl CombatBehaviorContextRangedMovement::*)(void)> > >::`scalar deleti
namespace f4m_141193180 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextRangedMovement;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextRangedMovement@@P81@EAA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141193180

// @f4 0x1411931d0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::`scalar deleting destructor'
namespace f4m_1411931e0 {
struct ManagedObject;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatBehaviorTreeNode_dtor(ManagedObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ManagedObject* CombatBehaviorTreeCreateContextNode_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1411931e0

// @f4 0x141193230
// CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorT
namespace f4m_141193240 {
struct MemoryManager;
struct CombatBehaviorNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatBehaviorTreeNode_dtor(CombatBehaviorNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CombatBehaviorNode* CombatBehaviorTreeNodeObject1_scalar_deleting_destructor(CombatBehaviorNode* node, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(node);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
    return node;
}
}   // namespace f4m_141193240

// @f4 0x141193290
// CombatBehaviorTreeNodeObject2<CombatBehaviorChangeResourcePriority,BSFixedString,enum CombatBehaviorResource::PRIORITY>::`scalar deleting destructor'
namespace f4m_1411932a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void CombatBehaviorTreeNode_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorTreeNodeObject2_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    CombatBehaviorTreeNode_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1411932a0

// @f4 0x141193300
// CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::`scalar deleting destructor'
namespace f4m_141193310 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCheckRangedTarget;

class CombatBehaviorCrouch;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorComposite@VCombatBehaviorCrouch@@VCombatBehaviorCheckRangedTarget@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141193310

// @f4 0x141193360
// CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>::`scalar deleting destructor'
namespace f4m_141193370 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAcquireOptimalRange;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAcquireOptimalRange@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141193370

// @f4 0x1411933c0
// CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>::`scalar deleting destructor'
namespace f4m_1411933d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAdjustRange;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAdjustRange@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411933d0

// @f4 0x141193420
// CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>::`scalar deleting destructor'
namespace f4m_141193430 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorMaintainOptimalRange;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorMaintainOptimalRange@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141193430

// @f4 0x141193480
// CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>::`scalar deleting destructor'
namespace f4m_141193490 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorStrafe;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorStrafe@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141193490

// @f4 0x1411934e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::`scalar deleting destructor'
namespace f4m_1411934f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCheckRangedTarget;

class CombatBehaviorCrouch;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorComposite@VCombatBehaviorCrouch@@VCombatBehaviorCheckRangedTarget@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411934f0

// @f4 0x141193540
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget> >::`scalar deleting destructor'
namespace f4m_141193550 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCheckRangedTarget;

class CombatBehaviorMovementIdle;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorComposite@VCombatBehaviorMovementIdle@@VCombatBehaviorCheckRangedTarget@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141193550

// @f4 0x1411935a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::`scalar deleting destructor'
namespace f4m_1411935b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAcquireOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAcquireOptimalRange@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411935b0

// @f4 0x141193600
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::`scalar deleting destructor'
namespace f4m_141193610 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAdjustRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAdjustRange@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141193610

// @f4 0x141193660
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::`scalar deleting destructor'
namespace f4m_141193670 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorChangeResourcePriority;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorChangeResourcePriority@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141193670

// @f4 0x1411936c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::`scalar deleting destructor'
namespace f4m_1411936d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorMaintainOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorMaintainOptimalRange@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411936d0

// @f4 0x141193720
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::`scalar deleting destructor'
namespace f4m_141193730 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorStrafe;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorStrafe@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141193730

// @f4 0x141193780
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const>,OpNot> > >::`scalar deleting de
namespace f4m_141193790 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class ActorState;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141193790

// @f4 0x1411937e0
// CombatBehaviorTreeValueNodeT<float,CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget> >
namespace f4m_1411937f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411937f0

// @f4 0x141193840
// CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase>,AITimer>::`scalar deleting destructor'
namespace f4m_141193850 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AITimer;

class CombatBehaviorContextBase;

class CombatBehaviorContextRangedMovement;

template <class T0, class T1> class CombatBehaviorStaticBlackboardBase;

template <class T0, class T1> class CombatStaticBlackboardMember;

void CombatBlackboardMemberBase_dtor(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer>* object);  // CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer>'s destructor

// src: RTTI (slot 0 of CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer>'s vtable, .?AV?$CombatStaticBlackboardMember@V?$CombatBehaviorStaticBlackboardBase@VCombatBehaviorContextRangedMovement@@VCombatBehaviorContextBase@@@@VAITimer@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141193850

// @f4 0x1411938a0
// CombatBehaviorAcquireOptimalRange::`scalar deleting destructor'
namespace f4m_1411938b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorAcquireOptimalRange_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1411938b0

// @f4 0x141193910
// CombatBehaviorAdjustRange::`scalar deleting destructor'
namespace f4m_141193920 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorAdjustRange_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141193920

// @f4 0x141193980
// CombatBehaviorChangeResourcePriority::`scalar deleting destructor'
namespace f4m_141193990 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorChangeResourcePriority_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141193990

// @f4 0x1411939f0
// CombatBehaviorContextRangedMovement::`scalar deleting destructor'
namespace f4m_141193a00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextRangedMovement_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextRangedMovement_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextRangedMovement_dtor(apArg1, apArg2);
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
}   // namespace f4m_141193a00

// @f4 0x141193a50
// CombatBehaviorMaintainOptimalRange::`scalar deleting destructor'
namespace f4m_141193a60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorMaintainOptimalRange_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141193a60

// @f4 0x141193ac0
// CombatBehaviorStrafe::`scalar deleting destructor'
namespace f4m_141193ad0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorStrafe_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141193ad0

// @f4 0x141193b30
// CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget>::Abort   combatbehavior.inl:39
namespace f4m_141193b40 {
struct Context_141193b40
{
    char pad00[0x14c];
    int32_t state;          // 0x14c
};

extern __declspec(thread) Context_141193b40* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(Context_141193b40* context);

void CombatBehaviorComposite_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (CombatBehaviorController_pCurrentThread->state == 1)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141193b40

// @f4 0x141193b80
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>::Abort   combatbehavior.inl:39
namespace f4m_141193b90 {
// CombatBehaviorComposite_Abort_2: runs CombatBehaviorThread_Ascend on the thread's current context, and once more when that context's state at
// +0x14C is 1. The context is a thread-local placeholder global; its type is a private stand-in.

struct ThreadContext
{
    uint8_t unknown000[0x14C];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(ThreadContext* context);

void CombatBehaviorComposite_Abort_2()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (CombatBehaviorController_pCurrentThread->state == 1)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141193b90

// @f4 0x141193bd0
// CombatBehaviorContext<CombatBehaviorContextRangedMovement>::Abort   combatbehaviorcontext.inl:23
namespace f4m_141193be0 {
// Abort for the ranged-movement combat behavior context.

class CombatBehaviorContextRangedMovement;

template <class T>
class CombatBehaviorContext
{
public:
    void Abort();
    void Fail();

    uint8_t unk000[0x148];
    uint32_t state;                 // 0x148
    uint8_t unk14c[4];
    uint32_t flags;                 // 0x150
    uint8_t unk154[0xc];
    CombatBehaviorContext* target;  // 0x160
};

static inline bool IsAbortFlagSet(uint32_t flags)
{
    return ((flags >> 3) & 1) != 0;
}

extern __declspec(thread) CombatBehaviorContext<CombatBehaviorContextRangedMovement>* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155
void CombatBehaviorContext<CombatBehaviorContextRangedMovement>::Abort()
{
    CombatBehaviorContext* context = CombatBehaviorController_pCurrentThread;
    if (context->state == 2)
    {
        uint32_t flags = context->flags;
        if (IsAbortFlagSet(flags))
        {
            CombatBehaviorContext* other = context->target;
            if (other == 0 || other->state != 2)
            {
                context->state = 0;
                context->flags = flags & ~0x8u;
            }
        }
    }
    Fail();
}
}   // namespace f4m_141193be0

// @f4 0x141193c40
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::Abort   combatbehaviortreenode.inl:287
namespace f4m_141193c50 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141193c50 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141193c50 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread141193c50* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141193c50::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread141193c50* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141193c50

// @f4 0x141193c50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_141193c60 {
// CombatBehaviorTreeNodeObjectBase_Abort: runs CombatBehaviorThread_Ascend on the thread's current context, and once more when that context's state at
// +0x14C is 1. The context is a thread-local placeholder global; its type is a private stand-in.

struct ThreadContext
{
    uint8_t unknown000[0x14C];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(ThreadContext* context);

void CombatBehaviorTreeNodeObjectBase_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (CombatBehaviorController_pCurrentThread->state == 1)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141193c60

// @f4 0x141193ca0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_141193cb0 {
// CombatBehaviorTreeNodeObjectBase_Abort_2: runs CombatBehaviorThread_Ascend on the thread's current context, and once more when that context's state at
// +0x14C is 1. The context is a thread-local placeholder global; its type is a private stand-in.

struct ThreadContext
{
    uint8_t unknown000[0x14C];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(ThreadContext* context);

void CombatBehaviorTreeNodeObjectBase_Abort_2()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (CombatBehaviorController_pCurrentThread->state == 1)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141193cb0

// @f4 0x141193cf0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141193d00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAcquireOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141193d00

// @f4 0x141193d20
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141193d30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAdjustRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141193d30

// @f4 0x141193d50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141193d60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorChangeResourcePriority;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141193d60

// @f4 0x141193d80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141193d90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorMaintainOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141193d90

// @f4 0x141193db0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141193dc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorStrafe;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141193dc0

// @f4 0x141193de0
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::Add   bstarray.inl:584
namespace f4m_141193df0 {
struct Functor_141193df0 {
    void* m_o0;
    void* m_o8;
};

struct Elem_141193df0 {
    uint32_t m_o0;
    uint32_t m_o4;
    uint32_t m_o8;
};

struct Obj_141193df0 {
    uint32_t m_o0;
    uint8_t m_o4[0x4];
    Elem_141193df0* m_o8;
    uint8_t m_o10[0x58];
    uint8_t m_o68;
};

extern void* DAT_142d08be0;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

uint32_t BSTArray_Add_2(Obj_141193df0* arg1, Elem_141193df0* arg2) {
    Functor_141193df0 functor;
    functor.m_o0 = &DAT_142d08be0;
    functor.m_o8 = arg1;
    uint32_t idx = BSTArrayBase_AddUninitialized(&arg1->m_o68, &functor, arg1->m_o0 & 0x7FFFFFFF, 0xc);
    if (idx != 0xFFFFFFFF) {
        Elem_141193df0* base = (arg1->m_o0 & 0x80000000)
            ? reinterpret_cast<Elem_141193df0*>(&arg1->m_o8)
            : arg1->m_o8;
        Elem_141193df0* dst = &base[idx];
        if (dst) {
            dst->m_o0 = arg2->m_o0;
            dst->m_o4 = arg2->m_o4;
            dst->m_o8 = arg2->m_o8;
        }
    }
    return idx;
}
}   // namespace f4m_141193df0

// @f4 0x141193e70
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::AddUninitialized   bstarray.inl:731
namespace f4m_141193e80 {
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
class Array : public BSTSmallArrayHeapAllocator<0x50>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x50> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_141193e80

// @f4 0x141193eb0
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::AddUninitialized   bstarray.inl:731
namespace f4m_141193ec0 {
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
class Array : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_2();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_2()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > functor(this);
    return AddUninitialized(functor, oldCapacity, 12);
}
}   // namespace f4m_141193ec0

// @f4 0x141193ef0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80> >::Allocate   bstarray.h:838
namespace f4m_141193f00 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 80); }
}   // namespace f4m_141193f00

// @f4 0x141193f00
// BSTSmallArrayHeapAllocator<80>::Allocate   bstsmallarray.inl:36
namespace f4m_141193f10 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x50);
}
}   // namespace f4m_141193f10

// @f4 0x141193f10
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase>::AllocateBuffer   combatblackboard.inl:697
namespace f4m_141193f20 {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void memset_f(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer(Obj* self, int a) { memset_f(self->m_arr, 0, a); }
}   // namespace f4m_141193f20

// @f4 0x141193f40
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::Clear   bstarray.inl:1188
namespace f4m_141193f50 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

class SmallArray_141193f50 : public BSTSmallArrayHeapAllocator<0x50>
{
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate();       // allocator Deallocate
    void BSTArray_Clear(bool freeMemory);

    BSTArrayBase base;          // 0x58
};

// Empties the array, optionally freeing its heap block.
void SmallArray_141193f50::BSTArray_Clear(bool freeMemory)
{
    if (GetData())
    {
        if (freeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_141193f50

// @f4 0x141193f80
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::Clear   bstarray.inl:1188
namespace f4m_141193f90 {
// BSTArray_Clear_2: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141193f90 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

struct SmallArray_141193f90 {
    void BSTArray_Clear_2(bool a_freeMemory);

    SmallArrayAllocator_141193f90 allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray_141193f90::BSTArray_Clear_2(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141193f90

// @f4 0x141193fc0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80> >::Deallocate   bstarray.h:847
namespace f4m_141193fd0 {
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
}   // namespace f4m_141193fd0

// @f4 0x141193fd0
// BSTSmallArrayHeapAllocator<80>::Deallocate   bstsmallarray.inl:59
namespace f4m_141193fe0 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_141193fe0

// @f4 0x141193fe0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase>::DeallocateBuffer   combatblackboard.inl:706
namespace f4m_141193ff0 {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer()
{
}
}   // namespace f4m_141193ff0

// @f4 0x141193ff0
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::DestructItems   bstarray.inl:1452
namespace f4m_141194000 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141194000

// @f4 0x141194000
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::DestructItems   bstarray.inl:1452
namespace f4m_141194010 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_141194010

// @f4 0x141194010
// CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget>::Enter   combatbehavior.inl:17
namespace f4m_141194020 {
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread;

extern float DAT_14371eef0;
extern float AITimer_fTimer;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Tgt141194020 {
    char pad[0x14c];        // Q4 debt
    int f14c;               // +0x14c
};

class Cls141194020 {
public:
    void* u00;              // +0x00
    float f08;              // +0x08
    float f0c;              // +0x0c

    void CombatBehaviorComposite_Enter();
};

extern void CombatBehaviorCrouch_Enter(Cls141194020*);

void Cls141194020::CombatBehaviorComposite_Enter()
{
    CombatBehaviorCrouch_Enter(this);
    Tgt141194020* v = (Tgt141194020*)CombatBehaviorController_pCurrentThread;
    if (v->f14c == 1) {
        float b = DAT_14371eef0;
        float a = AITimer_fTimer;
        f08 = a;
        f0c = b;
    }
}
}   // namespace f4m_141194020

// @f4 0x141194070
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>::Enter   combatbehavior.inl:17
namespace f4m_141194080 {
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread;

extern float DAT_14371eef0;
extern float AITimer_fTimer;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Tgt141194080 {
    char pad[0x14c];        // Q4 debt
    int f14c;               // +0x14c
};

class Cls141194080 {
public:
    void* u00;              // +0x00
    float f08;              // +0x08
    float f0c;              // +0x0c

    void CombatBehaviorComposite_Enter_2();
};

extern void CombatBehaviorMovementIdle_Enter(Cls141194080*);

void Cls141194080::CombatBehaviorComposite_Enter_2()
{
    CombatBehaviorMovementIdle_Enter(this);
    Tgt141194080* v = (Tgt141194080*)CombatBehaviorController_pCurrentThread;
    if (v->f14c == 1) {
        float b = DAT_14371eef0;
        float a = AITimer_fTimer;
        f08 = a;
        f0c = b;
    }
}
}   // namespace f4m_141194080

// @f4 0x1411940d0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement,bool (__cdecl CombatBehaviorContextRangedMovement::*)(void)> > >::Enter   combatbehaviortreenode.inl:214
namespace f4m_1411940e0 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;
  
  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend(a2);
  return;
}
}   // namespace f4m_1411940e0

// @f4 0x141194250
// CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorT   combatbehaviortreenode.inl:107
namespace f4m_141194260 {
typedef float (*Callback)(__int64);
extern float DAT_14371eef0;
extern float AITimer_fTimer;
extern __declspec(thread) __int64 CombatBehaviorController_pCurrentThread;
void CombatBehaviorStack_CheckBuffer(__int64, int);
void CombatBehaviorIdle_ctor(__int64, float);
__int64 CombatBehaviorTree_CombatBehaviorAttacker_op_convert(__int64);
void CombatBehaviorMovementIdle_Enter(__int64);

void CombatBehaviorTreeNodeObject1_Enter(__int64 obj, __int64 obj2)
{
    float f;
    unsigned int value = (unsigned int)*(int*)((char*)obj2 + 0xc) + 16;
    CombatBehaviorStack_CheckBuffer(obj2, value);
    unsigned int value2 = *(int*)((char*)obj2 + 0xc);
    *(int*)((char*)obj2 + 0xc) = value;
    __int64 ptr = value2 + *(__int64*)obj2;
    if (ptr != 0) {
        CombatBehaviorIdle_ctor(ptr, ((Callback)*(__int64*)((char*)obj + 0x28))(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(obj + 48)));
        *(int*)((char*)ptr + 8) = -8388609;
        *(int*)((char*)ptr + 0xc) = -8388609;
    }
    __int64 ptr2 = (unsigned int)*(int*)((char*)obj2 + 0x120) + *(__int64*)obj2;
    CombatBehaviorMovementIdle_Enter(ptr2);
    if (*(int*)((char*)CombatBehaviorController_pCurrentThread + 0x14c) == 1) {
        f = DAT_14371eef0;
        *(float*)((char*)ptr2 + 8) = AITimer_fTimer;
        *(float*)((char*)ptr2 + 0xc) = f;
    }
}
}   // namespace f4m_141194260

// @f4 0x141194310
// CombatBehaviorTreeNodeObject2<CombatBehaviorChangeResourcePriority,BSFixedString,enum CombatBehaviorResource::PRIORITY>::Enter   combatbehaviortreenode.inl:119
namespace f4m_141194320 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
	unsigned int u30;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorChangeResourcePriority_ctor(unsigned __int64, void*, unsigned int);
void CombatBehaviorChangeResourcePriority_Enter(unsigned __int64);

void CombatBehaviorTreeNodeObject2_Enter(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	CombatBehaviorChangeResourcePriority_ctor(v2, &apThis->k28, apThis->u30);
	}
	CombatBehaviorChangeResourcePriority_Enter((unsigned __int64)apArg1->u120 + apArg1->u0);
}
}   // namespace f4m_141194320

// @f4 0x141194370
// CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::Enter   combatbehaviortreenode.inl:95
namespace f4m_141194380 {
// Pushes a fresh limits record (all four values at the lowest float) on the buffer, prepares the buffer's current
// frame (+0x120 offset; CombatBehaviorCrouch_Enter) and, when the thread's context (thread-local at +0x8f0) is in mode 1 (+0x14c),
// gives the frame the default values AITimer_fTimer and DAT_14371eef0. The owning object (`this`) isn't used. Real
// names unknown.

extern const float AITimer_fTimer;
extern const float DAT_14371eef0;

struct Context141194380
{
    char unk000[0x14c];
    uint32_t mode;   // 14c
};

extern __declspec(thread) Context141194380* CombatBehaviorController_pCurrentThread;   // the thread's current context

struct Limits141194380
{
    Limits141194380()
    {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
    }

    float values[4];
};

struct Frame141194380
{
    void CombatBehaviorCrouch_Enter();

    char unk00[0x08];
    float first;    // 08
    float second;   // 0c
};

struct ByteBuffer141194380
{
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    template <class T>
    void PushNew()
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        new (data + offset) T();
    }

    Frame141194380* GetFrame() { return (Frame141194380*)(data + frameOffset); }

    char* data;             // 000
    uint32_t unk08;         // 008
    uint32_t size;          // 00c
    char unk010[0x120 - 0x10];
    uint32_t frameOffset;   // 120
};

struct Node141194380
{
    void Enter(ByteBuffer141194380* buffer);
};

void Node141194380::Enter(ByteBuffer141194380* buffer)
{
    buffer->PushNew<Limits141194380>();
    Frame141194380* frame = buffer->GetFrame();
    frame->CombatBehaviorCrouch_Enter();
    if (CombatBehaviorController_pCurrentThread->mode == 1) {
        float second = DAT_14371eef0;
        frame->first = AITimer_fTimer;
        frame->second = second;
    }
}
}   // namespace f4m_141194380

// @f4 0x141194410
// CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141194420 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorAcquireOptimalRange_Enter(void* ptr);

struct Cls_141194420 {
    void* unk00;
    uint8_t unk08[0x4];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter(Cls_141194420* self, Cls_141194420* other)
{
    uint32_t ebx = other->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(other, ebx);
    uint32_t ecx = other->unk0c;
    other->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(other->unk00) + ecx;
    if (rcx != nullptr) {
        *reinterpret_cast<uint64_t*>(rcx) = 0;
        *reinterpret_cast<uint32_t*>(rcx + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(rcx + 0xc) = 0xff7fffff;
    }
    uint32_t ecx2 = other->unk120;
    void* ptr = static_cast<uint8_t*>(other->unk00) + ecx2;
    CombatBehaviorAcquireOptimalRange_Enter(ptr);
}
}   // namespace f4m_141194420

// @f4 0x141194470
// CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141194480 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorAdjustRange {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
        }

        uint64_t value00;
    };

    // CombatBehaviorAdjustRange::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorAdjustRange_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorAdjustRange::Context>();
    thread->GetObject<CombatBehaviorAdjustRange>()->CombatBehaviorAdjustRange_Enter();
}
}   // namespace f4m_141194480

// @f4 0x1411944c0
// CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411944d0 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorMaintainOptimalRange {
public:
    // The data it keeps on the behavior stack (32 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
            value08 = -3.402823466e+38f;
            value0C = -3.402823466e+38f;
        }

        uint64_t value00;
        float value08;
        float value0C;
        uint8_t pad10[0x10];
    };

    // CombatBehaviorMaintainOptimalRange::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorMaintainOptimalRange_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorMaintainOptimalRange::Context>();
    thread->GetObject<CombatBehaviorMaintainOptimalRange>()->CombatBehaviorMaintainOptimalRange_Enter();
}
}   // namespace f4m_1411944d0

// @f4 0x141194520
// CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141194530 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorStrafe {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
        }

        uint64_t value00;
    };

    // CombatBehaviorStrafe::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStrafe_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorStrafe::Context>();
    thread->GetObject<CombatBehaviorStrafe>()->CombatBehaviorStrafe_Enter();
}
}   // namespace f4m_141194530

// @f4 0x141194570
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_141194580 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextRangedMovement behaviors run in.  src: RTTI
class CombatBehaviorContextRangedMovement {
public:
    // CombatBehaviorContextRangedMovement::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextRangedMovement_Enter();
    void Enter() { CombatBehaviorContextRangedMovement_Enter(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextRangedMovement* context = object.Get<CombatBehaviorContextRangedMovement>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_141194580

// @f4 0x141194640
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::Exit   combatbehaviortreenode.inl:297
namespace f4m_141194650 {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }

    template <class T> T Pop()
    {
        uint32_t uiNewSize = uiSize - sizeof(T);
        T* pTop = (T*)(pDataBuffer + uiNewSize);
        T kResult = *pTop;
        uiSize -= sizeof(T);
        return kResult;
    }

    template <class T> void Deallocate()
    {
        uint32_t uiObjectSize = T::GetStackSize();
        T* pObject = (T*)(pDataBuffer + (uiSize - uiObjectSize));
        pObject->~T();
        uiSize -= (uiObjectSize + 3) & ~3u;
    }

    char* pDataBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint32_t uiFrameCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };
};

class CombatState
{
public:
    uint8_t pad00[0x6d];
    bool bFleeing;
};

class CombatController
{
public:
    void CombatController_ClearStance(); // CombatController::ClearStance (pack callee_names)

    uint8_t pad00[0x48];
    CombatState* pState;
};

class CombatBehaviorController
{
public:
    uint8_t pad00[0x68];
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return ContextPtr; }

    CombatBehaviorStack Stack;
    uint8_t pad28[0x100];
    CombatBehaviorStack::ObjectPtr ContextPtr;
    uint8_t pad138[0x20];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct SingletonArray_141195790
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

SingletonArray_141195790* GetSingletonArray_141195790();

class CombatBehaviorContextRangedMovement
{
public:
    ~CombatBehaviorContextRangedMovement();

    static uint32_t GetStackSize() { return ((GetSingletonArray_141195790()->uiSize + 3) & ~3u) + sizeof(CombatBehaviorContextRangedMovement); }

    void Exit()
    {
        CombatBehaviorController_pCurrentThread->pController->pCombatController->CombatController_ClearStance();
    }

    uint8_t pad00[0x8];
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorStack::ObjectPtr kPrevious = apThread->Stack.Pop<CombatBehaviorStack::ObjectPtr>();
    apThread->GetCurrentObject().Get<T>()->Exit();
    apThread->Stack.Deallocate<T>();
    apThread->ContextPtr = kPrevious;
}

// src: PC_PDB_2019 0x141194650
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>;
}   // namespace f4m_141194650

// @f4 0x1411946f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_141194700 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorCrouch_Exit(uint64_t value);

void CombatBehaviorTreeNodeObjectBase_Exit(uint64_t context, Object* object)
{
    CombatBehaviorCrouch_Exit(object->unknown120 + object->unknown000);
    object->unknown00c -= 0x10;
}
}   // namespace f4m_141194700

// @f4 0x141194720
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_141194730 {
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<
// CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>, the composite
// that waits at an idle position and then checks a ranged target. The slot has
// no name in the symbol table, so it keeps its address-based name here.
// src: RTTI
class CombatBehaviorTreeNodeObjectBase_CombatBehaviorComposite_MovementIdle_CheckRangedTarget
{
public:
    // The behavior object this slot decrements: its vtable pointer, a 32-bit
    // word at 0x8 and the 32-bit word at 0xC that this slot reduces.
    struct BehaviorObject
    {
        int field_08;
        int field_0C;
        virtual int virtual_0();
    };

    void CombatBehaviorTreeNodeObjectBase_Exit_2(BehaviorObject *object);
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorComposite_MovementIdle_CheckRangedTarget::CombatBehaviorTreeNodeObjectBase_Exit_2(BehaviorObject *object)
{
    object->field_0C -= 0x10;
}
}   // namespace f4m_141194730

// @f4 0x141194730
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141194740 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_Exit_3(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_141194740

// @f4 0x141194770
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141194780 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorAdjustRange {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorAdjustRange::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorAdjustRange_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorAdjustRange>()->CombatBehaviorAdjustRange_Exit();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorAdjustRange::Context) + 3) & ~3u;
    CombatBehaviorAdjustRange::Context* context = reinterpret_cast<CombatBehaviorAdjustRange::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_141194780

// @f4 0x1411947b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411947c0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorChangeResourcePriority {
public:
    // The data it keeps on the behavior stack (16 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
        uint8_t pad08[0x8];
    };

    // CombatBehaviorChangeResourcePriority::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChangeResourcePriority_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorChangeResourcePriority>()->CombatBehaviorChangeResourcePriority_Exit();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorChangeResourcePriority::Context) + 3) & ~3u;
    CombatBehaviorChangeResourcePriority::Context* context = reinterpret_cast<CombatBehaviorChangeResourcePriority::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_1411947c0

// @f4 0x1411947f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141194800 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x20-byte entry, which releases the object it holds, then pops it.
void CombatBehaviorTreeNodeObjectBase_Exit_4(void* owner, EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x20))->~ObjectStackEntry();
    stack->top -= 0x20;
}
}   // namespace f4m_141194800

// @f4 0x141194830
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141194840 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorStrafe {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorStrafe::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStrafe_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorStrafe>()->CombatBehaviorStrafe_Exit();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorStrafe::Context) + 3) & ~3u;
    CombatBehaviorStrafe::Context* context = reinterpret_cast<CombatBehaviorStrafe::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_141194840

// @f4 0x141194870
// CombatBehaviorContext<CombatBehaviorContextRangedMovement>::Fail   combatbehaviorcontext.inl:35
namespace f4m_141194880 {
struct ScrapStackEntry_141194880
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_141194880
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_141194880* heap;
        ScrapStackEntry_141194880 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_141194880* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_141194880& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_141194880
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_141194880 entries; // 010
};

__declspec(thread) extern ScrapStack_141194880* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_141194880* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_141194880* stack);
void CombatBehaviorThread_Abort(ScrapStack_141194880* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_141194880* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace f4m_141194880

// @f4 0x1411948e0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_1411948f0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_1411948f0

// @f4 0x1411949a0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement,bool (__cdecl CombatBehaviorContextRangedMovement::*)(void)> > >::GetClassType   combatbehaviortreenode.h:231
namespace f4m_1411949b0 {
extern int DAT_145ad9f38;
extern unsigned char DAT_145ad9f30[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145ad9f38 & 1) == 0)
    {
        DAT_145ad9f38 = DAT_145ad9f38 | 1;
        BSFixedString_ctor(DAT_145ad9f30, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad9f30;
}
}   // namespace f4m_1411949b0

// @f4 0x141194a00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141194a10 {
extern int DAT_145ad9f18;
extern unsigned char DAT_145ad9f10[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ad9f18 & 1) == 0)
    {
        DAT_145ad9f18 = DAT_145ad9f18 | 1;
        BSFixedString_ctor(DAT_145ad9f10, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad9f10;
}
}   // namespace f4m_141194a10

// @f4 0x141194a60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141194a70 {
extern int DAT_145ad9f28;
extern unsigned char DAT_145ad9f20[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145ad9f28 & 1) == 0)
    {
        DAT_145ad9f28 = DAT_145ad9f28 | 1;
        BSFixedString_ctor(DAT_145ad9f20, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad9f20;
}
}   // namespace f4m_141194a70

// @f4 0x141194ac0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141194ad0 {
extern int DAT_145ad9ed8;
extern unsigned char DAT_145ad9ed0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145ad9ed8 & 1) == 0)
    {
        DAT_145ad9ed8 = DAT_145ad9ed8 | 1;
        BSFixedString_ctor(DAT_145ad9ed0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad9ed0;
}
}   // namespace f4m_141194ad0

// @f4 0x141194b20
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141194b30 {
extern int DAT_145ad9ef8;
extern unsigned char DAT_145ad9ef0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_4()
{
    if ((DAT_145ad9ef8 & 1) == 0)
    {
        DAT_145ad9ef8 = DAT_145ad9ef8 | 1;
        BSFixedString_ctor(DAT_145ad9ef0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad9ef0;
}
}   // namespace f4m_141194b30

// @f4 0x141194b80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141194b90 {
extern int DAT_145ad9f08;
extern unsigned char DAT_145ad9f00[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_5()
{
    if ((DAT_145ad9f08 & 1) == 0)
    {
        DAT_145ad9f08 = DAT_145ad9f08 | 1;
        BSFixedString_ctor(DAT_145ad9f00, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad9f00;
}
}   // namespace f4m_141194b90

// @f4 0x141194be0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141194bf0 {
extern int DAT_145ad9ec8;
extern unsigned char DAT_145ad9ec0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_6()
{
    if ((DAT_145ad9ec8 & 1) == 0)
    {
        DAT_145ad9ec8 = DAT_145ad9ec8 | 1;
        BSFixedString_ctor(DAT_145ad9ec0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ad9ec0;
}
}   // namespace f4m_141194bf0

// @f4 0x141194c40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141194c50 {
extern int DAT_145ad9ee8;
extern unsigned char DAT_145ad9ee0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_7()
{
    if ((DAT_145ad9ee8 & 1) == 0)
    {
        DAT_145ad9ee8 = DAT_145ad9ee8 | 1;
        BSFixedString_ctor(DAT_145ad9ee0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145ad9ee0;
}
}   // namespace f4m_141194c50

// @f4 0x141194cf0
// CombatBehaviorContextChild<CombatBehaviorContextRangedMovement,CombatBehaviorAction>::GetContext   combatbehaviorcontext.inl:16
namespace f4m_141194d00 {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace f4m_141194d00

// @f4 0x141194d40
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_141194d50 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance();

int CombatBehaviorStaticBlackboardBase_GetMemberSize()
{
    Object* obj = BSTSingletonImplicit_QInstance();
    return obj->field;
}
}   // namespace f4m_141194d50

// @f4 0x141194d60
// CombatBehaviorContext<CombatBehaviorContextRangedMovement>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_141194d70 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorContext_GetObjectExtraSize()
{
    UnkStruct_1410d8d10* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_141194d70

// @f4 0x141194d80
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement,bool (__cdecl CombatBehaviorContextRangedMovement::*)(void)> > >::GetType   combatbehaviortreenode.h:230
namespace f4m_141194d90 {
extern int DAT_145ad9f38;
extern unsigned char DAT_145ad9f30[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetType()
{
    if ((DAT_145ad9f38 & 1) == 0)
    {
        DAT_145ad9f38 = DAT_145ad9f38 | 1;
        BSFixedString_ctor(DAT_145ad9f30, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad9f30;
}
}   // namespace f4m_141194d90

// @f4 0x141194de0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::GetType   combatbehaviortreenode.h:91
namespace f4m_141194df0 {
extern int DAT_145ad9f18;
extern unsigned char DAT_145ad9f10[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad9f18 & 1) == 0)
    {
        DAT_145ad9f18 = DAT_145ad9f18 | 1;
        BSFixedString_ctor(DAT_145ad9f10, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad9f10;
}
}   // namespace f4m_141194df0

// @f4 0x141194e40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget> >::GetType   combatbehaviortreenode.h:91
namespace f4m_141194e50 {
extern int DAT_145ad9f28;
extern unsigned char DAT_145ad9f20[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145ad9f28 & 1) == 0)
    {
        DAT_145ad9f28 = DAT_145ad9f28 | 1;
        BSFixedString_ctor(DAT_145ad9f20, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad9f20;
}
}   // namespace f4m_141194e50

// @f4 0x141194ea0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::GetType   combatbehaviortreenode.h:91
namespace f4m_141194eb0 {
extern int DAT_145ad9ed8;
extern unsigned char DAT_145ad9ed0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145ad9ed8 & 1) == 0)
    {
        DAT_145ad9ed8 = DAT_145ad9ed8 | 1;
        BSFixedString_ctor(DAT_145ad9ed0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad9ed0;
}
}   // namespace f4m_141194eb0

// @f4 0x141194f00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::GetType   combatbehaviortreenode.h:91
namespace f4m_141194f10 {
extern int DAT_145ad9ef8;
extern unsigned char DAT_145ad9ef0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetType_4()
{
    if ((DAT_145ad9ef8 & 1) == 0)
    {
        DAT_145ad9ef8 = DAT_145ad9ef8 | 1;
        BSFixedString_ctor(DAT_145ad9ef0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad9ef0;
}
}   // namespace f4m_141194f10

// @f4 0x141194f60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::GetType   combatbehaviortreenode.h:91
namespace f4m_141194f70 {
extern int DAT_145ad9f08;
extern unsigned char DAT_145ad9f00[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetType_5()
{
    if ((DAT_145ad9f08 & 1) == 0)
    {
        DAT_145ad9f08 = DAT_145ad9f08 | 1;
        BSFixedString_ctor(DAT_145ad9f00, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad9f00;
}
}   // namespace f4m_141194f70

// @f4 0x141194fc0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::GetType   combatbehaviortreenode.h:91
namespace f4m_141194fd0 {
extern int DAT_145ad9ec8;
extern unsigned char DAT_145ad9ec0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetType_6()
{
    if ((DAT_145ad9ec8 & 1) == 0)
    {
        DAT_145ad9ec8 = DAT_145ad9ec8 | 1;
        BSFixedString_ctor(DAT_145ad9ec0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ad9ec0;
}
}   // namespace f4m_141194fd0

// @f4 0x141195020
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::GetType   combatbehaviortreenode.h:91
namespace f4m_141195030 {
extern int DAT_145ad9ee8;
extern unsigned char DAT_145ad9ee0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetType_7()
{
    if ((DAT_145ad9ee8 & 1) == 0)
    {
        DAT_145ad9ee8 = DAT_145ad9ee8 | 1;
        BSFixedString_ctor(DAT_145ad9ee0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145ad9ee0;
}
}   // namespace f4m_141195030

// @f4 0x141195080
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const>,OpNot> > >::GetValue   combatbehaviortreenode.h:283
namespace f4m_141195090 {
// The first part of the actor.
class ActorFirstPart {
public:
    virtual ~ActorFirstPart();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
};

// The state part of the actor.  src: RTTI (the member-function type in the owning node's name)
class ActorState {
public:
    virtual ~ActorState();
};

class Actor : public ActorFirstPart, public ActorState {};

// The actor the behavior tree is running for.
Actor* CombatBehaviorController_GetCurrentAttacker();

// A behavior tree node whose value is the opposite of what a state question answers.
// src: RTTI (CombatBehaviorTreeValueNodeT over a negated ActorState member function)
struct NegatedStateNode {
    typedef bool (ActorState::*StateQuestion)() const;

    uint32_t CombatBehaviorTreeValueNodeT_GetValue();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    StateQuestion question;
};

// Asks the running actor's state the question and answers 1 when it says no, 0 when it says yes.
uint32_t NegatedStateNode::CombatBehaviorTreeValueNodeT_GetValue()
{
    return !(CombatBehaviorController_GetCurrentAttacker()->*question)();
}
}   // namespace f4m_141195090

// @f4 0x1411950c0
// CombatBehaviorTreeValueNodeT<float,CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget> >   combatbehaviortreenode.h:283
namespace f4m_1411950d0 {
uint64_t CombatBehaviorTree_CombatBehaviorTarget_op_convert(uint64_t);
uint64_t CombatBehaviorTree_CombatBehaviorAttacker_op_convert(uint64_t);
typedef uint64_t (*HelperCallback1411950d0_36)(uint64_t, uint64_t);

void CombatBehaviorTreeValueNodeT_GetValue_2(uint64_t arg1)
{
    const uint64_t callResult1 = CombatBehaviorTree_CombatBehaviorTarget_op_convert((arg1 + 0x39));
    const uint64_t callResult2 = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(arg1 + 0x38);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    reinterpret_cast<HelperCallback1411950d0_36>(value3)(callResult2, callResult1);
    return;
}
}   // namespace f4m_1411950d0

// @f4 0x141195100
// ActorState::IsDrawingWeapon   actorstate.h:70
namespace f4m_141195110 {
// Selector of the "Wait To Draw Weapon" node: the weapon state is 1 or 2 (the weapon is not drawn yet).
bool ActorState_IsDrawingWeapon(const ActorState* actorState)
{
    return actorState->nWeaponState == 1 || actorState->nWeaponState == 2;
}
}   // namespace f4m_141195110

// @f4 0x141195120
// CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget>::LoadGame   combatbehavior.inl:68
namespace f4m_141195130 {
void AITimer_LoadGame(NiObject* object, void* arg);

void CombatBehaviorComposite_LoadGame(NiObject* object, void* arg)
{
    AITimer_LoadGame(object, arg);
    AITimer_LoadGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_141195130

// @f4 0x141195150
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>::LoadGame   combatbehavior.inl:68
namespace f4m_141195160 {
extern "C" {
    void CombatBehaviorIdle_LoadGame(void* param);
    void AITimer_LoadGame(void* param1, void* param2);
}

void CombatBehaviorComposite_LoadGame_2(void* param, void* param2) {
    CombatBehaviorIdle_LoadGame(param);
    AITimer_LoadGame((uint8_t*)param + 8, param2);
}
}   // namespace f4m_141195160

// @f4 0x141195290
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411952a0 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void AITimer_LoadGame(uint8_t* destination, void* source);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    uint32_t finalOffset = object->unknown120;
    uint8_t* destination = object->base + finalOffset;
    AITimer_LoadGame(destination, source);
    AITimer_LoadGame(destination + 8, source);
}
}   // namespace f4m_1411952a0

// @f4 0x141195390
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411953a0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load(void* self);
extern "C" void AITimer_LoadGame(void* self, void* other);

struct Cls_14115b1c0 {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted_14115b1c0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_2(Cls_14115b1c0* self, void* a2, void* a3)
{
    uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a2) + 0xc);
    void* rdi = a2;
    void* rsi = a3;
    ebx += 0x10;
    CombatBehaviorStack_CheckBuffer(rdi, ebx);
    uint32_t ecx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0xc);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0xc) = ebx;
    uint8_t* rcx = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rdi)) + ecx;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
        *reinterpret_cast<uint32_t*>(rcx + 8) = 0xff7fffffU;
        *reinterpret_cast<uint32_t*>(rcx + 0xc) = 0xff7fffffU;
    }
    uint32_t ebx2 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x120);
    void* rbx = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rdi)) + ebx2;
    void* rax = CombatObjectT_Load(rsi);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14115b1c0*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_14115b1c0*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
    AITimer_LoadGame(reinterpret_cast<uint8_t*>(rbx) + 8, rsi);
}
}   // namespace f4m_1411953a0

// @f4 0x141195430
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_141195440 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load(void* self);

struct Cls_14115e580 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted_14115e580 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_3(Cls_14115e580* self, Cls_14115e580* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14115e580*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_14115e580*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace f4m_141195440

// @f4 0x1411954b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411954c0 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorChangeResourcePriority {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorChangeResourcePriority()
    {
        value00 = 0;
    }

    uint64_t value00;
    uint8_t pad08[0x8];

    // CombatBehaviorChangeResourcePriority::LoadGame  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChangeResourcePriority_LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorChangeResourcePriority and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    thread->stack.Allocate<CombatBehaviorChangeResourcePriority>();
    thread->GetObject<CombatBehaviorChangeResourcePriority>()->CombatBehaviorChangeResourcePriority_LoadGame(buffer);
}
}   // namespace f4m_1411954c0

// @f4 0x141195510
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_141195520 {
struct CountedObject
{
    virtual void Slot00();
    virtual void Destroy();
    uint32_t refCount;
};

// Record appended to the block's data area.
struct Record
{
    void* link;
    float low;
    float high;
};

// Entry reached through an offset held in the block.
struct Entry
{
    CountedObject* object;
    uint64_t unk08;
    uint64_t unk10;
};

struct Block
{
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t entryOffset;
};

struct Source;

void CombatBehaviorStack_CheckBuffer(Block* block, uint32_t size);
void AITimer_LoadGame(void* target, Source* source);
CountedObject* CombatObjectT_Load(Source* source);
void BGSLoadGameBuffer_LoadDataEndian(Source* source, void* target, uint32_t size, uint32_t count);

void CombatBehaviorTreeNodeObjectBase_LoadGame_4(void* unused, Block* block, Source* source)
{
    uint32_t newSize = block->size + 0x20;
    CombatBehaviorStack_CheckBuffer(block, newSize);
    uint32_t oldSize = block->size;
    block->size = newSize;
    Record* record = (Record*)(block->data + oldSize);
    if (record)
    {
        record->link = 0;
        record->low = -3.402823466e+38f;
        record->high = -3.402823466e+38f;
    }
    Entry* entry = (Entry*)(block->data + block->entryOffset);
    AITimer_LoadGame(&entry->unk08, source);
    CountedObject* object = CombatObjectT_Load(source);
    CountedObject* old = entry->object;
    if (old != object)
    {
        if (object)
            _InterlockedIncrement((long*)&object->refCount);
        entry->object = object;
        if (old)
        {
            uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
            if (remaining == 0)
                old->Destroy();
        }
    }
    BGSLoadGameBuffer_LoadDataEndian(source, &entry->unk10, 12, 4);
}
}   // namespace f4m_141195520

// @f4 0x1411955c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411955d0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load(void* self);

struct Cls_14115e580 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted_14115e580 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_5(Cls_14115e580* self, Cls_14115e580* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14115e580*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_14115e580*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace f4m_1411955d0

// @f4 0x141195640
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_141195650 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_3(void*);
void BGSLoadGameBuffer_LoadStringA(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void CombatStaticBlackboard_LoadGame(void* arg2);
};

void Context140886780::CombatStaticBlackboard_LoadGame(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)BSTSingletonImplicit_QInstance(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_3(&local);
        BGSLoadGameBuffer_LoadStringA(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace f4m_141195650

// @f4 0x141195780
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_141195790 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());
void QInstance_10_destroy_instance();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_141195790 {
    SingletonArray_141195790() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad9e90;
extern uint32_t DAT_145ad9eb8;
extern SingletonArray_141195790 DAT_145ad9e98;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_141195790* GetSingletonArray_141195790()
{
    long state = DAT_145ad9e90;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad9e90, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad9e90;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad9eb8 & 1)) {
        DAT_145ad9eb8 |= 1;
        DAT_145ad9e98.SingletonArray_141195790::SingletonArray_141195790();
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad9e90 = 2;
    }
    return &DAT_145ad9e98;
}
}   // namespace f4m_141195790

// @f4 0x1411958b0
// BSTSmallArrayHeapAllocator<80>::Reallocate   bstsmallarray.inl:50
namespace f4m_1411958c0 {
// Forwards to BSTSmallArrayHeapAllocatorCore_Reallocate with the fixed size 0x50 as the last argument.

void* BSTSmallArrayHeapAllocatorCore_Reallocate(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, uint32_t a_arg5, uint32_t a_arg6,
                    uint32_t a_size);

void* BSTSmallArrayHeapAllocator_Reallocate(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, uint32_t a_arg5, uint32_t a_arg6)
{
	return BSTSmallArrayHeapAllocatorCore_Reallocate(a_arg1, a_arg2, a_arg3, a_arg4, a_arg5, a_arg6, 0x50);
}
}   // namespace f4m_1411958c0

// @f4 0x1411958e0
// CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget>::SaveGame   combatbehavior.inl:59
namespace f4m_1411958f0 {
struct BGSSaveFormBuffer;

// src: PDB 1.10.155
struct AITimer
{
    float fStartTime;
    float fTargetTime;
};

// The two timers a combat behavior composite saves.  // src: PDB 1.10.155
struct CombatBehaviorTimers
{
    AITimer CrouchTimer;
    AITimer UpdateTimer;
};

void AITimer_SaveGame(AITimer* apTimer, BGSSaveFormBuffer* apSaveGameBuffer);

// SaveGame of CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>.  // src: PDB 1.10.155
void CombatBehaviorComposite_SaveGame(CombatBehaviorTimers* apThis, BGSSaveFormBuffer* apSaveGameBuffer)
{
    AITimer_SaveGame(&apThis->CrouchTimer, apSaveGameBuffer);
    AITimer_SaveGame(&apThis->UpdateTimer, apSaveGameBuffer);
}
}   // namespace f4m_1411958f0

// @f4 0x141195910
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>::SaveGame   combatbehavior.inl:59
namespace f4m_141195920 {
extern "C" {
    void CombatBehaviorIdle_SaveGame(void* param);
    void AITimer_SaveGame(void* param1, void* param2);
}

void CombatBehaviorComposite_SaveGame_2(void* param, void* param2) {
    CombatBehaviorIdle_SaveGame(param);
    AITimer_SaveGame((uint8_t*)param + 8, param2);
}
}   // namespace f4m_141195920

// @f4 0x141195950
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_141195960 {
struct CombatObject;
struct ArchiveWriter;
struct ObjectSerializer;

struct SerializedEntry
{
    CombatObject* object;
};

struct SerializationContext
{
    unsigned char* objectData;
    unsigned char contextState[0x118];
    uint32_t entryOffset;
};

void CombatStaticBlackboard_SaveGame(SerializedEntry* entry, ArchiveWriter* archive);
void CombatObjectT_Save(ArchiveWriter* archive, CombatObject* object);

void CombatBehaviorTreeCreateContextNode_SaveGame(ObjectSerializer*, const SerializationContext* context, ArchiveWriter* archive)
{
    SerializedEntry* entry = reinterpret_cast<SerializedEntry*>(context->objectData + context->entryOffset);
    CombatStaticBlackboard_SaveGame(entry, archive);
    return CombatObjectT_Save(archive, entry->object);
}
}   // namespace f4m_141195960

// @f4 0x141195990
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411959a0 {
void AITimer_SaveGame(void* apThis, void* apArg);

void CombatBehaviorTreeNodeObjectBase_SaveGame(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	AITimer_SaveGame(pValue, apArg);
	AITimer_SaveGame(pValue + 8, apArg);
}
}   // namespace f4m_1411959a0

// @f4 0x1411959d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411959e0 {
uint64_t CombatBehaviorIdle_SaveGame(uint64_t, uint64_t);
uint64_t AITimer_SaveGame(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeNodeObjectBase_SaveGame_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    CombatBehaviorIdle_SaveGame((static_cast<uint64_t>(value1) + value2), arg3);
    return AITimer_SaveGame((static_cast<uint64_t>(value1) + value2) + 0x8, arg3);
}
}   // namespace f4m_1411959e0

// @f4 0x141195a10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141195a20 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorAcquireOptimalRange {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorAcquireOptimalRange's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorAcquireOptimalRange* object = thread->GetObject<CombatBehaviorAcquireOptimalRange>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save(buffer, object->combatObject00);
    object->aiTimer08.AITimer_SaveGame(buffer);
}
}   // namespace f4m_141195a20

// @f4 0x141195a50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141195a60 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_3(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_141195a60

// @f4 0x141195a70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141195a80 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorChangeResourcePriority_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_SaveGame_4(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorChangeResourcePriority_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_141195a80

// @f4 0x141195a90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141195aa0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorMaintainOptimalRange_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_5(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorMaintainOptimalRange_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_141195aa0

// @f4 0x141195ab0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141195ac0 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_6(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_141195ac0

// @f4 0x141195ad0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_141195ae0 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_141195ae0

// @f4 0x141195b90
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::Swap   bstarray.inl:1300
namespace f4m_141195ba0 {
// 16-byte element of the small array.
struct PairEntry {
    void* first;
    void* second;
};

void BSTArrayInternal_SwapElements(void* a, void* b, void* temp, uint32_t size);

// Small array whose first element lives inline while bit 31 of capacity is set.
struct SmallPairArray {
    uint32_t capacity;   // 0x00
    uint32_t pad04;
    union {
        PairEntry* heap;
        PairEntry local[1];
    };   // 0x08

    uint32_t IsLocal() const { return capacity >> 31; }
    PairEntry* GetData() { return IsLocal() ? local : heap; }

    void BSTArray_Swap(uint32_t a, uint32_t b);
};

// Swaps two elements through a temporary.
void SmallPairArray::BSTArray_Swap(uint32_t a, uint32_t b)
{
    PairEntry temp;
    BSTArrayInternal_SwapElements(&GetData()[a], &GetData()[b], &temp, sizeof(PairEntry));
}
}   // namespace f4m_141195ba0

// @f4 0x141195be0
// BSTArrayInternal::SwapItems<BSTTuple<NiPoint3,float>,16>::Swap   bstarray.inl:1231
namespace f4m_141195bf0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace f4m_141195bf0

// @f4 0x141195c00
// CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget>::Update   combatbehavior.inl:28
namespace f4m_141195c10 {
extern "C" float AITimer_fTimer; // AITimer::fTimer // src: PDB 1.10.155

struct CombatBehaviorCheckRangedTarget // src: PDB 1.10.155
{
    char _data; // incomplete type, at least 1 byte
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    char pad0[0x14C];
    unsigned int stateFlag; // offset 0x14C
};

// The per-thread combat behavior thread pointer.  // src: PDB 1.10.155
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern "C" void __fastcall CombatBehaviorThread_Ascend(CombatBehaviorThread* pThread); // Ascend // src: PDB 1.10.155
extern "C" void __fastcall CombatBehaviorCheckRangedTarget_Update(CombatBehaviorCheckRangedTarget* pCheckRangedTarget); // Update // src: PDB 1.10.155

// CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> // src: PDB 1.10.155
struct CombatBehaviorComposite_Crouch_CheckRangedTarget
{
    float fStartTime; // offset 0x0 // src: PDB 1.10.155 (CrouchTimer.fStartTime)
    float fTargetTime; // offset 0x4 // src: PDB 1.10.155 (CrouchTimer.fTargetTime)
    CombatBehaviorCheckRangedTarget CombatBehaviorCheckRangedTarget; // offset 0x8 // src: PDB 1.10.155
};

void __fastcall CombatBehaviorComposite_Update(CombatBehaviorComposite_Crouch_CheckRangedTarget* pComposite) // src: PDB 1.10.155
{
    if ((AITimer_fTimer - pComposite->fStartTime) >= pComposite->fTargetTime)
    {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
    if (CombatBehaviorController_pCurrentThread->stateFlag == 1)
    {
        CombatBehaviorCheckRangedTarget_Update(&pComposite->CombatBehaviorCheckRangedTarget);
    }
}
}   // namespace f4m_141195c10

// @f4 0x141195c80
// CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget>::Update   combatbehavior.inl:28
namespace f4m_141195c90 {
extern __declspec(thread) uint32_t CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorIdle_Update(void);
extern void CombatBehaviorCheckRangedTarget_Update(uint64_t);

void CombatBehaviorComposite_Update_2(int64_t argument1)
{

  CombatBehaviorIdle_Update();
  if (*(int *)(*(int64_t *)
                &CombatBehaviorController_pCurrentThread + 0x14c) == 1) {
    CombatBehaviorCheckRangedTarget_Update((uint64_t)(argument1 + 8));
    return;
  }
  return;
}
}   // namespace f4m_141195c90

// @f4 0x141195ce0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::Update   combatbehaviortreenode.inl:38
namespace f4m_141195cf0 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorComposite_Update(unsigned __int64, Ptr*);
void CombatBehaviorTreeNodeObjectBase_Update(int, Ptr* p) { CombatBehaviorComposite_Update(p->m_off + p->m_base, p); }
}   // namespace f4m_141195cf0

// @f4 0x141195cf0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget> >::Update   combatbehaviortreenode.inl:38
namespace f4m_141195d00 {
// CombatBehaviorTreeNodeObjectBase_Update_2: 80 bytes, ?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorComposite@VCombatBehaviorMovementIdle@@VCombatBehaviorCheckRangedTarget@@, virtual function slot 4.
// src: RTTI

// Stand-in for the combat behavior context passed in the second argument.
// Its fields are only known by offset here; the shared headers do not define it yet.
struct CombatBehaviorContext
{
    char* nodeBase;                 // +0x000
    __int64 field008;               // +0x008
    __int64 field010;               // +0x010
    __int64 field018;               // +0x018
    __int64 field020;               // +0x020
    __int64 field028;               // +0x028
    __int64 field030;               // +0x030
    __int64 field038;               // +0x038
    __int64 field040;               // +0x040
    __int64 field048;               // +0x048
    __int64 field050;               // +0x050
    __int64 field058;               // +0x058
    __int64 field060;               // +0x060
    __int64 field068;               // +0x068
    __int64 field070;               // +0x070
    __int64 field078;               // +0x078
    __int64 field080;               // +0x080
    __int64 field088;               // +0x088
    __int64 field090;               // +0x090
    __int64 field098;               // +0x098
    __int64 field0a0;               // +0x0a0
    __int64 field0a8;               // +0x0a8
    __int64 field0b0;               // +0x0b0
    __int64 field0b8;               // +0x0b8
    __int64 field0c0;               // +0x0c0
    __int64 field0c8;               // +0x0c8
    __int64 field0d0;               // +0x0d0
    __int64 field0d8;               // +0x0d8
    __int64 field0e0;               // +0x0e0
    __int64 field0e8;               // +0x0e8
    __int64 field0f0;               // +0x0f0
    __int64 field0f8;               // +0x0f8
    __int64 field100;               // +0x100
    __int64 field108;               // +0x108
    __int64 field110;               // +0x110
    __int64 field118;               // +0x118
    unsigned int nodeOffset;        // +0x120
};

// Stand-in for the thread-local combat data referenced by this node.
struct CombatThreadData
{
    __int64 field000;               // +0x000
    __int64 field008;               // +0x008
    __int64 field010;               // +0x010
    __int64 field018;               // +0x018
    __int64 field020;               // +0x020
    __int64 field028;               // +0x028
    __int64 field030;               // +0x030
    __int64 field038;               // +0x038
    __int64 field040;               // +0x040
    __int64 field048;               // +0x048
    __int64 field050;               // +0x050
    __int64 field058;               // +0x058
    __int64 field060;               // +0x060
    __int64 field068;               // +0x068
    __int64 field070;               // +0x070
    __int64 field078;               // +0x078
    __int64 field080;               // +0x080
    __int64 field088;               // +0x088
    __int64 field090;               // +0x090
    __int64 field098;               // +0x098
    __int64 field0a0;               // +0x0a0
    __int64 field0a8;               // +0x0a8
    __int64 field0b0;               // +0x0b0
    __int64 field0b8;               // +0x0b8
    __int64 field0c0;               // +0x0c0
    __int64 field0c8;               // +0x0c8
    __int64 field0d0;               // +0x0d0
    __int64 field0d8;               // +0x0d8
    __int64 field0e0;               // +0x0e0
    __int64 field0e8;               // +0x0e8
    __int64 field0f0;               // +0x0f0
    __int64 field0f8;               // +0x0f8
    __int64 field100;               // +0x100
    __int64 field108;               // +0x108
    __int64 field110;               // +0x110
    __int64 field118;               // +0x118
    __int64 field120;               // +0x120
    __int64 field128;               // +0x128
    __int64 field130;               // +0x130
    __int64 field138;               // +0x138
    __int64 field140;               // +0x140
    unsigned int field148;          // +0x148
    unsigned int combatPhase;       // +0x14c
};

void CombatBehaviorIdle_Update(char* node);
void CombatBehaviorCheckRangedTarget_Update(char* child);

extern __declspec(thread) CombatThreadData* CombatBehaviorController_pCurrentThread;

void CombatBehaviorTreeNodeObjectBase_Update_2(void* /* self */, CombatBehaviorContext* context)
{
    char* node = context->nodeBase + context->nodeOffset;
    CombatBehaviorIdle_Update(node);
    if (CombatBehaviorController_pCurrentThread->combatPhase == 1)
        CombatBehaviorCheckRangedTarget_Update(node + 8);
}
}   // namespace f4m_141195d00

// @f4 0x141195d40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::Update   combatbehaviortreenode.inl:38
namespace f4m_141195d50 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141195d50 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireOptimalRange_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141195d50 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread141195d50* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141195d50::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread141195d50* thread)
{
    CombatBehaviorAcquireOptimalRange_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141195d50

// @f4 0x141195d50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::Update   combatbehaviortreenode.inl:38
namespace f4m_141195d60 {
struct CombatBehaviorThread;

// The behavior thread that is running on this system thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// What the range behavior drives.
class RangeTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Update();

    uint64_t unk08;
    uint32_t unk10;
    int32_t state;
};

// The state of the adjust-range behavior on a thread's stack.  src: RTTI (name of the owning node's object)
struct CombatBehaviorAdjustRange {
    bool CombatBehavior_CheckTargetChanged();

    // Updates the target; the behavior ends once the target has left its four working states or the check passes.
    void Update()
    {
        target->Update();
        switch (target->state) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (!CombatBehavior_CheckTargetChanged()) {
                return;
            }
            break;
        }
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }

    RangeTarget* target;
};

// A behavior thread: a byte stack of behavior objects and the offset of the current one.
struct CombatBehaviorThread {
    template <class Type>
    Type* GetCurrentObject()
    {
        return reinterpret_cast<Type*>(buffer + current);
    }

    char* buffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t current;
};

// The tree node that runs the adjust-range behavior.
struct CombatBehaviorTreeNodeObjectBase {
    void CombatBehaviorTreeNodeObjectBase_Update_4(CombatBehaviorThread* thread);
};

// Updates the behavior object that is current on the thread.
void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Update_4(CombatBehaviorThread* thread)
{
    thread->GetCurrentObject<CombatBehaviorAdjustRange>()->Update();
}
}   // namespace f4m_141195d60

// @f4 0x141195db0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Update   combatbehaviortreenode.inl:38
namespace f4m_141195dc0 {
struct CombatBehaviorThread;

class CombatBehaviorSequenceNode;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_5(CombatBehaviorSequenceNode* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141195dc0

// @f4 0x141195de0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::Update   combatbehaviortreenode.inl:38
namespace f4m_141195df0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141195df0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorMaintainOptimalRange_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141195df0 {
    void CombatBehaviorTreeNodeObjectBase_Update_6(BehaviorThread141195df0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141195df0::CombatBehaviorTreeNodeObjectBase_Update_6(BehaviorThread141195df0* thread)
{
    CombatBehaviorMaintainOptimalRange_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141195df0

// @f4 0x141195df0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Update   combatbehaviortreenode.inl:38
namespace f4m_141195e00 {
// src: PC_PDB_2019 0x141195e00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Update: runs the strafe behaviour that sits on top of the
// thread's object stack. The behaviour updates its movement request and ascends the current thread when the request
// is no longer in one of its running states (1-4) or the combat target changed.

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// the movement request a strafe behaviour drives (reasoned name; only what this function needs)
class CombatMovementRequest
{
public:
    virtual ~CombatMovementRequest();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Update();   // 28

    char unk08[0x14 - 0x08];
    int eStatus;   // 14
};

class CombatBehavior
{
protected:
    bool CheckTargetChanged();
};

class CombatBehaviorStrafe : public CombatBehavior
{
public:
    void Update();

    CombatMovementRequest* pRequest;   // 00
};

class CombatBehaviorStack
{
public:
    char* pBuffer;   // 00
    char unk08[0x10 - 0x08];
};

class CombatBehaviorThread
{
public:
    void Ascend();

    template <class T>
    T* GetCurrentObject() { return (T*)(Stack.pBuffer + uiStackPosition); }

    CombatBehaviorStack Stack;   // 000
    char unk010[0x120 - 0x10];
    unsigned int uiStackPosition;   // 120
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread being run

inline void CombatBehaviorStrafe::Update()
{
    pRequest->Update();
    int status = pRequest->eStatus;
    if (status < 1 || status > 4 || CheckTargetChanged()) {
        CombatBehaviorController_pCurrentThread->Ascend();
    }
}

class CombatBehaviorTreeNode
{
public:
    char unk00[0x28];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    virtual void Update(CombatBehaviorThread* apThread) const;
};

template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::Update(CombatBehaviorThread* apThread) const
{
    apThread->GetCurrentObject<T>()->Update();
}

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>;
}   // namespace f4m_141195e00

// @f4 0x141195e50
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_141195e60 {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_RangedMovement_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace f4m_141195e60

// @f4 0x141195e80
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement,bool (__cdecl CombatBehaviorContextRangedMovement::*)(void)> > >::Validate   combatbehaviortreenode.inl:231
namespace f4m_141195e90 {
// CombatBehaviorTreeConditionalNode_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_141195e90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_141195e90 {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate(const Other_141195e90* a_other);
};

bool Object_141195e90::CombatBehaviorTreeConditionalNode_Validate(const Other_141195e90* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_141195e90

// @f4 0x141195e90
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::Validate   combatbehaviortreenode.inl:319
namespace f4m_141195ea0 {
// CombatBehaviorTreeCreateContextNode_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_141195ea0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_141195ea0 {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_Validate(const Other_141195ea0* a_other);
};

bool Object_141195ea0::CombatBehaviorTreeCreateContextNode_Validate(const Other_141195ea0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_141195ea0

// @f4 0x141195ea0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::Validate   combatbehaviortreenode.h:89
namespace f4m_141195eb0 {
class CombatBehaviorCheckRangedTarget;

class CombatBehaviorCrouch;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141195eb0

// @f4 0x141195eb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget> >::Validate   combatbehaviortreenode.h:89
namespace f4m_141195ec0 {
class CombatBehaviorCheckRangedTarget;

class CombatBehaviorMovementIdle;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141195ec0

// @f4 0x141195ec0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::Validate   combatbehaviortreenode.h:89
namespace f4m_141195ed0 {
class CombatBehaviorAcquireOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141195ed0

// @f4 0x141195ed0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::Validate   combatbehaviortreenode.h:89
namespace f4m_141195ee0 {
class CombatBehaviorAdjustRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_4(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141195ee0

// @f4 0x141195ee0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Validate   combatbehaviortreenode.h:89
namespace f4m_141195ef0 {
class CombatBehaviorChangeResourcePriority;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_5(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace f4m_141195ef0

// @f4 0x141195ef0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::Validate   combatbehaviortreenode.h:89
namespace f4m_141195f00 {
class CombatBehaviorMaintainOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_6(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141195f00

// @f4 0x141195f00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Validate   combatbehaviortreenode.h:89
namespace f4m_141195f10 {
class CombatBehaviorStrafe;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_7(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141195f10

// @f4 0x142abf050
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abf060 {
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
}   // namespace f4m_142abf060

// @f4 0x142abf080
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abf090 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abf090

// @f4 0x142abf090
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abf0a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abf0a0

// @f4 0x142abf0a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abf0b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abf0b0

// @f4 0x142abf0b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abf0c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abf0c0

// @f4 0x142abf0c0
// `dynamic initializer for 'CrouchRestrictionTimer''   combatbehaviorrangedmovement.cpp:352
namespace f4m_142abf0d0 {
extern void* CrouchRestrictionTimer_f;
extern uint32_t DAT_145ad9e48;
extern unsigned char DAT_142d74508[];

void CombatBlackboardMemberBase_ctor(void* member, const char* name);
void destroy_CrouchRestrictionTimer();
void atexit_f(void (*destroy)());

struct SingletonArray_141195790
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase members;
    uint32_t alignment;
    uint32_t storageSize;
};

SingletonArray_141195790* GetSingletonArray_141195790();

static inline void RegisterBlackboardMember(SingletonArray_141195790* owner, void** timer,
                                             uint32_t& offset)
{
    const uint32_t needed = owner->storageSize + 8;
    const uint32_t aligned = (needed + 3) & ~3u;
    offset = aligned;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&owner->allocator);
    const uint32_t index = owner->members.AddUninitialized(functor, owner->allocator.capacity, 8);
    if (index != static_cast<uint32_t>(-1))
    {
        void*** entries = static_cast<void***>(owner->allocator.data);
        void*** entry = entries + index;
        if (entry != nullptr)
            *entry = timer;
    }
    owner->storageSize += (aligned - needed) + 8;
}

// src: PC_PDB_2019 0x142abf0d0
void InitCrouchRestrictionTimer()
{
    void** timer = &CrouchRestrictionTimer_f;
    CombatBlackboardMemberBase_ctor(timer, "CrouchRestrictionTimer");
    DAT_145ad9e48 = 0;
    CrouchRestrictionTimer_f = DAT_142d74508;

    RegisterBlackboardMember(GetSingletonArray_141195790(), timer, DAT_145ad9e48);
    atexit_f(destroy_CrouchRestrictionTimer);
}
}   // namespace f4m_142abf0d0

// @f4 0x142abf190
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abf1a0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abf1a0

// @f4 0x142abf1b0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142abf1c0 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142abf1c0

// @f4 0x142abf1d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abf1e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abf1e0

// @f4 0x142abf1f0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142abf200 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142abf200

// @f4 0x142abf210
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142abf220 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142abf220

// @f4 0x142abf230
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142abf240 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142abf240

// @f4 0x142abf250
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abf260 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abf260

// @f4 0x142abf260
// `dynamic initializer for 'MaintainOptimalRangeRestrictionTimer''   combatbehaviorrangedmovement.cpp:486
namespace f4m_142abf270 {
extern void* MaintainOptimalRangeRestrictionTimer_f;
extern uint32_t DAT_145ad9e60;
extern unsigned char DAT_142d74508[];

void CombatBlackboardMemberBase_ctor(void* member, const char* name);
void destroy_MaintainOptimalRangeRestrictionTimer();
void atexit_f(void (*destroy)());

struct OptimalRangeBlackboardMembers
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase members;
    uint32_t alignment;
    uint32_t storageSize;
};

OptimalRangeBlackboardMembers* BSTSingletonImplicit_QInstance();

static inline void RegisterOptimalRangeTimer(OptimalRangeBlackboardMembers* owner,
                                              void** timer, uint32_t& offset)
{
    const uint32_t needed = owner->storageSize + 8;
    const uint32_t aligned = (needed + 3) & ~3u;
    offset = aligned;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&owner->allocator);
    const uint32_t index = owner->members.AddUninitialized(functor, owner->allocator.capacity, 8);
    if (index != static_cast<uint32_t>(-1))
    {
        void*** entries = static_cast<void***>(owner->allocator.data);
        void*** entry = entries + index;
        if (entry != nullptr)
            *entry = timer;
    }
    owner->storageSize += (aligned - needed) + 8;
}

// src: PC_PDB_2019 0x142abf270
void InitMaintainOptimalRangeRestrictionTimer()
{
    void** timer = &MaintainOptimalRangeRestrictionTimer_f;
    CombatBlackboardMemberBase_ctor(timer, "MaintainOptimalRangeRestrictionTimer");
    DAT_145ad9e60 = 0;
    MaintainOptimalRangeRestrictionTimer_f = DAT_142d74508;

    RegisterOptimalRangeTimer(BSTSingletonImplicit_QInstance(), timer, DAT_145ad9e60);
    atexit_f(destroy_MaintainOptimalRangeRestrictionTimer);
}
}   // namespace f4m_142abf270

// @f4 0x142abf330
// `dynamic initializer for 'RangedMovementTree''   combatbehaviorrangedmovement.cpp:155
namespace f4m_142abf340 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeRangedMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeRangedMovement RangedMovementTree_f;
// vtable of CombatBehaviorTreeRangedMovement (src: RTTI)
extern const void* const DAT_142d74320[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_RangedMovementTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "RangedMovement": dynamic initializer of the global CombatBehaviorTreeRangedMovement
void InitCombatBehaviorTreeRangedMovement()
{
    CombatBehaviorTree_ctor(&RangedMovementTree_f, "RangedMovement");
    RangedMovementTree_f.vtable = DAT_142d74320;
    atexit_f(destroy_RangedMovementTree);
}
}   // namespace f4m_142abf340

// @f4 0x142abf370
// `dynamic initializer for 'StrafeRestrictionTimer''   combatbehaviorrangedmovement.cpp:226
namespace f4m_142abf380 {
extern void* StrafeRestrictionTimer_f;
extern uint32_t DAT_145ad9e28;
extern unsigned char DAT_142d74508[];

void CombatBlackboardMemberBase_ctor(void* member, const char* name);
void destroy_StrafeRestrictionTimer();
void atexit_f(void (*destroy)());

struct SingletonArray_141195790
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase members;
    uint32_t alignment;
    uint32_t storageSize;
};

SingletonArray_141195790* GetSingletonArray_141195790();

static inline void RegisterStrafeTimer(SingletonArray_141195790* owner, void** timer,
                                      uint32_t& offset)
{
    const uint32_t needed = owner->storageSize + 8;
    const uint32_t aligned = (needed + 3) & ~3u;
    offset = aligned;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&owner->allocator);
    const uint32_t index = owner->members.AddUninitialized(functor, owner->allocator.capacity, 8);
    if (index != static_cast<uint32_t>(-1))
    {
        void*** entries = static_cast<void***>(owner->allocator.data);
        void*** entry = entries + index;
        if (entry != nullptr)
            *entry = timer;
    }
    owner->storageSize += (aligned - needed) + 8;
}

// src: PC_PDB_2019 0x142abf380
void InitStrafeRestrictionTimer()
{
    void** timer = &StrafeRestrictionTimer_f;
    CombatBlackboardMemberBase_ctor(timer, "StrafeRestrictionTimer");
    DAT_145ad9e28 = 0;
    StrafeRestrictionTimer_f = DAT_142d74508;

    RegisterStrafeTimer(GetSingletonArray_141195790(), timer, DAT_145ad9e28);
    atexit_f(destroy_StrafeRestrictionTimer);
}
}   // namespace f4m_142abf380

// @f4 0x142abf440
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abf450 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abf450

// @f4 0x142abf460
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abf470 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abf470

// @f4 0x142abf480
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abf490 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abf490

// @f4 0x142abf4a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abf4b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abf4b0

// @f4 0x142abf4c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abf4d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad9e84;
extern float DAT_145ad9e88;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad9e84 = fBS2HkScaleSC_f;
	DAT_145ad9e88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abf4d0

// @f4 0x142abf4f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abf500 {
struct AxisValues
{
    float x;
    float y;
    float z;
};

extern float fHk2BSScaleSC;
extern AxisValues vHk2BSScaleSC_f;

void bhkConvert_init_vHk2BSScaleSC()
{
    const float value = fHk2BSScaleSC;
    vHk2BSScaleSC_f.x = value;
    vHk2BSScaleSC_f.y = value;
    vHk2BSScaleSC_f.z = value;
}
}   // namespace f4m_142abf500

// @f4 0x142becf60
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142becf70 {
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
void DestroyNiPtrArray_142becf70() {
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
}   // namespace f4m_142becf70

// @f4 0x142becfc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142becfd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142becfd0

// @f4 0x142becfd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142becfe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142becfe0

// @f4 0x142becfe0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142becff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142becff0

// @f4 0x142becff0
// `dynamic atexit destructor for 'CrouchRestrictionTimer''
namespace f4m_142bed000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CrouchRestrictionTimer_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CrouchRestrictionTimer() { CombatBlackboardMemberBase_dtor(&CrouchRestrictionTimer_f); }
}   // namespace f4m_142bed000

// @f4 0x142bed000
// `dynamic atexit destructor for 'MaintainOptimalRangeRestrictionTimer''
namespace f4m_142bed010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MaintainOptimalRangeRestrictionTimer_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_MaintainOptimalRangeRestrictionTimer() { CombatBlackboardMemberBase_dtor(&MaintainOptimalRangeRestrictionTimer_f); }
}   // namespace f4m_142bed010

// @f4 0x142bed010
// `dynamic atexit destructor for 'RangedMovementTree''
namespace f4m_142bed020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RangedMovementTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_RangedMovementTree_2() { CombatBehaviorTree_dtor(&RangedMovementTree_f); }
}   // namespace f4m_142bed020

// @f4 0x142bed020
// `dynamic atexit destructor for 'StrafeRestrictionTimer''
namespace f4m_142bed030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StrafeRestrictionTimer_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_StrafeRestrictionTimer() { CombatBlackboardMemberBase_dtor(&StrafeRestrictionTimer_f); }
}   // namespace f4m_142bed030

// @f4 0x142bed030
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destruc
namespace f4m_142bed040 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad9e98;
void BSTArray_DestructItems_3(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145ad9e98.heap.data) {
        BSTArray_DestructItems_3(&DAT_145ad9e98, 0, DAT_145ad9e98.base.size);
        DAT_145ad9e98.heap.Deallocate();
        DAT_145ad9e98.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145ad9e98.base);
    BSTArrayHeapAllocator_dtor(&DAT_145ad9e98.heap);
}
}   // namespace f4m_142bed040

// @f4 0x142bed090
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement,bool (__cdecl CombatBehaviorContextRangedMovement::*)(void)> > >::GetClassType'
namespace f4m_142bed0a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9f30;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad9f30); }
}   // namespace f4m_142bed0a0

// @f4 0x142bed0a0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed0b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9f10;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145ad9f10); }
}   // namespace f4m_142bed0b0

// @f4 0x142bed0b0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorCheckRangedTarget> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9f20;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_3() { BSFixedString_dtor(&DAT_145ad9f20); }
}   // namespace f4m_142bed0c0

// @f4 0x142bed0c0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9ed0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_4() { BSFixedString_dtor(&DAT_145ad9ed0); }
}   // namespace f4m_142bed0d0

// @f4 0x142bed0d0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed0e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9ef0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_5() { BSFixedString_dtor(&DAT_145ad9ef0); }
}   // namespace f4m_142bed0e0

// @f4 0x142bed0e0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed0f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9f00;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_6() { BSFixedString_dtor(&DAT_145ad9f00); }
}   // namespace f4m_142bed0f0

// @f4 0x142bed0f0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9ec0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_7() { BSFixedString_dtor(&DAT_145ad9ec0); }
}   // namespace f4m_142bed100

// @f4 0x142bed100
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9ee0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_8() { BSFixedString_dtor(&DAT_145ad9ee0); }
}   // namespace f4m_142bed110
