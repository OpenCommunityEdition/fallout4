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
