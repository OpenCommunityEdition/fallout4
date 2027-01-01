#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <type_traits>
#include <new>
#include <float.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <atomic>
#include <string.h>

// @f4 0x14114e920
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14114e930 {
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
}   // namespace f4m_14114e930

// @f4 0x14114e940
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14114e950 {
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
}   // namespace f4m_14114e950

// @f4 0x14114e980
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14114e990 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14114e990

// @f4 0x14114e990
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14114e9a0 {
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
}   // namespace f4m_14114e9a0

// @f4 0x14114e9e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14114e9f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14114e9f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14114e9f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14114e9f0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14114e9f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry14114e9f0** item)
{
    EntryManager14114e9f0* manager = DAT_1458cd0a0;
    Entry14114e9f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14114e9f0

// @f4 0x14114efb0
// CombatBehaviorDiveBomb::Update   combatbehaviorflight.cpp:211
namespace f4m_14114efc0 {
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

    void CombatBehaviorDiveBomb_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatTaskOwner::CombatBehaviorDiveBomb_Update()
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
}   // namespace f4m_14114efc0

// @f4 0x14114f060
// CombatBehaviorDiveBomb::LoadGame   combatbehaviorflight.cpp:232
namespace f4m_14114f070 {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release slot 1)
struct Res14114f070 {
    virtual void slot0() {}
    virtual void slot1() {}
    volatile long ref;   // +0x08
};

struct Holder14114f070 {
    Res14114f070* ptr;       // +0x00
};

extern "C" Res14114f070* CombatObjectT_Load(Res14114f070*);

void CombatBehaviorDiveBomb_LoadGame(Holder14114f070* self, Res14114f070* p)
{
    Res14114f070* np = CombatObjectT_Load(p);
    Res14114f070* old = self->ptr;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    self->ptr = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->slot1();
    }
}
}   // namespace f4m_14114f070

// @f4 0x14114fe50
// CombatBehaviorHover::Exit   combatbehaviorflight.cpp:410
namespace f4m_14114fe60 {
class Actor;

struct ActorHandle
{
    uint32_t uiHandle;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    uint64_t m_vtable;
    uint64_t m_kBase08;
    uint64_t m_kBase10;
    uint64_t m_kBase18;
    BSHandleRefObject m_kRefObject;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

extern "C" float DAT_142c4b1f4;
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle* apHandle, NiPointer<Actor>* apOut);
extern "C" void Actor_RequestStopHover(Actor* apActor);

struct CachedActorRef
{
    Actor* pCached;
    ActorHandle hActor;
};

struct CombatActorSmartPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
    CachedActorRef kRef;
};

class CombatController
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60;
    uint32_t m_hAttacker;
    uint32_t m_hTarget;
    uint64_t m_kField70; uint64_t m_kField78; uint64_t m_kField80; uint64_t m_kField88;
    uint64_t m_kField90; uint64_t m_kField98; uint64_t m_kFieldA0; uint64_t m_kFieldA8;
    uint64_t m_kFieldB0; uint64_t m_kFieldB8; uint64_t m_kFieldC0; uint64_t m_kFieldC8;
    uint64_t m_kFieldD0; uint64_t m_kFieldD8; uint64_t m_kFieldE0; uint64_t m_kFieldE8;
    uint64_t m_kFieldF0; uint64_t m_kFieldF8; uint64_t m_kField100; uint64_t m_kField108;
    uint64_t m_kField110; uint64_t m_kField118; uint64_t m_kField120; uint64_t m_kField128;
    uint64_t m_kField130; uint64_t m_kField138; uint64_t m_kField140; uint64_t m_kField148;
    uint64_t m_kField150; uint64_t m_kField158; uint64_t m_kField160; uint64_t m_kField168;
    uint64_t m_kField170;
    Actor* m_pCachedAttacker;
};

class CombatBehaviorContext
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60;
    CombatController* m_pController;
};

class CombatBehaviorThread
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60; uint64_t m_kField68; uint64_t m_kField70; uint64_t m_kField78;
    uint64_t m_kField80; uint64_t m_kField88; uint64_t m_kField90; uint64_t m_kField98;
    uint64_t m_kFieldA0; uint64_t m_kFieldA8; uint64_t m_kFieldB0; uint64_t m_kFieldB8;
    uint64_t m_kFieldC0; uint64_t m_kFieldC8; uint64_t m_kFieldD0; uint64_t m_kFieldD8;
    uint64_t m_kFieldE0; uint64_t m_kFieldE8; uint64_t m_kFieldF0; uint64_t m_kFieldF8;
    uint64_t m_kField100; uint64_t m_kField108; uint64_t m_kField110; uint64_t m_kField118;
    uint64_t m_kField120; uint64_t m_kField128; uint64_t m_kField130; uint64_t m_kField138;
    uint64_t m_kField140; uint64_t m_kField148; uint64_t m_kField150;
    CombatBehaviorContext* m_pContext;
};

extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct AITimer
{
    float fStartTime;
    float fEndTime;
};

class CombatBehaviorHover
{
public:
    void Exit();

    void* m_pPath;
    void* m_pAimController;
    AITimer m_kHoverTimer;
    AITimer m_kStrafeTimer;
};

// src: PC_PDB_2019 0x14114fe60
void CombatBehaviorHover::Exit()
{
    if (DAT_142c4b1f4 >= m_kHoverTimer.fEndTime)
        return;

    CombatController* pController = CombatBehaviorController_pCurrentThread->m_pContext->m_pController;
    uint32_t uiHandle = pController->m_hAttacker;
    Actor* pCachedAttacker = pController->m_pCachedAttacker;

    const uint32_t* pHandleSource = pCachedAttacker != 0 ? &BSUntypedPointerHandle_hNull : &uiHandle;

    CombatActorSmartPtr spattacker;
    spattacker.kRef.pCached = pCachedAttacker;
    uint32_t uiResolvedHandle = *pHandleSource;
    Actor* pSmartActor = 0;
    spattacker.spActor.m_pObject = pSmartActor;
    spattacker.kRef.hActor.uiHandle = uiResolvedHandle;

    Actor* pAttacker = pCachedAttacker;
    if (uiResolvedHandle != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(&spattacker.kRef.hActor, &spattacker.spActor);
        pSmartActor = spattacker.spActor.m_pObject;
        pAttacker = pSmartActor;
        spattacker.pActor = pSmartActor;
    }
    else
    {
        spattacker.pActor = pAttacker;
    }

    if (pAttacker != 0)
        Actor_RequestStopHover(pAttacker);

    if (pSmartActor != 0)
        pSmartActor->m_kRefObject.DecRefCount();
}
}   // namespace f4m_14114fe60

// @f4 0x14114ff30
// CombatBehaviorHover::SaveGame   combatbehaviorflight.cpp:422
namespace f4m_14114ff40 {
struct FUN_14114ff40_Stream;

void CombatObjectT_Save(FUN_14114ff40_Stream* stream, void* form); // writes a form reference

struct FUN_14114ff40_Value
{
    void AITimer_SaveGame(FUN_14114ff40_Stream* stream); // writes the value
    uint64_t data;
};

// Reasoned: two form references and two values, written in order.
struct FUN_14114ff40_Record
{
    void*               first;  // 0x00
    void*               second; // 0x08
    FUN_14114ff40_Value third;  // 0x10
    FUN_14114ff40_Value fourth; // 0x18

    void CombatBehaviorHover_SaveGame(FUN_14114ff40_Stream* stream);
};

void FUN_14114ff40_Record::CombatBehaviorHover_SaveGame(FUN_14114ff40_Stream* stream)
{
    CombatObjectT_Save(stream, first);
    CombatObjectT_Save(stream, second);
    third.AITimer_SaveGame(stream);
    fourth.AITimer_SaveGame(stream);
}
}   // namespace f4m_14114ff40

// @f4 0x14114ff80
// CombatBehaviorHover::LoadGame   combatbehaviorflight.cpp:434
namespace f4m_14114ff90 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject_14114ff90
{
public:
    virtual ~RefObject_14114ff90() throw();
    virtual void DeleteThis() throw();
    long refCount;                  // 0x08
};

struct Source_14114ff90;
RefObject_14114ff90* CombatObjectT_Load(Source_14114ff90* source) throw();
void AITimer_LoadGame(void* target, Source_14114ff90* source) throw();

struct Pair_14114ff90
{
    void CombatBehaviorHover_LoadGame(Source_14114ff90* source);

    RefObject_14114ff90* first;     // 0x00
    RefObject_14114ff90* second;    // 0x08
    char partA[8];                  // 0x10
    char partB[8];                  // 0x18
};

void Pair_14114ff90::CombatBehaviorHover_LoadGame(Source_14114ff90* source)
{
    RefObject_14114ff90* a = CombatObjectT_Load(source);
    RefObject_14114ff90* old = first;
    if (old != a)
    {
        if (a)
            _InterlockedIncrement(&a->refCount);
        first = a;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    RefObject_14114ff90* b = CombatObjectT_Load(source);
    old = second;
    if (old != b)
    {
        if (b)
            _InterlockedIncrement(&b->refCount);
        second = b;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    AITimer_LoadGame(partA, source);
    AITimer_LoadGame(partB, source);
}
}   // namespace f4m_14114ff90

// @f4 0x141150310
// CombatBehaviorOrbit::SaveGame   combatbehaviorflight.cpp:494
namespace f4m_141150320 {
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save(void*, void*);

void CombatBehaviorOrbit_SaveGame(void* apArg1, void* apArg2)
{
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_141150320

// @f4 0x141150350
// CombatBehaviorOrbit::LoadGame   combatbehaviorflight.cpp:504
namespace f4m_141150360 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load(void* a_source);
void AITimer_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by CombatBehaviorOrbit_LoadGame.
struct PointerAndMember50360
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void CombatBehaviorOrbit_LoadGame(void* a_source);
};

void PointerAndMember50360::CombatBehaviorOrbit_LoadGame(void* a_source)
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
}   // namespace f4m_141150360

// @f4 0x141150c00
// CombatBehaviorGroundAttack::SaveGame   combatbehaviorflight.cpp:630
namespace f4m_141150c10 {
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save(void*, void*);

void CombatBehaviorGroundAttack_SaveGame(void* apArg1, void* apArg2)
{
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(apArg1));
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apArg1) + 8));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 0x10, apArg2);
}
}   // namespace f4m_141150c10

// @f4 0x141150c50
// CombatBehaviorGroundAttack::LoadGame   combatbehaviorflight.cpp:641
namespace f4m_141150c60 {
// An object shared through a reference count; the count sits at +8 and the second virtual function destroys it.
class SharedObject {
public:
    virtual void Unk00() throw();
    virtual void Destroy() throw();

    void AddReference() throw() { _InterlockedIncrement(&refCount); }
    void RemoveReference() throw()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            Destroy();
        }
    }

    volatile long refCount;

private:
    static bool IsZero(const long& count) throw() { return count == 0; }
};

// Holds one reference to a SharedObject.
struct SharedHandle {
    void Assign(SharedObject* other) throw()
    {
        SharedObject* previous = object;
        if (previous != other) {
            if (other) {
                other->AddReference();
            }
            object = other;
            if (previous) {
                previous->RemoveReference();
            }
        }
    }

    SharedObject* object;
};

struct Source;

// The rest of the holder, copied from the source by AITimer_LoadGame.
struct Tail {
    void* data;
};

SharedObject* CombatObjectT_Load(Source* source) throw();
void AITimer_LoadGame(Tail* tail, Source* source) throw();

struct Holder {
    void CombatBehaviorGroundAttack_LoadGame(Source* source) throw();

    SharedHandle first;
    SharedHandle second;
    Tail tail;
};

// Takes the two shared objects of the source and then lets the tail part copy the rest.
void Holder::CombatBehaviorGroundAttack_LoadGame(Source* source) throw()
{
    first.Assign(CombatObjectT_Load(source));
    second.Assign(CombatObjectT_Load(source));
    AITimer_LoadGame(&tail, source);
}
}   // namespace f4m_141150c60

// @f4 0x1411511f0
// CombatBehaviorLand::SaveGame   combatbehaviorflight.cpp:941
namespace f4m_141151200 {
extern "C" void CombatObjectT_Save(void* self, void* value);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Writer_14113c3f0 {
    void* unk00;
    void* unk08;
    float unk10;
};

struct Buffer_14113c3f0 {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatBehaviorLand_SaveGame(Writer_14113c3f0* self, Buffer_14113c3f0* buffer)
{
    CombatObjectT_Save(buffer, self->unk00);
    CombatObjectT_Save(buffer, self->unk08);
    float value = self->unk10;
    uint32_t newSize = buffer->size + 4;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(buffer->data) + buffer->size) = value;
    buffer->size = newSize;
}
}   // namespace f4m_141151200

// @f4 0x141151260
// CombatBehaviorLand::LoadGame   combatbehaviorflight.cpp:952
namespace f4m_141151270 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatDisableActionController)
class CombatDisableActionController : public CombatObject {
};

// The base of every combat behavior action.  src: PC_PDB_2019 CombatBehaviorAction
class CombatBehaviorAction {
};

// A flight action that counts how many of its kind are running.  src: PC_PDB_2019 CombatBehaviorTrackedFlightAction
template <class T>
class CombatBehaviorTrackedFlightAction : public CombatBehaviorAction {
};

// Lands a flying actor.  src: PC_PDB_2019 CombatBehaviorLand
class CombatBehaviorLand : public CombatBehaviorTrackedFlightAction<CombatBehaviorLand> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    float fDistance;
};

// Reads the path, the disable-action controller and the distance from a save game.  src: PC_PDB_2019 0x141151270
void CombatBehaviorLand::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spDisableActionController = static_cast<CombatDisableActionController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadDataEndian(&fDistance, 4, 4);
}
}   // namespace f4m_141151270

// @f4 0x141151300
// CombatBehaviorLand::CheckDistance   combatbehaviorflight.cpp:932
namespace f4m_141151310 {
struct Cls_141151310 {
    uint8_t unk00[0x10];
    float f10;
    uint8_t unk14[0xbc];
    __m128 v0d0;
};

extern "C" bool CombatBehaviorLand_CheckDistance(Cls_141151310* self, Cls_141151310* other, float* pos)
{
    float x = pos[0];
    float y = pos[1];
    float z = pos[2];
    __m128 p;
    p.m128_f32[0] = x;
    p.m128_f32[1] = y;
    p.m128_f32[2] = z;
    __m128 diff = _mm_sub_ps(other->v0d0, p);
    p.m128_f32[3] = 0.0f;
    float r2 = self->f10 * self->f10;
    float dx = diff.m128_f32[0];
    float dy = diff.m128_f32[1];
    float sum = dx * dx + dy * dy;
    return r2 > sum;
}
}   // namespace f4m_141151310

// @f4 0x141151e80
// CombatBehaviorPerchAttack::SaveGame   combatbehaviorflight.cpp:822
namespace f4m_141151e90 {
struct SaveWriter;
struct ExtraData;

struct DeferredState
{
    ExtraData* originalExtraData;
    ExtraData* updatedExtraData;
    void* originalTransform;
    void* updatedTransform;
};

void CombatObjectT_Save(SaveWriter* writer, ExtraData* extraData);
void AITimer_SaveGame(void** transform, SaveWriter* writer);

void CombatBehaviorPerchAttack_SaveGame(DeferredState* state, SaveWriter* writer)
{
    CombatObjectT_Save(writer, state->originalExtraData);
    CombatObjectT_Save(writer, state->updatedExtraData);
    AITimer_SaveGame(&state->originalTransform, writer);
    return AITimer_SaveGame(&state->updatedTransform, writer);
}
}   // namespace f4m_141151e90

// @f4 0x141151ed0
// CombatBehaviorPerchAttack::LoadGame   combatbehaviorflight.cpp:834
namespace f4m_141151ee0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatDisableActionController)
class CombatDisableActionController : public CombatObject {
};

// The base of every combat behavior action.  src: PC_PDB_2019 CombatBehaviorAction
class CombatBehaviorAction {
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Attacks from a perch.  src: PC_PDB_2019 CombatBehaviorPerchAttack
class CombatBehaviorPerchAttack : public CombatBehaviorAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    AITimer WaitTimer;
    AITimer CheckTargetTimer;
};

// Reads the path, the disable-action controller and both timers from a save game.  src: PC_PDB_2019 0x141151ee0
void CombatBehaviorPerchAttack::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spDisableActionController = static_cast<CombatDisableActionController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    WaitTimer.LoadGame(apLoadGameBuffer);
    CheckTargetTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_141151ee0

// @f4 0x141151f70
// CombatBehaviorPerchAttack::CheckTargetAngle   combatbehaviorflight.cpp:797
namespace f4m_141151f80 {
// CombatBehaviorPerchAttack_CheckTargetAngle: is the target within the allowed heading cone of the actor.

struct Vec3_141151f80
{
    float x, y, z;
};

struct Actor_141151f80
{
    char pad00[0xc8];
    float heading;          // 0xc8
    char pad0cc[4];
    __m128 position;        // 0xd0
};

float NiPoint3_GetZAngleFromVector(Vec3_141151f80* v);
float GetAngleDelta(float a, float b);

extern float DAT_143721c38;
extern float DEG_1_f;

bool CombatBehaviorPerchAttack_CheckTargetAngle(void* context, Actor_141151f80* actor, Actor_141151f80* target)
{
    __m128 d = _mm_sub_ps(target->position, actor->position);
    Vec3_141151f80 delta;
    delta.x = _mm_cvtss_f32(d);
    delta.y = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0x55));
    delta.z = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0xaa));
    float diff = GetAngleDelta(actor->heading, NiPoint3_GetZAngleFromVector(&delta));
    return (diff < 0.0f ? -diff : diff) < DEG_1_f * DAT_143721c38;
}
}   // namespace f4m_141151f80

// @f4 0x141152550
// CombatBehaviorFlyingAttack::SaveGame   combatbehaviorflight.cpp:1068
namespace f4m_141152560 {
uint64_t CombatObjectT_Save(uint64_t, uint64_t);
uint64_t AITimer_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorFlyingAttack_SaveGame(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    CombatObjectT_Save(arg2, value131);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    CombatObjectT_Save(arg2, value431);
    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    CombatObjectT_Save(arg2, value551);
    AITimer_SaveGame(arg1 + 0x24, arg2);
    const float value791 = *reinterpret_cast<const float*>(arg1 + 0x18);
    const float value841 = *reinterpret_cast<const float*>(arg1 + 0x1c);
    const float value891 = *reinterpret_cast<const float*>(arg1 + 0x20);
    const uint32_t value951 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value1011 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value951 + 12) <= value1011)) {
        BGSSaveGameBuffer_ExpandBuffer(arg2, (value951 + 12));
    }
    const uint32_t value1161 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<float*>((static_cast<uint64_t>(value1161) + value1191)) = value791;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value1161) + value1191) + 0x4) = value841;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value1161) + value1191) + 0x8) = value891;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value951 + 12);
    return (static_cast<uint64_t>(value1161) + value1191);
}
}   // namespace f4m_141152560

// @f4 0x141152600
// CombatBehaviorFlyingAttack::LoadGame   combatbehaviorflight.cpp:1082
namespace f4m_141152610 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


// Intrusively reference-counted object (count at +8, DeleteThis in slot 1).
class RefCounted_141152610
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (AtomicDecrement((long*)&refCount) == 0)
            DeleteThis();
    }

    uint32_t refCount;              // 0x08
};

