#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140f3c9c0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140f3c9d0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f3c9d0

// @f4 0x140f3c9e0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140f3c9f0 {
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
}   // namespace f4m_140f3c9f0

// @f4 0x140f3ca20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140f3ca30 {
// lambda_3917b636_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f3ca30 { int value; };
Self140f3ca30* lambda_3917b636_ctor(Self140f3ca30* self, Self140f3ca30* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f3ca30

// @f4 0x140f3ca30
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f3ca40 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3ca40

// @f4 0x140f3ca80
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f3ca90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f3ca90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f3ca90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f3ca90* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140f3ca90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140f3ca90** item)
{
    EntryManager140f3ca90* manager = DAT_1458cd0a0;
    Entry140f3ca90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f3ca90

// @f4 0x140f3cc60
// MovementPlannerAgentWarp::~MovementPlannerAgentWarp   movementplanneragentwarp.cpp:86
namespace f4m_140f3cc70 {
extern "C" void BSActorPathingMessageQueue_scalar_deleting_destructor(void* self, int flag);
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void IMovementInterface_dtor(void* self);
extern "C" void MovementPlannerAgent_dtor(void* self);
extern "C" uint8_t IMovementSetWarp_TypeString[];
extern "C" uint8_t DAT_142d488c8[];
extern "C" uint8_t DAT_142d48940[];
extern "C" uint8_t DAT_142d48968[];
extern "C" uint8_t DAT_142d48888[];

struct Cls_140f3cc70 {
    void* vtbl00;
    uint8_t unk08[0x10];
    void* vtbl18;
    void* vtbl20;
    uint8_t unk28[0x70];
    void* unk98;
    void* unka0;
    void* unka8;
};

struct RefCounted_140f3cc70 {
    volatile long refCount;
};

extern "C" void MovementPlannerAgentWarp_dtor(Cls_140f3cc70* self)
{
    self->vtbl00 = DAT_142d488c8;
    self->vtbl18 = DAT_142d48940;
    self->vtbl20 = DAT_142d48968;

    void* p = self->unka8;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[4])(p, IMovementSetWarp_TypeString);
        self->unka8 = nullptr;
    }

    void* pa0 = self->unka0;
    if (pa0 != nullptr) {
        RefCounted_140f3cc70* rc = reinterpret_cast<RefCounted_140f3cc70*>(pa0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_destructor(pa0, 1);
        }
    }

    void* p98 = self->unk98;
    if (p98 != nullptr) {
        RefCounted_140f3cc70* rc = reinterpret_cast<RefCounted_140f3cc70*>(p98);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_destructor(p98, 1);
        }
    }

    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 0x58);
    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);

    self->vtbl20 = DAT_142d48888;
    IMovementInterface_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);

    MovementPlannerAgent_dtor(self);
}
}   // namespace f4m_140f3cc70

// @f4 0x140f3cd30
// MovementPlannerAgentWarp::RegisterWithController   movementplanneragentwarp.cpp:129
namespace f4m_140f3cd40 {
class MovementPlannerArbiter;

extern const void* IMovementSetWarp_TypeString;  // an interface id

struct Registry_14253b350 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPlannerArbiter's vtable); the function's name is not known. Keeps the registry it is given at +0xa8 and
// asks it (its second virtual function) for the interface IMovementSetWarp_TypeString, stored at +0x20.
void MovementPlannerAgentWarp_RegisterWithController(MovementPlannerArbiter* object, Registry_14253b350* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_14253b350**>(bytes + 0xa8) = registry;
    registry->Find(&IMovementSetWarp_TypeString, bytes + 0x20);
}
}   // namespace f4m_140f3cd40

// @f4 0x140f3cd60
// MovementPlannerAgentWarp::UnregisterWithController   movementplanneragentwarp.cpp:140
namespace f4m_140f3cd70 {
class MovementPlannerArbiter;

extern const void* IMovementSetWarp_TypeString;

struct Registry_14253b380 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementPlannerArbiter's vtable); the function's name is not known. Withdraws the interface IMovementSetWarp_TypeString from the
// registry kept at +0xa8 (its fifth virtual function) and forgets the registry.
void MovementPlannerAgentWarp_UnregisterWithController(MovementPlannerArbiter* object)
{
    Registry_14253b380*& registry = *reinterpret_cast<Registry_14253b380**>(reinterpret_cast<char*>(object) + 0xa8);
    if (registry) {
        registry->Remove(&IMovementSetWarp_TypeString);
        registry = 0;
    }
}
}   // namespace f4m_140f3cd70

// @f4 0x140f3cda0
// MovementPlannerAgentWarp::Init   movementplanneragentwarp.cpp:151
namespace f4m_140f3cdb0 {
// MovementPlannerAgentWarp_Init: MovementPlannerAgentWarp, virtual function slot 7. Resolves the controlled
// object by form ID; when it exists, caches it as an actor (null if it is not one) and records
// whether that actor fails the movement check.

class Actor;

class TESForm
{
public:
    unsigned char pad00[0x1a];
    uint8_t formType;
};

TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);
bool Actor_CanWarpOnPathFailure(Actor* a_actor);

