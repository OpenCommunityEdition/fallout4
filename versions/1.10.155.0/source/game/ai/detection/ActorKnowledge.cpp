#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "intrin.h"
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <float.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f5d110
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f5d120 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5d120

// @f4 0x140f5d160
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f5d170 {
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
}   // namespace f4m_140f5d170

// @f4 0x140f5d1c0
// <lambda_22f64589d5793bbdcd43e69bbadc6a03>::operator()   aiprocess.h:1380
namespace f4m_140f5d1d0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_22f64589_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140f5d1d0

// @f4 0x140f5d1f0
// <lambda_76f81561fe9f7b9144e2a3d0ce52334c>::operator()   aiprocess.h:1395
namespace f4m_140f5d200 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_76f81561_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140f5d200

// @f4 0x140f5d550
// ActorKnowledge::RemoveDetectionListener   actorknowledge.cpp:92
namespace f4m_140f5d560 {
// The refcounted object stored in the array.  src: reasoned name
class RefObject
{
public:
    virtual void Slot0();                          // 0x00
    virtual void Slot1();                          // 0x08
    virtual void Slot2();                          // 0x10
    virtual void Slot3();                          // 0x18
    virtual void OnRemoved(void* pOwner);          // 0x20
};

// The pointer array (BSTArray layout).  src: reasoned name
struct RefArray
{
    RefObject** m_ppData;  // 0x00
    uint32_t m_uiCapacity; // 0x08
    uint32_t m_auUnk00C;   // 0x0c
    uint32_t m_uiSize;     // 0x10
};

// The owner of the array and its lock.  src: reasoned name
struct Owner
{
    uint8_t m_auUnk000[0x30];
    RefArray m_kArray;     // 0x30
    uint8_t m_auUnk048[0x08];
    BSSpinLock m_kLock;    // 0x50
};

extern "C" void BSSpinLock_Lock(BSSpinLock* pLock, uint32_t uiFlags);
extern "C" void BSTArray_RemoveFast(RefArray* pArray, uint32_t uiIndex, uint32_t uiCount);

static __forceinline void Unlock(BSSpinLock* pLock)
{
    uint32_t uiOldCount = pLock->lockCount;
    uint32_t uiNewCount = uiOldCount - 1;
    if (uiNewCount == 0)
    {
        pLock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&pLock->lockCount, uiNewCount, uiOldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&pLock->lockCount);
    }
}

struct LockRef
{
    BSSpinLock* m_pLock;
};

void ActorKnowledge_RemoveDetectionListener(Owner* pOwner, RefObject* pObject)
{
    {
        LockRef kLock = { &pOwner->m_kLock };
        BSSpinLock_Lock(kLock.m_pLock, 0);
        RefArray* pArray = &pOwner->m_kArray;
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < pArray->m_uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (pArray->m_ppData[i] == pObject)
                uiIndex = i;
        }
        if (uiIndex != 0xFFFFFFFF)
        {
            pObject->OnRemoved(pOwner);
            BSTArray_RemoveFast(pArray, uiIndex, 1);
        }
        if (kLock.m_pLock != NULL)
            Unlock(kLock.m_pLock);
    }
}
}   // namespace f4m_140f5d560

// @f4 0x140f5d760
// ActorKnowledge::CheckUpdateDetectionState   actorknowledge.cpp:143
namespace f4m_140f5d770 {
extern float AITimer_fTimer;

struct Timestamp
{
    float seconds;
};

struct TimedTarget
{
    uint8_t unk00[0x48];
    Timestamp expiry;
};

struct TimedOwner
{
    uint8_t unk00[0x28];
    TimedTarget* target;

    bool ActorKnowledge_CheckUpdateDetectionState();
};

bool TimedOwner::ActorKnowledge_CheckUpdateDetectionState()
{
    if (target)
    {
        Timestamp t = target->expiry;
        if (!(AITimer_fTimer - t.seconds > 0.0f))
            return false;
    }
    return true;
}
}   // namespace f4m_140f5d770