template <class T>
class SmartPointer_141152610
{
public:
    SmartPointer_141152610& operator=(T* const& object)
    {
        T* old = pointer;
        if (old != object)
        {
            if (object)
                object->IncRef();
            pointer = object;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    T* pointer;
};

struct SaveStream_141152610;

RefCounted_141152610* CombatObjectT_Load(SaveStream_141152610* stream);       // reads a saved object reference
void AITimer_LoadGame(void* value, SaveStream_141152610* stream);
void BGSLoadGameBuffer_LoadDataEndian(SaveStream_141152610* stream, void* buffer, uint32_t size, uint32_t elementSize);

struct SavedState_141152610
{
    void CombatBehaviorFlyingAttack_LoadGame(SaveStream_141152610* stream);

    SmartPointer_141152610<RefCounted_141152610> first;     // 0x00
    SmartPointer_141152610<RefCounted_141152610> second;    // 0x08
    SmartPointer_141152610<RefCounted_141152610> third;     // 0x10
    float position[3];                                      // 0x18
    char value24[0x4];                                      // 0x24
};

// Loads the three object references, the 0x24 value and the position from the save stream.
void SavedState_141152610::CombatBehaviorFlyingAttack_LoadGame(SaveStream_141152610* stream)
{
    first = CombatObjectT_Load(stream);
    second = CombatObjectT_Load(stream);
    third = CombatObjectT_Load(stream);
    AITimer_LoadGame(value24, stream);
    BGSLoadGameBuffer_LoadDataEndian(stream, position, sizeof(position), sizeof(float));
}
}   // namespace f4m_141152610

// @f4 0x1411529c0
// CombatBehaviorOrbitDistant::Update   combatbehaviorflight.cpp:1130
namespace f4m_1411529d0 {
// The thread-local holder slot at .tls offset 0x8f0.  src: data in the executable
extern "C" { extern __declspec(thread) void* CombatBehaviorController_pCurrentThread; }

// The queue advance.  src: traced callee
extern "C" void CombatBehaviorThread_Ascend(void* p);

// The object's virtual table; slot 5 is the reset.  src: reasoned name
struct VTable {
    void* m_pad000[5];
    void (*m_pMethod5)(void* self);   // +0x28
};

// The object.  src: reasoned name
struct Obj {
    VTable* m_pVTable;    // +0x00
    uint8_t m_pad008[0xc];
    uint32_t m_uField14;  // +0x14
};

// Resets the object and advances the queue outside the fast range.  src: reasoned name
void CombatBehaviorOrbitDistant_Update(Obj** self)
{
    (*self)->m_pVTable->m_pMethod5(*self);

    uint32_t n = (*self)->m_uField14;
    if (n - 1 > 3)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411529d0

// @f4 0x141152a40
// CombatBehaviorOrbitDistant::LoadGame   combatbehaviorflight.cpp:1147
namespace f4m_141152a50 {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release slot 1)
struct Res141152a50 {
    virtual void slot0() {}
    virtual void slot1() {}
    volatile long ref;   // +0x08
};

struct Holder141152a50 {
    Res141152a50* ptr;       // +0x00
};

extern "C" Res141152a50* CombatObjectT_Load(Res141152a50*);

void CombatBehaviorOrbitDistant_LoadGame(Holder141152a50* self, Res141152a50* p)
{
    Res141152a50* np = CombatObjectT_Load(p);
    Res141152a50* old = self->ptr;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    self->ptr = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->slot1();
    }
}
}   // namespace f4m_141152a50

// @f4 0x141152ad0
// <lambda_ffee55dc4ebe3bb68c3bcbefad6572de>::operator()   combatpathingrequest.h:70
namespace f4m_141152ae0 {
struct Node_141152ae0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141152ae0* a_node, Node_141152ae0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_141152ae0
{
    Node_141152ae0* node;
};

uint32_t lambda_ffee55dc_op_call(NodeRef_141152ae0* a_this, Node_141152ae0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141152ae0

// @f4 0x141152b40
// <lambda_35338c23492d49dc1bd54fe5f5516333>::operator()   combatpathingrequest.h:71
namespace f4m_141152b50 {
struct Node_141152b50
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141152b50* a_node, Node_141152b50* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_141152b50
{
    Node_141152b50* node;
};

uint32_t lambda_35338c23_op_call(NodeRef_141152b50* a_this, Node_141152b50* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141152b50

// @f4 0x141152bb0
// <lambda_56b90079db3086262206ceff2f8914c6>::operator()   combatpathingrequest.h:72
namespace f4m_141152bc0 {
struct Node_141152bc0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_141152bc0)(Node_141152bc0*, Node_141152bc0*);
extern PredFn_141152bc0** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int lambda_56b90079_op_call(Node_141152bc0** a, Node_141152bc0* b) {
    if ((b->flags & 0x80) != 0) {
        Node_141152bc0* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141152bc0

// @f4 0x141152c20
// <lambda_d2a81b9359cf08cbd3a0505821a6e676>::operator()   aiprocess.h:1380
namespace f4m_141152c30 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d2a81b93_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_141152c30

// @f4 0x141152c50
// <lambda_661123d3ba242f4b017a54c4362c0092>::operator()   aiprocess.h:1395
namespace f4m_141152c60 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_661123d3_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_141152c60

// @f4 0x141154370
// CanAttackTarget   combatbehaviorflight.cpp:67
namespace f4m_141154380 {
struct Object;
struct Localm28;

struct Object
{
	char pad00[0x328];
	unsigned __int64 u328;
};

struct Localm28
{
	char pad00[0x20];
};

unsigned __int64 TESObjectREFR_GetWorldLocation(unsigned __int64, void*);
void CombatController_CheckMovement(unsigned __int64, unsigned __int64, float);

void CanAttackTarget_f(Object* apThis, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	unsigned __int64 v0 = apThis->u328;
	unsigned __int64 r0 = TESObjectREFR_GetWorldLocation(auiArg1, &kLocalm28);
	CombatController_CheckMovement(v0, r0, 0.0f);
}
}   // namespace f4m_141154380

// @f4 0x1411543b0
// ShouldAttackerTakeOff   combatbehaviorflight.cpp:70
namespace f4m_1411543c0 {
extern uint32_t Actor_CanFly(void);

bool ShouldAttackerTakeOff_f(int64_t argument1)
{
  char value1;
  uint32_t value2;
  uint64_t value3;

  value1 = Actor_CanFly();
  if (value1 != '\0') {
    value2 = *(uint32_t *)(argument1 + 0x130) >> 0xe & 7;
    value3 = 0;
    if ((value2 == 0) || (value2 == 5)) goto finish;
  }
  value2 = *(uint32_t *)(argument1 + 0x130) & 0x1c000;
  value3 = (uint64_t)value2;
  if (value2 != 0xc000) {
    return 0;
  }
finish:
  return 1;
}
}   // namespace f4m_1411543c0

// @f4 0x141154400
// DiveBombPathController::SaveGame   combatbehaviorflight.cpp:170
namespace f4m_141154410 {
class DiveBombSaveBuffer;

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class DiveBombHandleRefObject {
public:
    virtual ~DiveBombHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct DiveBombReference {
    uint8_t unk00[0x20];
    DiveBombHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference, filled by the handle lookup)
struct DiveBombReferencePointer {
    DiveBombReference* object;
};

// src: modding community (the reference's handle reference released)
inline void ReleaseDiveBombReference(DiveBombReference* reference) throw()
{
    if (reference) {
        DiveBombHandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t& handle, DiveBombReferencePointer& reference) throw();     // looks the handle up (modding community: LookupREFRByHandle)
void BGSSaveGameBuffer_SaveFormID(DiveBombSaveBuffer* buffer, void* form, uint32_t flags) throw();   // saves a form as its ID

// src: RTTI (.?AVDiveBombPathController@@); fields from this function
struct DiveBombPathControllerSaveView {
    uint8_t unk00[0x18];
    uint32_t targetHandle;   // 18 (the target's handle)
};

void CombatPathController_SaveGame(DiveBombPathControllerSaveView* controller, DiveBombSaveBuffer* buffer) throw();  // the base controller's save

// src: RTTI (slot 3 of DiveBombPathController's vtable); the function's name is not known. Saves the base
// controller, then the reference its target handle at +0x18 resolves to.
void DiveBombPathController_SaveGame(DiveBombPathControllerSaveView* controller, DiveBombSaveBuffer* buffer)
{
    CombatPathController_SaveGame(controller, buffer);
    uint32_t handle = controller->targetHandle;
    DiveBombReferencePointer pointer;
    pointer.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, pointer);
    DiveBombReference* reference = pointer.object;
    BGSSaveGameBuffer_SaveFormID(buffer, reference, 0);
    ReleaseDiveBombReference(reference);
}
}   // namespace f4m_141154410

// @f4 0x141154480
// DiveBombPathController::LoadGame   combatbehaviorflight.cpp:179
namespace f4m_141154490 {
extern "C" {
    void CombatPathController_LoadGame(void* param1);
    void BGSLoadGameBuffer_LoadFormID(void* param1, void* param2);
}

void DiveBombPathController_LoadGame(void* param_rcx, void* param_rdx) {
    void* param_rbx = param_rcx;
    void* param_rdi = param_rdx;

    CombatPathController_LoadGame(param_rbx);

    void* arg_rdx = (uint8_t*)param_rbx + 0x18;
    void* arg_rcx = param_rdi;

    BGSLoadGameBuffer_LoadFormID(arg_rcx, arg_rdx);
}
}   // namespace f4m_141154490

// @f4 0x1411544e0
// <lambda_f9eeca40b85fa6fa38bc29cb875f203f>::operator()   combatbehaviorflight.cpp:691
namespace f4m_1411544f0 {
class Actor;
class BSFixedString;
class CombatDisableActionController;
class CombatPath;
class NiAVObject;
class TESObjectREFR;

class NiAVObject {
public:
    std::aligned_storage<0xa0, 8>::type sceneObjectData;
    NiPoint3 worldTranslate;
};

class TESObjectREFR {
public:
    struct VirtualFunctions {
        std::aligned_storage<0x460, 8>::type precedingFunctions;
        NiAVObject* (*Get3D)(const TESObjectREFR* reference);
    };

    const VirtualFunctions* virtualFunctions;
    std::aligned_storage<0xc8, 8>::type referenceData;
    NiPoint3 location;
};

template <class T>
class NiPointer {
public:
    T* pointer;
};

class Actor : public TESObjectREFR {
public:
    bool ReserveFurniture(TESObjectREFR* furniture);
    void ClearFurniture();
};

// src: PC_PDB_2019 0x1411d91a0 (CombatPath::Start).
class CombatPath {
public:
    struct VirtualFunctions {
        std::aligned_storage<0x38, 8>::type precedingFunctions;
        void (*Start)(CombatPath* path);
    };

    const VirtualFunctions* virtualFunctions;
};

// src: PC_PDB_2019 0x14116f990.
class CombatDisableActionController {
public:
    explicit CombatDisableActionController(Actor* actor);

private:
    std::aligned_storage<0x18, 8>::type controllerData;
};

// src: reasoned names for the perch search result and its captured inputs.
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

struct CombatActorContext {
    void* combatController;
    Actor* actor;
};

struct PerchSearchData {
    std::aligned_storage<0x1b0, 8>::type searchData;
    float maxPerchDistance;
};

extern float AITimer_fTimer;

struct CombatTimer {
    void Start(float seconds)
    {
        const float now = AITimer_fTimer;
        duration = seconds;
        startTime = now;
    }

    float startTime;
    float duration;
};

class CombatBehaviorPerchAttack {
public:
    NiPointer<CombatPath> landingPath;
    NiPointer<CombatDisableActionController> disableActionController;
    std::aligned_storage<8, 8>::type attackState;
    CombatTimer attackTimer;
};

struct PerchSearch {
    CombatActorContext* targetContext;
    PerchSearchData** searchData;
    CombatBehaviorPerchAttack* behavior;
    CombatActorContext* flightContext;
};

class CombatUtilities {
public:
    static bool CalculateLOS(Actor* viewer, TESObjectREFR* target, const NiPoint3& from,
                             const NiPoint3& to, int collisionFilter);
};

enum LANDING_TYPE { kPerch };

template <class T>
class CombatFlagsT {
public:
    T bits;
};

class CombatPathUtilities {
public:
    static CombatPath* CreateLandingPath(Actor* actor, TESObjectREFR* perch, LANDING_TYPE type,
                                         CombatFlagsT<int64_t> flags);
};

extern const BSFixedString FixedStrings_strPerchFireNode;

void* AllocateDefaultAlignedBytes(size_t size);
extern "C" float CombatUtilities_CalculateDistanceSquared(const TESObjectREFR* target, const TESObjectREFR* perch,
                              const PerchSearchData* searchData);
extern "C" bool CombatBehaviorPerchAttack_CheckTargetAngle(const CombatBehaviorPerchAttack* behavior, TESObjectREFR* perch,
                             Actor* target);
extern "C" CombatDisableActionController* CombatDisableActionController_ctor(CombatDisableActionController* controller,
                                                      Actor* actor);
extern "C" CombatPath* CombatPathUtilities_CreateLandingPath(Actor* actor, TESObjectREFR* perch, LANDING_TYPE type,
                                   CombatFlagsT<int64_t> flags);
extern "C" NiAVObject* BSUtilities_GetObjectByName(NiAVObject* root, const BSFixedString& name,
                                    bool searchChildren, bool searchRoot);
extern "C" void NiPointer_op_assign(NiPointer<CombatPath>* destination, CombatPath* path);
extern "C" void NiPointer_op_assign_2(NiPointer<CombatDisableActionController>* destination,
                             CombatDisableActionController* controller);

// src: PC_PDB_2019 0x1411544f0
BSContainer::ForEachResult lambda_f9eeca40_op_call(const PerchSearch* search, const NiPointer<TESObjectREFR>& aspPerch)
{
    BSContainer::ForEachResult result;
    {
        if (!aspPerch.pointer->virtualFunctions->Get3D(aspPerch.pointer))
            goto nextPerch;

        PerchSearchData* searchData = *search->searchData;
        float maxDistance = searchData->maxPerchDistance;
        Actor* target = search->targetContext->actor;
        if (CombatUtilities_CalculateDistanceSquared(target, aspPerch.pointer, searchData) >= maxDistance * maxDistance)
            goto nextPerch;

        target = search->targetContext->actor;
        if (!CombatBehaviorPerchAttack_CheckTargetAngle(search->behavior, aspPerch.pointer, target))
            goto nextPerch;

        Actor* actor = search->flightContext->actor;
        if (!actor->ReserveFurniture(aspPerch.pointer))
            goto nextPerch;

        NiAVObject* root = aspPerch.pointer->virtualFunctions->Get3D(aspPerch.pointer);
        NiAVObject* marker = BSUtilities_GetObjectByName(root, FixedStrings_strPerchFireNode, true, true);
        if (!marker || !CombatUtilities::CalculateLOS(nullptr, search->targetContext->actor,
                                                       marker->worldTranslate,
                                                       search->targetContext->actor->location, -1)) {
            search->flightContext->actor->ClearFurniture();
            goto nextPerch;
        }

        actor = search->flightContext->actor;
        CombatFlagsT<int64_t> landingFlags = {5};
        CombatPath* path = CombatPathUtilities_CreateLandingPath(actor, aspPerch.pointer, kPerch, landingFlags);
        NiPointer_op_assign(&search->behavior->landingPath, path);

        CombatPath* landingPath = search->behavior->landingPath.pointer;
        landingPath->virtualFunctions->Start(landingPath);

        CombatDisableActionController* controller =
            static_cast<CombatDisableActionController*>(AllocateDefaultAlignedBytes(sizeof(CombatDisableActionController)));
        if (controller) {
            Actor* controllerActor = search->flightContext->actor;
            controller = CombatDisableActionController_ctor(controller, controllerActor);
        }
        NiPointer_op_assign_2(&search->behavior->disableActionController, controller);

        result = BSContainer::kStop;
        search->behavior->attackTimer.Start(1.0f);
        goto done;
    }
nextPerch:
    result = BSContainer::kContinue;
done:
    return result;
}
}   // namespace f4m_1411544f0

// @f4 0x141154680
// <lambda_46eda8fe874a13108ba48dd826b6f314>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141154690 {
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
bool lambda_46eda8fe_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141154690

// @f4 0x141154700
// <lambda_fa1ca58cdb7faf4209570393486127ad>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141154710 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fa1ca58c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141154710

// @f4 0x141154790
// <lambda_245dccc9750796dbb1dc79f10d63f206>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411547a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_245dccc9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411547a0

// @f4 0x1411547b0
// <lambda_245dccc9750796dbb1dc79f10d63f206>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411547c0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* ctx, void* arg);
// Forwards the argument to the global handler.
bool lambda_245dccc9(void* arg)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, arg);
    return true;
}
}   // namespace f4m_1411547c0

// @f4 0x141154800
// <lambda_ec2cd596b394de8d91fe3f4a75ec1fe1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141154810 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ec2cd596_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141154810

// @f4 0x141154850
// <lambda_ec2cd596b394de8d91fe3f4a75ec1fe1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141154860 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ec2cd596(ManagedObject* const& object)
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
}   // namespace f4m_141154860

// @f4 0x141154930
// <lambda_aff1d933e653e4211f1ac5d60ee01e00>::operator()   aiprocess.h:1441
namespace f4m_141154940 {
struct EntryFilter141154940 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_aff1d933_op_call(const EntryFilter141154940* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141154940

// @f4 0x141154970
// <lambda_878ac925b0c900d682a2385185421b86>::operator()   aiprocess.h:1453
namespace f4m_141154980 {
void BSTArray_Add_2(void* apArg1);

int lambda_878ac925_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_141154980

// @f4 0x1411549b0
// <lambda_c7f2d1e8bd7c03295795881972bd9b29>::operator()   aiprocess.h:1441
namespace f4m_1411549c0 {
struct Form_1411549c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1411549c0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1411549c0** form);

struct Functor_1411549c0
{
    const uint8_t* formType;
    Collector_1411549c0** collector;

    uint32_t operator()(Form_1411549c0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_c7f2d1e8_op_call(Functor_1411549c0* self, Form_1411549c0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1411549c0

// @f4 0x141154a20
// CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const> >::operator==<enum FLY_STATE>   combatbehaviorexpression.h:67
namespace f4m_141154a30 {
class Actor;
class ActorState {};
enum FLY_STATE : int;
struct OpEquals;

template <class Object, class Member>
class CombatBehaviorMemberFunc
{
public:
    Member function;
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression
{
public:
    Left left;
    Right right;

    CombatBehaviorBinaryExpression(const Left& left, const Right& right)
        : left(left), right(right)
    {}
};

template <class Value>
class CombatBehaviorExpression
{
public:
    Value value;

    explicit CombatBehaviorExpression(const Value& value) : value(value) {}

    template <class Right>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<Value, Right, OpEquals> >
    operator==(const Right& arValue1);
};

typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> FlyMember;
typedef CombatBehaviorExpression<FlyMember> FlyExpression;
typedef CombatBehaviorBinaryExpression<FlyMember, FLY_STATE, OpEquals> FlyComparison;
typedef CombatBehaviorExpression<FlyComparison> FlyEquality;

// src: PC_PDB_2019 0x141154a30
template <>
template <>
FlyEquality FlyExpression::operator==<FLY_STATE>(const FLY_STATE& arValue1)
{
    return FlyEquality(FlyComparison(value, arValue1));
}
}   // namespace f4m_141154a30

// @f4 0x141154a50
// CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:37
namespace f4m_141154a60 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: a value callback first, the expected value at +8
struct PartValueOwner {
    int32_t (*value)(void* part);   // 00
    int32_t expected;               // 08
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartValueOwner* owner);   // finds the object

// src: the function's name is not known. Returns 1 when the owner's callback, for the found object's +0x128 part (or
// null), gives the expected value, else 0.
uint32_t CombatBehaviorBinaryExpression_op_lessunsigned(PartValueOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->value(object ? object->part : 0) == owner->expected;
}
}   // namespace f4m_141154a60

// @f4 0x141154a90
// CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> >::operator<unsigned int> unsigned in   combatbehaviorexpression.h:63
namespace f4m_141154aa0 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: a value callback first, the expected value at +8
struct PartValueOwner {
    int32_t (*value)(void* part);   // 00
    int32_t expected;               // 08
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartValueOwner* owner);   // finds the object

// src: the function's name is not known. Returns 1 when the owner's callback, for the found object's +0x128 part (or
// null), gives the expected value, else 0.
uint32_t CombatBehaviorExpression_op_lessunsigned(PartValueOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->value(object ? object->part : 0) == owner->expected;
}
}   // namespace f4m_141154aa0

// @f4 0x141154ad0
// CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_141154ae0 {
// Returns the base pointer for the current data.  src: reasoned name
extern "C" void* CombatBehaviorController_GetCurrentAttacker(void* self);

// A callback table: the callback at 0x00 and a signed byte offset at 0x08.  src: reasoned name
struct CallbackSlot {
    bool (*callback)(void* object);  // 0x00
    int32_t offset;                  // 0x08
};

// Invokes the slot's callback on the data at the configured offset.  src: reasoned name
int InvokeAtOffset(CallbackSlot* self)
{
    char* base = (char*)CombatBehaviorController_GetCurrentAttacker(self);
    return self->callback(base + self->offset);
}
}   // namespace f4m_141154ae0

// @f4 0x141154af0
// CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_141154b00 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: an object holding a test callback first
struct PartCallbackOwner {
    bool (*test)(void* part);   // 00
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartCallbackOwner* owner);   // finds the object

// src: the function's name is not known. Returns the owner's callback applied to the found object's +0x128 part, or
// to null when there is no object.
uint32_t CombatBehaviorExpression_op_lessunsigned_2(PartCallbackOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->test(object ? object->part : 0);
}
}   // namespace f4m_141154b00

// @f4 0x141154b30
// CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:144
namespace f4m_141154b40 {
class __multiple_inheritance FUN_141154b40_Target;
typedef bool (FUN_141154b40_Target::*FUN_141154b40_Method)();

struct FUN_141154b40_Call;
FUN_141154b40_Target* CombatBehaviorController_GetCurrentAttacker(FUN_141154b40_Call* call);

// Reasoned: a bound member call; invokes the method on the resolved target.
struct FUN_141154b40_Call
{
    uint32_t CombatBehaviorMemberFunc_op_lessunsigned();

    FUN_141154b40_Method method; // 0x00
};

uint32_t FUN_141154b40_Call::CombatBehaviorMemberFunc_op_lessunsigned()
{
    return (CombatBehaviorController_GetCurrentAttacker(this)->*method)();
}
}   // namespace f4m_141154b40

// @f4 0x141154b50
// CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:144
namespace f4m_141154b60 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: an object holding a test callback first
struct PartCallbackOwner {
    bool (*test)(void* part);   // 00
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartCallbackOwner* owner);   // finds the object

// src: the function's name is not known. Returns the owner's callback applied to the found object's +0x128 part, or
// to null when there is no object.
uint32_t CombatBehaviorMemberFunc_op_lessunsigned_2(PartCallbackOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->test(object ? object->part : 0);
}
}   // namespace f4m_141154b60

// @f4 0x141154b90
// CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>::operator<enum FLY_STATE> enum FLY_STATE   combatbehaviorexpression.h:144
namespace f4m_141154ba0 {
struct Dispatcher
{
    uint8_t unknown000[0x128];
    uint8_t unknown128;
};

Dispatcher* CombatBehaviorController_GetCurrentAttacker();

struct Object
{
    void (*callback)(void* argument);
};

void CombatBehaviorMemberFunc_op_lessenum(Object* object)
{
    Dispatcher* dispatcher = CombatBehaviorController_GetCurrentAttacker();
    if (dispatcher != NULL)
        object->callback(&dispatcher->unknown128);
    else
        object->callback(NULL);
}
}   // namespace f4m_141154ba0

// @f4 0x141154bd0
// CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals>::operator<bool> bool   combatbehaviorexpression.h:37
namespace f4m_141154be0 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: a value callback first, the expected value at +8
struct PartValueOwner {
    int32_t (*value)(void* part);   // 00
    int32_t expected;               // 08
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartValueOwner* owner);   // finds the object

// src: the function's name is not known. Says whether the owner's callback, for the found object's +0x128 part (or
// null), gives the expected value.
bool CombatBehaviorBinaryExpression_op_lessbool(PartValueOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->value(object ? object->part : 0) == owner->expected;
}
}   // namespace f4m_141154be0

// @f4 0x141154c10
// CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> >::operator<bool> bool   combatbehaviorexpression.h:63
namespace f4m_141154c20 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: a value callback first, the expected value at +8
struct PartValueOwner {
    int32_t (*value)(void* part);   // 00
    int32_t expected;               // 08
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartValueOwner* owner);   // finds the object

// src: the function's name is not known. Says whether the owner's callback, for the found object's +0x128 part (or
// null), gives the expected value.
bool CombatBehaviorExpression_op_lessbool(PartValueOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->value(object ? object->part : 0) == owner->expected;
}
}   // namespace f4m_141154c20

// @f4 0x141154c50
// CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget>,OpNot>    combatbehaviorexpression.h:63
namespace f4m_141154c60 {
struct Cmp {
    bool (*pred)(void*, void*);
    char left;
    char right;
};

void* CombatBehaviorTree_CombatBehaviorTarget_op_convert(void* p);
void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* p);

bool CombatBehaviorExpression_op_lessbool_2(Cmp* self) {
    void* r = CombatBehaviorTree_CombatBehaviorTarget_op_convert(&self->right);
    void* l = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(&self->left);
    return !self->pred(l, r);
}
}   // namespace f4m_141154c60

// @f4 0x141154c90
// CombatBehaviorFunc2<bool (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget>::operator<bool> bool   combatbehaviorexpression.h:113
namespace f4m_141154ca0 {
void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* p);
void* CombatBehaviorTree_CombatBehaviorTarget_op_convert(void* p);

typedef void (*Callback_141154ca0)(void* a, void* b);

struct Thunk_141154ca0
{
    Callback_141154ca0 fn;
    uint8_t byte8;
    uint8_t byte9;
};

void CombatBehaviorFunc2_op_lessbool(Thunk_141154ca0* self)
{
    void* b = CombatBehaviorTree_CombatBehaviorTarget_op_convert(&self->byte9);
    void* a = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(&self->byte8);
    self->fn(a, b);
}
}   // namespace f4m_141154ca0

// @f4 0x141154cd0
// CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget>,OpNot>::operator<bool> bool   combatbehaviorexpression.h:50
namespace f4m_141154ce0 {
void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(const void* selector);
void* CombatBehaviorTree_CombatBehaviorTarget_op_convert(const void* selector);

// A negated binary predicate over two selected values.
struct Predicate_141154ce0
{
    bool CombatBehaviorUnaryExpression_op_lessbool();

    bool (*test)(void* a, void* b); // 0x00
    uint8_t first;                  // 0x08
    uint8_t second;                 // 0x09
};

bool Predicate_141154ce0::CombatBehaviorUnaryExpression_op_lessbool()
{
    return !test(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(&first), CombatBehaviorTree_CombatBehaviorTarget_op_convert(&second));
}
}   // namespace f4m_141154ce0

// @f4 0x141154ed0
// CombatBehaviorTree::AddCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >   combatbehaviortree.inl:15
namespace f4m_141154ee0 {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// ??_7?$CombatBehaviorTreeNodeCondition@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpEquals@@@@@@@@6B@
extern void* DAT_142d70308[];

// The condition's expression: an actor-state member function compared with a fly state (16 bytes).
struct FUN_141154ee0_Expression
{
    uint64_t data[2];
};

// src: RTTI (CombatBehaviorTreeNodeCondition<... ActorState::GetFlyState() == FLY_STATE ...>)
struct FUN_141154ee0_ConditionNode
{
    FUN_141154ee0_ConditionNode* CombatBehaviorTreeNode_ctor(); // CombatBehaviorTreeNode constructor

    FUN_141154ee0_ConditionNode* Construct(const FUN_141154ee0_Expression& e)
    {
        CombatBehaviorTreeNode_ctor();
        vtable = DAT_142d70308;
        expression = e;
        return this;
    }

    void**                   vtable;     // 0x00
    uint8_t                  unk08[0x20];
    FUN_141154ee0_Expression expression; // 0x28
};

// Reasoned: the tree builder; adding a condition node returns the builder.
struct FUN_141154ee0_Builder
{
    void                   CombatBehaviorTree_AddNode(void* parent, FUN_141154ee0_ConditionNode* node);
    FUN_141154ee0_Builder* CombatBehaviorTree_AddCondition(void* parent, const FUN_141154ee0_Expression& expression);
};

FUN_141154ee0_Builder* FUN_141154ee0_Builder::CombatBehaviorTree_AddCondition(void* parent, const FUN_141154ee0_Expression& expression)
{
    void* memory = MemoryManager::GetSingleton().Allocate(sizeof(FUN_141154ee0_ConditionNode), 0, false);
    FUN_141154ee0_ConditionNode* node =
        memory ? static_cast<FUN_141154ee0_ConditionNode*>(memory)->Construct(expression) : NULL;
    CombatBehaviorTree_AddNode(parent, node);
    return this;
}
}   // namespace f4m_141154ee0

// @f4 0x141155190
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >   combatbehaviortree.h:72
namespace f4m_1411551a0 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_1411551a0

// @f4 0x1411551b0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const> > >   combatbehaviortree.h:72
namespace f4m_1411551c0 {
void CombatBehaviorTree_AddValueNodeT_2(void* apThis);

void* CombatBehaviorTree_AddValueNode_2(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_2(apThis);
	return apThis;
}
}   // namespace f4m_1411551c0

// @f4 0x1411551d0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const> > >   combatbehaviortree.h:72
namespace f4m_1411551e0 {
void CombatBehaviorTree_AddValueNodeT_3(void* apThis);

void* CombatBehaviorTree_AddValueNode_3(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_3(apThis);
	return apThis;
}
}   // namespace f4m_1411551e0

// @f4 0x1411553f0
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const> > >   combatbehaviortree.inl:86
namespace f4m_141155400 {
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
extern char DAT_142d706e8;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_3(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &DAT_142d706e8;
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
}   // namespace f4m_141155400

// @f4 0x1411554e0
// CombatBehaviorStack::Allocate<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >   combatbehaviorstack.inl:74
namespace f4m_1411554f0 {
struct Object;
struct Arg1;
struct Blob2;

struct Arg1;

struct Object
{
	Arg1 CombatBehaviorStack_Allocate();
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Arg1
{
	Arg1(Object* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	Object* p0;
	unsigned int u8;
};

struct Blob2
{
	char pad00[0x4];
	unsigned int u4;
	unsigned int u8;
};

void CombatBehaviorStack_CheckBuffer(Object*, unsigned int);

Arg1 Object::CombatBehaviorStack_Allocate()
{
	unsigned int v0 = this->uc + 0xc;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob2* v2 = (Blob2*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u4 = 0;
	v2->u8 = 0xffffffff;
	}
	return kResult;
}
}   // namespace f4m_1411554f0

// @f4 0x141155540
// CombatBehaviorStack::Allocate<CombatBehaviorDiveBomb>   combatbehaviorstack.inl:74
namespace f4m_141155550 {
struct Elem8_141155550 { uint64_t unk00_64; };

struct Iter_141155550 {
    void* arr;
    uint32_t off;
    Iter_141155550(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_141155550 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter_141155550 CombatBehaviorStack_Allocate_2();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_141155550 Arr_141155550::CombatBehaviorStack_Allocate_2() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_141155550 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_141155550* p = reinterpret_cast<Elem8_141155550*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_141155550

// @f4 0x141155590
// CombatBehaviorStack::Allocate<CombatBehaviorFlyingAttack>   combatbehaviorstack.inl:74
namespace f4m_1411555a0 {
// Appends a 0x30-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place (no pointers, the point from the global NiPoint3_ZERO, both limits at
// the lowest float). Real names unknown.

// src: modding community (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO;


struct Record1411555a0
{
    Record1411555a0() : first(0), second(0), third(0), point(NiPoint3_ZERO), lower(-3.402823466e+38f),
                        upper(-3.402823466e+38f)
    {
    }

    void* first;      // 00
    void* second;     // 08
    void* third;      // 10
    NiPoint3 point;   // 18
    float lower;      // 24
    float upper;      // 28
};

struct ByteBuffer1411555a0;

struct RecordRef1411555a0
{
    ByteBuffer1411555a0* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer1411555a0
{
    RecordRef1411555a0 Append();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef1411555a0 ByteBuffer1411555a0::Append()
{
    uint32_t newSize = size + sizeof(Record1411555a0);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef1411555a0 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) Record1411555a0();
    return ref;
}
}   // namespace f4m_1411555a0

// @f4 0x141155620
// CombatBehaviorStack::Allocate<CombatBehaviorGroundAttack>   combatbehaviorstack.inl:74
namespace f4m_141155630 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// How many ground attack behaviors exist.  src: reasoned (counted up by the constructor)
extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount;

// A behavior that attacks from the ground.  src: RTTI (name); layout src: reasoned
// Counts the objects of a behavior type.  src: reasoned (the count goes up before the fields are set)
struct CombatBehaviorGroundAttackCounter {
    CombatBehaviorGroundAttackCounter() { ++CombatBehaviorTrackedFlightAction_uiActiveCount; }
};

class CombatBehaviorGroundAttack : public CombatBehaviorGroundAttackCounter {
public:
    CombatBehaviorGroundAttack() : time1(-FLT_MAX), time2(-FLT_MAX) {}

    // CombatBehaviorGroundAttack::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorGroundAttack_Enter();
    void Enter() { CombatBehaviorGroundAttack_Enter(); }

    CombatPointer first;
    CombatPointer second;
    float time1;
    float time2;
};

// Makes room for a CombatBehaviorGroundAttack on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGroundAttack>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorGroundAttack) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorGroundAttack;
    return object;
}
}   // namespace f4m_141155630

// @f4 0x141155690
// CombatBehaviorStack::Allocate<CombatBehaviorHover>   combatbehaviorstack.inl:74
namespace f4m_1411556a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
    void* CombatBehaviorStack_Allocate_3(Object2* apArg2);
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned int m10; // +0x10
    unsigned int m14; // +0x14
    unsigned int m18; // +0x18
    unsigned int m1c; // +0x1c
};

extern int CombatBehaviorTrackedFlightAction_uiActiveCount_2;
void CombatBehaviorStack_CheckBuffer(Object*, int);

void* Object::CombatBehaviorStack_Allocate_3(Object2* __restrict apArg2)
{
    int value = this->mc + 0x20;
    CombatBehaviorStack_CheckBuffer(this, this->mc + 0x20);
    int value2 = this->mc;
    apArg2->m0 = this;
    apArg2->m8 = value2;
    this->mc = value;
    if (((uint8_t*)this->m0 + ((unsigned __int64)(unsigned int)value2)) != 0)
    {
        Object3* value3 = (Object3*)((uint8_t*)this->m0 + ((unsigned __int64)(unsigned int)value2));
        ++CombatBehaviorTrackedFlightAction_uiActiveCount_2;
        value3->m10 = 0xff7fffff;
        value3->m14 = 0xff7fffff;
        (&value3->m0)[0] = 0;
        value3->m18 = 0xff7fffff;
        value3->m8 = 0;
        value3->m1c = 0xff7fffff;
    }
    return apArg2;
}
}   // namespace f4m_1411556a0

// @f4 0x141155710
// CombatBehaviorStack::Allocate<CombatBehaviorLand>   combatbehaviorstack.inl:74
namespace f4m_141155720 {
extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount_3;

// A 24-byte block: two cleared pointers and a distance starting at FLT_MAX; counts how many were built.
struct DistanceBlock {
    DistanceBlock() {
        ++CombatBehaviorTrackedFlightAction_uiActiveCount_3;
        distance = 3.402823466e+38F;
        first = 0;
        second = 0;
    }