class MovementAgent
{
public:
    virtual void Unk_00();
    virtual uint32_t GetFormID();
};

class MovementPlannerAgentWarp
{
public:
    virtual void Unk_00();

    void MovementPlannerAgentWarp_Init();

    void* unk08;
    MovementAgent* agent;
    unsigned char pad18[0x78];
    Actor* actor;
    unsigned char pad98[0x29];
    bool cannotMove;
};

void MovementPlannerAgentWarp::MovementPlannerAgentWarp_Init()
{
    TESForm* form = TESForm_GetFormByNumericID(agent->GetFormID());
    if (form) {
        Actor* found = form->formType == 0x41 ? reinterpret_cast<Actor*>(form) : 0;
        actor = found;
        cannotMove = !Actor_CanWarpOnPathFailure(found);
    }
}
}   // namespace f4m_140f3cdb0

// @f4 0x140f3cdf0
// MovementPlannerAgentWarp::Kill   movementplanneragentwarp.cpp:165
namespace f4m_140f3ce00 {
void MovementPlannerAgentWarp_Kill(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x90) = 0;
}
}   // namespace f4m_140f3ce00

// @f4 0x140f3ce10
// MovementPlannerAgentWarp::GetAgentType   movementplanneragentwarp.cpp:94
namespace f4m_140f3ce20 {
extern int DAT_145ad3b98;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementPlannerAgentWarp_GetAgentType()
{
    if ((DAT_145ad3b98 & 1) == 0)
    {
        DAT_145ad3b98 = DAT_145ad3b98 | 1;
        BSFixedString_ctor(typeString_f, "FailSafe Warp");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140f3ce20

// @f4 0x140f3ce70
// MovementPlannerAgentWarp::QClassAgentType   movementplanneragentwarp.cpp:102
namespace f4m_140f3ce80 {
extern int DAT_145ad3b98;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementPlannerAgentWarp_QClassAgentType()
{
    if ((DAT_145ad3b98 & 1) == 0)
    {
        DAT_145ad3b98 = DAT_145ad3b98 | 1;
        BSFixedString_ctor(typeString_f, "FailSafe Warp");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140f3ce80

// @f4 0x140f3ced0
// MovementPlannerAgentWarp::GetAgentSaveType   movementplanneragentwarp.cpp:111
namespace f4m_140f3cee0 {
unsigned char MovementPlannerAgentWarp_GetAgentSaveType()
{
    return 0x8b;
}
}   // namespace f4m_140f3cee0

// @f4 0x140f3cee0
// MovementPlannerAgentWarp::QClassAgentSaveType   movementplanneragentwarp.cpp:119
namespace f4m_140f3cef0 {
// MovementPlannerAgentWarp_QClassAgentSaveType: returns the constant 139 in an 8-bit result.
unsigned char MovementPlannerAgentWarp_QClassAgentSaveType()
{
	return 139;
}
}   // namespace f4m_140f3cef0

// @f4 0x140f3d7c0
// MovementPlannerAgentWarp::UpdateLargeDelta   movementplanneragentwarp.cpp:388
namespace f4m_140f3d7d0 {
class MovementPlannerAgentWarp;

// src: RTTI (slot 3 of MovementPlannerAgentWarp's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementPlannerAgentWarp_UpdateLargeDelta(MovementPlannerAgentWarp* object)
{
}
}   // namespace f4m_140f3d7d0

// @f4 0x140f3da40
// MovementPlannerAgentWarp::OnNewPath   movementplanneragentwarp.cpp:585
namespace f4m_140f3da50 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

// PathingRequestStopMoving::GetClassType  // src: PDB 1.10.155
extern unsigned int PathingRequestStopMoving_GetClassType(void);

// BSPathingRequest  // src: PDB 1.10.155
struct BSPathingRequest
{
    virtual void slot0() = 0;
    virtual unsigned int GetType() const = 0;
};

// BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct PathingRequestPtr
{
    BSPathingRequest* pPtr; // 0x00
};

// MovementPlannerAgentWarp  // src: PDB 1.10.155
class MovementPlannerAgentWarp
{
public:
    char pad0[0x90];
    int eState;                      // 0x90
    unsigned int uiPathFailureCount; // 0x94
    BSSpinLock Lock;                 // 0x98

    // OnNewPath  // src: PDB 1.10.155
    void OnNewPath(const PathingRequestPtr* aspRequest);
};

// Holds the warp agent's spin lock for the duration of the call.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(MovementPlannerAgentWarp* self) : lock(&self->Lock) {}
};

// MovementPlannerAgentWarp::OnNewPath  // src: PDB 1.10.155
void MovementPlannerAgentWarp::OnNewPath(const PathingRequestPtr* aspRequest)
{
    LockHolder holder(this);
    BSSpinLock_Lock(holder.lock, nullptr);

    unsigned int requestType = aspRequest->pPtr->GetType();
    if (requestType != PathingRequestStopMoving_GetClassType() && this->eState == 3)
        this->eState = 4;

    if (holder.lock != nullptr)
    {
        long lockCount = (long)holder.lock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            holder.lock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&holder.lock->lockCount);
        }
    }
}
}   // namespace f4m_140f3da50

// @f4 0x140f3dad0
// MovementPlannerAgentWarp::OnPathComplete   movementplanneragentwarp.cpp:599
namespace f4m_140f3dae0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// The spin lock released by hand; the last release of the owning thread clears the owner first.
inline void ReleaseWarpLock(BSSpinLock* lock) throw()
{
    if (lock) {
        uint32_t count = lock->lockCount;
        uint32_t remaining = count - 1;
        if (remaining == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// src: reasoned layout from this function: an object whose slot 1 gives a 32-bit kind
class WarpEventSource {
public:
    virtual void v00();
    virtual uint32_t GetKind();
};

// src: reasoned layout from this function: the event, its source first
struct WarpEvent {
    WarpEventSource* source;
};

uint32_t PathingRequestStopMoving_GetClassType();  // the kind this agent waits for

// src: RTTI (.?AVMovementPlannerAgentWarp@@); fields from this function
class MovementPlannerAgentWarpLockView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();

    uint8_t unk08[0x90];
    BSSpinLock lock;   // 98
};

// src: reasoned (the lock held for the function, released by hand)
struct WarpLockHolder {
    BSSpinLock* lock;
};

// src: RTTI (slot 3 of MovementPlannerAgentWarp's vtable); the function's name is not known. Under the lock at
// +0x98, calls slot 6 when the event's source kind differs from PathingRequestStopMoving_GetClassType's.
void MovementPlannerAgentWarp_OnPathComplete(MovementPlannerAgentWarpLockView* agent, WarpEvent* event)
{
    WarpLockHolder holder;
    holder.lock = &agent->lock;
    BSSpinLock_Lock(holder.lock, 0);
    if (event->source->GetKind() != PathingRequestStopMoving_GetClassType()) {
        agent->v06();
    }
    ReleaseWarpLock(holder.lock);
}
}   // namespace f4m_140f3dae0

// @f4 0x140f3db60
// MovementPlannerAgentWarp::OnCommandModeTravel   movementplanneragentwarp.cpp:612
namespace f4m_140f3db70 {
void MovementPlannerAgentWarp_OnCommandModeTravel(void* self)
{
    *reinterpret_cast<uint32_t*>(static_cast<unsigned char*>(self) + 0x94) = 0;
}
}   // namespace f4m_140f3db70

// @f4 0x140f3db80
// MovementPlannerAgentWarp::SaveGame   movementplanneragentwarp.cpp:621
namespace f4m_140f3db90 {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, 4 and 11 a 32-bit value)
class WarpSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void WriteID(uint32_t value);
};

// src: reasoned layout from this function: the warp target, its ID at +0x14
struct WarpTarget {
    uint8_t unk00[0x14];
    uint32_t id;   // 14
};

// src: RTTI (.?AVMovementPlannerAgentWarp@@); fields from this function
struct MovementPlannerAgentWarpView {
    uint8_t unk00[0x28];
    uint8_t unk28[0x30];    // 28 (a saved location)
    uint8_t unk58[0x30];    // 58 (a saved location)
    float unk88;            // 88
    uint32_t unk8C;
    WarpTarget* target;     // 90
    uint8_t unk98[0x18];
    uint32_t unkB0;         // B0
    uint32_t unkB4;         // B4
};

void BSPathingLocation_Write(void* location, WarpSaveStream* stream);  // saves a location

// src: RTTI (slot 11 of MovementPlannerAgentWarp's vtable); the function's name is not known. Saves the locations at
// +0x28 and +0x58, the float at +0x88, the target's ID (0 without one) and the values at +0xB0 and +0xB4.
void MovementPlannerAgentWarp_SaveGame(MovementPlannerAgentWarpView* agent, WarpSaveStream* stream)
{
    BSPathingLocation_Write(agent->unk28, stream);
    BSPathingLocation_Write(agent->unk58, stream);
    stream->WriteFloat(agent->unk88);
    stream->WriteID(agent->target ? agent->target->id : 0);
    stream->WriteUInt32(agent->unkB0);
    stream->WriteUInt32(agent->unkB4);
}
}   // namespace f4m_140f3db90

// @f4 0x140f3dc10
// MovementPlannerAgentWarp::LoadGame   movementplanneragentwarp.cpp:634
namespace f4m_140f3dc20 {
struct EffectTransform;

struct LoadBuffer
{
    const void* const* dispatch;

