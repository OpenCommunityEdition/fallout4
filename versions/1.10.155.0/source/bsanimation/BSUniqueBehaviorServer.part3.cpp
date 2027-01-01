#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <cstdint>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <Windows.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141717810
// UniqueBehaviorServer::InitSDM   bsuniquebehaviorserver.cpp:159
namespace f4m_141717820 {
// The engine's thread-local guard word used during initialisation.
extern "C" __declspec(thread) uint32_t etMemContextS;

// Runs the guarded initialisation step.  src: reasoned name
extern "C" void BSTSingletonSDMBase_InitSDM();

// Builds the shared object.  src: reasoned name
extern "C" void* CleanupQueue_ctor(void* descriptor);

// The lazily created shared object.
// src: shared symbol map
extern "C" void* DAT_145b05780;

// The descriptor handed to the builder.
// src: shared symbol map
extern "C" char DAT_145b05800[];

// Creates the shared object once, under the thread-local guard.
// src: reasoned name
void SharedObject_EnsureCreated()
{
    struct TlsState { uint32_t saved; };
    TlsState state;
    state.saved = etMemContextS;
    etMemContextS = 0x73;

    BSTSingletonSDMBase_InitSDM();

    if (DAT_145b05780 == NULL)
        DAT_145b05780 = CleanupQueue_ctor(DAT_145b05800);

    etMemContextS = state.saved;
}
}   // namespace f4m_141717820

// @f4 0x141718b20
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,128,0>,BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,6   bstlocklessqueue.h:386
namespace f4m_141718b30 {
struct BehaviorGraphQueueItem {
    void* object;

    BehaviorGraphQueueItem() : object(0) {}
};

struct BehaviorGraphPointerQueue {
    BehaviorGraphQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    BehaviorGraphPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add(BehaviorGraphPointerQueue* queue, BehaviorGraphQueueItem* item);

// src: Reasoned from the BehaviorGraphQueuePolicy caller and the BSTLocklessQueue object layout.
struct BehaviorGraphObjectQueue {
    BehaviorGraphQueueItem data[64];
    BehaviorGraphPointerQueue queued;
    BehaviorGraphPointerQueue free;

    BehaviorGraphObjectQueue();
};

BehaviorGraphObjectQueue::BehaviorGraphObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add(&free, &data[i]);
}
}   // namespace f4m_141718b30

// @f4 0x141718e80
// BSScrapArray<LoadedBehavior>::~BSScrapArray<LoadedBehavior>
namespace f4m_141718e90 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_141718e90