// @f4 0x140f5d7a0
// ActorKnowledge::UpdateDetectionState   actorknowledge.cpp:151
namespace f4m_140f5d7b0 {
extern "C" void ActorKnowledge_QueueDetectionListenerUpdate(void* self);
extern "C" float DAT_142c4b1f4;

struct RefCounted_140f5d7b0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_140f5d7b0 {
    uint8_t unk00[0x28];
    RefCounted_140f5d7b0* ptr28;
    uint8_t unk30[0x10];
    uint32_t field40;
    uint8_t unk44[8];
    uint32_t field4c;
};

extern "C" void ActorKnowledge_UpdateDetectionState(Cls_140f5d7b0* self, RefCounted_140f5d7b0* ptr)
{
    RefCounted_140f5d7b0* old = self->ptr28;
    if (old != ptr) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        self->ptr28 = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                reinterpret_cast<void(*)(RefCounted_140f5d7b0*)>(old->vtable[1])(old);
            }
        }
    }
    float f = DAT_142c4b1f4;
    self->field4c = *reinterpret_cast<uint32_t*>(&f);
    if (self->field40 != 0) {
        ActorKnowledge_QueueDetectionListenerUpdate(self);
    }
}
}   // namespace f4m_140f5d7b0

// @f4 0x140f5d810
// ActorKnowledge::SetDetectionState   actorknowledge.cpp:162
namespace f4m_140f5d820 {
// An intrusively reference-counted object: the vtable sits at offset zero and
// the reference count follows it. Releasing the last reference disposes it.
struct RefCountedObject {
    virtual void Unk0() = 0;
    virtual void Dispose() = 0;

    volatile long refCount;
};

// Owner of a counted pointer. The pointer lives at 0x28; 0x40 gates a refresh.
struct CountedPointerOwner {
    char pad00[0x28];
    RefCountedObject* pointer;
    char pad30[0x40 - 0x28 - sizeof(RefCountedObject*)];
    int refresh;
    char pad44[0x48 - 0x40 - sizeof(int)];
};

void ActorKnowledge_QueueDetectionListenerUpdate(CountedPointerOwner* owner);

// Replaces the owned reference, disposing the old object when its last
// reference goes away, and refreshes the owner when requested.
void ActorKnowledge_SetDetectionState(CountedPointerOwner* owner, RefCountedObject* newValue)
{
    RefCountedObject* oldValue = owner->pointer;
    if (oldValue != newValue) {
        if (newValue) {
            _InterlockedIncrement(&newValue->refCount);
        }
        owner->pointer = newValue;
        if (oldValue) {
            if (_InterlockedDecrement(&oldValue->refCount) == 0) {
                oldValue->Dispose();
            }
        }
    }
    if (owner->refresh) {
        ActorKnowledge_QueueDetectionListenerUpdate(owner);
    }
}
}   // namespace f4m_140f5d820

// @f4 0x140f5d860
// ActorKnowledge::ClearDetectionState   actorknowledge.cpp:171
namespace f4m_140f5d870 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedObject_140882d70 {
public:
    virtual ~CountedObject_140882d70();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object holding a counted reference at +0x28.
struct HolderAt18_140882d70 {
    char unk00[0x28];
    CountedObject_140882d70* object;  // 28
};

// src: reasoned name (a reset, written out). Forgets the reference at +0x28 and releases it.
void ActorKnowledge_ClearDetectionState(HolderAt18_140882d70* holder)
{
    CountedObject_140882d70* held = holder->object;
    if (held) {
        holder->object = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }
}
}   // namespace f4m_140f5d870