    void ReadFloat(float& value)
    {
        typedef void (*Read)(LoadBuffer*, float*);
        reinterpret_cast<Read>(dispatch[1])(this, &value);
    }

    void ReadWord(uint32_t& value)
    {
        typedef void (*Read)(LoadBuffer*, uint32_t*);
        reinterpret_cast<Read>(dispatch[4])(this, &value);
    }

    void ReadFormId(uint32_t& id)
    {
        typedef void (*Read)(LoadBuffer*, uint32_t*);
        reinterpret_cast<Read>(dispatch[12])(this, &id);
    }
};

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t loadState;
    uint8_t type;
};

Form* TESForm_GetFormByNumericID(uint32_t id);
bool Actor_CanWarpOnPathFailure(Form* actor);
void BSPathingLocation_Read(EffectTransform* transform, LoadBuffer* buffer);

struct EffectState
{
    template <class T>
    T& FieldAt(size_t offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset);
    }

    void LoadBase(LoadBuffer* buffer)
    {
        struct BaseState
        {
            const void* const* dispatch;
        };
        BaseState& base = FieldAt<BaseState>(0x20);
        typedef void (*Load)(BaseState*, LoadBuffer*);
        reinterpret_cast<Load>(base.dispatch[6])(&base, buffer);
    }
};