// @f4 0x1417196c0
// UniqueBehaviorServerHelper::`scalar deleting destructor'
namespace f4m_1417196d0 {
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void BSTScatterTableBase_dtor_2(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_145b05778;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* UniqueBehaviorServerHelper_scalar_deleting_destructor(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_dtor(p + 0x48);
    BSTScatterTableBase_dtor_2(p + 0x18);
    DAT_145b05778 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1417196d0

// @f4 0x14171a030
// BSTSingletonSDMOpStaticBuffer<UniqueBehaviorServerHelper>::Destroy   bstsingleton.h:225
namespace f4m_14171a040 {
struct Object;

struct Member18_Object
{
	char data[0x30];
};

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Member48_Object k48;
};

extern unsigned __int64 DAT_145b05778;
unsigned __int64 BSTScatterTableBase_dtor(void*);
unsigned __int64 BSTScatterTableBase_dtor_2(void*);

void BSTSingletonSDMOpStaticBuffer_Destroy(Object* apThis)
{
	unsigned __int64 r0 = BSTScatterTableBase_dtor(&apThis->k48);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSTScatterTableBase_dtor_2(&apThis->k18);
	unsigned __int64 v1 = r1;
	DAT_145b05778 = 0;
}
}   // namespace f4m_14171a040

// @f4 0x14171a330
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_14171a340 {
// Returns the string "DeferredDeleter:hkbBehaviorGraph".  src: STRING "DeferredDeleter:hkbBehaviorGraph"
const char* GetDeferredDeleterHkbBehaviorGraphName()
{
    return "DeferredDeleter:hkbBehaviorGraph";
}
}   // namespace f4m_14171a340

// @f4 0x14171ac90
// BSTSingletonSDM<UniqueBehaviorServerHelper,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14171aca0 {
// A managed array block owned by the global registry.  The two release
// routines clear the slot count, the entry data and the backing store.
struct ManagedArray {
    uint32_t field00;
    uint32_t count;
    uint8_t  field08[0x18];
    void*    data;
    uint8_t  field28[8];
};

// The global registry holds two such blocks, reached at +0x18 and +0x48.
struct GlobalRegistry {
    uint8_t      field00[0x18];
    ManagedArray entries;
    ManagedArray misc;
};

extern GlobalRegistry* DAT_145b05778;

void BSTScatterTableBase_dtor(ManagedArray* block);
void BSTScatterTableBase_dtor_2(ManagedArray* block);

// Drops the two managed blocks of the global registry and clears the pointer.
// src: reasoned name (global teardown / reset)
void BSTSingletonSDM_KillSDM_2()
{
    GlobalRegistry* registry = DAT_145b05778;
    if (registry) {
        BSTScatterTableBase_dtor(&registry->misc);
        BSTScatterTableBase_dtor_2(&registry->entries);
        DAT_145b05778 = nullptr;
    }
}
}   // namespace f4m_14171aca0

// @f4 0x14171ad00
// BSTSingletonSDMBase<BSTSDMTraits<UniqueBehaviorServerHelper,BSTSingletonSDMOpStaticBuffer<UniqueBehaviorServerHelper> > >::KillSDM   bstsingleton.h:128
namespace f4m_14171ad10 {
struct Manager_145b05778 {
    char unk00[0x18];
    char first[0x30];   // 18
    char second[8];     // 48
};

extern Manager_145b05778* DAT_145b05778;

void BSTScatterTableBase_dtor(void* part);
void BSTScatterTableBase_dtor_2(void* part);

// src: reasoned; tears down the global manager two parts and clears the global. Name unknown.
void BSTSingletonSDMBase_KillSDM()
{
    Manager_145b05778* manager = DAT_145b05778;
    if (manager) {
        BSTScatterTableBase_dtor(manager->second);
        BSTScatterTableBase_dtor_2(manager->first);
        DAT_145b05778 = 0;
    }
}
}   // namespace f4m_14171ad10

// @f4 0x14171ae30
// QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,64>::Pop   ideferreddeleter.h:294
namespace f4m_14171ae40 {
class hkbBehaviorGraph : public hkReferencedObject {
};

struct BSTSmartPointerHavokRefCount {
    static void Acquire(hkbBehaviorGraph *p) throw() { p->addReference(); }
    static void Release(hkbBehaviorGraph *p) throw() {
        if (p) p->removeReference();
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() { RefCount::Release(_ptr); }
    const BSTSmartPointer &operator=(const BSTSmartPointer &aRhs) throw();
    BSTSmartPointer &operator=(T *apRhs) throw() {
        if (_ptr != apRhs) {
            T *old = _ptr;
            if (apRhs) RefCount::Acquire(apRhs);
            _ptr = apRhs;
            RefCount::Release(old);
        }
        return *this;
    }
    T *_ptr;
};

typedef BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> GraphPtr;

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void *apBlock) const throw();
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page *next;
    };
    Page *head;
    Page **nextLink;
    Page *tail;
    Page *freePages;
    T *pEnd;
    T *pBegin;
    unsigned size;
    char pad[0x78 - 0x34];

    __forceinline void PopFront() throw() {
        pBegin->~T();
        ++pBegin;
        if (pBegin >= head->items + N) {
            Page *n = head->next;
            if (head == tail) {
                pEnd = 0;
                pBegin = 0;
                nextLink = &head;
                tail = 0;
            } else {
                pBegin = reinterpret_cast<T *>(n);
            }
            this->Deallocate(head);
            head = n;
        }
        --size;
    }
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M>
class PtrMultiProdCons {
public:
    T *Next() throw();
    void Add(T *apElement) throw();
    char storage[0x600];
};

template <class T, unsigned N, unsigned M>
class ObjMultiProdCons {
public:
    char items[N * sizeof(T)];
    PtrMultiProdCons<T, N * 2, M> Queue;
    PtrMultiProdCons<T, N * 2, M> FreeQueue;

    __forceinline bool Pop(T &arItem) throw() {
        T *p = Queue.Next();
        if (p) {
            arItem = *p;
            *p = 0;
            FreeQueue.Add(p);
            return true;
        }
        return false;
    }
};
}

template <class T, unsigned N>
class QueueWithOverflow {
public:
    BSTLocklessQueue::ObjMultiProdCons<T, N, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;

    bool Pop(T &arItem) throw();
};

// src: PC_PDB_2019 0x14171ae40
template <>
bool QueueWithOverflow<GraphPtr, 64>::Pop(GraphPtr &arItem) throw() {
    bool popped = false;
    if (ItemQueue.Pop(arItem)) {
        popped = true;
    } else {
        BSAutoLock<BSSpinLock> guard(OverflowLock);
        if (OverflowA.size) {
            arItem = *OverflowA.pBegin;
            OverflowA.PopFront();
            popped = true;
        }
    }
    return popped;
}
}   // namespace f4m_14171ae40