    void* first;
    void* second;
    float distance;
    uint32_t unk14;
};

struct BlockBuffer;

struct BlockRef {
    BlockBuffer* buffer;
    uint32_t offset;
};

struct BlockBuffer {
    char* data;
    uint32_t capacity;
    uint32_t used;

    BlockRef CombatBehaviorStack_Allocate_4();
};

void CombatBehaviorStack_CheckBuffer(BlockBuffer* buffer, uint32_t size);

// Appends a fresh 24-byte block and returns a reference to it.
BlockRef BlockBuffer::CombatBehaviorStack_Allocate_4() {
    uint32_t newUsed = used + sizeof(DistanceBlock);
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    BlockRef ref;
    ref.buffer = this;
    ref.offset = used;
    used = newUsed;
    new (data + ref.offset) DistanceBlock();
    return ref;
}
}   // namespace f4m_141155720

// @f4 0x141155770
// CombatBehaviorStack::Allocate<CombatBehaviorLand,float>   combatbehaviorstack.inl:86
namespace f4m_141155780 {
struct Object;
struct Arg1;
struct Arg2;
struct Blob3;

struct Arg1;

struct Object
{
	Arg1 CombatBehaviorStack_Allocate_5(Arg2* apArg2);
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Arg1
{
	Arg1(Object* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	Object* p0;
	unsigned int u8;
};

struct Arg2
{
	float f0;
};


extern unsigned int CombatBehaviorTrackedFlightAction_uiActiveCount_3;
void CombatBehaviorStack_CheckBuffer(Object*, unsigned int);

inline void* operator new(unsigned __int64, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

struct Inner_Blob3
{
	Inner_Blob3() { ++CombatBehaviorTrackedFlightAction_uiActiveCount_3; u0 = 0; }
	unsigned __int64 u0;
};

struct Blob3
{
	Blob3(float a2) { u8 = 0; f10 = a2; }
	Inner_Blob3 kInner;
	unsigned __int64 u8;
	float f10;
};

Arg1 Object::CombatBehaviorStack_Allocate_5(Arg2* apArg2)
{
	unsigned int v0 = this->uc + 0x18;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob3* v2 = (Blob3*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
		float v3 = apArg2->f0;
		new (v2) Blob3(v3);
	}
	return kResult;
}
}   // namespace f4m_141155780

// @f4 0x1411557e0
// CombatBehaviorStack::Allocate<CombatBehaviorLandNearby>   combatbehaviorstack.inl:74
namespace f4m_1411557f0 {
// Number of entries created so far.
extern int32_t CombatBehaviorTrackedFlightAction_uiActiveCount_3;

// 24-byte buffer entry: two empty pointers and an unset (maximum) distance.
struct BufferEntry {
    void* first;
    void* second;
    float distance;

    BufferEntry() {
        ++CombatBehaviorTrackedFlightAction_uiActiveCount_3;
        first = 0;
        second = 0;
        distance = FLT_MAX;
    }
};

struct ByteBuffer;

// Position of an entry inside a byte buffer.
struct BufferRef {
    ByteBuffer* buffer;
    uint32_t offset;
};

// Growable byte buffer.
struct ByteBuffer {
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    BufferRef CombatBehaviorStack_Allocate_6();
};

// Appends a default-constructed entry and returns where it lives.
BufferRef ByteBuffer::CombatBehaviorStack_Allocate_6() {
    uint32_t newSize = size + sizeof(BufferEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferRef ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) BufferEntry();
    return ref;
}
}   // namespace f4m_1411557f0

// @f4 0x141155840
// CombatBehaviorStack::Allocate<CombatBehaviorLandNearby,float>   combatbehaviorstack.inl:86
namespace f4m_141155850 {
extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount_3;

struct CombatBehaviorStack;

extern void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t requiredSize);

struct CombatBehaviorBase {
    CombatBehaviorBase() {
        ++CombatBehaviorTrackedFlightAction_uiActiveCount_3;
        memset(this, 0, sizeof(*this));
    }

    uint64_t unk00;
    uint64_t unk08;
};

struct CombatBehaviorFloatEntry : CombatBehaviorBase {
    CombatBehaviorFloatEntry(float inValue) {
        value = inValue;
    }

    float value;
};

struct CombatBehaviorStackObjectPtr {
    CombatBehaviorStack* stack;
    uint32_t offset;
};

struct CombatBehaviorStack {
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    CombatBehaviorStackObjectPtr PushFloatEntry(const float& value);
};

// src: reasoned
CombatBehaviorStackObjectPtr CombatBehaviorStack::PushFloatEntry(const float& value) {
    uint32_t newSize = size + static_cast<uint32_t>(sizeof(CombatBehaviorFloatEntry));
    CombatBehaviorStack_CheckBuffer(this, newSize);

    uint32_t oldOffset = size;
    CombatBehaviorStackObjectPtr result;
    result.stack = this;
    result.offset = oldOffset;
    size = newSize;

    new (data + oldOffset) CombatBehaviorFloatEntry(value);
    return result;
}
}   // namespace f4m_141155850

// @f4 0x1411558b0
// CombatBehaviorStack::Allocate<CombatBehaviorOrbit>   combatbehaviorstack.inl:74
namespace f4m_1411558c0 {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    RangeStreamRef AppendEntry_1411558c0();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry_1411558c0()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace f4m_1411558c0

// @f4 0x141155910
// CombatBehaviorStack::Allocate<CombatBehaviorOrbitDistant>   combatbehaviorstack.inl:74
namespace f4m_141155920 {
struct Elem8_141155920 { uint64_t unk00_64; };

struct Iter_141155920 {
    void* arr;
    uint32_t off;
    Iter_141155920(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_141155920 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter_141155920 CombatBehaviorStack_Allocate_7();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_141155920 Arr_141155920::CombatBehaviorStack_Allocate_7() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_141155920 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_141155920* p = reinterpret_cast<Elem8_141155920*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_141155920

// @f4 0x141155960
// CombatBehaviorStack::Allocate<CombatBehaviorPerchAttack>   combatbehaviorstack.inl:74
namespace f4m_141155970 {
// Appends a 32-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place (no pointers, all four values at the lowest float; skipped for a null
// address like a placement new). Real names unknown.


struct Record141155970
{
    Record141155970()
    {
        for (int i = 0; i < 2; ++i) {
            values[i][0] = -3.402823466e+38f;
            values[i][1] = -3.402823466e+38f;
            pointers[i] = 0;
        }
    }

    void* pointers[2];    // 00
    float values[2][2];   // 10
};

struct ByteBuffer141155970;

struct RecordRef141155970
{
    ByteBuffer141155970* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer141155970
{
    RecordRef141155970 Append();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef141155970 ByteBuffer141155970::Append()
{
    uint32_t newSize = size + sizeof(Record141155970);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef141155970 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) Record141155970();
    return ref;
}
}   // namespace f4m_141155970

// @f4 0x1411559d0
// CombatBehaviorStack::Allocate<CombatBehaviorRepeat,enum CombatBehaviorRepeat::FLAGS>   combatbehaviorstack.inl:86
namespace f4m_1411559e0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A set of flags.  src: reasoned
struct CombatFlags {
    CombatFlags(uint32_t value) : value(value) {}

    uint32_t value;
};

// A behavior that repeats its child.  src: RTTI (name); layout src: reasoned
class CombatBehaviorRepeat {
public:
    // How a repeat behavior repeats.  src: modding community (Buffout 4 PDB, name)
    enum FLAGS {
    };

    CombatBehaviorRepeat(FLAGS flags) : flags(flags), delay(0.001f), startTime(-FLT_MAX), endTime(-FLT_MAX) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    CombatFlags flags;
    float delay;
    float startTime;
    float endTime;
};

// Makes room for a CombatBehaviorRepeat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>(CombatBehaviorRepeat::FLAGS& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorRepeat) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorRepeat(a1);
    return object;
}
}   // namespace f4m_1411559e0

// @f4 0x141155a50
// CombatBehaviorStack::Allocate<CombatBehaviorTakeoff>   combatbehaviorstack.inl:74
namespace f4m_141155a60 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_8(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_141155a60

// @f4 0x141155aa0
// OpEquals::Apply<unsigned int,CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE>   combatbehaviorexpression.h:22
namespace f4m_141155ab0 {
class MagicTarget {
public:
    virtual ~MagicTarget();

private:
    char magicTargetData[0x10];
};

struct IMovementInterface {
    virtual ~IMovementInterface();
};

struct IMovementState : IMovementInterface {};

class ActorState : public IMovementState {
    uint32_t stateFlags[2];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {};
enum FLY_STATE : int;

template <class Object, class Member>
class CombatBehaviorMemberFunc;

class CombatBehaviorController {
protected:
    static Actor* GetCurrentAttacker();

    template <class Object, class Member>
    friend class CombatBehaviorMemberFunc;
};

template <class Object, class Member>
class CombatBehaviorMemberFunc {
public:
    FLY_STATE operator()() const
    {
        const Object* object = CombatBehaviorController::GetCurrentAttacker();
        return (object->*function)();
    }

private:
    Member function;
};

struct OpEquals {
    template <class Result, class Left, class Right>
    static bool Apply(const Left& left, const Right& right);
};

typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> FlyMember;

// src: PC_PDB_2019 0x141155ab0
template <>
bool OpEquals::Apply<unsigned, FlyMember, FLY_STATE>(const FlyMember& left, const FLY_STATE& right)
{
    return left() == right;
}
}   // namespace f4m_141155ab0

// @f4 0x141155af0
// OpEquals::Apply<bool,CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE>   combatbehaviorexpression.h:22
namespace f4m_141155b00 {
struct Data_141155b00
{
    uint8_t unk000[0x128];
    uint8_t value[8]; // 0x128
};

struct Object_141155b00;
Data_141155b00* CombatBehaviorController_GetCurrentAttacker(Object_141155b00* object, const int32_t* key);

// A predicate: compares a computed value against the key.
struct Object_141155b00
{
    bool OpEquals_Apply(const int32_t* key);

    int32_t (*compute)(void* value); // 0x00
};

bool Object_141155b00::OpEquals_Apply(const int32_t* key)
{
    Data_141155b00* data = CombatBehaviorController_GetCurrentAttacker(this, key);
    return compute(data ? data->value : NULL) == *key;
}
}   // namespace f4m_141155b00

// @f4 0x141155b40
// CombatUtilities::CheckXYDistance<CombatHandlePtr<Actor>,NiPoint3>   combatutilities.h:210
namespace f4m_141155b50 {
// src: reasoned layout from this function: the returned value (a float and a cleared dword)
struct FloatResult {
    float value;      // 00
    uint32_t extra;   // 04

    FloatResult(float v) throw() : value(v), extra(0) {}
};

// src: reasoned layout from this function: the second argument (the queried object at +8)
struct FloatResultSubject {
    uint8_t unk00[8];
    void* object;   // 08
};

float CombatUtilities_CalculateDistanceSquared_2(void* object, void* key);   // the value

// src: the function's name is not known. Returns CombatUtilities_CalculateDistanceSquared_2(the subject's +8 object, key) with a cleared second dword.
FloatResult CombatUtilities_CheckXYDistance(FloatResultSubject* subject, void* key)
{
    return FloatResult(CombatUtilities_CalculateDistanceSquared_2(subject->object, key));
}
}   // namespace f4m_141155b50

// @f4 0x141155b70
// BSTArray<BSPathingGoal,BSScrapArrayAllocator>::ConstructItems<BSPathingGoal const &>   bstarray.inl:1352
namespace f4m_141155b80 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

class BSPathingLocation;
extern void BSPathingLocation_ctor(BSPathingLocation* destination, const BSPathingLocation& source) throw();

class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other) { BSPathingLocation_ctor(this, other); }
private:
    float position[3];
    void* world;
    void* cell;
    void* navmesh;
    unsigned short triangle;
    unsigned char locationType, flags;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

class BSPathingGoal {
    NiPoint3 position;
    float radius;
    BSPathingLocation Location;
    float tangent, tolerance, weight;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141155b80
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BSPathingGoal, BSScrapArrayAllocator>::ConstructItems<const BSPathingGoal&>(
    unsigned, unsigned, const BSPathingGoal&);
}   // namespace f4m_141155b80

// @f4 0x141155cb0
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEqu   combatbehaviortree.inl:178
namespace f4m_141155cc0 {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void CombatBehaviorTreeNode_ctor(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* DAT_142d70628[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        CombatBehaviorTreeNode_ctor(this);
        vtable = DAT_142d70628;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* CombatBehaviorTree_CreateConditionalNode(const NodeExpression* condition, bool negated)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*condition, negated) : nullptr;
}
}   // namespace f4m_141155cc0

// @f4 0x141155d50
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatB   combatbehaviortree.inl:178
namespace f4m_141155d60 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

extern const void* DAT_142d705c8[];

// Unary NOT over a two-actor predicate (attacker, target).
struct CombatBehaviorExpression
{
    const void* function;
    const void* argument;
};

struct CombatBehaviorTreeConditionalNode
{
    const void* const* vtable;
    const void* name;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    CombatBehaviorExpression expression;
    bool negate;
};

void* CombatBehaviorTreeNode_ctor(CombatBehaviorTreeConditionalNode* node);

CombatBehaviorTreeConditionalNode* CombatBehaviorTree_CreateConditionalNode_2(const CombatBehaviorExpression& expression, bool negate)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CombatBehaviorTreeConditionalNode* node =
        static_cast<CombatBehaviorTreeConditionalNode*>(MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = DAT_142d705c8;
        node->expression = expression;
        node->negate = negate;
        return node;
    }
    return 0;
}
}   // namespace f4m_141155d60

// @f4 0x141155df0
// CombatBehaviorTree::CreateExpression<bool (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget>   combatbehaviortree.inl:287
namespace f4m_141155e00 {
struct Pair {
    void* first;
    uint64_t second;
};

// CombatBehaviorTree_CreateExpression: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* CombatBehaviorTree_CreateExpression(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}
}   // namespace f4m_141155e00

// @f4 0x141155e30
// CombatBehaviorTree::CreateObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >   combatbehaviortree.inl:100
namespace f4m_141155e40 {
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
class WeightedRandomChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorFallbackSelector;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::Create();
}   // namespace f4m_141155e40

// @f4 0x141155ea0
// CombatBehaviorTree::CreateObject<CombatBehaviorDiveBomb>   combatbehaviortree.inl:100
namespace f4m_141155eb0 {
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

class CombatBehaviorDiveBomb;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>::Create();
}   // namespace f4m_141155eb0

// @f4 0x141155f10
// CombatBehaviorTree::CreateObject<CombatBehaviorFlyingAttack>   combatbehaviortree.inl:100
namespace f4m_141155f20 {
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

class CombatBehaviorFlyingAttack;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>::Create();
}   // namespace f4m_141155f20

// @f4 0x141155f80
// CombatBehaviorTree::CreateObject<CombatBehaviorGroundAttack>   combatbehaviortree.inl:100
namespace f4m_141155f90 {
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

class CombatBehaviorGroundAttack;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>::Create();
}   // namespace f4m_141155f90

// @f4 0x141155ff0
// CombatBehaviorTree::CreateObject<CombatBehaviorHover>   combatbehaviortree.inl:100
namespace f4m_141156000 {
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

class CombatBehaviorHover;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorHover>::Create();
}   // namespace f4m_141156000

// @f4 0x141156060
// CombatBehaviorTree::CreateObject<CombatBehaviorLand>   combatbehaviortree.inl:100
namespace f4m_141156070 {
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

class CombatBehaviorLand;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorLand>::Create();
}   // namespace f4m_141156070

// @f4 0x1411560d0
// CombatBehaviorTree::CreateObject<CombatBehaviorLand,float>   combatbehaviortree.inl:109
namespace f4m_1411560e0 {
struct MemoryManager;
class CombatBehaviorLand;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void CombatBehaviorTreeNode_ctor(void* node) throw();

class __declspec(novtable) CombatBehaviorNodeBase
{
public:
    virtual ~CombatBehaviorNodeBase() {}
    uint8_t header[0x20];
    CombatBehaviorNodeBase() throw() { CombatBehaviorTreeNode_ctor(this); }
};

template <class Owner, class Expression>
class CombatBehaviorTreeNodeObject1 : public CombatBehaviorNodeBase
{
public:
    Expression expression;
    CombatBehaviorTreeNodeObject1(const Expression& source) throw() : expression(source) {}
    virtual ~CombatBehaviorTreeNodeObject1() {}
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float> LandNode;

// Allocates a land behavior node holding the given value.
void* CombatBehaviorTree_CreateObject(const float* value)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(LandNode), 0, false);
    return memory ? new (memory) LandNode(*value) : 0;
}
}   // namespace f4m_1411560e0

// @f4 0x141156150
// CombatBehaviorTree::CreateObject<CombatBehaviorLandNearby,float>   combatbehaviortree.inl:109
namespace f4m_141156160 {
// CombatBehaviorTree_CreateObject_2: creates a CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float> from
// the small-block pool holding the given float argument.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class CombatBehaviorLandNearby;

template <class Behavior, class Arg>
class CombatBehaviorTreeNodeObject1
{
public:
    virtual ~CombatBehaviorTreeNodeObject1() {}

    void CombatBehaviorTreeNode_ctor();

    unsigned char pad08[0x20];
    Arg argument;
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float> LandNearbyNode;

struct LandNearbyArgs
{
    LandNearbyNode* CombatBehaviorTree_CreateObject_2();

    float distance;
};

LandNearbyNode* LandNearbyArgs::CombatBehaviorTree_CreateObject_2()
{
    if (DAT_1438cce00.state != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    LandNearbyNode* node = static_cast<LandNearbyNode*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node) {
        node->CombatBehaviorTreeNode_ctor();
        node->LandNearbyNode::~CombatBehaviorTreeNodeObject1();
        node->argument = distance;
        return node;
    }
    return 0;
}
}   // namespace f4m_141156160

// @f4 0x1411561d0
// CombatBehaviorTree::CreateObject<CombatBehaviorOrbit>   combatbehaviortree.inl:100
namespace f4m_1411561e0 {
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

class CombatBehaviorOrbit;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>::Create();
}   // namespace f4m_1411561e0

// @f4 0x141156240
// CombatBehaviorTree::CreateObject<CombatBehaviorOrbitDistant>   combatbehaviortree.inl:100
namespace f4m_141156250 {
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

class CombatBehaviorOrbitDistant;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>::Create();
}   // namespace f4m_141156250

// @f4 0x1411562b0
// CombatBehaviorTree::CreateObject<CombatBehaviorPerchAttack>   combatbehaviortree.inl:100
namespace f4m_1411562c0 {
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

class CombatBehaviorPerchAttack;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>::Create();
}   // namespace f4m_1411562c0

// @f4 0x141156320
// CombatBehaviorTree::CreateObject<CombatBehaviorRepeat,enum CombatBehaviorRepeat::FLAGS>   combatbehaviortree.inl:109
namespace f4m_141156330 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char DAT_142d702a8;

// A behaviour-tree node: its vtable and the value copied from the caller.
struct CombatBehaviorTreeNode {
    const void* vtable;
    uint8_t gap_08[0x20];
    uint32_t value;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// Allocates a 0x30-byte node, runs the base initialiser on it, installs the node's vtable and copies a value.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_3(const uint32_t* value)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d702a8;
        node->value = *value;
        return node;
    }

    return 0;
}
}   // namespace f4m_141156330

// @f4 0x1411563a0
// CombatBehaviorTree::CreateObject<CombatBehaviorTakeoff>   combatbehaviortree.inl:100
namespace f4m_1411563b0 {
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

class CombatBehaviorTakeoff;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>::Create();
}   // namespace f4m_1411563b0

// @f4 0x141156420
// CombatBehaviorStack::Deallocate<CombatBehaviorDiveBomb>   combatbehaviorstack.inl:138
namespace f4m_141156430 {
// CombatBehaviorStack_Deallocate: pops the top 8-byte entry off a byte stack, releasing the reference it holds.

struct StackRefObject
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

struct StackEntry
{
    ~StackEntry()
    {
        StackRefObject* held = ref;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    StackRefObject* ref;
};

struct EntryStack
{
    void CombatBehaviorStack_Deallocate();