void MovementPlannerAgentWarp_LoadGame(EffectState* state, LoadBuffer* buffer)
{
    state->LoadBase(buffer);
    BSPathingLocation_Read(&state->FieldAt<EffectTransform>(0x28), buffer);
    BSPathingLocation_Read(&state->FieldAt<EffectTransform>(0x58), buffer);
    buffer->ReadFloat(state->FieldAt<float>(0x88));

    uint32_t actorId;
    buffer->ReadFormId(actorId);
    Form* actor = TESForm_GetFormByNumericID(actorId);
    state->FieldAt<Form*>(0x90) = actor ? (actor->type == 0x41 ? actor : 0) : 0;

    uint32_t mode;
    buffer->ReadWord(mode);
    state->FieldAt<uint32_t>(0xb0) = mode;
    buffer->ReadWord(state->FieldAt<uint32_t>(0xb4));

    Form* owner = state->FieldAt<Form*>(0x90);
    if (owner)
        state->FieldAt<bool>(0xc1) = !Actor_CanWarpOnPathFailure(owner);
    if (state->FieldAt<uint32_t>(0xb0) == 2)
        state->FieldAt<uint32_t>(0xb0) = 1;
}
}   // namespace f4m_140f3dc20

// @f4 0x140f3e2f0
// MovementPlannerAgentWarp::BuildForwardRequest   movementplanneragentwarp.cpp:480
namespace f4m_140f3e300 {
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
        T* pOld = pPtr;
        if (pOld != apPtr)
        {
            pPtr = apPtr;
            apPtr = pOld;
        }
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

class BSPathingAvoidNode;
class BSTArrayHeapAllocator;

template <class T, class Allocator>
class BSTArrayRefCounted
{
public:
    void DecRefCount();
};

struct BSPathingRestrictions
{
    BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>* pAvoidNodes;   // +00
};

struct BSPathingSearchParameters
{
    char pad00[0x10];
};

struct BSPathingActorAttributes
{
    float fUnk00;                     // +00
    char pad04[0x1c - 0x04];
    char cUnk1C;                      // +1C
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyInto(BSPathingRequest* apRequest) const;   // name is a guess

    char pad10[0x98 - 0x10];
    BSPathingRestrictions Restrictions;            // +98
    char padA0[0xb0 - 0xa0];
    BSPathingSearchParameters SearchParameters;    // +B0
    BSPathingActorAttributes ActorAttributes;      // +C0
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key Key;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(Key aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xc];
    unsigned int uiCapacity;          // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;                 // +18
    char pad20[0x620 - 0x20];
    Entry* pEntries;                  // +620
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingRequest>, 64, BSTSingletonImplicit> PathingRequestFactory;

extern "C" const float DAT_143799ed0;

class MovementPlannerAgentWarp
{
private:
    bool BuildForwardRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspOutRequest, const BSPathingRequest& arPreviousRequest);
};

// src: PC_PDB_2019 0x140f3e300
bool MovementPlannerAgentWarp::BuildForwardRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspOutRequest, const BSPathingRequest& arPreviousRequest)
{
    const unsigned int uiType = arPreviousRequest.GetType();
    BSPathingRequest* pRequest = 0;
    const PathingRequestFactory::Entry* pEntry = BSTSingletonImplicit<PathingRequestFactory>::QInstance().Find(uiType);
    if (pEntry)
    {
        const IBSTCreator<BSPathingRequest>* pCreator = pEntry->pValue;
        if (pCreator)
            pRequest = pCreator->Create();
    }
    aspOutRequest = pRequest;

    const bool bResult = aspOutRequest.get() != 0;
    if (bResult)
    {
        arPreviousRequest.CopyInto(aspOutRequest.get());
        BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>*& rpAvoidNodes = aspOutRequest->Restrictions.pAvoidNodes;
        if (rpAvoidNodes)
        {
            BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>* pAvoidNodes = rpAvoidNodes;
            rpAvoidNodes = 0;
            pAvoidNodes->DecRefCount();
        }
        aspOutRequest->ActorAttributes.fUnk00 = DAT_143799ed0;
        aspOutRequest->ActorAttributes.cUnk1C = 11;
    }
    return bResult;
}
}   // namespace f4m_140f3e300