// @f4 0x140f5d9d0
// ActorKnowledge::LoadGame   actorknowledge.cpp:336
namespace f4m_140f5d9e0 {
struct MemoryManager;
struct SaveStream;
// Small state block restored by AITimeStamp_LoadGame.
struct LoadedState
{
    uint8_t data[4];
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void BGSLoadGameBuffer_LoadFormID(SaveStream* stream, uint32_t* formID);
void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* data, uint32_t size, uint32_t elementSize);
void AITimeStamp_LoadGame(LoadedState* state, SaveStream* stream);

// Allocates memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Reference-counted engine object (NiRefObject: count at 0x08, slot 1 deletes it).
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 0x08
};

// Optional sub-record (0x58 bytes, game heap).
struct SubRecord : NiRefObject
{
    uint8_t pad10[0x58 - 0x10];
};

SubRecord* DetectionState_ctor(SubRecord* memory);
void DetectionState_LoadGame(SubRecord* record, SaveStream* stream);

// Counted pointer (NiPointer).
template <class T>
struct NiPointer
{
    T* object;

    NiPointer& operator=(T* newObject)
    {
        T* oldObject = object;
        if (oldObject != newObject)
        {
            if (newObject)
                _InterlockedIncrement(&newObject->refCount);
            object = newObject;
            if (oldObject && !_InterlockedDecrement(&oldObject->refCount))
                oldObject->DeleteThis();
        }
        return *this;
    }
};

// A record restored from a save game.
struct SavedRecord
{
    uint8_t pad00[0x10];
    uint32_t firstID;              // 0x10
    uint32_t secondID;             // 0x14
    uint8_t pad18[0x28 - 0x18];
    NiPointer<SubRecord> sub;      // 0x28
    uint8_t pad30[0x48 - 0x30];
    uint32_t value;                // 0x48
    LoadedState state;             // 0x4c

    void ActorKnowledge_LoadGame(SaveStream* stream);
};

// Loads the record's ids, value and state, then the optional sub-record.
void SavedRecord::ActorKnowledge_LoadGame(SaveStream* stream)
{
    BGSLoadGameBuffer_LoadFormID(stream, &firstID);
    BGSLoadGameBuffer_LoadFormID(stream, &secondID);
    BGSLoadGameBuffer_LoadDataEndian(stream, &value, 4, 4);
    AITimeStamp_LoadGame(&state, stream);
    bool hasSub = false;
    BGSLoadGameBuffer_LoadDataEndian(stream, &hasSub, 1, 1);
    if (hasSub)
    {
        SubRecord* memory = (SubRecord*)GameHeapAllocate(sizeof(SubRecord));
        sub = memory ? DetectionState_ctor(memory) : 0;
        DetectionState_LoadGame(sub.object, stream);
    }
}
}   // namespace f4m_140f5d9e0

// @f4 0x140f5ddf0
// ActorKnowledge::QueueDetectionRequest   actorknowledge.cpp:225
namespace f4m_140f5de00 {
struct Arg {
    void* p;
};

extern void* pDetectionManager;

bool DetectionManager_QueueDetectionRequest(void*, Arg, uint32_t);

bool ActorKnowledge_QueueDetectionRequest(Arg a, uint32_t b)
{
    return DetectionManager_QueueDetectionRequest(pDetectionManager, a, b);
}
}   // namespace f4m_140f5de00

// @f4 0x140f5e020
// ActorKnowledge::QueueDetectionListenerUpdate   actorknowledge.cpp:285
namespace f4m_140f5e030 {
extern uint32_t ActorKnowledge_QueuedDetectionListenerLock;
extern long DAT_145ad48ec;
extern uint64_t* ActorKnowledge_QueuedDetectionListenerArray;
extern uint32_t DAT_145ad48f8;
extern uint32_t DAT_145ad4900;
extern void* DAT_142c4a948;

extern void BSSpinLock_Lock(void* a1, const char* a2);
extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);

struct BSTArrayAllocatorFunctor_140f5e030 {
    void* vftable;
    void* m_allocator;
};