    char* data;
    unsigned int unk08;
    unsigned int top;
};

void EntryStack::CombatBehaviorStack_Deallocate()
{
    StackEntry* entry = reinterpret_cast<StackEntry*>(data + (top - 0x8));
    entry->~StackEntry();
    top -= 0x8;
}
}   // namespace f4m_141156430

// @f4 0x1411564c0
// CombatBehaviorStack::Deallocate<CombatBehaviorGroundAttack>   combatbehaviorstack.inl:138
namespace f4m_1411564d0 {
// A reference-counted object.  The first virtual slot is unused here; the
// engine's DeleteThis is the second slot, which is what the listing calls.
class RefObject {
public:
    virtual void AddRef();
    virtual void DeleteThis();
    uint32_t refCount;
};

// One 24-byte record held at the end of the byte-sized stack.
struct Entry {
    RefObject* first;
    RefObject* second;
    void* payload;
};

// A stack of records whose used size is kept in bytes at +0xc.
struct EntryStack {
    Entry* data;
    uint32_t capacity;
    uint32_t byteSize;
};

extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount;

static inline void ReleaseObject(RefObject* object)
{
    if (object) {
        long count = _InterlockedDecrement((long*)&object->refCount);
        if (count == 0)
            object->DeleteThis();
    }
}

void CombatBehaviorStack_Deallocate_2(EntryStack* stack)
{
    Entry* entry = (Entry*)((char*)stack->data + (stack->byteSize - 0x18));
    ReleaseObject(entry->second);
    ReleaseObject(entry->first);
    --CombatBehaviorTrackedFlightAction_uiActiveCount;
    stack->byteSize -= 0x18;
}
}   // namespace f4m_1411564d0

// @f4 0x141156520
// CombatBehaviorStack::Deallocate<CombatBehaviorHover>   combatbehaviorstack.inl:138
namespace f4m_141156530 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int CombatBehaviorTrackedFlightAction_uiActiveCount_2;

void CombatBehaviorStack_Deallocate_3(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x20)));
    if (sub->m8 != 0)
    {
        Object3* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    --CombatBehaviorTrackedFlightAction_uiActiveCount_2;
    apArg1->mc += -0x20;
}
}   // namespace f4m_141156530

// @f4 0x141156580
// CombatBehaviorStack::Deallocate<CombatBehaviorLand>   combatbehaviorstack.inl:138
namespace f4m_141156590 {
// A reference-counted object.  The first virtual slot is unused here; the
// engine's DeleteThis is the second slot, which is what the listing calls.
class RefObject {
public:
    virtual void AddRef();
    virtual void DeleteThis();
    uint32_t refCount;
};

// One 24-byte record held at the end of the byte-sized stack.
struct Entry {
    RefObject* first;
    RefObject* second;
    void* payload;
};

// A stack of records whose used size is kept in bytes at +0xc.
struct EntryStack {
    Entry* data;
    uint32_t capacity;
    uint32_t byteSize;
};

extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount_3;

static inline void ReleaseObject(RefObject* object)
{
    if (object) {
        long count = _InterlockedDecrement((long*)&object->refCount);
        if (count == 0)
            object->DeleteThis();
    }
}

void CombatBehaviorStack_Deallocate_4(EntryStack* stack)
{
    Entry* entry = (Entry*)((char*)stack->data + (stack->byteSize - 0x18));
    ReleaseObject(entry->second);
    ReleaseObject(entry->first);
    --CombatBehaviorTrackedFlightAction_uiActiveCount_3;
    stack->byteSize -= 0x18;
}
}   // namespace f4m_141156590

// @f4 0x1411565e0
// CombatBehaviorStack::Deallocate<CombatBehaviorLandNearby>   combatbehaviorstack.inl:138
namespace f4m_1411565f0 {
// A reference-counted object.  The first virtual slot is unused here; the
// engine's DeleteThis is the second slot, which is what the listing calls.
class RefObject {
public:
    virtual void AddRef();
    virtual void DeleteThis();
    uint32_t refCount;
};

// One 24-byte record held at the end of the byte-sized stack.
struct Entry {
    RefObject* first;
    RefObject* second;
    void* payload;
};

// A stack of records whose used size is kept in bytes at +0xc.
struct EntryStack {
    Entry* data;
    uint32_t capacity;
    uint32_t byteSize;
};

extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount_3;

static inline void ReleaseObject(RefObject* object)
{
    if (object) {
        long count = _InterlockedDecrement((long*)&object->refCount);
        if (count == 0)
            object->DeleteThis();
    }
}

void CombatBehaviorStack_Deallocate_5(EntryStack* stack)
{
    Entry* entry = (Entry*)((char*)stack->data + (stack->byteSize - 0x18));
    ReleaseObject(entry->second);
    ReleaseObject(entry->first);
    --CombatBehaviorTrackedFlightAction_uiActiveCount_3;
    stack->byteSize -= 0x18;
}
}   // namespace f4m_1411565f0

// @f4 0x141156640
// CombatBehaviorStack::Deallocate<CombatBehaviorOrbit>   combatbehaviorstack.inl:138
namespace f4m_141156650 {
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
void CombatBehaviorStack_Deallocate_6(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_141156650

// @f4 0x141156670
// CombatBehaviorStack::Deallocate<CombatBehaviorOrbitDistant>   combatbehaviorstack.inl:138
namespace f4m_141156680 {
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
void CombatBehaviorStack_Deallocate_7(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_141156680

// @f4 0x141156720
// LoadedReferenceMap::ForEach<FindPerchFunctor>   bgsloadedreferencecollection.h:57
namespace f4m_141156730 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach(void* apArg1, void* apArg2)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace f4m_141156730

// @f4 0x141156760
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >,BSScrapArrayAllocator>::ForEach<<lambda_f9eeca40b85fa6fa38bc29cb875f203f> >   bstarray.h:700
namespace f4m_141156770 {
int lambda_f9eeca40_op_call(void* visitor, void** item);

struct ItemList_141156770
{
    void* unknown00;            // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int BSTArray_ForEach(ItemList_141156770* list, void* visitor)
{
    void** it = list->begin();
    void** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = lambda_f9eeca40_op_call(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141156770

// @f4 0x1411567d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1520
namespace f4m_1411567e0 {
// BSTScatterTableBase_ForEachImpl: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (FindPerchFunctor_op_call), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class ReferenceHandle
{
public:
    ReferenceHandle(const ReferenceHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class EntryVisitor
{
public:
    uint32_t FindPerchFunctor_op_call(uint32_t key, ReferenceHandle value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        ReferenceHandle value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void BSTScatterTableBase_ForEachImpl(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl(const EntryVisitor& visitor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = visitor.FindPerchFunctor_op_call(it.entry->key, it.entry->value);
}
}   // namespace f4m_1411567e0

// @f4 0x141156b70
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatTargetSelectorFixed>   combatobject.h:47
namespace f4m_141156b80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load(void* apThis);

void CombatObjectT_Load_2(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_141156b80

// @f4 0x141156bb0
// Shuffle<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >,BSScrapArrayAllocator>   bstarrayalg.inl:471
namespace f4m_141156bc0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class TESIdleForm;
class ScrapHeap;

// The scrap-heap allocator a BSScrapArray draws its block from.  src: CommonLibF4
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;      // 00
    void* pBuffer;         // 08
    uint32_t uiCapacity;   // 10
    uint32_t uiReserved;   // 14
};

// The engine's dynamic array.  src: CommonLibF4
template <class T, class Allocator>
class BSTArray
{
public:
    Allocator _allocator;   // 00
    uint32_t uiSize;        // 18
};

namespace BSRandom
{
    uint32_t UnsignedInt(uint32_t auiRange);
}

// Draws the array's items into a random order: every item from the top down trades places
// with one drawn from the items at or below it.
// src: PC_PDB_2019 0x141156bc0
template <class T, class Allocator>
void Shuffle_141156bc0(BSTArray<T, Allocator>& arArray)
{
    uint32_t uiSize = arArray.uiSize;
    if (uiSize > 1)
    {
        for (uint32_t i = uiSize - 1; i > 0; --i)
        {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            T* pBuffer = static_cast<T*>(arArray._allocator.pBuffer);
            T* pItem = pBuffer + i;
            T* pOther = pBuffer + j;
            T tTemp = *pItem;
            *pItem = *pOther;
            *pOther = tTemp;
        }
    }
}

template void Shuffle_141156bc0<const TESIdleForm*, BSScrapArrayAllocator>(
    BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arArray);
}   // namespace f4m_141156bc0

// @f4 0x141156c10
// Shuffle<NiPoint3,BSScrapArrayAllocator>   bstarrayalg.inl:471
namespace f4m_141156c20 {
namespace BSRandom { uint32_t UnsignedInt(uint32_t aMax); }
namespace BSTArrayInternal { void SwapElements(void* a, void* b, void* temp, uint32_t size); }

class NiPoint3 { public: float x, y, z; };

template <class T, class A>
class BSTArray : public A
{
public:
    BSTArrayBase base;
    T* begin() { return (T*)this->data; }
    uint32_t size() const { return base.size; }
    void Swap(uint32_t i, uint32_t j)
    {
        T temp;
        BSTArrayInternal::SwapElements((char*)this->data + i * sizeof(T), (char*)this->data + j * sizeof(T), &temp, sizeof(T));
    }
};

template <class T, class A>
void Shuffle(BSTArray<T, A>& arArray)
{
    uint32_t count = arArray.size();
    if (count > 1)
    {
        for (uint32_t i = count - 1; 0 < i; --i)
        {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            arArray.Swap(i, j);
        }
    }
}

template void Shuffle<NiPoint3, BSScrapArrayAllocator>(BSTArray<NiPoint3, BSScrapArrayAllocator>&);
}   // namespace f4m_141156c20

// @f4 0x141156c80
// AutoRegisterCombatObject<DiveBombPathController>::AutoRegisterCombatObject<DiveBombPathController>   combatobject.h:106
namespace f4m_141156c90 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d6fb80;
extern char DAT_142d6fbc0;
extern unsigned int DAT_145ad978c;
extern unsigned int DAT_145ad9790;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145ad9790 & 1) == 0) {
        DAT_145ad9790 |= 1;
        DAT_145ad978c = CombatObjectBase_GenerateClassType("DiveBombPathController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad978c;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d6fb80;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d6fbc0;
    return object;
}
}   // namespace f4m_141156c90

// @f4 0x141156d70
// AutoRegisterCreator<DiveBombPathController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<DiveBombPathController,BSTCreateFactoryManager<unsigned int,CombatObjectBas   bstcreatefactory.h:124
namespace f4m_141156d80 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class DiveBombPathController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<DiveBombPathController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141156d80

// @f4 0x141156dc0
// AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<DiveBombPathControlle   bstfactory.h:205
namespace f4m_141156dd0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class DiveBombPathController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_141156dd0

// @f4 0x141156e10
// BSScrapArray<BSPathingGoal>::BSScrapArray<BSPathingGoal>   bsscraparray.inl:23
namespace f4m_141156e20 {
struct InitializedOwner141156e20 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner141156e20* BSScrapArray_ctor(InitializedOwner141156e20* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_141156e20

// @f4 0x141156e40
// BSTArray<Actor *,BSTSmallArrayHeapAllocator<1024> >::BSTArray<Actor *,BSTSmallArrayHeapAllocator<1024> >   bstarray.inl:43
namespace f4m_141156e50 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_141156e50

// @f4 0x141156e70
// BSTArray<BSPathingGoal,BSScrapArrayAllocator>::BSTArray<BSPathingGoal,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141156e80 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_2(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_141156e80

// @f4 0x141156eb0
// BSTSmallArray<Actor *,128>::BSTSmallArray<Actor *,128>   bstsmallarray.inl:129
namespace f4m_141156ec0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_141156ec0

// @f4 0x141156ff0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >   combatbehaviortreenode.h:224
namespace f4m_141157000 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned char u38;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* DAT_142d70628[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = DAT_142d70628;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_141157000

// @f4 0x141157040
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorT   combatbehaviortreenode.h:224
namespace f4m_141157050 {
// The unary "not" expression over a two-actor function (two pointer-sized words).
struct NotExpression {
    const void* function;
    const void* arguments;
};

// A behaviour-tree node that runs its children while its expression holds.
struct ConditionalNode {
    const void* const* vtable;
    void* name;
    void* unk10;
    void* unk18;
    uint32_t unk20;
    NotExpression expression;
    bool flag;

    ConditionalNode* CombatBehaviorTreeConditionalNode_ctor_2(const NotExpression& condition, bool value);
};

// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<...,OpNot>>> vtable.  src: RTTI
extern const void* DAT_142d705c8[];

ConditionalNode* CombatBehaviorTreeNode_ctor(ConditionalNode* node);

// Builds the node: base node construction, then its own vtable, expression and flag.
ConditionalNode* ConditionalNode::CombatBehaviorTreeConditionalNode_ctor_2(const NotExpression& condition, bool value)
{
    CombatBehaviorTreeNode_ctor(this);
    vtable = DAT_142d705c8;
    expression = condition;
    flag = value;
    return this;
}
}   // namespace f4m_141157050

// @f4 0x141157090
// CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >::   combatbehaviortreenode.h:164
namespace f4m_1411570a0 {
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
extern void* DAT_142d70308[];

Object* CombatBehaviorTreeNodeCondition_ctor(Object* apThis, Source* apOther)
{
	CombatBehaviorTreeNode_ctor(apThis, apOther);
	apThis->pVtable = DAT_142d70308;
	apThis->u28 = apOther->u0;
	apThis->u30 = apOther->u8;
	return apThis;
}
}   // namespace f4m_1411570a0

// @f4 0x1411570d0
// CombatBehaviorTreeNodeObject1<CombatBehaviorLand,float>::CombatBehaviorTreeNodeObject1<CombatBehaviorLand,float>   combatbehaviortreenode.h:110
namespace f4m_1411570e0 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d703c8[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorLand_float(CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float* object, const float& arg1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = DAT_142d703c8;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_1411570e0

// @f4 0x141157110
// CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby,float>::CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby,float>   combatbehaviortreenode.h:110
namespace f4m_141157120 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d70488[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float(CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float* object, const float& arg1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = DAT_142d70488;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_141157120

// @f4 0x141157150
// CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat,enum CombatBehaviorRepeat::FLAGS>::CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat,enum CombatBehaviorRepeat::FLAGS>   combatbehaviortreenode.h:110
namespace f4m_141157160 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_CombatBehaviorRepeatFLAGS {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d702a8[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_CombatBehaviorRepeatFLAGS* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_CombatBehaviorRepeatFLAGS(CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_CombatBehaviorRepeatFLAGS* object, const float& arg1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = DAT_142d702a8;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_141157160

// @f4 0x141157190
// CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >
namespace f4m_1411571a0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char DAT_142d6fe88;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeNodeObject_ctor(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d6fe88;
    return object;
}
}   // namespace f4m_1411571a0

// @f4 0x1411571c0
// CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>::CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>
namespace f4m_1411571d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d700c8[];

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
    vftable = DAT_142d700c8;
    return this;
}
}   // namespace f4m_1411571d0

// @f4 0x1411571f0
// CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>::CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>
namespace f4m_141157200 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d70248[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_3();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_3()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d70248;
    return this;
}
}   // namespace f4m_141157200

// @f4 0x141157220
// CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>::CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>
namespace f4m_141157230 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6ff48[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_4();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_4()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d6ff48;
    return this;
}
}   // namespace f4m_141157230

// @f4 0x141157250
// CombatBehaviorTreeNodeObject<CombatBehaviorHover>::CombatBehaviorTreeNodeObject<CombatBehaviorHover>
namespace f4m_141157260 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d70008[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_5();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_5()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d70008;
    return this;
}
}   // namespace f4m_141157260

// @f4 0x141157280
// CombatBehaviorTreeNodeObject<CombatBehaviorLand>::CombatBehaviorTreeNodeObject<CombatBehaviorLand>
namespace f4m_141157290 {
struct DispatchObject141157290 { const void* dispatch; };
extern const char DAT_142d704e8[];
void CombatBehaviorTreeNode_ctor(DispatchObject141157290* self);

DispatchObject141157290* CombatBehaviorTreeNodeObject_ctor_6(DispatchObject141157290* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d704e8;
    return self;
}
}   // namespace f4m_141157290

// @f4 0x1411572b0
// CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>::CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>
namespace f4m_1411572c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6fdc8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_7();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_7()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d6fdc8;
    return this;
}
}   // namespace f4m_1411572c0

// @f4 0x1411572e0
// CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>::CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>
namespace f4m_1411572f0 {
struct DispatchObject1411572f0 { const void* dispatch; };
extern const char DAT_142d6fd08[];
void CombatBehaviorTreeNode_ctor(DispatchObject1411572f0* self);

DispatchObject1411572f0* CombatBehaviorTreeNodeObject_ctor_8(DispatchObject1411572f0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d6fd08;
    return self;
}
}   // namespace f4m_1411572f0

// @f4 0x141157310
// CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>::CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>
namespace f4m_141157320 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d70188[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_9();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_9()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d70188;
    return this;
}
}   // namespace f4m_141157320

// @f4 0x141157340
// CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>::CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>
namespace f4m_141157350 {
extern "C" {
void CombatBehaviorTreeNode_ctor(void* self);
extern const unsigned char DAT_142d6fc48[];
}

// CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>  // src: PDB 1.10.155
struct CombatBehaviorTakeoffNode
{
    const unsigned char* vftable; // __vftable

    CombatBehaviorTakeoffNode* CombatBehaviorTreeNodeObject_ctor_10(); // src: PDB 1.10.155
};

CombatBehaviorTakeoffNode* CombatBehaviorTakeoffNode::CombatBehaviorTreeNodeObject_ctor_10()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d6fc48;
    return this;
}
}   // namespace f4m_141157350

// @f4 0x141157370
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >
namespace f4m_141157380 {
struct DispatchObject141157380 { const void* dispatch; };
extern const char DAT_142d6fe28[];
void CombatBehaviorTreeNode_ctor(DispatchObject141157380* self);

DispatchObject141157380* CombatBehaviorTreeNodeObjectBase_ctor(DispatchObject141157380* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d6fe28;
    return self;
}
}   // namespace f4m_141157380

// @f4 0x1411573a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>
namespace f4m_1411573b0 {
struct DispatchObject1411573b0 { const void* dispatch; };
extern const char DAT_142d70068[];
void CombatBehaviorTreeNode_ctor(DispatchObject1411573b0* self);

DispatchObject1411573b0* CombatBehaviorTreeNodeObjectBase_ctor_2(DispatchObject1411573b0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d70068;
    return self;
}
}   // namespace f4m_1411573b0

// @f4 0x1411573d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>
namespace f4m_1411573e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d701e8[];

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
    vftable = DAT_142d701e8;
    return this;
}
}   // namespace f4m_1411573e0

// @f4 0x141157400
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>
namespace f4m_141157410 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6fee8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_4();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_4()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d6fee8;
    return this;
}
}   // namespace f4m_141157410

// @f4 0x141157430
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>
namespace f4m_141157440 {
struct DispatchObject141157440 { const void* dispatch; };
extern const char DAT_142d6ffa8[];
void CombatBehaviorTreeNode_ctor(DispatchObject141157440* self);

DispatchObject141157440* CombatBehaviorTreeNodeObjectBase_ctor_5(DispatchObject141157440* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d6ffa8;
    return self;
}
}   // namespace f4m_141157440

// @f4 0x141157460
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>
namespace f4m_141157470 {
struct DispatchObject141157470 { const void* dispatch; };
extern const char DAT_142d70368[];
void CombatBehaviorTreeNode_ctor(DispatchObject141157470* self);

DispatchObject141157470* CombatBehaviorTreeNodeObjectBase_ctor_6(DispatchObject141157470* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d70368;
    return self;
}
}   // namespace f4m_141157470

// @f4 0x141157490
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>
namespace f4m_1411574a0 {
struct DispatchObject1411574a0 { const void* dispatch; };
extern const char DAT_142d70428[];
void CombatBehaviorTreeNode_ctor(DispatchObject1411574a0* self);

DispatchObject1411574a0* CombatBehaviorTreeNodeObjectBase_ctor_7(DispatchObject1411574a0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d70428;
    return self;
}
}   // namespace f4m_1411574a0

// @f4 0x1411574c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>
namespace f4m_1411574d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6fd68[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_8();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_8()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d6fd68;
    return this;
}
}   // namespace f4m_1411574d0

// @f4 0x1411574f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>
namespace f4m_141157500 {
extern const void* DAT_142d6fca8[];

// Stands in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant> (class name from its RTTI vtable).
struct CombatBehaviorTreeNodeObjectBaseOrbitDistant
{
    const void* const* vtable;

    CombatBehaviorTreeNodeObjectBaseOrbitDistant* CombatBehaviorTreeNodeObjectBase_ctor_9();
};

void CombatBehaviorTreeNode_ctor(void* node);

CombatBehaviorTreeNodeObjectBaseOrbitDistant* CombatBehaviorTreeNodeObjectBaseOrbitDistant::CombatBehaviorTreeNodeObjectBase_ctor_9()
{
    CombatBehaviorTreeNode_ctor(this);
    vtable = DAT_142d6fca8;
    return this;
}
}   // namespace f4m_141157500

// @f4 0x141157520
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>
namespace f4m_141157530 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d70128[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_10();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_10()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d70128;
    return this;
}
}   // namespace f4m_141157530

// @f4 0x141157550
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>
namespace f4m_141157560 {
struct DispatchObject141157560 { const void* dispatch; };
extern const char DAT_142d6fbe8[];
void CombatBehaviorTreeNode_ctor(DispatchObject141157560* self);

DispatchObject141157560* CombatBehaviorTreeNodeObjectBase_ctor_11(DispatchObject141157560* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d6fbe8;
    return self;
}
}   // namespace f4m_141157560

// @f4 0x141157580
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEqu   combatbehaviortreenode.h:281
namespace f4m_141157590 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_141157590 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d70688[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpEquals@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_141157590* ConstructCombatBehaviorTreeValueNodeT_141157590(CombatBehaviorTreeValueNodeT_141157590* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d70688;
    object->expression = expression;
    return object;
}
}   // namespace f4m_141157590

// @f4 0x1411575d0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const> > >::CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpre   combatbehaviortreenode.h:281
namespace f4m_1411575e0 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_1411575e0 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d70568[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_1411575e0* ConstructCombatBehaviorTreeValueNodeT_1411575e0(CombatBehaviorTreeValueNodeT_1411575e0* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d70568;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1411575e0

// @f4 0x141157620
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const> > >::CombatBehaviorTreeValueNodeT<unsigned int,CombatBehavior   combatbehaviortreenode.h:281
namespace f4m_141157630 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_141157630 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d706e8[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA_NXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_141157630* ConstructCombatBehaviorTreeValueNodeT_141157630(CombatBehaviorTreeValueNodeT_141157630* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d706e8;
    object->expression = expression;
    return object;
}
}   // namespace f4m_141157630

// @f4 0x141157820
// CombatBehaviorTreeFlight::CombatBehaviorTreeFlight   combatbehaviorflight.cpp:62
namespace f4m_141157830 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlight {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeFlight (src: RTTI)
extern const void* const DAT_142d6f970[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Flight": constructor of CombatBehaviorTreeFlight
CombatBehaviorTreeFlight* ConstructCombatBehaviorTreeFlight(CombatBehaviorTreeFlight* tree)
{
    CombatBehaviorTree_ctor(tree, "Flight");
    tree->vtable = DAT_142d6f970;
    return tree;
}
}   // namespace f4m_141157830

// @f4 0x1411578b0
// FindLandingAvoidActorsFunctor::FindLandingAvoidActorsFunctor   combatbehaviorflight.cpp:526
namespace f4m_1411578c0 {
struct Object;

struct Member408_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x404];
	Member408_Object k408;
};

extern unsigned __int64 DAT_1458cee98;
void BSTArrayBase_ctor(void*);
void ProcessLists_ForHighProcessArray(unsigned __int64, Object*);

Object* FindLandingAvoidActorsFunctor_ctor(Object* apThis)
{
	apThis->u0 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k408);
	ProcessLists_ForHighProcessArray(DAT_1458cee98, apThis);
	return apThis;
}
}   // namespace f4m_1411578c0

// @f4 0x1411578f0
// FindPerchFunctor::FindPerchFunctor
namespace f4m_141157900 {
struct InitializedOwner141157900 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner141157900* FindPerchFunctor_ctor(InitializedOwner141157900* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_141157900

// @f4 0x141157960
// BSScrapArray<BSPathingGoal>::~BSScrapArray<BSPathingGoal>
namespace f4m_141157970 {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSPathingLocation_dtor(void* p);

struct _141157970_Elem {
    uint8_t pad0[0x10];
    void* name;
    uint8_t tail[0x38];
};

struct _141157970_Arr {
    uint64_t pad0;
    _141157970_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _141157970_Arr::Clear() {
    _141157970_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSPathingLocation_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_141157970

// @f4 0x1411579c0
// BSTArray<Actor *,BSTSmallArrayHeapAllocator<1024> >::~BSTArray<Actor *,BSTSmallArrayHeapAllocator<1024> >   bstarray.inl:155
namespace f4m_1411579d0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x3f8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_1411579d0

// @f4 0x141157a00
// BSTArray<BSPathingGoal,BSScrapArrayAllocator>::~BSTArray<BSPathingGoal,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141157a10 {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSPathingLocation_dtor(void* p);

struct _141157a10_Elem {
    uint8_t pad0[0x10];
    void* name;
    uint8_t tail[0x38];
};

struct _141157a10_Arr {
    uint64_t pad0;
    _141157a10_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _141157a10_Arr::Clear() {
    _141157a10_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSPathingLocation_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_141157a10

// @f4 0x141157a70
// BSTSmallArray<Actor *,128>::~BSTSmallArray<Actor *,128>
namespace f4m_141157a80 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x3f8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTSmallArray_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_141157a80

// @f4 0x141157d00
// CombatBehaviorFlyingAttack::~CombatBehaviorFlyingAttack
namespace f4m_141157d10 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Three reference-counted pointers; CombatBehaviorFlyingAttack_dtor releases them last to first.
struct PointerSet57d10
{
	NiPointer<NiRefObject> m_first;  // 00
	NiPointer<NiRefObject> m_second;  // 08
	NiPointer<NiRefObject> m_third;  // 10

	void CombatBehaviorFlyingAttack_dtor();
};

void PointerSet57d10::CombatBehaviorFlyingAttack_dtor()
{
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141157d10

// @f4 0x141157d60
// CombatBehaviorGroundAttack::~CombatBehaviorGroundAttack
namespace f4m_141157d70 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

extern int CombatBehaviorTrackedFlightAction_uiActiveCount;

// Two reference-counted pointers; CombatBehaviorGroundAttack_dtor releases both, the second first, then counts one instance down.
struct PointerPair57d70
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorGroundAttack_dtor();
};

void PointerPair57d70::CombatBehaviorGroundAttack_dtor()
{
	m_second.Release();
	m_first.Release();
	--CombatBehaviorTrackedFlightAction_uiActiveCount;
}
}   // namespace f4m_141157d70

// @f4 0x141157db0
// CombatBehaviorHover::~CombatBehaviorHover
namespace f4m_141157dc0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

extern int CombatBehaviorTrackedFlightAction_uiActiveCount_2;

// Two reference-counted pointers; CombatBehaviorHover_dtor releases both, the second first, then counts one instance down.
struct PointerPair57dc0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorHover_dtor();
};

void PointerPair57dc0::CombatBehaviorHover_dtor()
{
	m_second.Release();
	m_first.Release();
	--CombatBehaviorTrackedFlightAction_uiActiveCount_2;
}
}   // namespace f4m_141157dc0

// @f4 0x141157e00
// CombatBehaviorLand::~CombatBehaviorLand
namespace f4m_141157e10 {
extern unsigned CombatBehaviorTrackedFlightAction_uiActiveCount_3;  // CombatBehaviorTrackedFlightAction<CombatBehaviorLand>::uiActiveCount  // src: PDB 1.10.155

// src: PDB 1.10.155
struct NiRefObject {
    virtual void dtr_NiRefObject();  // vtable slot 0
    virtual void DeleteThis();       // vtable slot 1
    volatile long m_uiRefCount;      // offset 8
};

// src: PDB 1.10.155
struct CombatBehaviorLand {
    NiRefObject* spPath;                    // offset 0: NiPointer<CombatPath>
    NiRefObject* spDisableActionController; // offset 8: NiPointer<CombatDisableActionController>
    float fDistance;                        // offset 0x10

    // CombatBehaviorLand::~CombatBehaviorLand  // src: PDB 1.10.155
    void CombatBehaviorLand_dtor();
};

void CombatBehaviorLand::CombatBehaviorLand_dtor()
{
    NiRefObject* object;
    long remaining;

    object = spDisableActionController;
    if (object != nullptr)
    {
        remaining = _InterlockedDecrement(&object->m_uiRefCount);
        if (remaining == 0)
            object->DeleteThis();
    }

    object = spPath;
    if (object != nullptr)
    {
        remaining = _InterlockedDecrement(&object->m_uiRefCount);
        if (remaining == 0)
            object->DeleteThis();
    }

    --CombatBehaviorTrackedFlightAction_uiActiveCount_3;
}
}   // namespace f4m_141157e10

// @f4 0x141157e50
// CombatBehaviorLandNearby::~CombatBehaviorLandNearby
namespace f4m_141157e60 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

extern int CombatBehaviorTrackedFlightAction_uiActiveCount_3;

// Two reference-counted pointers; CombatBehaviorLandNearby_dtor releases both, the second first, then counts one instance down.
struct PointerPair57e60
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorLandNearby_dtor();
};

void PointerPair57e60::CombatBehaviorLandNearby_dtor()
{
	m_second.Release();
	m_first.Release();
	--CombatBehaviorTrackedFlightAction_uiActiveCount_3;
}
}   // namespace f4m_141157e60

// @f4 0x141157ee0
// CombatBehaviorPerchAttack::~CombatBehaviorPerchAttack
namespace f4m_141157ef0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; CombatBehaviorPerchAttack_dtor releases both, the second first.
struct PointerPair57ef0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorPerchAttack_dtor();
};

void PointerPair57ef0::CombatBehaviorPerchAttack_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141157ef0

// @f4 0x141157f40
// DiveBombPathController::~DiveBombPathController
namespace f4m_141157f50 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x10];
    RefCounted* refCounted;
};

void CombatObjectBase_dtor(Owner* object);

void DiveBombPathController_dtor(Owner* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    CombatObjectBase_dtor(object);
}
}   // namespace f4m_141157f50

// @f4 0x141157f70
// FindLandingAvoidActorsFunctor::~FindLandingAvoidActorsFunctor
namespace f4m_141157f80 {
// The object's first sub-object is a string-like value: the top flag bit says
// the value is stored inline at offset 8, otherwise offset 8 holds a pointer
// to it.  A no-op base sub-object sits at 0x408.
struct Object
{
    uint32_t flags;              // 0x00
    unsigned char pad04[4];
    void* value;                 // 0x08 (or inline storage)
    unsigned char pad10[0x3F8];
    uint32_t state;              // 0x408
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* self);
extern "C" void BSTArrayBase_dtor(uint32_t* state);

// Releases the stored value, marks the object unused and runs the final
// no-op base destructor.
extern "C" void FindLandingAvoidActorsFunctor_dtor(Object* self)
{
    void* stored = (self->flags & 0x80000000) ? (void*)&self->value : self->value;
    if (stored)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->state = 0;
    }
    BSTArrayBase_dtor(&self->state);
}
}   // namespace f4m_141157f80

// @f4 0x141157fc0
// NiPointer<CombatTargetSelectorFixed>::operator=   nismartpointer.h:155
namespace f4m_141157fd0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_3(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141157fd0

// @f4 0x141158100
// FindPerchFunctor::operator()   combatbehaviorflight.cpp:669
namespace f4m_141158110 {
extern uint8_t DAT_142c49db8[];
void BSPointerHandleManagerInterface_GetSmartPointer_3(void*, void*);
unsigned char TESObjectREFR_IsPerch(void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

struct RefObj {
    virtual void vf0();
    virtual void vf1();
    uint8_t pad8[0x20];
    uint32_t refCount;
};

struct Functor {
    void* vtbl;
    void* owner;
};

struct FindPerchFunctor {
    uint8_t pad0[0x8];
    void* data;
    uint32_t capacity;
    uint32_t size;
    uint8_t alloc;
};

struct RefHolder {
    RefObj* ptr;
};

int FindPerchFunctor_op_call(FindPerchFunctor* thisPtr, uint32_t index, RefHolder* handle)
{
    RefHolder spref;
    spref.ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_3(handle, &spref);
    RefObj* sprefPtr = spref.ptr;
    if (sprefPtr != 0)
    {
        if (TESObjectREFR_IsPerch(sprefPtr) != 0)
        {
            Functor functor;
            functor.vtbl = &DAT_142c49db8[0];
            functor.owner = thisPtr;
            uint32_t newIndex = BSTArrayBase_AddUninitialized(&thisPtr->alloc, &functor, thisPtr->capacity, 8);
            if (newIndex != 0xffffffff)
            {
                uint32_t offsetIndex = newIndex;
                RefObj** dest = (RefObj**)thisPtr->data + offsetIndex;
                if (dest != 0)
                {
                    *dest = sprefPtr;
                    _InterlockedIncrement((long*)&sprefPtr->refCount);
                    sprefPtr = spref.ptr;
                    *dest = sprefPtr;
                }
            }
        }
        RefObj* ref = sprefPtr;
        RefObj* sub = (RefObj*)((uint8_t*)ref + 0x20);
        long oldCount = _InterlockedExchangeAdd((long*)((uint8_t*)sub + 8), -1);
        if (((oldCount - 1) & 0x3ff) == 0)
        {
            void** vt = *(void***)sub;
            ((void (__fastcall *)(RefObj*))vt[1])(sub);
        }
    }
    return 1;
}
}   // namespace f4m_141158110

// @f4 0x1411581b0
// AutoRegisterCombatObject<DiveBombPathController>::`scalar deleting destructor'
namespace f4m_1411581c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class DiveBombPathController;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<DiveBombPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<DiveBombPathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VDiveBombPathController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VDiveBombPathController@@@@)
template <>
class AutoRegisterCombatObject<DiveBombPathController> : public AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<DiveBombPathController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<DiveBombPathController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<DiveBombPathController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411581c0

// @f4 0x141158200
// AutoRegisterCreator<DiveBombPathController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141158210 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class DiveBombPathController;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<DiveBombPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<DiveBombPathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VDiveBombPathController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141158210

// @f4 0x141158250
// AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141158260 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class DiveBombPathController;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<DiveBombPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<DiveBombPathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141158260

// @f4 0x1411582a0
// BSTDerivedCreator<DiveBombPathController,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1411582b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class DiveBombPathController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<DiveBombPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<DiveBombPathController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<DiveBombPathController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<DiveBombPathController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411582b0

// @f4 0x1411582f0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >
namespace f4m_141158300 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class ActorState;

enum FLY_STATE : int;

struct OpEquals;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpEquals@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>* object, unsigned int flags)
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
}   // namespace f4m_141158300

// @f4 0x141158350
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorT
namespace f4m_141158360 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141158360

// @f4 0x1411583b0
// CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >::
namespace f4m_1411583c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class ActorState;

enum FLY_STATE : int;

struct OpEquals;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeCondition;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>* object);  // CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>'s vtable, .?AV?$CombatBehaviorTreeNodeCondition@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpEquals@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>* object, unsigned int flags)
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
}   // namespace f4m_1411583c0

// @f4 0x141158410
// CombatBehaviorTreeNodeObject1<CombatBehaviorLand,float>::`scalar deleting destructor'
namespace f4m_141158420 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorLand;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorLand@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float>* object, unsigned int flags)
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
}   // namespace f4m_141158420

// @f4 0x141158470
// CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby,float>::`scalar deleting destructor'
namespace f4m_141158480 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorLandNearby;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorLandNearby@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float>* object, unsigned int flags)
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
}   // namespace f4m_141158480