// @f4 0x140f3e440
// <lambda_df918afb0362f0d8f847d4067f8a212d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f3e450 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_df918afb_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3e450

// @f4 0x140f3e4c0
// <lambda_c02cab9e6586e7356908770a71d4677b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f3e4d0 {
// lambda_c02cab9e_op_call: visitor body. Registers each visited item under the visitor's ID in the
// global table. Returns false.

struct RegistryTable
{
    void BSResource_Streamer_RescheduleEntry_3(void* a_item, unsigned int a_id);
};

struct GlobalRegistry
{
    unsigned char pad000[0x200];
    RegistryTable table;
};

extern GlobalRegistry* DAT_1438ccfd0;

struct RegisterItemsVisitor
{
    bool lambda_c02cab9e_op_call(void** a_item);

    unsigned int id;
};

bool RegisterItemsVisitor::lambda_c02cab9e_op_call(void** a_item)
{
    void* item = *a_item;
    if (item) {
        DAT_1438ccfd0->table.BSResource_Streamer_RescheduleEntry_3(item, id);
    }
    return false;
}
}   // namespace f4m_140f3e4d0

// @f4 0x140f3e550
// <lambda_2b1331f66542bc670ec6de51c5a9399c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f3e560 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2b1331f6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f3e560

// @f4 0x140f3e570
// <lambda_2b1331f66542bc670ec6de51c5a9399c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f3e580 {
extern unsigned __int64 DAT_1438ccfd8;

// Forces an entry into the static tri-shape database. // src: PDB 1.10.155
extern "C" void BSResource_EntryDB_Force(unsigned __int64 aSingleton, void* aHandle);

// src: PDB 1.10.155  <lambda_2b1331f66542bc670ec6de51c5a9399c>::<helper_func_cdecl>
char lambda_2b1331f6(void* aHandle) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, aHandle);
    return 1;
}
}   // namespace f4m_140f3e580

// @f4 0x140f3e5c0
// <lambda_e0d9fdf6c0868881692395717a5ddde3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f3e5d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e0d9fdf6_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f3e5d0

// @f4 0x140f3e610
// <lambda_e0d9fdf6c0868881692395717a5ddde3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f3e620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e0d9fdf6(ManagedObject* const& object)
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
}   // namespace f4m_140f3e620

// @f4 0x140f3e690
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::Add<NiPoint3 const &,float,float,enum BSPathingAvoidNode::AVOID_NODE_TYPE>   bstarray.inl:665
namespace f4m_140f3e6a0 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0xc];
	float f18;
	float f1c;
	unsigned int u20;
};



unsigned int BSTArray_Add(Object* apThis, Arg1* apArg1, float afArg2, float afArg3, unsigned int auiArg4)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm38(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm38, v0, 0x24);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->f18 = afArg2;
	v2->f1c = afArg3;
	v2->u20 = (unsigned int)auiArg4;
	}
	}
	return v1;
}
}   // namespace f4m_140f3e6a0

// @f4 0x140f3e740
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::ConstructItems<NiPoint3 const &,float,float,enum BSPathingAvoidNode::AVOID_NODE_TYPE>   bstarray.inl:1394
namespace f4m_140f3e750 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class BSPathingAvoidNode {
public:
    enum AVOID_NODE_TYPE : int;
private:
    NiPoint3 Point1, Point2;
    float fRadius, fCost;
    AVOID_NODE_TYPE eType;
public:
    BSPathingAvoidNode(const NiPoint3& point, float radius, float cost, AVOID_NODE_TYPE type)
        : Point1(point), fRadius(radius), fCost(cost), eType(type) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3);
};

template<> template<>
// src: PC_PDB_2019 0x140f3e750
void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<const NiPoint3&, float, float, BSPathingAvoidNode::AVOID_NODE_TYPE>(
    unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0, float aP1, float aP2, BSPathingAvoidNode::AVOID_NODE_TYPE aP3)
{
    BSPathingAvoidNode* next = static_cast<BSPathingAvoidNode*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingAvoidNode(aP0, aP1, aP2, aP3);
}
}   // namespace f4m_140f3e750

// @f4 0x140f3e8a0
// BSPathingStreamRead::ReadEnum<enum MovementPlannerAgentWarp::STATE>   bspathingstream.h:142
namespace f4m_140f3e8b0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source140f3e8b0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source140f3e8b0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_140f3e8b0