void ActorKnowledge_QueueDetectionListenerUpdate(uint64_t a1) {
    BSSpinLock_Lock(&ActorKnowledge_QueuedDetectionListenerLock, 0);
    uint32_t size = DAT_145ad4900;
    uint32_t found = 0xFFFFFFFF;
    uint32_t i = 0;
    if (size != 0) {
        uint64_t* data = ActorKnowledge_QueuedDetectionListenerArray;
        do {
            if (found != 0xFFFFFFFF) {
                break;
            }
            if (*data == a1) {
                found = i;
            }
            ++i;
            ++data;
        } while (i < size);
        if (found != 0xFFFFFFFF) {
            goto unlock;
        }
    }
    {
        BSTArrayAllocatorFunctor_140f5e030 functor;
        functor.vftable = &DAT_142c4a948;
        functor.m_allocator = &ActorKnowledge_QueuedDetectionListenerArray;
        uint32_t idx = BSTArrayBase_AddUninitialized(&DAT_145ad4900, &functor, DAT_145ad48f8, 8);
        if (idx != 0xFFFFFFFF) {
            uint64_t* dst = ActorKnowledge_QueuedDetectionListenerArray + idx;
            if (dst) {
                *dst = a1;
                if (a1) {
                    _InterlockedIncrement((long*)((char*)a1 + 8));
                }
            }
        }
    }
unlock:
    long lockCount = DAT_145ad48ec;
    if (lockCount - 1 == 0) {
        ActorKnowledge_QueuedDetectionListenerLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145ad48ec, 0, lockCount);
    } else {
        _InterlockedDecrement(&DAT_145ad48ec);
    }
}
}   // namespace f4m_140f5e030

// @f4 0x140f5e130
// <lambda_9a28fc3d2bfe9d49e552d8df59f24232>::operator()   actorknowledge.cpp:118
namespace f4m_140f5e140 {
struct Cls_140f5e140 {
    void* unk00;
    uint8_t* unk08;
    void* unk10;
    int* unk18;
};

extern "C" int lambda_9a28fc3d_op_call(Cls_140f5e140* self, void** a2, uint8_t* a3)
{
    void* rcx = *a2;
    void* rax = self->unk00;
    void** r9 = *reinterpret_cast<void***>(rcx);
    void* rdx = *reinterpret_cast<void**>(rax);
    int eax = reinterpret_cast<int(*)(void*, void*)>(r9[2])(rcx, rdx);
    if (eax != 0 && *self->unk08 == 0) {
        int* rcx2 = self->unk18;
        if (eax > *rcx2) {
            *rcx2 = eax;
        }
    } else {
        void* rcx3 = *a2;
        void* rdx3 = self->unk10;
        void** rax3 = *reinterpret_cast<void***>(rcx3);
        reinterpret_cast<void(*)(void*, void*)>(rax3[4])(rcx3, rdx3);
        *a3 = 1;
    }
    return 1;
}
}   // namespace f4m_140f5e140

// @f4 0x140f5e1b0
// <lambda_d59aa8360fbfc91a171b163bd3e0ddd4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f5e1c0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d59aa836_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5e1c0

// @f4 0x140f5e230
// <lambda_17705738110af52fc47dd39f1b302530>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f5e240 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_17705738_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5e240

// @f4 0x140f5e2c0
// <lambda_583890d7ab72ff5550359335096366cc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f5e2d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_583890d7_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f5e2d0

// @f4 0x140f5e2e0
// <lambda_583890d7ab72ff5550359335096366cc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f5e2f0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_583890d7(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f5e2f0

// @f4 0x140f5e330
// <lambda_0271a65b91124005d611eb579e05ab67>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f5e340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0271a65b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f5e340

// @f4 0x140f5e380
// <lambda_0271a65b91124005d611eb579e05ab67>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f5e390 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0271a65b(ManagedObject* const& object)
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
}   // namespace f4m_140f5e390

// @f4 0x140f5e420
// <lambda_1bc1e0fb638251a1b18ea9d6f6d84627>::operator()   aiprocess.h:1441
namespace f4m_140f5e430 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_1bc1e0fb_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f5e430