// @f4 0x1411584d0
// CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat,enum CombatBehaviorRepeat::FLAGS>::`scalar deleting destructor'
namespace f4m_1411584e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject1_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1411584e0

// @f4 0x141158530
// CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::`scalar deleting destructor'
namespace f4m_141158540 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class WeightedRandomChildSelector;

template <class T> class CombatBehaviorFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorFallbackSelector@VWeightedRandomChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>* object, unsigned int flags)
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
}   // namespace f4m_141158540

// @f4 0x141158590
// CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>::`scalar deleting destructor'
namespace f4m_1411585a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorDiveBomb;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorDiveBomb@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>* object, unsigned int flags)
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
}   // namespace f4m_1411585a0

// @f4 0x1411585f0
// CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>::`scalar deleting destructor'
namespace f4m_141158600 {
struct BehaviorNode;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatBehaviorTreeNode_dtor(BehaviorNode* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BehaviorNode* CombatBehaviorTreeNodeObject_scalar_deleting_destructor(BehaviorNode* object, uint32_t flags)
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
}   // namespace f4m_141158600

// @f4 0x141158650
// CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>::`scalar deleting destructor'
namespace f4m_141158660 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorGroundAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorGroundAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>* object, unsigned int flags)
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
}   // namespace f4m_141158660

// @f4 0x1411586b0
// CombatBehaviorTreeNodeObject<CombatBehaviorHover>::`scalar deleting destructor'
namespace f4m_1411586c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorHover;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorHover>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorHover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorHover>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorHover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorHover>* object, unsigned int flags)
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
}   // namespace f4m_1411586c0

// @f4 0x141158710
// CombatBehaviorTreeNodeObject<CombatBehaviorLand>::`scalar deleting destructor'
namespace f4m_141158720 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorLand;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorLand>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorLand>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorLand>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorLand@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorLand>* object, unsigned int flags)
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
}   // namespace f4m_141158720

// @f4 0x141158770
// CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>::`scalar deleting destructor'
namespace f4m_141158780 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorOrbit;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorOrbit@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>* object, unsigned int flags)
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
}   // namespace f4m_141158780

// @f4 0x1411587d0
// CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>::`scalar deleting destructor'
namespace f4m_1411587e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorOrbitDistant;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorOrbitDistant@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>* object, unsigned int flags)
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
}   // namespace f4m_1411587e0

// @f4 0x141158830
// CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>::`scalar deleting destructor'
namespace f4m_141158840 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPerchAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorPerchAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>* object, unsigned int flags)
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
}   // namespace f4m_141158840

// @f4 0x141158890
// CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>::`scalar deleting destructor'
namespace f4m_1411588a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorTakeoff;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorTakeoff@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>* object, unsigned int flags)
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
}   // namespace f4m_1411588a0

// @f4 0x1411588f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::`scalar deleting destructor'
namespace f4m_141158900 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class WeightedRandomChildSelector;

template <class T> class CombatBehaviorFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorFallbackSelector@VWeightedRandomChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>* object, unsigned int flags)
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
}   // namespace f4m_141158900

// @f4 0x141158950
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::`scalar deleting destructor'
namespace f4m_141158960 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorDiveBomb;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorDiveBomb@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>* object, unsigned int flags)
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
}   // namespace f4m_141158960

// @f4 0x1411589b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::`scalar deleting destructor'
namespace f4m_1411589c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFlyingAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlyingAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>* object, unsigned int flags)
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
}   // namespace f4m_1411589c0

// @f4 0x141158a10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::`scalar deleting destructor'
namespace f4m_141158a20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorGroundAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorGroundAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>* object, unsigned int flags)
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
}   // namespace f4m_141158a20

// @f4 0x141158a70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::`scalar deleting destructor'
namespace f4m_141158a80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorHover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorHover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>* object, unsigned int flags)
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
}   // namespace f4m_141158a80

// @f4 0x141158ad0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::`scalar deleting destructor'
namespace f4m_141158ae0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorLand;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorLand@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>* object, unsigned int flags)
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
}   // namespace f4m_141158ae0

// @f4 0x141158b30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::`scalar deleting destructor'
namespace f4m_141158b40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorLandNearby;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorLandNearby@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>* object, unsigned int flags)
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
}   // namespace f4m_141158b40

// @f4 0x141158b90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::`scalar deleting destructor'
namespace f4m_141158ba0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorOrbit;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorOrbit@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>* object, unsigned int flags)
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
}   // namespace f4m_141158ba0

// @f4 0x141158bf0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::`scalar deleting destructor'
namespace f4m_141158c00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorOrbitDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorOrbitDistant@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>* object, unsigned int flags)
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
}   // namespace f4m_141158c00

// @f4 0x141158c50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::`scalar deleting destructor'
namespace f4m_141158c60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPerchAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPerchAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>* object, unsigned int flags)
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
}   // namespace f4m_141158c60

// @f4 0x141158cb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::`scalar deleting destructor'
namespace f4m_141158cc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorTakeoff;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorTakeoff@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>* object, unsigned int flags)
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
}   // namespace f4m_141158cc0

// @f4 0x141158d10
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEqu
namespace f4m_141158d20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class ActorState;

enum FLY_STATE : int;

struct OpEquals;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpEquals@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>* object, unsigned int flags)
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
}   // namespace f4m_141158d20

// @f4 0x141158d70
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const> > >::`scalar deleting destructor'
namespace f4m_141158d80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_141158d80

// @f4 0x141158dd0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const> > >::`scalar deleting destructor'
namespace f4m_141158de0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class ActorState;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_141158de0

// @f4 0x141158e30
// CombatBehaviorDiveBomb::`scalar deleting destructor'
namespace f4m_141158e40 {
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

void* CombatBehaviorDiveBomb_scalar_deleting_destructor(void** self, uint32_t flags) {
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
}   // namespace f4m_141158e40

// @f4 0x141158ea0
// CombatBehaviorFlyingAttack::`scalar deleting destructor'
namespace f4m_141158eb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFlyingAttack_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m0 != 0)
    {
        Object4* value3 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value3->vf1();
        }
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
}   // namespace f4m_141158eb0

// @f4 0x141158f40
// CombatBehaviorGroundAttack::`scalar deleting destructor'
namespace f4m_141158f50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int CombatBehaviorTrackedFlightAction_uiActiveCount;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorGroundAttack_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
    --CombatBehaviorTrackedFlightAction_uiActiveCount;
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
}   // namespace f4m_141158f50

// @f4 0x141158fd0
// CombatBehaviorHover::`scalar deleting destructor'
namespace f4m_141158fe0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int CombatBehaviorTrackedFlightAction_uiActiveCount_2;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorHover_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
    --CombatBehaviorTrackedFlightAction_uiActiveCount_2;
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
}   // namespace f4m_141158fe0

// @f4 0x141159060
// CombatBehaviorLand::`scalar deleting destructor'
namespace f4m_141159070 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int CombatBehaviorTrackedFlightAction_uiActiveCount_3;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorLand_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
    --CombatBehaviorTrackedFlightAction_uiActiveCount_3;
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
}   // namespace f4m_141159070

// @f4 0x1411590f0
// CombatBehaviorLandNearby::`scalar deleting destructor'
namespace f4m_141159100 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int CombatBehaviorTrackedFlightAction_uiActiveCount_3;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorLandNearby_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
    --CombatBehaviorTrackedFlightAction_uiActiveCount_3;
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
}   // namespace f4m_141159100

// @f4 0x141159180
// CombatBehaviorOrbit::`scalar deleting destructor'
namespace f4m_141159190 {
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

void* CombatBehaviorOrbit_scalar_deleting_destructor(void** self, uint32_t flags) {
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
}   // namespace f4m_141159190

// @f4 0x1411591f0
// CombatBehaviorOrbitDistant::`scalar deleting destructor'
namespace f4m_141159200 {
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

void* CombatBehaviorOrbitDistant_scalar_deleting_destructor(void** self, uint32_t flags) {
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
}   // namespace f4m_141159200

// @f4 0x141159260
// CombatBehaviorPerchAttack::`scalar deleting destructor'
namespace f4m_141159270 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorPerchAttack_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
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
}   // namespace f4m_141159270

// @f4 0x1411592f0
// DiveBombPathController::`scalar deleting destructor'
namespace f4m_141159300 {
// A reference-counted engine object: virtual table at +0x00, count at +0x08.
// src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;  // +0x08
};

// A pointer that holds one reference to its object.  src: RTTI (NiPointer)
struct NiPointer {
    NiRefObject* object;  // +0x00
};

// The combat path controller this destructor belongs to.  src: RTTI (DiveBombPathController)
struct DiveBombPathController : NiRefObject {
    NiPointer member;  // +0x10
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* block, int32_t mode);
extern "C" void CombatObjectBase_dtor(NiRefObject* object);

// Releases the controller's member, runs the base destructor and, when asked,
// returns the block to the engine heap.  src: RTTI (DiveBombPathController vtable)
void* ScalarDeletingDestructor(DiveBombPathController* self, unsigned int flags)
{
    NiRefObject* object = self->member.object;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis();
    CombatObjectBase_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141159300

// @f4 0x141159360
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_141159370 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class WeightedRandomChildSelector;

template <class T> class CombatBehaviorFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141159370

// @f4 0x141159390
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411593a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorDiveBomb;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411593a0

// @f4 0x1411593c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411593d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFlyingAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411593d0

// @f4 0x1411593f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141159400 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorGroundAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141159400

// @f4 0x141159420
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141159430 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorHover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141159430

// @f4 0x141159450
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141159460 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorLand;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141159460

// @f4 0x141159480
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141159490 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorLandNearby;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141159490

// @f4 0x1411594b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411594c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorOrbit;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411594c0

// @f4 0x1411594e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411594f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorOrbitDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411594f0

// @f4 0x141159510
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141159520 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPerchAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141159520

// @f4 0x141159540
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141159550 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorTakeoff;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141159550

// @f4 0x141159570
// NiPointer<CombatTargetSelectorFixed>::Acquire   nismartpointer.h:72
namespace f4m_141159580 {
extern "C" long _InterlockedIncrement(long* addend);

struct Counted
{
    uint8_t unknown000[8];
    long unknown008;
};

Counted* NiPointer_Acquire(void* context, Counted* object)
{
    if (object != NULL)
        _InterlockedIncrement(&object->unknown008);
    return object;
}
}   // namespace f4m_141159580

// @f4 0x141159650
// BSTArray<Actor *,BSTSmallArrayHeapAllocator<1024> >::AddUninitialized   bstarray.inl:731
namespace f4m_141159660 {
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
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_141159660

// @f4 0x141159690
// BSTArray<BSPathingGoal,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1411596a0 {
struct BSPathingGoal;  // BSPathingGoal
class ScrapHeap;

// BSTArray<BSPathingGoal, BSScrapArrayAllocator>
struct BSPathingGoalArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingGoalArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(BSPathingGoal) */);
}
}   // namespace f4m_1411596a0

// @f4 0x1411596d0
// BSTArray<Actor *,BSTSmallArrayHeapAllocator<1024> >::Clear   bstarray.inl:1188
namespace f4m_1411596e0 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

struct FUN_140516970_Struct {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x3F8];
    uint32_t unk408;
};

extern "C" void BSTArray_Clear(FUN_140516970_Struct* self, uint8_t flag)
{
    void* ptr;
    if ((self->flags & 0x80000000U) != 0) {
        ptr = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        ptr = self->data;
    }
    if (ptr != nullptr) {
        if (flag != 0) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        }
        self->unk408 = 0;
    }
}
}   // namespace f4m_1411596e0

// @f4 0x141159710
// BSTArray<BSPathingGoal,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141159720 {
void BSPathingLocation_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_2(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = *(int64_t *)(argument1 + 8) + 0x10;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        BSPathingLocation_dtor((uint64_t)(value1));
        value1 = value1 + 0x50;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_141159720

// @f4 0x141159780
// BSTDerivedCreator<DiveBombPathController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_141159790 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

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

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathController : public CombatObjectBase {
public:
    CombatPathController() {}
    virtual ~CombatPathController();

    NiPointer<void> path;
};

// Steers a flying actor into a dive.  src: RTTI (vtable name); layout src: reasoned
class DiveBombPathController : public CombatPathController {
public:
    DiveBombPathController()
    {
    }
    ~DiveBombPathController();

    Counter state;
};

// Allocates and constructs a new DiveBombPathController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<DiveBombPathController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x20, 0, false);  // sizeof(DiveBombPathController)
    return memory ? new (memory) DiveBombPathController : 0;
}
}   // namespace f4m_141159790

// @f4 0x1411597f0
// BSTDerivedCreator<DiveBombPathController,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141159800 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141159800
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141159810
// BSTArray<Actor *,BSTSmallArrayHeapAllocator<1024> >::DestructItems   bstarray.inl:1452
namespace f4m_141159820 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141159820

// @f4 0x141159820
// BSTArray<BSPathingGoal,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141159830 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

struct PathLocation;
extern void BSPathingLocation_dtor(PathLocation* location);

struct PathLocation {
    float position[3];
    unsigned char locationData[36];
    ~PathLocation() { BSPathingLocation_dtor(this); }
};

class BSPathingGoal {
    unsigned char goalData[16];
    PathLocation location;
    unsigned char remainingData[16];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x141159830
void BSTArray<BSPathingGoal, BSScrapArrayAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSPathingGoal* first = static_cast<BSPathingGoal*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~BSPathingGoal();
}
}   // namespace f4m_141159830

// @f4 0x141159870
// CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::Enter   combatbehaviorflowcontrol.inl:79
namespace f4m_141159880 {
// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;     // 0x00
    unsigned int uiBufferSize;  // 0x08
    unsigned int uiSize;        // 0x0c
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x110];                 // 0x010 - stack frame array
    unsigned int uiStackPosition;       // 0x120
    char pad124[0x14];                  // 0x124
    void* pCurrentNode;                 // 0x138
};

// src: PDB 1.10.155
struct WeightedRandomChildSelector
{
    char pad0[4];
};

// src: PDB 1.10.155
struct CombatBehaviorFallbackSelector
{
    char pad0[4];                          // 0x00
    WeightedRandomChildSelector selector;  // 0x04
    unsigned int uiCurrentChild;           // 0x08
};

// The current combat behavior thread.  // src: PDB 1.10.155
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// WeightedRandomChildSelector::SelectChild (src: PDB 1.10.155)
extern "C" int __fastcall WeightedRandomChildSelector_SelectChild(void* selector, void* currentNode, unsigned int index);

// CombatBehaviorThread::SetFailed (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_SetFailed(CombatBehaviorThread* thread, bool failed);

// CombatBehaviorThread::Ascend (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// CombatBehaviorThread::Descend (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_Descend(CombatBehaviorThread* thread, int childIndex);

// CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::Enter  // src: PDB 1.10.155
void __fastcall CombatBehaviorFallbackSelector_Enter(CombatBehaviorFallbackSelector* thisptr)
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    void* currentNode = thread->pCurrentNode;
    unsigned int child = WeightedRandomChildSelector_SelectChild(&thisptr->selector, currentNode, thisptr->uiCurrentChild);
    thisptr->uiCurrentChild = child;

    if (child != -1)
    {
        CombatBehaviorThread_Descend(CombatBehaviorController_pCurrentThread, child);
    }
    else
    {
        CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace f4m_141159880

// @f4 0x1411598f0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >   combatbehaviortreenode.inl:214
namespace f4m_141159900 {
extern "C" void* CombatBehaviorController_GetCurrentAttacker(void* self);
extern "C" void CombatBehaviorThread_Descend(void* self, int flag);
extern "C" void CombatBehaviorThread_Ascend(void* self);

struct Cls_141159900 {
    uint8_t unk00[0x28];
    int (__fastcall* unk28)(void*);
    uint8_t unk30[8];
    uint8_t unk38;
};

struct Cls_141159900_arg {
    uint8_t unk00[0x148];
    int unk148;
};

extern "C" void CombatBehaviorTreeConditionalNode_Enter(Cls_141159900* self, Cls_141159900_arg* arg)
{
    void* rax = CombatBehaviorController_GetCurrentAttacker(self);
    void* rcx;
    if (rax != nullptr) {
        rcx = reinterpret_cast<uint8_t*>(rax) + 0x128;
    } else {
        rcx = nullptr;
    }
    int result = self->unk28(rcx);
    if (result == *reinterpret_cast<int*>(self->unk30)) {
        CombatBehaviorThread_Descend(arg, 0);
        return;
    }
    if (self->unk38 != 0) {
        arg->unk148 = 1;
    }
    CombatBehaviorThread_Ascend(arg);
}
}   // namespace f4m_141159900

// @f4 0x141159960
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorT   combatbehaviortreenode.inl:214
namespace f4m_141159970 {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_op_convert(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* self);
extern "C" void CombatBehaviorThread_Descend(void* self, int flag);
extern "C" void CombatBehaviorThread_Ascend(void* self);

struct Cls_141159970 {
    uint8_t unk00[0x28];
    bool (*unk28)(void*, void*);
    uint8_t unk30[8];
    uint8_t unk38;
};

extern "C" void CombatBehaviorTreeConditionalNode_Enter_2(Cls_141159970* self, void* arg)
{
    void* rbx = CombatBehaviorTree_CombatBehaviorTarget_op_convert(&self->unk30[1]);
    void* rax = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(&self->unk30[0]);
    if (!self->unk28(rax, rbx)) {
        CombatBehaviorThread_Descend(arg, 0);
        return;
    }
    if (self->unk38 != 0) {
        *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(arg) + 0x148) = 1;
    }
    CombatBehaviorThread_Ascend(arg);
}
}   // namespace f4m_141159970

// @f4 0x1411599e0
// CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >::   combatbehaviortreenode.inl:155
namespace f4m_1411599f0 {
struct CombatTarget {
    void CombatBehaviorThread_Ascend();

    uint8_t unk00[0x148];
    uint32_t dirty;
};

struct CombatGroup {
    uint8_t unk00[0x128];
    uint8_t members[8];
};

struct CombatWatcher {
    CombatGroup* CombatBehaviorController_GetCurrentAttacker();
    void CombatBehaviorTreeNodeCondition_Enter(CombatTarget* target);

    uint8_t unk00[0x28];
    int32_t (*getState)(void* members);
    int32_t lastState;
};

// Marks the target dirty when the group state changed, then updates it.
void CombatWatcher::CombatBehaviorTreeNodeCondition_Enter(CombatTarget* target) {
    CombatGroup* group = CombatBehaviorController_GetCurrentAttacker();
    if (getState(group ? group->members : 0) != lastState) {
        target->dirty = 1;
    }
    target->CombatBehaviorThread_Ascend();
}
}   // namespace f4m_1411599f0

// @f4 0x141159a30
// CombatBehaviorTreeNodeObject1<CombatBehaviorLand,float>::Enter   combatbehaviortreenode.inl:107
namespace f4m_141159a40 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorLand_Enter(void* self);
extern "C" uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount_3;

struct BSSimpleList_141159a40 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct Target_141159a40 {
    uint8_t unk00[0x28];
    float unk28;
};

struct Entry_141159a40 {
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
};

extern "C" void CombatBehaviorTreeNodeObject1_Enter(Target_141159a40* self, BSSimpleList_141159a40* list)
{
    uint32_t newOffset = list->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(list, newOffset);
    uint32_t oldOffset = list->unk0c;
    list->unk0c = newOffset;
    Entry_141159a40* entry = (Entry_141159a40*)((uint8_t*)list->unk00 + oldOffset);
    if (entry != nullptr) {
        float value = self->unk28;
        ++CombatBehaviorTrackedFlightAction_uiActiveCount_3;
        entry->unk00 = 0;
        entry->unk08 = 0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        entry->unk10 = value;
    }
    void* tail = (uint8_t*)list->unk00 + list->unk120;
    CombatBehaviorLand_Enter(tail);
}
}   // namespace f4m_141159a40

// @f4 0x141159aa0
// CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby,float>::Enter   combatbehaviortreenode.inl:107
namespace f4m_141159ab0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorLandNearby_Enter(void* self);
extern "C" uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount_3;

struct BSSimpleList_141159a40 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct Target_141159a40 {
    uint8_t unk00[0x28];
    float unk28;
};

struct Entry_141159a40 {
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
};

extern "C" void CombatBehaviorTreeNodeObject1_Enter_2(Target_141159a40* self, BSSimpleList_141159a40* list)
{
    uint32_t newOffset = list->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(list, newOffset);
    uint32_t oldOffset = list->unk0c;
    list->unk0c = newOffset;
    Entry_141159a40* entry = (Entry_141159a40*)((uint8_t*)list->unk00 + oldOffset);
    if (entry != nullptr) {
        float value = self->unk28;
        ++CombatBehaviorTrackedFlightAction_uiActiveCount_3;
        entry->unk00 = 0;
        entry->unk08 = 0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        entry->unk10 = value;
    }
    void* tail = (uint8_t*)list->unk00 + list->unk120;
    CombatBehaviorLandNearby_Enter(tail);
}
}   // namespace f4m_141159ab0