// @f4 0x140f3e8d0
// AutoRegisterCreator<MovementPlannerAgentWarp,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementPlannerAgentWarp,BSTCreateFactoryManager<BSFixedString,MovementAgent   bstcreatefactory.h:124
namespace f4m_140f3e8e0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPlannerAgentWarp;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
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
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_140f3e8e0

// @f4 0x140f3e920
// AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp,   bstfactory.h:205
namespace f4m_140f3e930 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPlannerAgentWarp;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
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
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140f3e930

// @f4 0x140f3e970
// AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>::AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>   movementagent.h:166
namespace f4m_140f3e980 {
// Vtables stored into the object during construction.
extern void* DAT_142d489e0;
extern void* DAT_142d48a20;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142d489e0;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_142d48a20;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_140f3e980

// @f4 0x140f3eab0
// AutoRegisterCreator<MovementPlannerAgentWarp,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140f3eac0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentWarp;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementPlannerAgentWarp@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3eac0

// @f4 0x140f3eb00
// AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140f3eb10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentWarp;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3eb10

// @f4 0x140f3eb50
// AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>::`scalar deleting destructor'
namespace f4m_140f3eb60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentWarp;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementPlannerAgentWarp@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementPlannerAgentWarp@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp> : public AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3eb60

// @f4 0x140f3eba0
// BSTDerivedCreator<MovementPlannerAgentWarp,MovementAgent>::`scalar deleting destructor'
namespace f4m_140f3ebb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementPlannerAgentWarp;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3ebb0

// @f4 0x140f3ebf0
// IMovementSetWarp::`scalar deleting destructor'
namespace f4m_140f3ec00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetWarp, vtable slot 0 is its scalar deleting destructor)
class IMovementSetWarp
{
public:
	virtual ~IMovementSetWarp() { IMovementInterface_dtor(this); }

