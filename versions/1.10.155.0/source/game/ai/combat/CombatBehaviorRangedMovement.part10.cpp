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

// @f4 0x141195ab0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141195ac0 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_6(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_141195ac0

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