// @f4 0x141159b10
// CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat,enum CombatBehaviorRepeat::FLAGS>::Enter   combatbehaviortreenode.inl:107
namespace f4m_141159b20 {
extern __declspec(thread) uint32_t CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
extern void CombatBehaviorThread_Descend(uint64_t, uint64_t);

void CombatBehaviorTreeNodeObject1_Enter_3(int64_t argument1,int64_t *argument2)
{
  uint32_t value1;
  uint32_t *value2;
  int value3;

  value3 = *(int *)((int64_t)argument2 + 0xc) + 0x10;
  CombatBehaviorStack_CheckBuffer((uint64_t)(argument2), (uint32_t)(value3));
  value1 = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(int *)((int64_t)argument2 + 0xc) = value3;
  value2 = (uint32_t *)((uint64_t)value1 + *argument2);
  if (value2 != (uint32_t *)0x0) {
    *value2 = *(uint32_t *)(argument1 + 0x28);
    value2[1] = 0x3a83126f;
    value2[2] = 0xff7fffff;
    value2[3] = 0xff7fffff;
  }
  CombatBehaviorThread_Descend((uint64_t)(*(uint64_t *)
                 &CombatBehaviorController_pCurrentThread), (uint64_t)(0));
  return;
}
}   // namespace f4m_141159b20

// @f4 0x141159b90
// CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::Enter   combatbehaviortreenode.inl:95
namespace f4m_141159ba0 {
extern "C" {
void CombatBehaviorStack_CheckBuffer(void* buffer, uint32_t byteCount);
void CombatBehaviorFallbackSelector_Enter(void* record);
}

// A growable work buffer with a write cursor and a cached secondary index.
struct WorkBuffer {
    void* data;        // 0x000
    uint32_t reserved; // 0x008
    uint32_t count;    // 0x00c
    uint64_t unk010;  // 0x010
    uint64_t unk018;  // 0x018
    uint64_t unk020;  // 0x020
    uint64_t unk028;  // 0x028
    uint64_t unk030;  // 0x030
    uint64_t unk038;  // 0x038
    uint64_t unk040;  // 0x040
    uint64_t unk048;  // 0x048
    uint64_t unk050;  // 0x050
    uint64_t unk058;  // 0x058
    uint64_t unk060;  // 0x060
    uint64_t unk068;  // 0x068
    uint64_t unk070;  // 0x070
    uint64_t unk078;  // 0x078
    uint64_t unk080;  // 0x080
    uint64_t unk088;  // 0x088
    uint64_t unk090;  // 0x090
    uint64_t unk098;  // 0x098
    uint64_t unk0A0;  // 0x0a0
    uint64_t unk0A8;  // 0x0a8
    uint64_t unk0B0;  // 0x0b0
    uint64_t unk0B8;  // 0x0b8
    uint64_t unk0C0;  // 0x0c0
    uint64_t unk0C8;  // 0x0c8
    uint64_t unk0D0;  // 0x0d0
    uint64_t unk0D8;  // 0x0d8
    uint64_t unk0E0;  // 0x0e0
    uint64_t unk0E8;  // 0x0e8
    uint64_t unk0F0;  // 0x0f0
    uint64_t unk0F8;  // 0x0f8
    uint64_t unk100;  // 0x100
    uint64_t unk108;  // 0x108
    uint64_t unk110;  // 0x110
    uint64_t unk118;  // 0x118
    uint32_t tailIndex; // 0x120
};

// Reserves a 12-byte record, initializes it, then hands the secondary record to the next stage.
void CombatBehaviorTreeNodeObject_Enter(void* self, WorkBuffer* buffer)
{
    const uint32_t newCount = buffer->count + 0xC;
    CombatBehaviorStack_CheckBuffer(buffer, newCount);

    const uint32_t oldCount = buffer->count;
    buffer->count = newCount;

    void* record = reinterpret_cast<char*>(buffer->data) + oldCount;
    if (record) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(record) + 4) = 0;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(record) + 8) = 0xFFFFFFFFu;
    }

    void* tail = reinterpret_cast<char*>(buffer->data) + buffer->tailIndex;
    CombatBehaviorFallbackSelector_Enter(tail);
}
}   // namespace f4m_141159ba0

// @f4 0x141159be0
// CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141159bf0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorDiveBomb_Enter(void* self);

struct Target_140885b10 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_2(void* unused_rcx, Target_140885b10* self)
{
    uint32_t newSize = self->size + 8;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* slot = self->data + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = self->data + self->unk120;
    CombatBehaviorDiveBomb_Enter(tail);
}
}   // namespace f4m_141159bf0

// @f4 0x141159c30
// CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141159c40 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A point in 3D space.  src: modding community (Buffout 4 PDB)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The zero point.  src: reasoned (.data, copied into new behaviors)
extern NiPoint3 NiPoint3_ZERO;

// A behavior that attacks while flying.  src: RTTI (name); layout src: reasoned (0x30 bytes)
class CombatBehaviorFlyingAttack {
public:
    CombatBehaviorFlyingAttack() : first(0), second(0), third(0), targetPoint(NiPoint3_ZERO), startTime(-FLT_MAX), endTime(-FLT_MAX) {}

    // The behavior's Enter (the PDB has no name at this address).  src: reasoned
    void CombatBehaviorFlyingAttack_Enter();
    void Enter() { CombatBehaviorFlyingAttack_Enter(); }

    void* first;  // src: reasoned (three pointers, cleared)
    void* second;
    void* third;
    NiPoint3 targetPoint;  // src: reasoned (starts at the zero point)
    float startTime;  // src: reasoned (-FLT_MAX: never)
    float endTime;
    uint32_t unset2c;  // src: reasoned (not set by the constructor)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorFlyingAttack))) CombatBehaviorFlyingAttack;
    thread->GetObject<CombatBehaviorFlyingAttack>()->Enter();
}
}   // namespace f4m_141159c40

// @f4 0x141159cc0
// CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141159cd0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// How many ground attack behaviors exist.  src: reasoned (counted up by the constructor)
extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount;

// A behavior that attacks from the ground.  src: RTTI (name); layout src: reasoned
// Counts the objects of a behavior type.  src: reasoned (the count goes up before the fields are set)
struct CombatBehaviorGroundAttackCounter {
    CombatBehaviorGroundAttackCounter() { ++CombatBehaviorTrackedFlightAction_uiActiveCount; }
};

class CombatBehaviorGroundAttack : public CombatBehaviorGroundAttackCounter {
public:
    CombatBehaviorGroundAttack() : time1(-FLT_MAX), time2(-FLT_MAX) {}

    // CombatBehaviorGroundAttack::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorGroundAttack_Enter();
    void Enter() { CombatBehaviorGroundAttack_Enter(); }

    CombatPointer first;
    CombatPointer second;
    float time1;
    float time2;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorGroundAttack))) CombatBehaviorGroundAttack;
    thread->GetObject<CombatBehaviorGroundAttack>()->Enter();
}
}   // namespace f4m_141159cd0

// @f4 0x141159d20
// CombatBehaviorTreeNodeObject<CombatBehaviorHover>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141159d30 {
extern int CombatBehaviorTrackedFlightAction_uiActiveCount_2;           // CombatBehaviorHover instance counter

struct CombatBehaviorStack {
    void CheckBuffer(unsigned int uiSize) throw();

    char* pData;                // 0x00
    uint32_t pad08;
    uint32_t uiTop;             // 0x0c
};

class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;  // 0x00
    char pad10[0x120 - 0x10];
    uint32_t uiStackPosition;   // 0x120
};

struct CombatBehaviorCounted {
    CombatBehaviorCounted() throw() { ++CombatBehaviorTrackedFlightAction_uiActiveCount_2; }
};

struct AITimer
{
    AITimer() throw() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    float fStartTime;
    float fTargetTime;
};

struct ZeroPtr_141159d30 { ZeroPtr_141159d30() throw() : p(0) {} void* p; };

class CombatBehaviorHover : public CombatBehaviorCounted {
public:
    void Enter() throw();

    ZeroPtr_141159d30 pA;
    ZeroPtr_141159d30 pB;
    AITimer TimerA;
    AITimer TimerB;
};

class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Slot1();
};

template <class Node>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNode {
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x141159d30
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorHover>::Enter(CombatBehaviorThread* apThread) const
{
    uint32_t top = apThread->Stack.uiTop + sizeof(CombatBehaviorHover);
    apThread->Stack.CheckBuffer(top);
    uint32_t offset = apThread->Stack.uiTop;
    apThread->Stack.uiTop = top;
    new (apThread->Stack.pData + offset) CombatBehaviorHover();
    ((CombatBehaviorHover*)(apThread->Stack.pData + apThread->uiStackPosition))->Enter();
}

template class CombatBehaviorTreeNodeObject<CombatBehaviorHover>;
}   // namespace f4m_141159d30

// @f4 0x141159d90
// CombatBehaviorTreeNodeObject<CombatBehaviorLand>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141159da0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorLand_Enter(void* self);
extern "C" int CombatBehaviorTrackedFlightAction_uiActiveCount_3;

struct Cls_141159da0 {
    void* data;
    uint8_t unk08[0x4];
    uint32_t count;
    uint8_t unk10[0x110];
    uint32_t f120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_3(Cls_141159da0* self, Cls_141159da0* other)
{
    uint32_t ebx = other->count + 0x18;
    CombatBehaviorStack_CheckBuffer(other, ebx);
    uint32_t ecx = other->count;
    other->count = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(other->data) + ecx;
    if (rcx != nullptr) {
        ++CombatBehaviorTrackedFlightAction_uiActiveCount_3;
        *reinterpret_cast<uint32_t*>(rcx + 0x10) = 0x7f7fffff;
        *reinterpret_cast<uint64_t*>(rcx) = 0;
        *reinterpret_cast<uint64_t*>(rcx + 8) = 0;
    }
    uint32_t ecx2 = other->f120;
    uint8_t* rcx2 = static_cast<uint8_t*>(other->data) + ecx2;
    CombatBehaviorLand_Enter(rcx2);
}
}   // namespace f4m_141159da0

// @f4 0x141159df0
// CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141159e00 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorOrbit_Enter(void* self);

struct FUN_141101fe0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_4(FUN_141101fe0_Struct* self, FUN_141101fe0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset;
    CombatBehaviorOrbit_Enter(target);
}
}   // namespace f4m_141159e00

// @f4 0x141159e50
// CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141159e60 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorOrbitDistant_Enter(void* self);

struct Target_140885b10 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_5(void* unused_rcx, Target_140885b10* self)
{
    uint32_t newSize = self->size + 8;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* slot = self->data + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = self->data + self->unk120;
    CombatBehaviorOrbitDistant_Enter(tail);
}
}   // namespace f4m_141159e60

// @f4 0x141159ea0
// CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141159eb0 {
// Grows the buffer to the requested size.  src: traced callee
extern "C" void CombatBehaviorStack_CheckBuffer(void* buffer, uint32_t size);

// Initialises the sub-object at the end of the data.  src: traced callee
extern "C" void CombatBehaviorPerchAttack_Enter(void* subObject);

// The 0x20-byte element appended to the buffer.  src: reasoned name
struct FloatQuad {
    uint64_t word0;  // 0x00
    uint64_t word8;  // 0x08
    float min10;     // 0x10
    float min14;     // 0x14
    float min18;     // 0x18
    float min1c;     // 0x1c
};

// The growable buffer: the data block at 0 and the size at 0x0c, with a
// sub-object offset at 0x120.  src: reasoned name
struct FloatBuffer {
    void* data;             // 0x000
    uint8_t pad08[0x04];    // 0x008
    uint32_t size;          // 0x00c
    uint8_t pad10[0x110];   // 0x010
    uint32_t subOffset;     // 0x120
};

// Appends a default element and returns the sub-object behind the data.
// src: reasoned name
void FloatBuffer_Append(void* unused, FloatBuffer* buffer)
{
    uint32_t newSize = buffer->size;
    newSize += 0x20;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t offset = buffer->size;
    buffer->size = newSize;

    FloatQuad* element = (FloatQuad*)((char*)buffer->data + offset);
    if (element != NULL) {
        element->min10 = -3.402823466e38f;
        element->min14 = -3.402823466e38f;
        uint64_t& word0 = element->word0;
        word0 = 0;
        element->min18 = -3.402823466e38f;
        element->min1c = -3.402823466e38f;
        element->word8 = 0;
    }

    CombatBehaviorPerchAttack_Enter((char*)buffer->data + buffer->subOffset);
}
}   // namespace f4m_141159eb0

// @f4 0x141159f10
// CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141159f20 {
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
class CombatBehaviorTakeoff {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorTakeoff::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorTakeoff_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorTakeoff::Context>();
    thread->GetObject<CombatBehaviorTakeoff>()->CombatBehaviorTakeoff_Enter();
}
}   // namespace f4m_141159f20

// @f4 0x141159f50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_141159f60 {
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>,
// virtual slot 3 (RTTI). Subtracts 0xC from the int at offset 0xC of its argument.
struct BehaviorNodeState
{
	int unk00;
	int unk04;
	int unk08;
	int unk0C;
};

class CombatBehaviorTreeNodeObjectBase
{
public:
	void CombatBehaviorTreeNodeObjectBase_Exit(BehaviorNodeState* state);
};

void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit(BehaviorNodeState* state)
{
	state->unk0C += -12;
}
}   // namespace f4m_141159f60

// @f4 0x141159f60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141159f70 {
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
void CombatBehaviorTreeNodeObjectBase_Exit_2(void* owner, PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_141159f70

// @f4 0x141159fa0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141159fb0 {
extern void CombatBehaviorStack_Deallocate_8(void* value);

void CombatBehaviorTreeNodeObjectBase_Exit_3(void*, void* value)
{
    CombatBehaviorStack_Deallocate_8(value);
}
}   // namespace f4m_141159fb0

// @f4 0x141159fb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141159fc0 {
extern int32_t CombatBehaviorTrackedFlightAction_uiActiveCount;

struct RefObject {
    virtual void Dummy0();
    virtual void DeleteThis();
    long refCount;

    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }
};

struct StackEntry {
    RefObject* first;
    RefObject* second;
    uint64_t extra;
};

struct BehaviorStack {
    uint8_t* data;
    uint32_t capacity;
    uint32_t offset;
};

void CombatBehaviorTreeNodeObjectBase_Exit_4(void* self, BehaviorStack* stack) {
    uint32_t newOffset = stack->offset - sizeof(StackEntry);
    StackEntry* entry = reinterpret_cast<StackEntry*>(stack->data + newOffset);
    if (entry->second) {
        entry->second->DecRef();
    }
    if (entry->first) {
        entry->first->DecRef();
    }
    --CombatBehaviorTrackedFlightAction_uiActiveCount;
    stack->offset -= sizeof(StackEntry);
}
}   // namespace f4m_141159fc0

// @f4 0x14115a010
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14115a020 {
struct Counted {
    virtual void Unk00();
    virtual void Destroy();
    uint32_t refCount;
};

struct Element {
    Counted* first;   // 00
    Counted* second;  // 08
    void* unk10;
    void* unk18;
};

struct Stack {
    uint8_t* data;     // 00
    uint32_t unk08;
    uint32_t used;     // 0c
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
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    uint32_t offset;   // 120
};

extern int32_t CombatBehaviorTrackedFlightAction_uiActiveCount_2;
void CombatBehaviorHover_Exit(void* item) throw();

void CombatBehaviorTreeNodeObjectBase_Exit_5(void* unused, Stack* stack)
{
    CombatBehaviorHover_Exit(stack->data + stack->offset);
    Element* e = (Element*)(stack->data + (stack->used - 0x20));
    Counted* second = e->second;
    if (second) {
        uint32_t remaining = _InterlockedDecrement((long*)&second->refCount);
        if (remaining == 0)
            second->Destroy();
    }
    Counted* first = e->first;
    if (first) {
        uint32_t remaining = _InterlockedDecrement((long*)&first->refCount);
        if (remaining == 0)
            first->Destroy();
    }
    --CombatBehaviorTrackedFlightAction_uiActiveCount_2;
    stack->used -= 0x20;
}
}   // namespace f4m_14115a020

// @f4 0x14115a080
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14115a090 {
extern int32_t CombatBehaviorTrackedFlightAction_uiActiveCount_3;

struct RefObject {
    virtual void Dummy0();
    virtual void DeleteThis();
    long refCount;

    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }
};

struct StackEntry {
    RefObject* first;
    RefObject* second;
    uint64_t extra;
};

struct BehaviorStack {
    uint8_t* data;
    uint32_t capacity;
    uint32_t offset;
};

void CombatBehaviorTreeNodeObjectBase_Exit_6(void* self, BehaviorStack* stack) {
    uint32_t newOffset = stack->offset - sizeof(StackEntry);
    StackEntry* entry = reinterpret_cast<StackEntry*>(stack->data + newOffset);
    if (entry->second) {
        entry->second->DecRef();
    }
    if (entry->first) {
        entry->first->DecRef();
    }
    --CombatBehaviorTrackedFlightAction_uiActiveCount_3;
    stack->offset -= sizeof(StackEntry);
}
}   // namespace f4m_14115a090

// @f4 0x14115a0e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14115a0f0 {
extern int32_t CombatBehaviorTrackedFlightAction_uiActiveCount_3;

struct RefObject {
    virtual void Dummy0();
    virtual void DeleteThis();
    long refCount;

    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }
};

struct StackEntry {
    RefObject* first;
    RefObject* second;
    uint64_t extra;
};

struct BehaviorStack {
    uint8_t* data;
    uint32_t capacity;
    uint32_t offset;
};

void CombatBehaviorTreeNodeObjectBase_Exit_7(void* self, BehaviorStack* stack) {
    uint32_t newOffset = stack->offset - sizeof(StackEntry);
    StackEntry* entry = reinterpret_cast<StackEntry*>(stack->data + newOffset);
    if (entry->second) {
        entry->second->DecRef();
    }
    if (entry->first) {
        entry->first->DecRef();
    }
    --CombatBehaviorTrackedFlightAction_uiActiveCount_3;
    stack->offset -= sizeof(StackEntry);
}
}   // namespace f4m_14115a0f0

// @f4 0x14115a140
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14115a150 {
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
void CombatBehaviorTreeNodeObjectBase_Exit_8(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_14115a150

// @f4 0x14115a180
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14115a190 {
// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>, virtual function slot 3

// Reference-counted object; DeleteThis is the second virtual function.
class NiRefObject
{
public:
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long m_uiRefCount;   // +0x8
};

// Growth stack: byte offsets into one shared allocation.
struct BehaviorStack
{
    char*        m_data;    // +0x0
    int          m_reserved;// +0x8
    unsigned int m_size;    // +0xc
};

// Drops the reference-counted object held in the top stack slot, then pops the slot.
void CombatBehaviorTreeNodeObjectBase_Exit_9(void* self, BehaviorStack& stack)
{
    NiRefObject** slot = reinterpret_cast<NiRefObject**>(
        stack.m_data + (stack.m_size - 8));
    if (*slot)
    {
        NiRefObject* obj = *slot;
        if (_InterlockedDecrement(&obj->m_uiRefCount) == 0)
            obj->DeleteThis();
    }
    stack.m_size -= 8;
}
}   // namespace f4m_14115a190

// @f4 0x14115a1c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14115a1d0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    long DecRefCount()
    {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0)
            DeleteThis();
        return remaining;
    }
};

template <class T>
struct NiPointer {
    T* ptr;
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

struct CombatBehaviorPerchAttack {
    NiPointer<NiRefObject> destination;
    NiPointer<NiRefObject> approach;
    unsigned char state[16];

};

struct CombatBehaviorThread {
    char* stack;
    unsigned capacity;
    unsigned size;
    unsigned char stackState[0x110];
    unsigned frameOffset;
};

extern void CombatBehaviorPerchAttack_Exit(CombatBehaviorPerchAttack*);

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

template<class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14115a1d0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorPerchAttack_Exit(reinterpret_cast<CombatBehaviorPerchAttack*>(apThread->stack + apThread->frameOffset));
    const unsigned size = sizeof(CombatBehaviorPerchAttack);
    CombatBehaviorPerchAttack* frame = reinterpret_cast<CombatBehaviorPerchAttack*>(apThread->stack + (apThread->size - size));
    frame->~CombatBehaviorPerchAttack();
    apThread->size -= size;
}
}   // namespace f4m_14115a1d0

// @f4 0x14115a230
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14115a240 {
class CombatBehaviorTakeoff;

// Value stack used by the combat behavior tree: a base pointer and a byte
// offset into it. Only the offset field is touched here.
struct CombatBehaviorTreeValueStack {
    void* unk00;
    int unk08;
    int unk0C;
};

template <typename T>
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_10(CombatBehaviorTreeValueStack* stack);
};

// Removes this node's four-byte result from the value stack.
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::CombatBehaviorTreeNodeObjectBase_Exit_10(CombatBehaviorTreeValueStack* stack)
{
    stack->unk0C -= 4;
}
}   // namespace f4m_14115a240

