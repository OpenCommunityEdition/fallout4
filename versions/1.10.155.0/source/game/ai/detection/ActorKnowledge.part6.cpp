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