	void* IMovementSetWarp_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementSetWarp::IMovementSetWarp_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementSetWarp::~IMovementSetWarp();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f3ec00

// @f4 0x140f3ec50
// MovementPlannerAgentWarp::`scalar deleting destructor'
namespace f4m_140f3ec60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementPlannerAgentWarp;

void MovementPlannerAgentWarp_dtor(MovementPlannerAgentWarp* object);  // MovementPlannerAgentWarp's destructor

// src: RTTI (slot 0 of MovementPlannerAgentWarp's vtable, .?AVMovementPlannerAgentWarp@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementPlannerAgentWarp* object, unsigned int flags)
{
    MovementPlannerAgentWarp_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3ec60

// @f4 0x140f3ecb0
// MovementPlannerAgentWarp::AllowPlayerDialogueWarping   movementplanneragentwarp.h:123
namespace f4m_140f3ecc0 {
struct Obj {
    char m_pad[0xa0];
    unsigned char m_value;
};

void MovementPlannerAgentWarp_AllowPlayerDialogueWarping(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140f3ecc0

// @f4 0x140f3ecc0
// BSTDerivedCreator<MovementPlannerAgentWarp,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_140f3ecd0 {
class MemoryManager;
class MovementPlannerAgentWarp;
class MovementAgent;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MovementPlannerAgentWarp* MovementPlannerAgentWarp_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> {
public:
    virtual ~BSTDerivedCreator();
    virtual MovementPlannerAgentWarp* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MovementPlannerAgentWarp* BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xc8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return MovementPlannerAgentWarp_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140f3ecd0

// @f4 0x140f3ed10
// BSTDerivedCreator<MovementPlannerAgentWarp,MovementAgent>::Destroy   bstcreatefactory.h:111
namespace f4m_140f3ed20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementPlannerAgentWarp;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f3ed20

// @f4 0x140f3ed30
// BSPathingSolution::GetFirstLoadedVirtualNode   bspathingsolution.h:548
namespace f4m_140f3ed40 {
// src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode
{
public:
    unsigned __int64 data[7];
};

struct NodeArray_140f3ed40
{
    unsigned int capacity;
    union
    {
        BSVirtualPathingNode* heap;
        char local[2 * sizeof(BSVirtualPathingNode)];
    } storage;
    unsigned int size;

    const BSVirtualPathingNode* QBuffer() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const BSVirtualPathingNode*>(storage.local) : storage.heap;
    }

    const BSVirtualPathingNode& operator[](unsigned int index) const { return QBuffer()[index]; }
};

// src: RTTI
class BSPathingSolution
{
public:
    unsigned int refCount;
    NodeArray_140f3ed40 VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;

    const BSVirtualPathingNode* GetLastLoadedVirtualNode() const;
};

// src: PC_PDB_2019 0x140f3ed40
const BSVirtualPathingNode* BSPathingSolution::GetLastLoadedVirtualNode() const
{
    if (iFirstLoadedVirtualNodeIndex >= 0)
        return &VirtualPathingNodes[iFirstLoadedVirtualNodeIndex];
    return 0;
}
}   // namespace f4m_140f3ed40

// @f4 0x140f3ed60
// BSPathingSolution::GetLastLoadedVirtualNode   bspathingsolution.h:555
namespace f4m_140f3ed70 {
struct Elem_140f3ed70 {
    char data[0x38];
};

#pragma pack(push, 4)
struct Holder_140f3ed70 {
    char pad0[8];
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t pad1;
    union {
        char inlineData[0x7c];
        Elem_140f3ed70* external;
    };
    uint32_t index;

    Elem_140f3ed70* Current()
    {
        Elem_140f3ed70* result = 0;
        if ((int32_t)index >= 0) {
            Elem_140f3ed70* base;
            if (isLocal) {
                base = (Elem_140f3ed70*)inlineData;
            } else {
                base = external;
            }
            result = &base[index];
        }
        return result;
    }
};

#pragma pack(pop)

Elem_140f3ed70* BSPathingSolution_GetLastLoadedVirtualNode(Holder_140f3ed70* self)
{
    return self->Current();
}
}   // namespace f4m_140f3ed70

// @f4 0x140f3ed90
// BSVirtualPathingNode::GetLocation   bsvirtualpathingnode.h:114
namespace f4m_140f3eda0 {
void* BSVirtualPathingNode_GetLocation(void* value)
{
    return value;
}
}   // namespace f4m_140f3eda0

// @f4 0x140f3eda0
// BSPathingActorAttributes::QAllowWarpOnConsecutiveFailure   bspathingactorattributes.h:191
namespace f4m_140f3edb0 {
struct Object_140f3edb0
{
    uint32_t BSPathingActorAttributes_QAllowWarpOnConsecutiveFailure() const;

    uint8_t unk00[0x18];
    uint32_t unkBits : 10; // 0x18
    uint32_t flag : 1;    // bit 10
};

// Returns flag bit 10.
uint32_t Object_140f3edb0::BSPathingActorAttributes_QAllowWarpOnConsecutiveFailure() const
{
    return flag;
}
}   // namespace f4m_140f3edb0

// @f4 0x140f3edb0
// BSPathingRequest::QAllowWarpOnConsecutiveFailure   bspathingrequest.h:324
namespace f4m_140f3edc0 {
struct Obj {
    char m_pad_0x0[0xd8];
    unsigned m_value;
};

unsigned BSPathingRequest_QAllowWarpOnConsecutiveFailure(Obj* self) { return (self->m_value >> 10) & 1; }
}   // namespace f4m_140f3edc0

// @f4 0x142aaf870
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aaf880 {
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
}   // namespace f4m_142aaf880

// @f4 0x142aaf8a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aaf8b0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aaf8b0

// @f4 0x142aaf8b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aaf8c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aaf8c0

// @f4 0x142aaf8c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aaf8d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aaf8d0

// @f4 0x142aaf8d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aaf8e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aaf8e0

// @f4 0x142aaf8e0
// `dynamic initializer for 'IMovementSetWarp::TypeString''   movementplanneragentwarp.cpp:44
namespace f4m_142aaf8f0 {
class BSFixedString;

extern BSFixedString IMovementSetWarp_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetWarpFixedString()
{
    BSFixedString_ctor(&IMovementSetWarp_TypeString, "IMovementSetWarp");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_142aaf8f0

// @f4 0x142aaf910
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aaf920 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aaf920

// @f4 0x142aaf930
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aaf940 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aaf940

// @f4 0x142aaf950
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aaf960 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aaf960

// @f4 0x142aafa80
// `anonymous namespace'::`dynamic initializer for 'bWarpOnConsecutiveFailuresSC''   movementplanneragentwarp.cpp:50
namespace f4m_142aafa90 {
// dynamic initializer for 'bWarpOnConsecutiveFailuresSC'  // src: PDB 1.10.155

extern unsigned int tls_index;            // thread-local guard index
extern __declspec(thread) int etMemContextS;  // dynamic-initialization guard
extern void* SettingT_pCollection;                   // INISettingCollection instance
extern unsigned char DAT_143799e98[];         // bWarpOnConsecutiveFailuresSC

void SettingT_InitCollection();                 // initialize the settings collection
__int64 atexit_f(__int64);       // register an atexit callback
void destroy_bWarpOnConsecutiveFailuresSC();                 // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_bWarpOnConsecutiveFailuresSC()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_InitCollection();
    void* collection = SettingT_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_143799e98);

    __int64 destructor = (__int64)&destroy_bWarpOnConsecutiveFailuresSC;
    etMemContextS = savedGuard;
    return atexit_f(destructor);
}
}   // namespace f4m_142aafa90

// @f4 0x142aafae0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aafaf0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aafaf0

// @f4 0x142aafb00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aafb10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aafb10

// @f4 0x142aafb90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aafba0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aafba0

// @f4 0x142aafbb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aafbc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aafbc0

// @f4 0x142aafd20
// `anonymous namespace'::`dynamic initializer for 'iWarpMaxPathFailureCountSC''   movementplanneragentwarp.cpp:51
namespace f4m_142aafd30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143799eb0;   // INISetting "iWarpMaxPathFailureCount:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iWarpMaxPathFailureCountSC();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iWarpMaxPathFailureCount:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iWarpMaxPathFailureCount:Pathfinding" (the key of the setting at DAT_143799eb0)
void InitINISetting_iWarpMaxPathFailureCount_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143799eb0);
    etMemContextS = uiSaved;
    atexit_f(destroy_iWarpMaxPathFailureCountSC);
}
}   // namespace f4m_142aafd30

// @f4 0x142aafd80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aafd90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad3b84;
extern float DAT_145ad3b88;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad3b84 = fBS2HkScaleSC_f;
	DAT_145ad3b88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aafd90

// @f4 0x142aafdb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aafdc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad3b74;
extern float DAT_145ad3b78;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad3b74 = fHk2BSScaleSC;
	DAT_145ad3b78 = fHk2BSScaleSC;
}
}   // namespace f4m_142aafdc0