// @f4 0x14115a240
// BSTArray<NiPoint3,BSScrapArrayAllocator>::GetAt   bstarray.inl:481
namespace f4m_14115a250 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint32_t* GetDwordArrayEntryAt8StrideC(const uint32_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_14115a250

// @f4 0x14115a250
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >   combatbehaviortreenode.h:231
namespace f4m_14115a260 {
extern int DAT_145ad9870;
extern unsigned char DAT_145ad9868[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145ad9870 & 1) == 0)
    {
        DAT_145ad9870 = DAT_145ad9870 | 1;
        BSFixedString_ctor(DAT_145ad9868, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad9868;
}
}   // namespace f4m_14115a260

// @f4 0x14115a2b0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorT   combatbehaviortreenode.h:231
namespace f4m_14115a2c0 {
extern int DAT_145ad9860;
extern unsigned char DAT_145ad9858[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeConditionalNode_GetClassType_2()
{
    if ((DAT_145ad9860 & 1) == 0)
    {
        DAT_145ad9860 = DAT_145ad9860 | 1;
        BSFixedString_ctor(DAT_145ad9858, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad9858;
}
}   // namespace f4m_14115a2c0

// @f4 0x14115a310
// CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >::   combatbehaviortreenode.h:169
namespace f4m_14115a320 {
extern int DAT_145ad9830;
extern unsigned char DAT_145ad9828[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeCondition_GetClassType()
{
    if ((DAT_145ad9830 & 1) == 0)
    {
        DAT_145ad9830 = DAT_145ad9830 | 1;
        BSFixedString_ctor(DAT_145ad9828, "CombatBehaviorTreeNodeCondition");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad9828;
}
}   // namespace f4m_14115a320

// @f4 0x14115a370
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115a380 {
extern int DAT_145ad97d0;
extern unsigned char DAT_145ad97c8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ad97d0 & 1) == 0)
    {
        DAT_145ad97d0 = DAT_145ad97d0 | 1;
        BSFixedString_ctor(DAT_145ad97c8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad97c8;
}
}   // namespace f4m_14115a380

// @f4 0x14115a3d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115a3e0 {
extern int DAT_145ad9800;
extern unsigned char DAT_145ad97f8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145ad9800 & 1) == 0)
    {
        DAT_145ad9800 = DAT_145ad9800 | 1;
        BSFixedString_ctor(DAT_145ad97f8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad97f8;
}
}   // namespace f4m_14115a3e0

// @f4 0x14115a430
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115a440 {
extern int DAT_145ad9820;
extern unsigned char DAT_145ad9818[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145ad9820 & 1) == 0)
    {
        DAT_145ad9820 = DAT_145ad9820 | 1;
        BSFixedString_ctor(DAT_145ad9818, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad9818;
}
}   // namespace f4m_14115a440

// @f4 0x14115a490
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115a4a0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145ad97e0;
extern FixedString DAT_145ad97d8;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void GetClassType_2_destroy_type_7();

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_4()
{
    if (!(DAT_145ad97e0 & 1))
    {
        DAT_145ad97e0 |= 1;
        BSFixedString_ctor(&DAT_145ad97d8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return &DAT_145ad97d8;
}
}   // namespace f4m_14115a4a0

// @f4 0x14115a4f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115a500 {
extern int DAT_145ad97f0;
extern unsigned char DAT_145ad97e8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_5()
{
    if ((DAT_145ad97f0 & 1) == 0)
    {
        DAT_145ad97f0 = DAT_145ad97f0 | 1;
        BSFixedString_ctor(DAT_145ad97e8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145ad97e8;
}
}   // namespace f4m_14115a500

// @f4 0x14115a550
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115a560 {
extern int DAT_145ad9840;
extern unsigned char DAT_145ad9838[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_9();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_6()
{
    if ((DAT_145ad9840 & 1) == 0)
    {
        DAT_145ad9840 = DAT_145ad9840 | 1;
        BSFixedString_ctor(DAT_145ad9838, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_9);
    }
    return DAT_145ad9838;
}
}   // namespace f4m_14115a560

// @f4 0x14115a5b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115a5c0 {
extern int DAT_145ad9850;
extern unsigned char DAT_145ad9848[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_10();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_7()
{
    if ((DAT_145ad9850 & 1) == 0)
    {
        DAT_145ad9850 = DAT_145ad9850 | 1;
        BSFixedString_ctor(DAT_145ad9848, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_10);
    }
    return DAT_145ad9848;
}
}   // namespace f4m_14115a5c0

// @f4 0x14115a610
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115a620 {
extern int DAT_145ad97c0;
extern unsigned char DAT_145ad97b8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_11();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_8()
{
    if ((DAT_145ad97c0 & 1) == 0)
    {
        DAT_145ad97c0 = DAT_145ad97c0 | 1;
        BSFixedString_ctor(DAT_145ad97b8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_11);
    }
    return DAT_145ad97b8;
}
}   // namespace f4m_14115a620

// @f4 0x14115a670
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115a680 {
extern int DAT_145ad97b0;
extern unsigned char DAT_145ad97a8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_12();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_9()
{
    if ((DAT_145ad97b0 & 1) == 0)
    {
        DAT_145ad97b0 = DAT_145ad97b0 | 1;
        BSFixedString_ctor(DAT_145ad97a8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_12);
    }
    return DAT_145ad97a8;
}
}   // namespace f4m_14115a680

// @f4 0x14115a6d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115a6e0 {
extern int DAT_145ad9810;
extern unsigned char DAT_145ad9808[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_13();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_10()
{
    if ((DAT_145ad9810 & 1) == 0)
    {
        DAT_145ad9810 = DAT_145ad9810 | 1;
        BSFixedString_ctor(DAT_145ad9808, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_13);
    }
    return DAT_145ad9808;
}
}   // namespace f4m_14115a6e0

// @f4 0x14115a730
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115a740 {
extern int DAT_145ad97a0;
extern unsigned char DAT_145ad9798[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_14();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_11()
{
    if ((DAT_145ad97a0 & 1) == 0)
    {
        DAT_145ad97a0 = DAT_145ad97a0 | 1;
        BSFixedString_ctor(DAT_145ad9798, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_14);
    }
    return DAT_145ad9798;
}
}   // namespace f4m_14115a740

// @f4 0x14115a790
// DiveBombPathController::GetClassType   combatbehaviorflight.cpp:160
namespace f4m_14115a7a0 {
extern uint32_t DAT_145ad9790, DAT_145ad978c;
extern const char DAT_142d6fb40[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string DiveBombPathController; caches the registered type ID.
uint32_t DiveBombPathController_GetClassType() {
    if (!(DAT_145ad9790 & 1)) {
        DAT_145ad9790 |= 1;
        return DAT_145ad978c = CombatObjectBase_GenerateClassType(DAT_142d6fb40);
    }
    return DAT_145ad978c;
}
}   // namespace f4m_14115a7a0

// @f4 0x14115a7d0
// DiveBombPathController::GetObjectType   combatbehaviorflight.cpp:159
namespace f4m_14115a7e0 {
extern uint32_t DAT_145ad9790, DAT_145ad978c;
extern const char DAT_142d6fb40[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string DiveBombPathController; caches the registered type ID.
uint32_t DiveBombPathController_GetObjectType() {
    if (!(DAT_145ad9790 & 1)) {
        DAT_145ad9790 |= 1;
        return DAT_145ad978c = CombatObjectBase_GenerateClassType(DAT_142d6fb40);
    }
    return DAT_145ad978c;
}
}   // namespace f4m_14115a7e0

// @f4 0x14115a810
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >   combatbehaviortreenode.h:230
namespace f4m_14115a820 {
extern int DAT_145ad9870;
extern unsigned char DAT_145ad9868[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetType()
{
    if ((DAT_145ad9870 & 1) == 0)
    {
        DAT_145ad9870 = DAT_145ad9870 | 1;
        BSFixedString_ctor(DAT_145ad9868, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad9868;
}
}   // namespace f4m_14115a820

// @f4 0x14115a870
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorT   combatbehaviortreenode.h:230
namespace f4m_14115a880 {
extern int DAT_145ad9860;
extern unsigned char DAT_145ad9858[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeConditionalNode_GetType_2()
{
    if ((DAT_145ad9860 & 1) == 0)
    {
        DAT_145ad9860 = DAT_145ad9860 | 1;
        BSFixedString_ctor(DAT_145ad9858, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad9858;
}
}   // namespace f4m_14115a880

// @f4 0x14115a8d0
// CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >::   combatbehaviortreenode.h:168
namespace f4m_14115a8e0 {
class BSFixedString {
public:
    explicit BSFixedString(const char* value) throw();

private:
    const char* data;
};

extern BSFixedString DAT_145ad9828;
extern uint32_t DAT_145ad9830;

void GetClassType_2_destroy_type_3();
int atexit_f(void (*callback)());

// src: string "CombatBehaviorTreeNodeCondition" returned by the node name accessor.
const BSFixedString& GetCombatBehaviorTreeConditionTypeName()
{
    const uint32_t initializationFlags = DAT_145ad9830;
    BSFixedString* name = &DAT_145ad9828;
    if ((initializationFlags & 1) == 0) {
        DAT_145ad9830 = initializationFlags | 1;
        ::new (name) BSFixedString("CombatBehaviorTreeNodeCondition");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return *name;
}
}   // namespace f4m_14115a8e0

// @f4 0x14115a930
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::GetType   combatbehaviortreenode.h:91
namespace f4m_14115a940 {
extern int DAT_145ad97d0;
extern unsigned char DAT_145ad97c8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad97d0 & 1) == 0)
    {
        DAT_145ad97d0 = DAT_145ad97d0 | 1;
        BSFixedString_ctor(DAT_145ad97c8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad97c8;
}
}   // namespace f4m_14115a940

// @f4 0x14115a990
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::GetType   combatbehaviortreenode.h:91
namespace f4m_14115a9a0 {
struct FixedString;
extern FixedString DAT_145ad97f8;
extern uint32_t DAT_145ad9800;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());
void GetClassType_2_destroy_type_5();

const FixedString* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if (!(DAT_145ad9800 & 1))
    {
        DAT_145ad9800 |= 1;
        FixedString* name = &DAT_145ad97f8;
        BSFixedString_ctor(name, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return &DAT_145ad97f8;
}
}   // namespace f4m_14115a9a0

// @f4 0x14115a9f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::GetType   combatbehaviortreenode.h:91
namespace f4m_14115aa00 {
extern int DAT_145ad9820;
extern unsigned char DAT_145ad9818[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145ad9820 & 1) == 0)
    {
        DAT_145ad9820 = DAT_145ad9820 | 1;
        BSFixedString_ctor(DAT_145ad9818, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad9818;
}
}   // namespace f4m_14115aa00

// @f4 0x14115aa50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::GetType   combatbehaviortreenode.h:91
namespace f4m_14115aa60 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145ad97d8;
extern uint32_t DAT_145ad97e0;

FixedString* BSFixedString_ctor(FixedString* destination, const char* text);
void GetClassType_2_destroy_type_7();
int atexit_f(void (*cleanup)());

const FixedString* CombatBehaviorTreeNodeObjectBase_GetType_4()
{
    const uint32_t initialized = 1;
    if (!(DAT_145ad97e0 & initialized))
    {
        DAT_145ad97e0 |= initialized;
        BSFixedString_ctor(&DAT_145ad97d8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return &DAT_145ad97d8;
}
}   // namespace f4m_14115aa60

// @f4 0x14115aab0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::GetType   combatbehaviortreenode.h:91
namespace f4m_14115aac0 {
extern int DAT_145ad97f0;
extern unsigned char DAT_145ad97e8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetType_5()
{
    if ((DAT_145ad97f0 & 1) == 0)
    {
        DAT_145ad97f0 = DAT_145ad97f0 | 1;
        BSFixedString_ctor(DAT_145ad97e8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145ad97e8;
}
}   // namespace f4m_14115aac0

// @f4 0x14115ab10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::GetType   combatbehaviortreenode.h:91
namespace f4m_14115ab20 {
extern int DAT_145ad9840;
extern unsigned char DAT_145ad9838[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_9();

void* CombatBehaviorTreeNodeObjectBase_GetType_6()
{
    if ((DAT_145ad9840 & 1) == 0)
    {
        DAT_145ad9840 = DAT_145ad9840 | 1;
        BSFixedString_ctor(DAT_145ad9838, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_9);
    }
    return DAT_145ad9838;
}
}   // namespace f4m_14115ab20

// @f4 0x14115ab70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::GetType   combatbehaviortreenode.h:91
namespace f4m_14115ab80 {
extern int DAT_145ad9850;
extern unsigned char DAT_145ad9848[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_10();

void* CombatBehaviorTreeNodeObjectBase_GetType_7()
{
    if ((DAT_145ad9850 & 1) == 0)
    {
        DAT_145ad9850 = DAT_145ad9850 | 1;
        BSFixedString_ctor(DAT_145ad9848, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_10);
    }
    return DAT_145ad9848;
}
}   // namespace f4m_14115ab80

// @f4 0x14115abd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::GetType   combatbehaviortreenode.h:91
namespace f4m_14115abe0 {
extern int DAT_145ad97c0;
extern unsigned char DAT_145ad97b8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_11();

void* CombatBehaviorTreeNodeObjectBase_GetType_8()
{
    if ((DAT_145ad97c0 & 1) == 0)
    {
        DAT_145ad97c0 = DAT_145ad97c0 | 1;
        BSFixedString_ctor(DAT_145ad97b8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_11);
    }
    return DAT_145ad97b8;
}
}   // namespace f4m_14115abe0

// @f4 0x14115ac30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::GetType   combatbehaviortreenode.h:91
namespace f4m_14115ac40 {
extern int DAT_145ad97b0;
extern unsigned char DAT_145ad97a8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_12();

void* CombatBehaviorTreeNodeObjectBase_GetType_9()
{
    if ((DAT_145ad97b0 & 1) == 0)
    {
        DAT_145ad97b0 = DAT_145ad97b0 | 1;
        BSFixedString_ctor(DAT_145ad97a8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_12);
    }
    return DAT_145ad97a8;
}
}   // namespace f4m_14115ac40

// @f4 0x14115ac90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::GetType   combatbehaviortreenode.h:91
namespace f4m_14115aca0 {
extern int DAT_145ad9810;
extern unsigned char DAT_145ad9808[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_13();

void* CombatBehaviorTreeNodeObjectBase_GetType_10()
{
    if ((DAT_145ad9810 & 1) == 0)
    {
        DAT_145ad9810 = DAT_145ad9810 | 1;
        BSFixedString_ctor(DAT_145ad9808, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_13);
    }
    return DAT_145ad9808;
}
}   // namespace f4m_14115aca0

// @f4 0x14115acf0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::GetType   combatbehaviortreenode.h:91
namespace f4m_14115ad00 {
extern int DAT_145ad97a0;
extern unsigned char DAT_145ad9798[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_14();

void* CombatBehaviorTreeNodeObjectBase_GetType_11()
{
    if ((DAT_145ad97a0 & 1) == 0)
    {
        DAT_145ad97a0 = DAT_145ad97a0 | 1;
        BSFixedString_ctor(DAT_145ad9798, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_14);
    }
    return DAT_145ad9798;
}
}   // namespace f4m_14115ad00

// @f4 0x14115ad50
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEqu   combatbehaviortreenode.h:283
namespace f4m_14115ad60 {
extern "C" void* CombatBehaviorController_GetCurrentAttacker(void* self);

struct Cls_14115ad60 {
    uint8_t unk00[0x30];
    uint32_t (__fastcall* callback)(void*);
    uint32_t expected;
};

extern "C" uint32_t CombatBehaviorTreeValueNodeT_GetValue(Cls_14115ad60* self)
{
    void* result = CombatBehaviorController_GetCurrentAttacker(self);
    void* arg = result ? reinterpret_cast<uint8_t*>(result) + 0x128 : nullptr;
    uint32_t value = self->callback(arg);
    uint32_t flag = (value == self->expected) ? 1U : 0U;
    return flag;
}
}   // namespace f4m_14115ad60

// @f4 0x14115ad90
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const> > >::GetValue   combatbehaviortreenode.h:283
namespace f4m_14115ada0 {
class __multiple_inheritance FUN_14115ada0_Target;
typedef bool (FUN_14115ada0_Target::*FUN_14115ada0_Method)();

struct FUN_14115ada0_Call;
FUN_14115ada0_Target* CombatBehaviorController_GetCurrentAttacker(FUN_14115ada0_Call* call);

// Reasoned: a bound member call; invokes the method on the resolved target.
struct FUN_14115ada0_Call
{
    uint32_t CombatBehaviorTreeValueNodeT_GetValue_2();

    uint8_t unk00[0x30];
    FUN_14115ada0_Method method; // 0x30
};

uint32_t FUN_14115ada0_Call::CombatBehaviorTreeValueNodeT_GetValue_2()
{
    return (CombatBehaviorController_GetCurrentAttacker(this)->*method)();
}
}   // namespace f4m_14115ada0

// @f4 0x14115adc0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*)(void)const> > >::GetValue   combatbehaviortreenode.h:283
namespace f4m_14115add0 {
uint64_t CombatBehaviorController_GetCurrentAttacker();
typedef uint64_t (*MemberCallback14115add0_28)(uint32_t);
typedef uint64_t (*MemberCallback14115add0_1a)(uint64_t);

uint32_t CombatBehaviorTreeValueNodeT_GetValue_3(uint64_t arg1)
{
    const uint64_t callResult91 = CombatBehaviorController_GetCurrentAttacker();
    if (!(callResult91 == 0)) {
        const uint64_t callResult261 = (*reinterpret_cast<const MemberCallback14115add0_1a*>(arg1 + 0x30))(callResult91 + 0x128);
        return static_cast<uint32_t>(static_cast<uint8_t>(callResult261));
    } else {
        const uint64_t callResult401 = (*reinterpret_cast<const MemberCallback14115add0_28*>(arg1 + 0x30))(0);
        return static_cast<uint32_t>(static_cast<uint8_t>(callResult401));
    }
}
}   // namespace f4m_14115add0

// @f4 0x14115ae00
// CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::LoadGame   combatbehaviorflowcontrol.inl:124
namespace f4m_14115ae10 {
extern "C" void WeightedRandomChildSelector_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void CombatBehaviorFallbackSelector_LoadGame(void* self, void* dst)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    WeightedRandomChildSelector_LoadGame(p + 4);
    BGSLoadGameBuffer_LoadDataEndian(dst, p + 8, 4, 4);
}
}   // namespace f4m_14115ae10

// @f4 0x14115ae40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14115ae50 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void WeightedRandomChildSelector_LoadGame(void* dst, void* src);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* dst, void* src, uint32_t size, uint32_t align);

struct Buffer_14115ae50 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame(Buffer_14115ae50* self, Buffer_14115ae50* src, void* value)
{
    uint32_t newSize = src->size + 0xc;
    CombatBehaviorStack_CheckBuffer(src, newSize);
    uint32_t oldSize = src->size;
    src->size = newSize;
    uint8_t* slot = src->data + oldSize;
    if (slot != nullptr) {
        *(uint32_t*)(slot + 4) = 0;
        *(uint32_t*)(slot + 8) = 0xFFFFFFFF;
    }
    uint8_t* entry = src->data + src->unk120;
    WeightedRandomChildSelector_LoadGame(entry + 4, value);
    BGSLoadGameBuffer_LoadDataEndian(value, entry + 8, 4, 4);
}
}   // namespace f4m_14115ae50

// @f4 0x14115aec0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14115aed0 {
extern "C" {
    void CombatBehaviorStack_CheckBuffer(void* aStack, unsigned int aNewSize);
    void* CombatObjectT_Load(void* apLoadGameBuffer);
}

struct CombatBehaviorStack {
    unsigned char* pBuffer;   // 0x00
    unsigned int uiCapacity;  // 0x08
    unsigned int uiSize;      // 0x0C
};

class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;  // 0x00
    char pad[0x110];            // 0x10
    unsigned int uiStackPosition; // 0x120
};

struct CombatObject;

struct CombatObjectVTable {
    void* reserved;
    void (*DeleteThis)(CombatObject* self);
};

struct CombatObject {
    CombatObjectVTable* vtable;   // 0x00
    volatile long m_uiRefCount;   // 0x08
};

class CombatBehaviorDiveBomb;
class BGSLoadFormBuffer;

template <class T>
struct CombatBehaviorTreeNodeObjectBase {
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::LoadGame  // src: PC_PDB_2019 0x14115aed0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    unsigned int newSize = apThread->Stack.uiSize + 8;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, newSize);

    unsigned int oldSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = newSize;
    unsigned char* newSlot = apThread->Stack.pBuffer + oldSize;
    if (newSlot != nullptr)
        *(unsigned __int64*)newSlot = 0;

    CombatObject** frameSlot = (CombatObject**)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    CombatObject* loaded = (CombatObject*)CombatObjectT_Load(apLoadGameBuffer);
    CombatObject* previous = *frameSlot;
    if (previous != loaded) {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        *frameSlot = loaded;
        if (previous != nullptr) {
            long oldRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (oldRefCount == 0)
                previous->vtable->DeleteThis(previous);
        }
    }
}
}   // namespace f4m_14115aed0

// @f4 0x14115af40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14115af50 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Range_14115af50
{
    float lo;
    float hi;
    Range_14115af50() throw() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {}
};

struct Block_14115af50
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    float x;
    float y;
    float z;
    Range_14115af50 range;
    float pad;
    Block_14115af50() throw() : a(0), b(0), c(0), x(NiPoint3_ZERO), y(DAT_145c08da4), z(DAT_145c08da8) {}
};

struct Buffer_14115af50
{
    char* data;
    char pad08[4];
    uint32_t used;
    char pad10[0x120 - 0x10];
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer_14115af50* buffer, uint32_t size);
void CombatBehaviorFlyingAttack_LoadGame(void* where, void* arg);

class CombatBehaviorFlyingAttack_14115af50
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void CombatBehaviorTreeNodeObjectBase_LoadGame_2(Buffer_14115af50* buffer, void* arg);
};

void CombatBehaviorFlyingAttack_14115af50::CombatBehaviorTreeNodeObjectBase_LoadGame_2(Buffer_14115af50* buffer, void* arg)
{
    uint32_t newUsed = buffer->used + sizeof(Block_14115af50);
    CombatBehaviorStack_CheckBuffer(buffer, newUsed);
    uint32_t oldUsed = buffer->used;
    buffer->used = newUsed;
    Block_14115af50* block = (Block_14115af50*)(buffer->data + oldUsed);
    if (block)
        new (block) Block_14115af50();
    CombatBehaviorFlyingAttack_LoadGame(buffer->data + buffer->offset, arg);
}
}   // namespace f4m_14115af50

// @f4 0x14115afe0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14115aff0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI
class BGSLoadFormBuffer;

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// How many ground attack behaviors exist.  src: reasoned (counted up by the constructor)
extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount;

// A behavior that attacks from the ground.  src: RTTI (name); layout src: reasoned
// Counts the objects of a behavior type.  src: reasoned (the count goes up before the fields are set)
struct CombatBehaviorGroundAttackCounter {
    CombatBehaviorGroundAttackCounter() { ++CombatBehaviorTrackedFlightAction_uiActiveCount; }
};

class CombatBehaviorGroundAttack : public CombatBehaviorGroundAttackCounter {
public:
    CombatBehaviorGroundAttack() : time1(-FLT_MAX), time2(-FLT_MAX) {}

    // CombatBehaviorGroundAttack::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorGroundAttack_Enter();
    void Enter() { CombatBehaviorGroundAttack_Enter(); }
    // CombatBehaviorGroundAttack::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorGroundAttack_LoadGame(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { CombatBehaviorGroundAttack_LoadGame(buffer); }

    CombatPointer first;
    CombatPointer second;
    float time1;
    float time2;
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Loads the node: makes its behavior object on top of the thread's stack and lets it read its saved state.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorGroundAttack))) CombatBehaviorGroundAttack;
    thread->GetObject<CombatBehaviorGroundAttack>()->LoadGame(buffer);
}
}   // namespace f4m_14115aff0

// @f4 0x14115b0d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14115b0e0 {
extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount_3;   // live behavior count

struct CombatBehaviorCounted_14115b0e0
{
    CombatBehaviorCounted_14115b0e0() throw() { ++CombatBehaviorTrackedFlightAction_uiActiveCount_3; }
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>, virtual slot 7)
class CombatBehaviorLand : public CombatBehaviorCounted_14115b0e0
{
public:
    CombatBehaviorLand() throw() : target(0), path(0), distance(3.402823466e+38F) {}

    void* target;          // 0x00
    void* path;            // 0x08
    float distance;        // 0x10
};

struct BehaviorStack_14115b0e0
{
    char* data;            // 0x000
    uint32_t pad08;
    uint32_t top;          // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t frame;        // 0x120
};

void CombatBehaviorStack_CheckBuffer(BehaviorStack_14115b0e0* stack, uint32_t size);
void CombatBehaviorLand_LoadGame(void* frame, void* argument);

// Pushes a new CombatBehaviorLand onto the behavior stack and continues with CombatBehaviorLand_LoadGame on the current frame.
void CombatBehaviorTreeNodeObjectBase_LoadGame_3(void* node, BehaviorStack_14115b0e0* stack, void* argument)
{
    uint32_t top = stack->top + sizeof(CombatBehaviorLand);
    CombatBehaviorStack_CheckBuffer(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) CombatBehaviorLand;
    CombatBehaviorLand_LoadGame(stack->data + stack->frame, argument);
}
}   // namespace f4m_14115b0e0

// @f4 0x14115b140
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14115b150 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorLand_LoadGame(void* pointer, void* context);

extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount_3;

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_4(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x18;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        ++CombatBehaviorTrackedFlightAction_uiActiveCount_3;
        element->unknown010 = 0x7f7fffff;
        element->unknown000 = 0;
        element->unknown008 = 0;
    }
    CombatBehaviorLand_LoadGame(object->base + object->unknown120, source);
}
}   // namespace f4m_14115b150

// @f4 0x14115b1b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14115b1c0 {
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

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_5(Cls_14115b1c0* self, void* a2, void* a3)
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
}   // namespace f4m_14115b1c0

// @f4 0x14115b2d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14115b2e0 {
struct BehaviorArena;
void CombatBehaviorStack_CheckBuffer(BehaviorArena* arena, uint32_t requiredSize);

struct BehaviorArena
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t usedSize;

    void* Reserve(uint32_t size)
    {
        const uint32_t newSize = usedSize + size;
        CombatBehaviorStack_CheckBuffer(this, newSize);
        const uint32_t offset = usedSize;
        usedSize = newSize;
        return data + offset;
    }

    void* GetPerchAttackState() const
    {
        const size_t perchAttackOffsetSlot = 0x120;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return data + *reinterpret_cast<const uint32_t*>(fields + perchAttackOffsetSlot);
    }
};

struct PerchAttackData
{
    void* candidate;
    void* target;
    float candidateScore;
    float candidateDistance;
    float targetScore;
    float targetDistance;

    PerchAttackData() throw()
    {
        candidateScore = -FLT_MAX;
        candidateDistance = -FLT_MAX;
        memset(&candidate, 0, sizeof(candidate));
        targetScore = -FLT_MAX;
        targetDistance = -FLT_MAX;
        memset(&target, 0, sizeof(target));
    }
};

struct PerchAttackNode
{
    void CombatBehaviorTreeNodeObjectBase_LoadGame_6(BehaviorArena* arena, const void* context);
};

void CombatBehaviorPerchAttack_LoadGame(void* state, const void* context);

void PerchAttackNode::CombatBehaviorTreeNodeObjectBase_LoadGame_6(BehaviorArena* arena, const void* context)
{
    new (arena->Reserve(sizeof(PerchAttackData))) PerchAttackData;
    CombatBehaviorPerchAttack_LoadGame(arena->GetPerchAttackState(), context);
}
}   // namespace f4m_14115b2e0

// @f4 0x14115b350
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14115b360 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_7(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14115b360

// @f4 0x14115b3e0
// CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::SaveGame   combatbehaviorflowcontrol.inl:113
namespace f4m_14115b3f0 {
class ByteWriter_14115b3f0
{
public:
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

struct Entry_14115b3f0
{
    char pad00[4];
    char base[4];               // 0x04
    uint32_t value;             // 0x08

    void CombatBehaviorFallbackSelector_SaveGame(ByteWriter_14115b3f0* writer);
};

void BGSSaveGameBuffer_ExpandBuffer(ByteWriter_14115b3f0* writer, uint32_t newCapacity);
void WeightedRandomChildSelector_SaveGame(void* base, ByteWriter_14115b3f0* writer);

// Serializes the embedded base, then appends the value dword.
void Entry_14115b3f0::CombatBehaviorFallbackSelector_SaveGame(ByteWriter_14115b3f0* writer)
{
    WeightedRandomChildSelector_SaveGame(base, writer);
    uint32_t v = value;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    *(uint32_t*)(writer->data + writer->size) = v;
    writer->size = newSize;
}
}   // namespace f4m_14115b3f0

// @f4 0x14115b440
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115b450 {
extern "C" void WeightedRandomChildSelector_SaveGame(void* self, void* src);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls_14115b450 {
    uint8_t unk00[0x08];
    void* data;
    uint32_t unk10;
    uint32_t size;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame(void* self, Cls_14115b450* src, Cls_14115b450* dst)
{
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 0x120);
    uint8_t* base = static_cast<uint8_t*>(*reinterpret_cast<void**>(src)) + offset;
    WeightedRandomChildSelector_SaveGame(base + 4, dst);
    uint32_t value = *reinterpret_cast<uint32_t*>(base + 8);
    uint32_t newSize = dst->size + 4;
    if (newSize > dst->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(dst, newSize);
    }
    uint32_t pos = dst->size;
    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(dst->data) + pos) = value;
    dst->size = newSize;
}
}   // namespace f4m_14115b450

// @f4 0x14115b4a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115b4b0 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_2(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_14115b4b0

// @f4 0x14115b4c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115b4d0 {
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
void CombatBehaviorFlyingAttack_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_SaveGame_3(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorFlyingAttack_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_14115b4d0

// @f4 0x14115b4e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115b4f0 {
extern "C" void CombatObjectT_Save(void* self, void* value);
extern "C" void AITimer_SaveGame(void* self, void* value);

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_4(uint8_t* param_rcx, uint8_t* param_rdx, void* param_r8)
{
    uint64_t offset = *reinterpret_cast<uint32_t*>(param_rdx + 0x120);
    uint8_t* base = reinterpret_cast<uint8_t*>(offset + *reinterpret_cast<uint64_t*>(param_rdx));
    void* value = *reinterpret_cast<void**>(base);
    CombatObjectT_Save(param_r8, value);
    void* value2 = *reinterpret_cast<void**>(base + 8);
    CombatObjectT_Save(param_r8, value2);
    AITimer_SaveGame(base + 0x10, param_r8);
}
}   // namespace f4m_14115b4f0

// @f4 0x14115b530
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115b540 {
struct SaveBuffer;
struct SavedObject;

// Saved timer state.
struct SavedTimer
{
    uint64_t data;
};

void CombatObjectT_Save(SaveBuffer* buffer, SavedObject* object);
void AITimer_SaveGame(SavedTimer* timer, SaveBuffer* buffer);

// Per-node data of the hover behavior.
struct HoverBehaviorData
{
    SavedObject* first;
    SavedObject* second;  // 0x08
    SavedTimer timer0;    // 0x10
    SavedTimer timer1;    // 0x18
};

// Behavior tree execution stack: node data lives at base + offset.
struct BehaviorTreeStack
{
    uint8_t* base;
    uint8_t pad08[0x118];
    uint32_t dataOffset;  // 0x120
};

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>.
struct HoverNodeObject
{
    void CombatBehaviorTreeNodeObjectBase_SaveGame_5(BehaviorTreeStack* stack, SaveBuffer* buffer);
};

// Saves the node's data from the stack.
void HoverNodeObject::CombatBehaviorTreeNodeObjectBase_SaveGame_5(BehaviorTreeStack* stack, SaveBuffer* buffer)
{
    HoverBehaviorData* data = (HoverBehaviorData*)(stack->base + stack->dataOffset);
    CombatObjectT_Save(buffer, data->first);
    CombatObjectT_Save(buffer, data->second);
    AITimer_SaveGame(&data->timer0, buffer);
    AITimer_SaveGame(&data->timer1, buffer);
}
}   // namespace f4m_14115b540

// @f4 0x14115b580
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115b590 {
// CombatBehaviorTreeNodeObjectBase_SaveGame_6: writes a record of the owner's data block (at the offset the owner keeps at +0x120) to a byte writer:
// its two 8-byte values through CombatObjectT_Save, then its float, growing the writer (BGSSaveGameBuffer_ExpandBuffer) when it is full. The
// first argument is not used. The owner, the record and the writer are private stand-ins in own words.

struct ByteWriter
{
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);   // makes room for the given size

    void WriteFloat(float value)
    {
        uint32_t newSize = size + sizeof(float);
        if (newSize > capacity)
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }

    uint8_t unknown000[0x8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

void CombatObjectT_Save(ByteWriter* writer, void* value);   // writes an 8-byte value

struct SavedRecord
{
    void* first;
    void* second;
    float value;
};

struct RecordOwner
{
    uint8_t* block;
    uint8_t unknown008[0x118];
    uint32_t recordOffset;
};

void CombatBehaviorTreeNodeObjectBase_SaveGame_6(void* context, RecordOwner* owner, ByteWriter* writer)
{
    SavedRecord* record = reinterpret_cast<SavedRecord*>(owner->block + owner->recordOffset);
    CombatObjectT_Save(writer, record->first);
    CombatObjectT_Save(writer, record->second);
    writer->WriteFloat(record->value);
}
}   // namespace f4m_14115b590

// @f4 0x14115b5f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115b600 {
// CombatBehaviorTreeNodeObjectBase_SaveGame_7: writes a record of the owner's data block (at the offset the owner keeps at +0x120) to a byte writer:
// its two 8-byte values through CombatObjectT_Save, then its float, growing the writer (BGSSaveGameBuffer_ExpandBuffer) when it is full. The
// first argument is not used. The owner, the record and the writer are private stand-ins in own words.

struct ByteWriter
{
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);   // makes room for the given size

    void WriteFloat(float value)
    {
        uint32_t newSize = size + sizeof(float);
        if (newSize > capacity)
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }

    uint8_t unknown000[0x8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

void CombatObjectT_Save(ByteWriter* writer, void* value);   // writes an 8-byte value

struct SavedRecord
{
    void* first;
    void* second;
    float value;
};

struct RecordOwner
{
    uint8_t* block;
    uint8_t unknown008[0x118];
    uint32_t recordOffset;
};

void CombatBehaviorTreeNodeObjectBase_SaveGame_7(void* context, RecordOwner* owner, ByteWriter* writer)
{
    SavedRecord* record = reinterpret_cast<SavedRecord*>(owner->block + owner->recordOffset);
    CombatObjectT_Save(writer, record->first);
    CombatObjectT_Save(writer, record->second);
    writer->WriteFloat(record->value);
}
}   // namespace f4m_14115b600

// @f4 0x14115b660
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115b670 {
struct ByteWriter_14115b670;

struct Context_14115b670
{
    char* base;                 // 0x00
    char pad08[0x118];
    uint32_t offset;            // 0x120
};

struct Member_14115b670
{
    void* ref;                  // 0x00
    char data[8];               // 0x08
};

void CombatObjectT_Save(ByteWriter_14115b670* writer, void* ptr);
void AITimer_SaveGame(void* data, ByteWriter_14115b670* writer);

class CombatBehaviorOrbit
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void CombatBehaviorTreeNodeObjectBase_SaveGame_8(Context_14115b670* ctx, ByteWriter_14115b670* writer);   // slot 6
};

void CombatBehaviorOrbit::CombatBehaviorTreeNodeObjectBase_SaveGame_8(Context_14115b670* ctx, ByteWriter_14115b670* writer)
{
    Member_14115b670* m = (Member_14115b670*)(ctx->base + ctx->offset);
    CombatObjectT_Save(writer, m->ref);
    AITimer_SaveGame(m->data, writer);
}
}   // namespace f4m_14115b670

// @f4 0x14115b6a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115b6b0 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_9(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_14115b6b0

// @f4 0x14115b6c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115b6d0 {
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
class CombatBehaviorPerchAttack {
public:
    CombatObject* combatObject00;
    CombatObject* combatObject08;
    AITimer aiTimer10;
    AITimer aiTimer18;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorPerchAttack's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorPerchAttack* object = thread->GetObject<CombatBehaviorPerchAttack>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save(buffer, object->combatObject00);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save(buffer, object->combatObject08);
    object->aiTimer10.AITimer_SaveGame(buffer);
    object->aiTimer18.AITimer_SaveGame(buffer);
}
}   // namespace f4m_14115b6d0

// @f4 0x14115b710
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115b720 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_10()
{
}
}   // namespace f4m_14115b720

// @f4 0x14115b720
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_14115b730 {
struct PointerArray {
    void* unk00;
    void** data;
};

void BSTArray_Swap(PointerArray* array, uint32_t firstIndex, uint32_t secondIndex)
{
    void** items = array->data;

    void** firstSlot = &items[firstIndex];
    void** secondSlot = &items[secondIndex];

    void* firstValue = *firstSlot;
    void* secondValue = *secondSlot;

    *firstSlot = secondValue;
    *secondSlot = firstValue;
}
}   // namespace f4m_14115b730

// @f4 0x14115b740
// BSTArray<NiPoint3,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_14115b750 {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* tmp, uint32_t size);

extern "C" void BSTArray_Swap_2(void* self, uint32_t destIndex, uint32_t srcIndex)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    uint8_t tmp[12];
    uint8_t* src = base + static_cast<uint64_t>(srcIndex) * 12;
    uint8_t* dest = base + static_cast<uint64_t>(destIndex) * 12;
    BSTArrayInternal_SwapElements(dest, src, tmp, 12);
}
}   // namespace f4m_14115b750

// @f4 0x14115b790
// CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::Update   combatbehaviorflowcontrol.inl:97
namespace f4m_14115b7a0 {
struct ThreadCtx_14115b7a0
{
    char pad[0x148];
    int mode;           // 0x148
};

extern __declspec(thread) ThreadCtx_14115b7a0* CombatBehaviorController_pCurrentThread;

struct Object_14115b7a0;

void CombatBehaviorThread_Ascend(ThreadCtx_14115b7a0* context);
void CombatBehaviorThread_SetFailed(ThreadCtx_14115b7a0* context, uint32_t flag);
void CombatBehaviorFallbackSelector_Enter(Object_14115b7a0* object);

void CombatBehaviorFallbackSelector_Update(Object_14115b7a0* object)
{
    ThreadCtx_14115b7a0* context = CombatBehaviorController_pCurrentThread;
    if (context->mode != 1)
    {
        CombatBehaviorThread_Ascend(context);
    }
    else
    {
        CombatBehaviorThread_SetFailed(context, 0);
        CombatBehaviorFallbackSelector_Enter(object);
    }
}
}   // namespace f4m_14115b7a0

// @f4 0x14115b7e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::Update   combatbehaviortreenode.inl:38
namespace f4m_14115b7f0 {
// CombatBehaviorTreeNodeObjectBase_Update: looks at the record at a byte buffer's current offset: when the thread's current context is in state
// 1 it runs CombatBehaviorThread_SetFailed on the context and hands the record to CombatBehaviorFallbackSelector_Enter, otherwise it runs CombatBehaviorThread_Ascend on
// the context. The context is a thread-local placeholder global; the buffer, the context and the caller are private
// stand-ins in own words.

struct ThreadContext
{
    uint8_t unknown000[0x148];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

struct RecordBuffer
{
    uint8_t* data;
    uint8_t unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorThread_SetFailed(ThreadContext* context, bool flag);
void CombatBehaviorThread_Ascend(ThreadContext* context);
void CombatBehaviorFallbackSelector_Enter(void* record);

struct RecordVisitor
{
    void CombatBehaviorTreeNodeObjectBase_Update(RecordBuffer* buffer);
};

void RecordVisitor::CombatBehaviorTreeNodeObjectBase_Update(RecordBuffer* buffer)
{
    void* record = buffer->data + buffer->offset;
    ThreadContext* context = CombatBehaviorController_pCurrentThread;
    if (context->state != 1)
    {
        CombatBehaviorThread_Ascend(context);
    }
    else
    {
        CombatBehaviorThread_SetFailed(context, false);
        CombatBehaviorFallbackSelector_Enter(record);
    }
}
}   // namespace f4m_14115b7f0

// @f4 0x14115b840
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115b850 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b850 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDiveBomb_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b850 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread14115b850* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b850::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread14115b850* thread)
{
    CombatBehaviorDiveBomb_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b850

// @f4 0x14115b850
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115b860 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b860 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFlyingAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b860 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread14115b860* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b860::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread14115b860* thread)
{
    CombatBehaviorFlyingAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b860

// @f4 0x14115b860
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115b870 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b870 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGroundAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b870 {
    void CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread14115b870* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b870::CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread14115b870* thread)
{
    CombatBehaviorGroundAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b870

// @f4 0x14115b870
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115b880 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b880 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorHover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b880 {
    void CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread14115b880* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b880::CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread14115b880* thread)
{
    CombatBehaviorHover_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b880

// @f4 0x14115b880
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115b890 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b890 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorLand_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b890 {
    void CombatBehaviorTreeNodeObjectBase_Update_6(BehaviorThread14115b890* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b890::CombatBehaviorTreeNodeObjectBase_Update_6(BehaviorThread14115b890* thread)
{
    CombatBehaviorLand_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b890

// @f4 0x14115b890
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115b8a0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b8a0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorLand_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b8a0 {
    void CombatBehaviorTreeNodeObjectBase_Update_7(BehaviorThread14115b8a0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b8a0::CombatBehaviorTreeNodeObjectBase_Update_7(BehaviorThread14115b8a0* thread)
{
    CombatBehaviorLand_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b8a0

// @f4 0x14115b8a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115b8b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b8b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorOrbit_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b8b0 {
    void CombatBehaviorTreeNodeObjectBase_Update_8(BehaviorThread14115b8b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b8b0::CombatBehaviorTreeNodeObjectBase_Update_8(BehaviorThread14115b8b0* thread)
{
    CombatBehaviorOrbit_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b8b0

// @f4 0x14115b8b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115b8c0 {
class CombatBehaviorPursueTarget {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Update();

    uint8_t unknown08[0xc];
    uint32_t state;
};

// The behavior thread's node-object storage: each running node's object lives at an offset from the base.
struct CombatBehaviorThread {
    char* objectBase;
    uint8_t unknown008[0x118];
    uint32_t objectOffset;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread; // current combat behavior thread

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

class CombatBehaviorPursueTargetNode {
public:
    void UpdateObject_14115b8c0(CombatBehaviorThread* thread);
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget> vtable slot 4); reasoned name
void CombatBehaviorPursueTargetNode::UpdateObject_14115b8c0(CombatBehaviorThread* thread)
{
    CombatBehaviorPursueTarget** slot =
        reinterpret_cast<CombatBehaviorPursueTarget**>(thread->objectBase + thread->objectOffset);
    (*slot)->Update();
    if ((*slot)->state - 1 > 3)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14115b8c0

// @f4 0x14115b910
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115b920 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b920 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorPerchAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b920 {
    void CombatBehaviorTreeNodeObjectBase_Update_9(BehaviorThread14115b920* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b920::CombatBehaviorTreeNodeObjectBase_Update_9(BehaviorThread14115b920* thread)
{
    CombatBehaviorPerchAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b920

// @f4 0x14115b920
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115b930 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115b930 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorTakeoff_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115b930 {
    void CombatBehaviorTreeNodeObjectBase_Update_10(BehaviorThread14115b930* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115b930::CombatBehaviorTreeNodeObjectBase_Update_10(BehaviorThread14115b930* thread)
{
    CombatBehaviorTakeoff_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115b930

// @f4 0x14115b930
// DiveBombPathController::Update   combatbehaviorflight.cpp:142
namespace f4m_14115b940 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;  // 20
};

struct RefPointer
{
    TESObjectREFR* object;
    uint64_t unk08;
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t& handle, RefPointer& out);

// src: PDB 1.10.155
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* from, const TESObjectREFR* to);
};

extern float DAT_143721998;

class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void SetState(uint32_t state);

    uint64_t unk08;
    uint32_t actorHandle;   // 10
};

// src: PDB 1.10.155
class DiveBombPathController
{
public:
    virtual ~DiveBombPathController();

    uint64_t unk08;
    uint64_t unk10;
    uint32_t targetHandle;  // 18

    virtual void Update(CombatPath* path);
};

// src: PDB 1.10.155
void DiveBombPathController::Update(CombatPath* path)
{
    uint32_t actorHandle = path->actorHandle;
    RefPointer actor;
    actor.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(actorHandle, actor);
    uint32_t target = targetHandle;
    RefPointer targetRef;
    targetRef.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(target, targetRef);
    TESObjectREFR* actorObject = actor.object;
    TESObjectREFR* targetObject = targetRef.object;
    if (actorObject && targetObject)
    {
        uint32_t state = 5;
        float distance = CombatUtilities::CalculateDistanceSquared(actorObject, targetObject);
        if (DAT_143721998 * DAT_143721998 > distance)
            state = 1;
        path->SetState(state);
    }
    if (targetObject)
    {
        targetObject->handleRefObject.DecRefHandle();
        actorObject = actor.object;
    }
    if (actorObject)
        actorObject->handleRefObject.DecRefHandle();
}
}   // namespace f4m_14115b940

// @f4 0x14115ba20
// CombatBehaviorChildSelector<WeightedRandomChildSelector>::Validate   combatbehaviorflowcontrol.inl:65
namespace f4m_14115ba30 {
bool CombatBehaviorNode_Validate(void* apThis);
bool WeightedRandomChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!WeightedRandomChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_14115ba30

// @f4 0x14115ba60
// CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::Validate   combatbehaviorflowcontrol.h:73
namespace f4m_14115ba70 {
bool CombatBehaviorNode_Validate(void* apThis);
bool WeightedRandomChildSelector_Validate(void* apThis);

bool CombatBehaviorFallbackSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!WeightedRandomChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_14115ba70

// @f4 0x14115baa0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >   combatbehaviortreenode.inl:231
namespace f4m_14115bab0 {
// CombatBehaviorTreeConditionalNode_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_14115bab0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_14115bab0 {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate(const Other_14115bab0* a_other);
};

bool Object_14115bab0::CombatBehaviorTreeConditionalNode_Validate(const Other_14115bab0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_14115bab0

// @f4 0x14115bab0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorT   combatbehaviortreenode.inl:231
namespace f4m_14115bac0 {
struct Other_14115bac0
{
    uint8_t unk00[0x20];
    uint32_t state; // 0x20
};

struct Object_14115bac0
{
    bool CombatBehaviorTreeConditionalNode_Validate_2(const Other_14115bac0* other) const;
};

// Whether the other object is in state 1.
bool Object_14115bac0::CombatBehaviorTreeConditionalNode_Validate_2(const Other_14115bac0* other) const
{
    return other->state == 1;
}
}   // namespace f4m_14115bac0

// @f4 0x14115bac0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::Validate   combatbehaviortreenode.h:89
namespace f4m_14115bad0 {
// CombatBehaviorTreeNodeObjectBase_Validate: a filter's test of an object: true when both CombatBehaviorNode_Validate and WeightedRandomChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool WeightedRandomChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate(TestedObject* object)
{
    bool accepted = CombatBehaviorNode_Validate(object);
    if (!WeightedRandomChildSelector_Validate(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_14115bad0

// @f4 0x14115bb00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::Validate   combatbehaviortreenode.h:89
namespace f4m_14115bb10 {
class CombatBehaviorDiveBomb;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14115bb10

// @f4 0x14115bb10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::Validate   combatbehaviortreenode.h:89
namespace f4m_14115bb20 {
class CombatBehaviorFlyingAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14115bb20

// @f4 0x14115bb20
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::Validate   combatbehaviortreenode.h:89
namespace f4m_14115bb30 {
class CombatBehaviorGroundAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_4(CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14115bb30

// @f4 0x14115bb30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::Validate   combatbehaviortreenode.h:89
namespace f4m_14115bb40 {
class CombatBehaviorHover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_5(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14115bb40

// @f4 0x14115bb40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::Validate   combatbehaviortreenode.h:89
namespace f4m_14115bb50 {
class CombatBehaviorLand;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_6(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14115bb50

// @f4 0x14115bb50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::Validate   combatbehaviortreenode.h:89
namespace f4m_14115bb60 {
class CombatBehaviorLandNearby;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_7(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14115bb60

// @f4 0x14115bb60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::Validate   combatbehaviortreenode.h:89
namespace f4m_14115bb70 {
class CombatBehaviorOrbit;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_8(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14115bb70

// @f4 0x14115bb70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::Validate   combatbehaviortreenode.h:89
namespace f4m_14115bb80 {
class CombatBehaviorOrbitDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_9(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14115bb80

// @f4 0x14115bb80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::Validate   combatbehaviortreenode.h:89
namespace f4m_14115bb90 {
class CombatBehaviorPerchAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_10(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14115bb90

// @f4 0x14115bb90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::Validate   combatbehaviortreenode.h:89
namespace f4m_14115bba0 {
class CombatBehaviorTakeoff;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_11(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14115bba0

// @f4 0x142abde00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abde10 {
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
}   // namespace f4m_142abde10

// @f4 0x142abde30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abde40 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abde40

// @f4 0x142abde40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abde50 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abde50

// @f4 0x142abde50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142abde60 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abde60

// @f4 0x142abde60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abde70 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abde70

// @f4 0x142abde70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142abde80 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142abde80

// @f4 0x142abde80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142abde90 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142abde90

// @f4 0x142abde90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abdea0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142abdea0

// @f4 0x142abdea0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abdeb0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abdeb0

// @f4 0x142abdec0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abded0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abded0

// @f4 0x142abdee0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abdef0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abdef0

// @f4 0x142abdef0
// `dynamic initializer for 'FlightTree''   combatbehaviorflight.cpp:115
namespace f4m_142abdf00 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlight {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFlight FlightTree_f;
// vtable of CombatBehaviorTreeFlight (src: RTTI)
extern const void* const DAT_142d6f970[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_FlightTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Flight": dynamic initializer of the global CombatBehaviorTreeFlight
void InitCombatBehaviorTreeFlight()
{
    CombatBehaviorTree_ctor(&FlightTree_f, "Flight");
    FlightTree_f.vtable = DAT_142d6f970;
    atexit_f(destroy_FlightTree);
}
}   // namespace f4m_142abdf00

// @f4 0x142abdf30
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abdf40 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abdf40

// @f4 0x142abdf50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abdf60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abdf60

// @f4 0x142abdf70
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142abdf80 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142abdf80

// @f4 0x142abdf90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abdfa0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abdfa0

// @f4 0x142abdfb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abdfc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abdfc0

// @f4 0x142abdfd0
// `anonymous namespace'::`dynamic initializer for 'registerDiveBombPathController''   combatbehaviorflight.cpp:165
namespace f4m_142abdfe0 {
struct GlobalObject;
extern GlobalObject DAT_145ad9750;
void AutoRegisterCombatObject_ctor(GlobalObject* object);
void destroy_registerDiveBombPathController();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerDiveBombPathController()
{
    AutoRegisterCombatObject_ctor(&DAT_145ad9750);
    return atexit_f(destroy_registerDiveBombPathController);
}
}   // namespace f4m_142abdfe0

// @f4 0x142abdff0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abe000 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad9774;
extern float DAT_145ad9778;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad9774 = fBS2HkScaleSC_f;
	DAT_145ad9778 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abe000

// @f4 0x142abe020
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abe030 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad9764;
extern float DAT_145ad9768;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad9764 = fHk2BSScaleSC;
	DAT_145ad9768 = fHk2BSScaleSC;
}
}   // namespace f4m_142abe030

// @f4 0x142bec650
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bec660 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    volatile long refCount; // 0x08
};

// One entry of the handle table.
struct HandleEntry_142bec660
{
    ~HandleEntry_142bec660()
    {
        BSHandleRefObject* released = object;
        if (released && ((_InterlockedExchangeAdd(&released->refCount, -1) - 1) & 0x3FF) == 0)
        {
            released->DeleteThis();
        }
    }

    BSHandleRefObject* object; // 0x00
    uint64_t           unk08;
};

extern HandleEntry_142bec660 DAT_1438cd038[0x200000];

// Static destructor: releases every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x1FFFFF;
    HandleEntry_142bec660* entry = DAT_1438cd038 + 0x200000;
    do
    {
        --entry;
        entry->~HandleEntry_142bec660();
    } while (--i >= 0);
}
}   // namespace f4m_142bec660

// @f4 0x142bec6b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bec6c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bec6c0

// @f4 0x142bec6c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bec6d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bec6d0

// @f4 0x142bec6d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bec6e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bec6e0

// @f4 0x142bec6e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bec6f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bec6f0

// @f4 0x142bec6f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bec700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bec700

// @f4 0x142bec700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bec710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bec710

// @f4 0x142bec710
// `dynamic atexit destructor for 'FlightTree''
namespace f4m_142bec720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlightTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_FlightTree_2() { CombatBehaviorTree_dtor(&FlightTree_f); }
}   // namespace f4m_142bec720

// @f4 0x142bec720
// `anonymous namespace'::`dynamic atexit destructor for 'registerDiveBombPathController''
namespace f4m_142bec730 {
extern void* DAT_142d096b8[]; // ??_7?$IBSTCreator@VCombatObjectBase@@@@6B@

// src: RTTI (IBSTCreator<CombatObjectBase>: only the vtable)
struct IBSTCreator_CombatObjectBase_142bec730
{
    void** vtable;
};

extern IBSTCreator_CombatObjectBase_142bec730 DAT_145ad9750; // the creator object

// Static initialiser of the CombatObjectBase creator: installs its vtable.
void destroy_registerDiveBombPathController()
{
    DAT_145ad9750.vtable = DAT_142d096b8;
}
}   // namespace f4m_142bec730

// @f4 0x142bec730
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> >
namespace f4m_142bec740 {
// src: reasoned name (thin dispatch thunk: passes a static object's address
// to a start-up routine and lets it return straight to the caller)
extern unsigned char DAT_145ad9868[];
void BSFixedString_dtor(void* object);

void GetClassType_2_destroy_type()
{
    BSFixedString_dtor(DAT_145ad9868);
}
}   // namespace f4m_142bec740

// @f4 0x142bec740
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehavior
namespace f4m_142bec750 {
// src: reasoned name (thin dispatch thunk: passes a static object's address
// to a start-up routine and lets it return straight to the caller)
void BSFixedString_dtor(void*);
extern unsigned char DAT_145ad9858;

void GetClassType_2_destroy_type_2()
{
    BSFixedString_dtor(&DAT_145ad9858);
}
}   // namespace f4m_142bec750

// @f4 0x142bec750
// `CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpEquals> > >:
namespace f4m_142bec760 {
void BSFixedString_dtor(void* object);
extern char DAT_145ad9828;

void GetClassType_2_destroy_type_3()
{
    BSFixedString_dtor(&DAT_145ad9828);
}
}   // namespace f4m_142bec760

// @f4 0x142bec760
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec770 {
void BSFixedString_dtor(void* object);
extern char DAT_145ad97c8;

void GetClassType_2_destroy_type_4()
{
    BSFixedString_dtor(&DAT_145ad97c8);
}
}   // namespace f4m_142bec770

// @f4 0x142bec770
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec780 {
void BSFixedString_dtor(void* object);
extern char DAT_145ad97f8;

void GetClassType_2_destroy_type_5()
{
    BSFixedString_dtor(&DAT_145ad97f8);
}
}   // namespace f4m_142bec780

// @f4 0x142bec780
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec790 {
extern char DAT_145ad9818;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_6() { BSFixedString_dtor(&DAT_145ad9818); }
}   // namespace f4m_142bec790

// @f4 0x142bec790
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec7a0 {
void BSFixedString_dtor(void* object);
extern char DAT_145ad97d8;

void GetClassType_2_destroy_type_7()
{
    BSFixedString_dtor(&DAT_145ad97d8);
}
}   // namespace f4m_142bec7a0

// @f4 0x142bec7a0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec7b0 {
void BSFixedString_dtor(void* object);
extern char DAT_145ad97e8;

void GetClassType_2_destroy_type_8()
{
    BSFixedString_dtor(&DAT_145ad97e8);
}
}   // namespace f4m_142bec7b0

// @f4 0x142bec7b0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec7c0 {
extern unsigned char DAT_145ad9838[];
void BSFixedString_dtor(void*);

void GetClassType_2_destroy_type_9()
{
    BSFixedString_dtor(DAT_145ad9838);
}
}   // namespace f4m_142bec7c0

// @f4 0x142bec7c0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec7d0 {
void BSFixedString_dtor(void* object);
extern char DAT_145ad9848;

void GetClassType_2_destroy_type_10()
{
    BSFixedString_dtor(&DAT_145ad9848);
}
}   // namespace f4m_142bec7d0

// @f4 0x142bec7d0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec7e0 {
void BSFixedString_dtor(void* object);
extern char DAT_145ad97b8;

void GetClassType_2_destroy_type_11()
{
    BSFixedString_dtor(&DAT_145ad97b8);
}
}   // namespace f4m_142bec7e0

// @f4 0x142bec7e0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec7f0 {
void BSFixedString_dtor(void* object);
extern char DAT_145ad97a8;

void GetClassType_2_destroy_type_12()
{
    BSFixedString_dtor(&DAT_145ad97a8);
}
}   // namespace f4m_142bec7f0

// @f4 0x142bec7f0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec800 {
void BSFixedString_dtor(void* object);
extern char DAT_145ad9808;

void GetClassType_2_destroy_type_13()
{
    BSFixedString_dtor(&DAT_145ad9808);
}
}   // namespace f4m_142bec800

// @f4 0x142bec800
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec810 {
void BSFixedString_dtor(void* object);
extern char DAT_145ad9798;

void GetClassType_2_destroy_type_14()
{
    BSFixedString_dtor(&DAT_145ad9798);
}
}   // namespace f4m_142bec810

// @f4 0x142bec810
// `CombatBehaviorTreeValueNode<unsigned int>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec820 {
void BSFixedString_dtor(void* object);
extern char DAT_145a5c7b8;

void GetClassType_2_destroy_type_15()
{
    BSFixedString_dtor(&DAT_145a5c7b8);
}
}   // namespace f4m_142bec820

// @f4 0x142bec820
// `CombatBehaviorTreeValueNode<float>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec830 {
void BSFixedString_dtor(void* object);
extern char DAT_145a5c7c8;

void GetClassType_2_destroy_type_16()
{
    BSFixedString_dtor(&DAT_145a5c7c8);
}
}   // namespace f4m_142bec830