// @f4 0x140f5e460
// <lambda_a1a85ba520a6633fffc698e882cc69ac>::operator()   aiprocess.h:1453
namespace f4m_140f5e470 {
void BSTArray_Add_2(void* apArg1);

int lambda_a1a85ba5_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140f5e470

// @f4 0x140f5e4a0
// <lambda_d55cf89dfbcc721710696ae0e95f05b6>::operator()   aiprocess.h:1441
namespace f4m_140f5e4b0 {
struct Form_140f5e4b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f5e4b0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140f5e4b0** form);

struct Functor_140f5e4b0
{
    const uint8_t* formType;
    Collector_140f5e4b0** collector;

    uint32_t operator()(Form_140f5e4b0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_d55cf89d_op_call(Functor_140f5e4b0* self, Form_140f5e4b0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f5e4b0

// @f4 0x140f5e4d0
// BSTArray<NiPointer<ActorKnowledge>,BSTArrayHeapAllocator>::Add<ActorKnowledge *>   bstarray.inl:629
namespace f4m_140f5e4e0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_3(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140f5e4e0

// @f4 0x140f5e540
// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::Add<DetectionListener *>   bstarray.inl:629
namespace f4m_140f5e550 {
struct DetectionListener { // src: PDB 1.10.155
    char pad[8];
    volatile long refCount; // +8 m_uiRefCount
};

// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct DetectionListenerArray {
    DetectionListener** buffer; // +0x00 pBuffer
    unsigned int allocSize;     // +0x08 iAllocSize
    unsigned int pad;           // +0x0c
    char base;                  // +0x10 BSTArrayBase
};

// The allocator functor passed to BSTArrayBase::AddUninitialized. // src: PDB 1.10.155
struct DetectionListenerAllocatorFunctor {
    const void* vftable;
    DetectionListenerArray* owner;
};

extern const unsigned char DAT_142c4a948[]; // allocator functor vftable

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
extern unsigned int BSTArrayBase_AddUninitialized(void* base, void* functor, unsigned int allocSize, unsigned int elemSize);

// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::Add<DetectionListener *>  // src: PDB 1.10.155
unsigned int BSTArray_Add_4(DetectionListenerArray* array, DetectionListener* value)
{
    DetectionListenerAllocatorFunctor functor;
    functor.vftable = &DAT_142c4a948;
    functor.owner = array;
    unsigned int index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocSize, 8u);
    if (index != 0xFFFFFFFFu) {
        DetectionListener** slot = &array->buffer[index];
        if (slot != nullptr) {
            *slot = value;
            if (value != nullptr)
                _InterlockedIncrement(&value->refCount);
        }
    }
    return index;
}
}   // namespace f4m_140f5e550

// @f4 0x140f5e7a0
// Find<NiPointer<ActorKnowledge>,ArrayEqualFunctor<NiPointer<ActorKnowledge>,ActorKnowledge *>,BSTArrayHeapAllocator,ActorKnowledge *>   bstarrayalg.h:197
namespace f4m_140f5e7b0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_f(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140f5e7b0

// @f4 0x140f5e7f0
// Find<NiPointer<DetectionListener>,ArrayEqualFunctor<NiPointer<DetectionListener>,DetectionListener *>,BSTArrayHeapAllocator,DetectionListener *>   bstarrayalg.h:197
namespace f4m_140f5e800 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_2(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140f5e800

// @f4 0x140f5e840
// Find<NiPointer<DetectionListener>,BSTArrayHeapAllocator,DetectionListener *>   bstarrayalg.h:220
namespace f4m_140f5e850 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_3(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f5e850

// @f4 0x140f5e890
// IsInArray<NiPointer<ActorKnowledge>,ArrayEqualFunctor<NiPointer<ActorKnowledge>,ActorKnowledge *>,BSTArrayHeapAllocator,ActorKnowledge *>   bstarrayalg.h:305
namespace f4m_140f5e8a0 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    bool IsInArray_f(void* const& value) const;
};

bool PointerArray::IsInArray_f(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex != -1;
}
}   // namespace f4m_140f5e8a0

// @f4 0x140f5e8f0
// IsInArray<NiPointer<ActorKnowledge>,BSTArrayHeapAllocator,ActorKnowledge *>   bstarrayalg.h:310
namespace f4m_140f5e900 {
// Private type for IsInArray_2 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_2(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140f5e900

// @f4 0x140f5e950
// IsInArray<NiPointer<DetectionListener>,ArrayEqualFunctor<NiPointer<DetectionListener>,DetectionListener *>,BSTArrayHeapAllocator,DetectionListener *>   bstarrayalg.h:305
namespace f4m_140f5e960 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_3(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140f5e960

// @f4 0x140f5e9b0
// IsInArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator,DetectionListener *>   bstarrayalg.h:310
namespace f4m_140f5e9c0 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_4(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140f5e9c0

// @f4 0x140f5ea10
// BSTArray<NiPointer<ActorKnowledge>,BSTArrayHeapAllocator>::BSTArray<NiPointer<ActorKnowledge>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140f5ea20 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140f5ea20

// @f4 0x140f5ea30
// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140f5ea40 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140f5ea40

// @f4 0x140f5eac0
// BSTArray<NiPointer<ActorKnowledge>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<ActorKnowledge>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f5ead0 {
struct RefBase_140f5ead0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140f5ead0 { RefBase_140f5ead0* obj; };

struct ScrapArr_140f5ead0 {
    Elem_140f5ead0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140f5ead0::BSTArray_dtor() {
    Elem_140f5ead0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_140f5ead0

// @f4 0x140f5eb30
// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f5eb40 {
struct RefBase_140f5eb40 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140f5eb40 { RefBase_140f5eb40* obj; };

struct ScrapArr_140f5eb40 {
    Elem_140f5eb40* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_2();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140f5eb40::BSTArray_dtor_2() {
    Elem_140f5eb40* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_140f5eb40

// @f4 0x140f5ebe0
// ActorKnowledge::~ActorKnowledge
namespace f4m_140f5ebf0 {
extern "C" void BSTArray_dtor_2(void* self);
extern "C" void* DAT_142c4cc38;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct NiRefObject_140f5ebf0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_140f5ebf0 {
    void* vtable;
    uint8_t unk08[0x20];
    NiRefObject_140f5ebf0* refObj;
    uint8_t unk30[0x30];
};

extern "C" void ActorKnowledge_dtor(Cls_140f5ebf0* self)
{
    BSTArray_dtor_2(reinterpret_cast<uint8_t*>(self) + 0x30);
    NiRefObject_140f5ebf0* ref = self->refObj;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(void*)>(vt[1])(ref);
        }
    }
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_140f5ebf0

// @f4 0x140f5ec30
// NiPointer<DetectionState>::operator=   nismartpointer.h:155
namespace f4m_140f5ec40 {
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
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140f5ec40

// @f4 0x140f5ed20
// NiPointer<ActorKnowledge>::`scalar deleting destructor'
namespace f4m_140f5ed30 {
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

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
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
}   // namespace f4m_140f5ed30

// @f4 0x140f5ed90
// NiPointer<DetectionListener>::`scalar deleting destructor'
namespace f4m_140f5eda0 {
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

void* NiPointer_scalar_deleting_destructor_2(void** self, uint32_t flags) {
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
}   // namespace f4m_140f5eda0

// @f4 0x140f5ee00
// ActorKnowledge::`scalar deleting destructor'
namespace f4m_140f5ee10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    unsigned char m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* BSTArray_dtor_2(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ActorKnowledge_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTArray_dtor_2(&apArg1->m30, apArg2);
    if (apArg1->m28 != 0)
    {
        Object2* value2 = apArg1->m28;
        if (_InterlockedDecrement((long*)&apArg1->m28->m8) == 0)
        {
            value2->vf1();
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace f4m_140f5ee10

// @f4 0x140f5ee90
// BSTArray<NiPointer<ActorKnowledge>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f5eea0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140f5eea0

// @f4 0x140f5eed0
// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f5eee0 {
struct NiPointerDetectionListener;  // NiPointer<DetectionListener>

// BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>
struct NiPointerDetectionListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerDetectionListenerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<DetectionListener>) */);
}
}   // namespace f4m_140f5eee0

// @f4 0x140f5ef10
// BSTArray<NiPointer<ActorKnowledge>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f5ef20 {
struct RefBase_140f5ef20 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140f5ef20 {
    RefBase_140f5ef20* obj;
};
struct Elem16_140f5ef20 {
    RefBase_140f5ef20* obj;
    uint64_t unk08;
};

struct ScrapArr_140f5ef20 {
    Elem8_140f5ef20* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140f5ef20::BSTArray_Clear(bool freeMem) {
    Elem8_140f5ef20* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f5ef20

// @f4 0x140f5ef90
// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f5efa0 {
struct RefBase_140f5efa0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140f5efa0 {
    RefBase_140f5efa0* obj;
};
struct Elem16_140f5efa0 {
    RefBase_140f5efa0* obj;
    uint64_t unk08;
};

struct ScrapArr_140f5efa0 {
    Elem8_140f5efa0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_2(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140f5efa0::BSTArray_Clear_2(bool freeMem) {
    Elem8_140f5efa0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f5efa0

// @f4 0x140f5f010
// BSTArray<NiPointer<ActorKnowledge>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f5f020 {
// Object with an intrusive reference count at 0x08.
struct RefCounted
{
    virtual ~RefCounted();
    virtual void DeleteThis();

    long refCount;  // 0x08

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
};

// Array of counted pointers.
struct RefArray
{
    RefCounted** items;
};

// Drops the references held by count entries starting at first.
void BSTArray_DestructItems(RefArray* array, uint32_t first, uint32_t count)
{
    RefCounted** item = &array->items[first];
    for (uint32_t i = 0; i < count; ++i, ++item) {
        if (*item)
            (*item)->DecRef();
    }
}
}   // namespace f4m_140f5f020

// @f4 0x140f5f060
// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f5f070 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_2(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140f5f070

// @f4 0x140f5f0e0
// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140f5f0f0 {
struct NiPointerDetectionListener;  // NiPointer<DetectionListener>

// BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>
struct NiPointerDetectionListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerDetectionListenerArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<DetectionListener>) */);
}
}   // namespace f4m_140f5f0f0

// @f4 0x140f5f130
// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140f5f140 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class DetectionListener : public NiRefObject {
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

// BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>
struct NiPointerDetectionListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140f5f140
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerDetectionListenerArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<DetectionListener>* items = (NiPointer<DetectionListener>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<DetectionListener>();
            }
            size = 0;
        }
    } else {
        NiPointer<DetectionListener>* items = (NiPointer<DetectionListener>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<DetectionListener>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<DetectionListener>));
        size -= count;
    }
}
}   // namespace f4m_140f5f140

// @f4 0x140f5f210
// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140f5f220 {
class DetectionListener;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140f5f220
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<DetectionListener> > BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<DetectionListener> >);
}   // namespace f4m_140f5f220

// @f4 0x140f5f280
// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140f5f290 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr_140f5f290 {
    ~SmartPtr_140f5f290()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr_140f5f290* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr_140f5f290* ptr;
};

struct SmartPtrArray {
    Iterator BSTArray_RemoveFast_2(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr_140f5f290* Data() { return static_cast<SmartPtr_140f5f290*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::BSTArray_RemoveFast_2(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr_140f5f290();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr_140f5f290));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140f5f290

// @f4 0x140f5f340
// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140f5f350 {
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

// A BSTArray of counted pointers.
struct PointerArray_140f5f350 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_140f5f350::BSTArray_RemoveFast(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_140f5f350

// @f4 0x142ab2670
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab2680 {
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
}   // namespace f4m_142ab2680

// @f4 0x142ab26a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab26b0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab26b0

// @f4 0x142ab26b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab26c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab26c0

// @f4 0x142ab26c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab26d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab26d0

// @f4 0x142ab26d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab26e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab26e0

// @f4 0x142ab26e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab26f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab26f0

// @f4 0x142ab26f0
// `dynamic initializer for 'ActorKnowledge::QueuedDetectionListenerArray''   actorknowledge.cpp:25
namespace f4m_142ab2700 {
extern unsigned char ActorKnowledge_QueuedDetectionListenerArray[];
extern unsigned char DAT_145ad4900[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_QueuedDetectionListenerArray();

void init_QueuedDetectionListenerArray()
{
    BSTArrayHeapAllocator_ctor(ActorKnowledge_QueuedDetectionListenerArray);
    BSTArrayBase_ctor(DAT_145ad4900);
    atexit_f(destroy_QueuedDetectionListenerArray);
}
}   // namespace f4m_142ab2700

// @f4 0x142ab2720
// `dynamic initializer for 'ActorKnowledge::QueuedDetectionListenerLock''   actorknowledge.cpp:24
namespace f4m_142ab2730 {
extern uint32_t DAT_145ad48ec;

void init_QueuedDetectionListenerLock()
{
    DAT_145ad48ec = 0;
}
}   // namespace f4m_142ab2730

// @f4 0x142ab2730
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab2740 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab2740

// @f4 0x142ab2750
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab2760 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab2760

// @f4 0x142ab2770
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab2780 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab2780

// @f4 0x142ab2780
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab2790 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab2790

// @f4 0x142ab27a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab27b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab27b0

// @f4 0x142ab27c0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab27d0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab27d0

// @f4 0x142ab27e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab27f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab27f0

// @f4 0x142ab2800
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab2810 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab2810

// @f4 0x142ab2820
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab2830 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad4924;
extern float DAT_145ad4928;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad4924 = fBS2HkScaleSC_f;
    DAT_145ad4928 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab2830

// @f4 0x142ab2850
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab2860 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad4914;
extern float DAT_145ad4918;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad4914 = fHk2BSScaleSC;
    DAT_145ad4918 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab2860

// @f4 0x142be6c10
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be6c20 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be6c20

// @f4 0x142be6c70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be6c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be6c80

// @f4 0x142be6c80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be6c90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be6c90

// @f4 0x142be6c90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be6ca0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be6ca0

// @f4 0x142be6ca0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be6cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be6cb0

// @f4 0x142be6cb0
// `dynamic atexit destructor for 'ActorKnowledge::QueuedDetectionListenerArray''
namespace f4m_142be6cc0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_145ad4900;
extern void* ActorKnowledge_QueuedDetectionListenerArray;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void destroy_QueuedDetectionListenerArray()
{
    Object* value7 = (Object*)ActorKnowledge_QueuedDetectionListenerArray;
    if (ActorKnowledge_QueuedDetectionListenerArray != 0)
    {
        Object* value6 = (Object*)ActorKnowledge_QueuedDetectionListenerArray;
        if (DAT_145ad4900 != 0)
        {
            void* value = ActorKnowledge_QueuedDetectionListenerArray;
            int value2 = DAT_145ad4900;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&ActorKnowledge_QueuedDetectionListenerArray);
        DAT_145ad4900 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DAT_145ad4900);
    BSTArrayHeapAllocator_dtor(&ActorKnowledge_QueuedDetectionListenerArray);
}
}   // namespace f4m_142be6cc0