// @f4 0x142be54d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be54e0 {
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
void DestroyNiPtrArray_142be54e0() {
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
}   // namespace f4m_142be54e0

// @f4 0x142be5530
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be5540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be5540

// @f4 0x142be5540
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be5550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be5550

// @f4 0x142be5550
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be5560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be5560

// @f4 0x142be5560
// `dynamic atexit destructor for 'IMovementSetWarp::TypeString''
namespace f4m_142be5570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetWarp_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&IMovementSetWarp_TypeString); }
}   // namespace f4m_142be5570

// @f4 0x142be5570
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementPathManagerAgentFailSafeWarp''
namespace f4m_142be5580 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3b68;

void destroy_autoRegisterMovementPathManagerAgentFailSafeWarp()
{
    DAT_145ad3b68 = &DAT_142c69048;
}
}   // namespace f4m_142be5580

// @f4 0x142be5580
// `anonymous namespace'::`dynamic atexit destructor for 'bWarpOnConsecutiveFailuresSC''
namespace f4m_142be5590 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143799e98;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bWarpOnConsecutiveFailures:Pathfinding" (the key of the setting at DAT_143799e98)
void DestroyINISetting_bWarpOnConsecutiveFailures_Pathfinding()
{
	DAT_143799e98 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143799e98));
	Setting_dtor(&DAT_143799e98);
}
}   // namespace f4m_142be5590

// @f4 0x142be55c0
// `anonymous namespace'::`dynamic atexit destructor for 'fMinFailureDistanceSC''
namespace f4m_142be55d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143799f10;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMinFailureDistance:Pathfinding" (the key of the setting at DAT_143799f10)
void DestroyINISetting_fMinFailureDistance_Pathfinding()
{
	DAT_143799f10 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143799f10));
	Setting_dtor(&DAT_143799f10);
}
}   // namespace f4m_142be55d0

// @f4 0x142be5600
// `anonymous namespace'::`dynamic atexit destructor for 'fWarpMaxTimeSC''
namespace f4m_142be5610 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143799ef8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWarpMaxTime:Pathfinding" (the key of the setting at DAT_143799ef8)
void DestroyINISetting_fWarpMaxTime_Pathfinding()
{
	DAT_143799ef8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143799ef8));
	Setting_dtor(&DAT_143799ef8);
}
}   // namespace f4m_142be5610

// @f4 0x142be5640
// `anonymous namespace'::`dynamic atexit destructor for 'fWarpPathOffsetSC''
namespace f4m_142be5650 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143799ee0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWarpPathOffset:Pathfinding" (the key of the setting at DAT_143799ee0)
void DestroyINISetting_fWarpPathOffset_Pathfinding()
{
	DAT_143799ee0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143799ee0));
	Setting_dtor(&DAT_143799ee0);
}
}   // namespace f4m_142be5650

// @f4 0x142be5680
// `anonymous namespace'::`dynamic atexit destructor for 'fWarpRequestActorRadiusSC''
namespace f4m_142be5690 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143799ec8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWarpRequestActorRadius:Pathfinding" (the key of the setting at DAT_143799ec8)
void DestroyINISetting_fWarpRequestActorRadius_Pathfinding()
{
	DAT_143799ec8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143799ec8));
	Setting_dtor(&DAT_143799ec8);
}
}   // namespace f4m_142be5690

// @f4 0x142be56c0
// `anonymous namespace'::`dynamic atexit destructor for 'iWarpMaxPathFailureCountSC''
namespace f4m_142be56d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143799eb0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iWarpMaxPathFailureCount:Pathfinding" (the key of the setting at DAT_143799eb0)
void DestroyINISetting_iWarpMaxPathFailureCount_Pathfinding()
{
	DAT_143799eb0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143799eb0));
	Setting_dtor(&DAT_143799eb0);
}
}   // namespace f4m_142be56d0

// @f4 0x142be5700
// `MovementPlannerAgentWarp::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142be5710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142be5710
