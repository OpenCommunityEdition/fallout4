#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <xlocale>

// @f4 0x142486d30
// BSMusicEvent::ProcessEvent   bsmusicmanager.cpp:163
namespace f4m_142486d40 {
// src: reasoned name

extern unsigned char DAT_146593ca0[];
void* BSTEventSource_Notify(void*, void*);

void* BSMusicEvent_ProcessEvent(char* rcx)
{
    return BSTEventSource_Notify(DAT_146593ca0, rcx);
}
}   // namespace f4m_142486d40

// @f4 0x142486e30
// BSMusicManager::KillSDM   bsmusicmanager.cpp:204
namespace f4m_142486e40 {
extern "C" void BSTEventSource_UnregisterSink(void* self, void* a);
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);
extern "C" void* DAT_1438a31d0;
extern "C" char DAT_146593ca0;
extern "C" void* DAT_146593c88;
extern "C" void* DAT_146593c70;
extern "C" uint32_t DAT_146593c98;

extern "C" void BSMusicManager_KillSDM()
{
    BSTEventSource_UnregisterSink(&DAT_146593ca0, &DAT_1438a31d0);
    if (DAT_146593c88 != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&DAT_146593c88);
        DAT_146593c98 = 0;
        DAT_146593c70 = nullptr;
        return;
    }
    DAT_146593c70 = nullptr;
}
}   // namespace f4m_142486e40

// @f4 0x142486e90
// BSMusicManager::Reset   bsmusicmanager.cpp:212
namespace f4m_142486ea0 {
extern uint32_t DAT_146593c80;                  // lock: owning thread
extern uint32_t DAT_146593c84;                  // lock: lock count
extern BSTArrayHeapAllocator DAT_146593c88;     // array storage
extern uint32_t DAT_146593c98;                  // array size
extern void* DAT_146593c70;
extern char DAT_146593ca0[];
extern char DAT_1438a31d0[];

void BSSpinLock_Lock(uint32_t* lock, const char* name);
void BSTEventSource_UnregisterSink(void* target, void* source);
void BSMusicManager_InitSDM();

void BSMusicManager_Reset()
{
    BSSpinLock_Lock(&DAT_146593c80, 0);
    BSTEventSource_UnregisterSink(DAT_146593ca0, DAT_1438a31d0);
    if (DAT_146593c88.data)
    {
        DAT_146593c88.Deallocate();
        DAT_146593c98 = 0;
    }
    DAT_146593c70 = 0;
    BSMusicManager_InitSDM();

    uint32_t expected = DAT_146593c84;
    uint32_t count = expected - 1;
    if (count == 0)
    {
        DAT_146593c80 = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_146593c84, count, expected);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_146593c84);
    }
}
}   // namespace f4m_142486ea0

// @f4 0x1424871d0
// BSMusicManager::QCurrentMusic   bsmusicmanager.cpp:221
namespace f4m_1424871e0 {
extern void* DAT_146593c70;

void* BSMusicManager_QCurrentMusic()
{
    return DAT_146593c70;
}
}   // namespace f4m_1424871e0

// @f4 0x1424871e0
// `anonymous namespace'::TrackPriorityCompareFunctor::operator()   bsmusicmanager.cpp:171
namespace f4m_1424871f0 {
struct FUN_1424871f0_Item
{
    uint8_t unk00[0xc];
    uint8_t priority; // 0x0c
};

// Reasoned: orders items by priority (higher first; a missing item first, a missing other last).
struct FUN_1424871f0_Compare
{
    bool TrackPriorityCompareFunctor_op_call(const FUN_1424871f0_Item* a, const FUN_1424871f0_Item* b) const;
};

bool FUN_1424871f0_Compare::TrackPriorityCompareFunctor_op_call(const FUN_1424871f0_Item* a, const FUN_1424871f0_Item* b) const
{
    if (!a)
        return true;
    if (!b)
        return false;
    return a->priority > b->priority ? true : false;
}
}   // namespace f4m_1424871f0

// @f4 0x142487590
// Find<BSTEventSink<BSMusicEvent> *,ArrayEqualFunctor<BSTEventSink<BSMusicEvent> *,BSTEventSink<BSMusicEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSMusicEvent> *>   bstarrayalg.h:197
namespace f4m_1424875a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1424875a0

// @f4 0x1424875e0
// Find<BSTEventSink<BSMusicEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSMusicEvent> *>   bstarrayalg.h:220
namespace f4m_1424875f0 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSMusicEventPtrArray& array, BSTEventSinkBSMusicEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSMusicEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1424875f0

// @f4 0x142487630
// BSTPriorityQueue<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTDefaultBinaryHeap>::Find<<lambda_9af16a7a3f8433f69519ff3324f741a8> >   bstpriorityqueue.h:131
namespace f4m_142487640 {
struct Cls_142487640 {
    void** data;
    uint8_t unk08[8];
    uint32_t size;
};

extern "C" bool BSTPriorityQueue_Find(Cls_142487640* self, void** key)
{
    uint32_t count = self->size;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t off = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void** items = self->data;
            void** k = static_cast<void**>(*key);
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(items) + off);
            if (*k == item) {
                idx = i;
            }
            ++i;
            off += 8;
        } while (i < count);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_142487640

// @f4 0x142487690
// BSTPriorityQueue<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTDefaultBinaryHeap>::Find<<lambda_9af16a7a3f8433f69519ff3324f741a8> >   bstpriorityqueue.h:138
namespace f4m_1424876a0 {
struct TrackPriorityFindLambda
{
    void** m_ptr;   // 0x00
};

struct MusicPriorityHeap
{
    void** m_data;       // 0x00
    int unk08;           // 0x08
    int unk0c;           // 0x0c
    unsigned int m_size; // 0x10
};

// src: PC_PDB_2019 0x1424876a0 (BSTPriorityQueue::Find)
bool BSTPriorityQueue_Find_2(MusicPriorityHeap* self, const TrackPriorityFindLambda* arFunctor, void** arElement)
{
    unsigned int numElements = self->m_size;
    unsigned int index = (unsigned int)-1;
    unsigned int i = 0;
    while (i < numElements)
    {
        if (index != (unsigned int)-1)
            break;
        if (*arFunctor->m_ptr == self->m_data[i])
            index = i;
        ++i;
    }
    bool found = index != (unsigned int)-1;
    if (found)
    {
        *arElement = self->m_data[index];
    }
    return found;
}
}   // namespace f4m_1424876a0

// @f4 0x142487700
// BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>::FindImpl<<lambda_9af16a7a3f8433f69519ff3324f741a8> >   bstbinaryheap.inl:239
namespace f4m_142487710 {
struct Cls_142487710 {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" bool BSTBinaryHeap_FindImpl(Cls_142487710* self, void** key, void** out)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t off = i;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void** data = self->data;
            void* val = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(data) + off);
            if (*reinterpret_cast<void**>(*key) == val) {
                idx = i;
            }
            ++i;
            off += 8;
        } while (i < count);
    }
    bool found = idx != 0xFFFFFFFF;
    if (found) {
        void** data = self->data;
        *out = data[idx];
    }
    return found;
}
}   // namespace f4m_142487710

// @f4 0x142487770
// BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>::FindInHeap<<lambda_9af16a7a3f8433f69519ff3324f741a8> >   bstbinaryheap.inl:396
namespace f4m_142487780 {
// A dynamic array of pointers: the allocator block, its capacity, and the live element count.
struct PointerArray {
    BSTArrayHeapAllocator alloc;  // block at 0x00, capacity at 0x08
    uint32_t size;                // 0x10
};

// Index of the element equal to the pointer held in *key, or -1 when it is absent.
int BSTBinaryHeap_FindInHeap(PointerArray* list, void* const* const* key)
{
    int index = -1;
    for (uint32_t i = 0; i < list->size; ++i) {
        if (index != -1)
            break;
        if (**key == ((void**)list->alloc.data)[i])
            index = (int)i;
    }
    return index;
}
}   // namespace f4m_142487780

// @f4 0x1424877c0
// IsInArray<BSTEventSink<BSMusicEvent> *,ArrayEqualFunctor<BSTEventSink<BSMusicEvent> *,BSTEventSink<BSMusicEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSMusicEvent> *>   bstarrayalg.h:305
namespace f4m_1424877d0 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSMusicEvent>*, BSTEventSink<BSMusicEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSMusicEventEqualFunctor {
    bool operator()(const BSTEventSinkBSMusicEvent* a, const BSTEventSinkBSMusicEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSMusicEventPtrArray& array, BSTEventSinkBSMusicEvent*& key, BSTEventSinkBSMusicEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSMusicEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1424877d0

// @f4 0x142487820
// IsInArray<BSTEventSink<BSMusicEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSMusicEvent> *>   bstarrayalg.h:310
namespace f4m_142487830 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSMusicEventPtrArray& array, BSTEventSinkBSMusicEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSMusicEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_142487830

// @f4 0x142487880
// BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>::RemoveAtImpl<InternalBinaryHeapAlg::FindFunctor<BSIMusicType *> >   bstbinaryheap.inl:172
namespace f4m_142487890 {
class BSIMusicType;

namespace InternalBinaryHeapAlg
{
    // src: PC_PDB_2019 (InternalBinaryHeapAlg::FindFunctor<T>: matches one item)
    template <class T>
    struct FindFunctor
    {
        bool operator()(const T& arCandidate) const { return arCandidate == rItem; }

        const T& rItem;
    };
}

namespace
{
    // src: PC_PDB_2019 (the music tracks' priority order)
    struct TrackPriorityCompareFunctor
    {
    };
}

// src: PC_PDB_2019 (BSTBinaryHeap<T, Compare, Allocator>: a heap kept in a BSTArray)
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Allocator, public BSTArrayBase
{
};

typedef BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor, BSTArrayHeapAllocator> MusicTypeHeap;

void BSTBinaryHeap_MoveDown(MusicTypeHeap* apHeap, unsigned int auiIndex) throw();   // BSTBinaryHeap<...>::MoveDown (the heap is its first parameter)

// BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor>::RemoveAtImpl<FindFunctor<BSIMusicType*>> (the heap is its
// first parameter): removes the first item the functor matches by moving the last item into its place; true when one
// was removed.
// src: PC_PDB_2019 0x142487890
bool BSTBinaryHeap_RemoveAtImpl(MusicTypeHeap* apHeap, const InternalBinaryHeapAlg::FindFunctor<BSIMusicType*>& arFunctor)
{
    bool bRemoved = false;
    unsigned int uiSize = apHeap->size;
    for (unsigned int i = 0; i < uiSize; ++i)
    {
        BSIMusicType** pItems = static_cast<BSIMusicType**>(apHeap->data);
        if (arFunctor(pItems[i]))
        {
            const unsigned int uiLast = --uiSize;
            if (i == uiLast)
                apHeap->size = uiLast;
            else
            {
                BSIMusicType*& rRemoved = pItems[i];
                BSIMusicType*& rLast = pItems[uiLast];
                BSIMusicType* const pRemoved = rRemoved;
                rRemoved = rLast;
                rLast = pRemoved;
                --apHeap->size;
                BSTBinaryHeap_MoveDown(apHeap, i);
            }
            bRemoved = true;
            uiSize = apHeap->size;
            i = uiSize;
        }
    }
    return bRemoved;
}
}   // namespace f4m_142487890

// @f4 0x142487900
// BSTArray<BSTEventSink<BSMusicEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSMusicEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142487910 {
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
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_142487910

// @f4 0x142487920
// BSTArray<BSIMusicType *,BSTArrayHeapAllocator>::BSTArray<BSIMusicType *,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_142487930 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_2(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_142487930

// @f4 0x1424879a0
// BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>::BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllo   bstbinaryheap.inl:42
namespace f4m_1424879b0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_1424879b0
{
    void* value;
};

// BSTArray<PointerEntry_1424879b0, BSTArrayHeapAllocator>
struct PointerEntryArray_1424879b0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_1424879b0* BSTBinaryHeap_ctor(PointerEntryArray_1424879b0* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry_1424879b0));
    return array;
}
}   // namespace f4m_1424879b0

// @f4 0x142487a00
// BSTDefaultBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor>::BSTDefaultBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor>   bstbinaryheap.h:143
namespace f4m_142487a10 {
// BSTArray<BSIMusicType *,BSTArrayHeapAllocator> held by the default binary heap.  src: PDB 1.10.155
struct MusicTypeArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The allocator functor passed to BSTArrayBase::InitialReserve.  src: PDB 1.10.155
struct AllocatorFunctor
{
    const void* vftable;               // 0x00
    BSTArrayHeapAllocator* allocator;  // 0x08
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: PDB 1.10.155
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   unsigned int aiReserveSize, unsigned int aiItemSize);

// BSTDefaultBinaryHeap<BSIMusicType *,TrackPriorityCompareFunctor>::BSTDefaultBinaryHeap  // src: PDB 1.10.155
MusicTypeArray* BSTDefaultBinaryHeap_ctor(MusicTypeArray* array, unsigned int aiReserveSize)
{
    AllocatorFunctor functor;

    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    functor.vftable = DAT_142c4a948;
    functor.allocator = &array->allocator;
    BSTArrayBase_InitialReserve(&array->base, (BSTArrayBase::IAllocatorFunctor*)&functor, aiReserveSize, 8);
    return array;
}
}   // namespace f4m_142487a10

// @f4 0x142487a70
// BSTEventSource<BSMusicEvent>::BSTEventSource<BSMusicEvent>   bstevent.h:126
namespace f4m_142487a80 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists142487A80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists142487A80();
};

// Starts unlocked with empty lists.
LockedLists142487A80::LockedLists142487A80() : flag(false)
{
}
}   // namespace f4m_142487a80

// @f4 0x142487ae0
// BSTPriorityQueue<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTDefaultBinaryHeap>::BSTPriorityQueue<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTDefaultB   bstpriorityqueue.h:91
namespace f4m_142487af0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_142487af0
{
    void* value;
};

// BSTArray<PointerEntry_142487af0, BSTArrayHeapAllocator>
struct PointerEntryArray_142487af0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_142487af0* BSTPriorityQueue_ctor(PointerEntryArray_142487af0* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry_142487af0));
    return array;
}
}   // namespace f4m_142487af0

// @f4 0x142487b60
// `anonymous namespace'::NoMusic::NoMusic   bsmusicmanager.cpp:133
namespace f4m_142487b70 {
struct Object
{
	void** pVtable;
	char pad08[0x4];
	unsigned char uiValue;
};
extern void* DAT_14302dca8[];
void BSIMusicType_ctor(Object* apThis);

Object* NoMusic_ctor(Object* apThis)
{
	BSIMusicType_ctor(apThis);
	apThis->pVtable = DAT_14302dca8;
	apThis->uiValue = 0x64;
	return apThis;
}
}   // namespace f4m_142487b70

// @f4 0x142487b90
// BSTArray<BSTEventSink<BSMusicEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSMusicEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142487ba0 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSMusicEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142487ba0

// @f4 0x142487bd0
// BSTArray<BSIMusicType *,BSTArrayHeapAllocator>::~BSTArray<BSIMusicType *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142487be0 {
struct BSIMusicType;  // BSIMusicType
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSIMusicType*, BSTArrayHeapAllocator>
struct BSIMusicTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSIMusicTypePtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142487be0

// @f4 0x142487c30
// BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>::~BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAll   bstbinaryheap.inl:48
namespace f4m_142487c40 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTBinaryHeap_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTBinaryHeap_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142487c40

// @f4 0x142487c70
// BSTDefaultBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor>::~BSTDefaultBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor>
namespace f4m_142487c80 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTDefaultBinaryHeap_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTDefaultBinaryHeap_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142487c80

// @f4 0x142487cc0
// BSTEventSource<BSMusicEvent>::~BSTEventSource<BSMusicEvent>
namespace f4m_142487cd0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_142487cd0

// @f4 0x142487d60
// BSTPriorityQueue<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTDefaultBinaryHeap>::~BSTPriorityQueue<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTDefault
namespace f4m_142487d70 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTPriorityQueue_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTPriorityQueue_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142487d70

// @f4 0x142487e40
// BSTEventSink<BSMusicEvent>::`scalar deleting destructor'
namespace f4m_142487e50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSMusicEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBSMusicEvent@@@@)
template <>
class BSTEventSink<BSMusicEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSMusicEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSMusicEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSMusicEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_142487e50

// @f4 0x142487e90
// `anonymous namespace'::MusicEventSink::`scalar deleting destructor'
namespace f4m_142487ea0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSMusicEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBSMusicEvent@@@@)
template <>
class BSTEventSink<BSMusicEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVMusicEventSink@?A0x82383a1f@@; in an anonymous namespace in the original)
class MusicEventSink : public BSTEventSink<BSMusicEvent> {
public:
    virtual ~MusicEventSink() {}
};

// src: RTTI (slot 0 of MusicEventSink's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MusicEventSink* object, unsigned int flags)
{
    object->MusicEventSink::~MusicEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_142487ea0

// @f4 0x142487ee0
// `anonymous namespace'::NoMusic::`scalar deleting destructor'
namespace f4m_142487ef0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSIMusicType_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NoMusic_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSIMusicType_dtor(apArg1, apArg2);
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
}   // namespace f4m_142487ef0

// @f4 0x142487f40
// BSTArray<BSTEventSink<BSMusicEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_142487f50 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSMusicEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSMusicEventPtrArray::Add(BSTEventSinkBSMusicEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSMusicEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSMusicEvent**>(data)[index]) BSTEventSinkBSMusicEvent*(item);
    }
    return index;
}
}   // namespace f4m_142487f50

// @f4 0x142487fa0
// BSTArray<BSIMusicType *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_142487fb0 {
struct BSIMusicType;  // BSIMusicType

// BSTArray<BSIMusicType*, BSTArrayHeapAllocator>
struct BSIMusicTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSIMusicType* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSIMusicTypePtrArray::Add(BSIMusicType* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSIMusicType*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSIMusicType**>(data)[index]) BSIMusicType*(item);
    }
    return index;
}
}   // namespace f4m_142487fb0

// @f4 0x142488000
// BSTArray<BSTEventSink<BSMusicEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142488010 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSMusicEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSMusicEvent*));
}
}   // namespace f4m_142488010

// @f4 0x142488040
// BSTArray<BSIMusicType *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142488050 {
struct BSIMusicType;  // BSIMusicType

// BSTArray<BSIMusicType*, BSTArrayHeapAllocator>
struct BSIMusicTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSIMusicTypePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSIMusicType*));
}
}   // namespace f4m_142488050

// @f4 0x142488090
// BSTArray<BSTEventSink<BSMusicEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424880a0 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSMusicEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424880a0

// @f4 0x1424880c0
// BSTArray<BSIMusicType *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424880d0 {
struct BSIMusicType;  // BSIMusicType

// BSTArray<BSIMusicType*, BSTArrayHeapAllocator>
struct BSIMusicTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSIMusicTypePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424880d0

// @f4 0x1424880f0
// BSTPriorityQueue<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTDefaultBinaryHeap>::Clear   bstpriorityqueue.h:177
namespace f4m_142488100 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTPriorityQueue_Clear(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_142488100

// @f4 0x142488130
// BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>::ClearImpl   bstbinaryheap.inl:304
namespace f4m_142488140 {
// src: REASONED; Clears the array and optionally frees its storage.
void BSTBinaryHeap_ClearImpl(void* array, bool releaseStorage) {
    if (static_cast<BSTArrayHeapAllocator*>(array)->data) {
        if (releaseStorage) {
            static_cast<BSTArrayHeapAllocator*>(array)->Deallocate();
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_142488140

// @f4 0x142488170
// BSTArray<BSIMusicType *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142488180 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_142488180

// @f4 0x142488180
// `anonymous namespace'::NoMusic::DoFinish   bsmusicmanager.cpp:137
namespace f4m_142488190 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt48To4(uint32_t* fields) {
    fields[18] = 0x4;
}
}   // namespace f4m_142488190

// @f4 0x142488190
// `anonymous namespace'::NoMusic::DoPause   bsmusicmanager.cpp:136
namespace f4m_1424881a0 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt48To2(uint32_t* fields) {
    fields[18] = 0x2;
}
}   // namespace f4m_1424881a0

// @f4 0x1424881a0
// `anonymous namespace'::NoMusic::DoPlay   bsmusicmanager.cpp:135
namespace f4m_1424881b0 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt48To1(uint32_t* fields) {
    fields[18] = 0x1;
}
}   // namespace f4m_1424881b0

// @f4 0x1424881b0
// `anonymous namespace'::NoMusic::DoUpdate   bsmusicmanager.cpp:134
namespace f4m_1424881c0 {
// Does nothing (an empty override or callback).
void NoMusic_DoUpdate()
{
}
}   // namespace f4m_1424881c0

// @f4 0x1424881c0
// BSIMusicType::Finish   bsimusictype.h:102
namespace f4m_1424881d0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void BSIMusicType_Finish(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace f4m_1424881d0

// @f4 0x1424881d0
// BSTArray<BSIMusicType *,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1424881e0 {
// BSTArray_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1424881e0 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_GetAt(uint32_t a_index);
};

uint64_t* Object_1424881e0::BSTArray_GetAt(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1424881e0

// @f4 0x1424881e0
// BSTArray<BSIMusicType *,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1424881f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_1424881f0

// @f4 0x142488220
// BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>::MoveDown   bstbinaryheap.inl:353
namespace f4m_142488230 {
// BSIMusicType: PC_PDB_2019 class layout (fields up to the priority)
class BSIMusicType {
public:
    virtual ~BSIMusicType();

    uint32_t uiFlags;     // 0x08
    uint8_t ucPriority;   // 0x0c
};

namespace {
// Orders music types so the lowest priority value sits on top; an empty slot always rises.
struct TrackPriorityCompareFunctor {
    bool operator()(BSIMusicType* apLeft, BSIMusicType* apRight) const
    {
        if (!apLeft)
            return true;
        if (!apRight)
            return false;
        return apLeft->ucPriority > apRight->ucPriority;
    }
};
}

// PC_PDB_2019 class layout: BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare {
protected:
    uint32_t MoveDown(uint32_t aiIndex);

    BSTArray<T, Allocator> HeapArray;
};

// src: PC_PDB_2019 0x142488230
template <>
uint32_t BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::MoveDown(uint32_t aiIndex)
{
    if (aiIndex >= HeapArray.size / 2)
        return aiIndex;
    char tempBuffer[sizeof(BSIMusicType*)];
    memcpy_s(tempBuffer, sizeof(tempBuffer), &static_cast<BSIMusicType**>(HeapArray.data)[aiIndex], sizeof(tempBuffer));
    uint32_t uiStart = aiIndex;
    while (aiIndex < HeapArray.size / 2) {
        uint32_t uiChild = aiIndex * 2 + 1;
        if (uiChild < HeapArray.size - 1) {
            BSIMusicType** pItems = static_cast<BSIMusicType**>(HeapArray.data);
            if ((*this)(pItems[uiChild], pItems[uiChild + 1]))
                ++uiChild;
        }
        BSIMusicType** pItems = static_cast<BSIMusicType**>(HeapArray.data);
        if ((*this)(pItems[uiChild], *reinterpret_cast<BSIMusicType**>(tempBuffer)))
            break;
        memcpy_s(&pItems[aiIndex], sizeof(BSIMusicType*), &pItems[uiChild], sizeof(BSIMusicType*));
        aiIndex = uiChild;
    }
    if (aiIndex != uiStart)
        memcpy_s(&static_cast<BSIMusicType**>(HeapArray.data)[aiIndex], sizeof(tempBuffer), tempBuffer, sizeof(tempBuffer));
    return aiIndex;
}
}   // namespace f4m_142488230

// @f4 0x142488340
// BSTArray<BSTEventSink<BSMusicEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_142488350 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSMusicEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSMusicEvent*));
}
}   // namespace f4m_142488350

// @f4 0x142488370
// BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>::MoveUp   bstbinaryheap.inl:313
namespace f4m_142488380 {
// src: PC_PDB_2019 0x142488380

// BSIMusicType: one of the music types the manager can play. The heap only reads the priority, the byte at 0x0C.
// src: PDB 1.10.155 (the names)
class BSIMusicType
{
public:
    void* pVTable;       // 0x00
    uint32_t uiFlags;    // 0x08
    uint8_t ucPriority;  // 0x0C
};

// TrackPriorityCompareFunctor: whether apLeft comes before apRight in the heap: the higher priority first, and a
// missing track ahead of any other. src: PC_PDB_2019 0x142488380 (its own copy in the image is 0x1424871f0)
namespace
{
    struct TrackPriorityCompareFunctor
    {
        bool operator()(const BSIMusicType* apLeft, const BSIMusicType* apRight) const
        {
            if (apLeft == nullptr)
                return true;
            if (apRight == nullptr)
                return false;
            return apLeft->ucPriority > apRight->ucPriority;
        }
    };
}

// BSTBinaryHeap: the entries of a BSTArray, kept in heap order by TCompare. src: PC_PDB_2019 0x142488380
template <class T, class TCompare, class TAllocator>
class BSTBinaryHeap : public TCompare
{
protected:
    unsigned int MoveUp(unsigned int aiIndex);

    BSTArray<T, TAllocator> HeapArray;  // 0x00
};

// Moves the entry at aiIndex up while its parent comes before it, and returns the index the entry ends at.
// The entry is copied aside as raw bytes, the size of one T.
// src: PC_PDB_2019 0x142488380
template <class T, class TCompare, class TAllocator>
unsigned int BSTBinaryHeap<T, TCompare, TAllocator>::MoveUp(unsigned int aiIndex)
{
    if (aiIndex == 0)
        return 0;

    uint8_t tempBuffer[sizeof(T)];
    memcpy_s(tempBuffer, sizeof(tempBuffer), &static_cast<T*>(HeapArray.data)[aiIndex], sizeof(tempBuffer));

    unsigned int origIndex = aiIndex;
    // Q14: `> 0`, not `!= 0`: for the compiler only the greater-than is a condition of its own, so the loop keeps
    // its entry check after the first copy.
    while (aiIndex > 0)
    {
        unsigned int parentIndex = (aiIndex - 1) >> 1;
        if (!(*this)(static_cast<T*>(HeapArray.data)[parentIndex], *reinterpret_cast<T*>(tempBuffer)))
            break;

        memcpy_s(&static_cast<T*>(HeapArray.data)[aiIndex], sizeof(tempBuffer),
                 &static_cast<T*>(HeapArray.data)[parentIndex], sizeof(tempBuffer));
        aiIndex = parentIndex;
    }

    if (aiIndex != origIndex)
        memcpy_s(&static_cast<T*>(HeapArray.data)[aiIndex], sizeof(tempBuffer), tempBuffer, sizeof(tempBuffer));

    return aiIndex;
}

// The music manager's track heap is the instance the image keeps at this address.
template unsigned int BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::MoveUp(unsigned int aiIndex);
}   // namespace f4m_142488380

// @f4 0x142488440
// BSTEventSource<BSMusicEvent>::Notify   bstevent.h:207
namespace f4m_142488450 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142488450Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown142488450Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent142488450;
class Unknown142488450;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink142488450 {
public:
    virtual ~UnknownSink142488450();
    virtual int ProcessEvent(const UnknownEvent142488450* event, Unknown142488450* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown142488450 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink142488450*> sinks;
    BSTArray<UnknownSink142488450*> pendingRegisters;
    BSTArray<UnknownSink142488450*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent142488450* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown142488450::BSTEventSource_Notify(const UnknownEvent142488450* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_142488450

// @f4 0x1424887c0
// BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>::PushImpl   bstbinaryheap.inl:144
namespace f4m_1424887d0 {
struct Handler;

inline void* operator new(size_t, void* where) { return where; }

struct HandlerList {
    bool BSTBinaryHeap_PushImpl(Handler* const* handler);
    void BSTBinaryHeap_MoveUp(uint32_t index);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends handler and notifies.
bool HandlerList::BSTBinaryHeap_PushImpl(Handler* const* handler) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Handler*));
    if (index != 0xffffffff) {
        new (&static_cast<Handler**>(allocator.data)[index]) Handler*(*handler);
    }
    bool added = index != 0xffffffff;
    if (added) {
        BSTBinaryHeap_MoveUp(index);
    }
    return added;
}
}   // namespace f4m_1424887d0

// @f4 0x1424888b0
// BSTEventSource<BSMusicEvent>::RegisterSink   bstevent.h:131
namespace f4m_1424888c0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_1424888c0

// @f4 0x142488a70
// BSTArray<BSTEventSink<BSMusicEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_142488a80 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_142488a80

// @f4 0x142488ad0
// BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>::RemoveImpl   bstbinaryheap.inl:161
namespace f4m_142488ae0 {
class BSIMusicType;

// Binary heap of music types ordered by track priority, stored in a heap-allocated array.
struct MusicTypeHeap
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BSIMusicType** Items() const { return static_cast<BSIMusicType**>(allocator.data); }

    void RemoveImpl(BSIMusicType* const& arElement);
};

void BSTBinaryHeap_MoveDown(MusicTypeHeap* heap, uint32_t index);

// src: PC_PDB_2019 0x142488ae0
void MusicTypeHeap::RemoveImpl(BSIMusicType* const& arElement)
{
    uint32_t count = base.size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (Items()[i] == arElement)
        {
            uint32_t last = count - 1;
            if (i == last)
            {
                base.size = last;
            }
            else
            {
                BSIMusicType*& slot = Items()[i];
                BSIMusicType*& lastSlot = Items()[last];
                BSIMusicType* removed = slot;
                slot = lastSlot;
                lastSlot = removed;
                --base.size;
                BSTBinaryHeap_MoveDown(this, i);
            }
            count = base.size;
            i = count;
        }
    }
}
}   // namespace f4m_142488ae0

// @f4 0x142488b90
// BSTEventSource<BSMusicEvent>::UnregisterSink   bstevent.h:166
namespace f4m_142488ba0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_142488ba0

// @f4 0x142b38500
// `anonymous namespace'::`dynamic initializer for 'MESink''   bsmusicmanager.cpp:156
namespace f4m_142b38510 {
void destroy_MESink();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1438a31d0 is statically initialised with the `anonymous namespace'::MusicEventSink vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MusicEventSink object.
int RegisterExitDestructor_MusicEventSink()
{
    return atexit_f(destroy_MESink);
}
}   // namespace f4m_142b38510

// @f4 0x142b38510
// `anonymous namespace'::`dynamic initializer for 'MESource''   bsmusicmanager.cpp:151
namespace f4m_142b38520 {
extern void *volatile DAT_146593ca0;
extern volatile uint32_t DAT_146593ca4;
extern char DAT_146593ca8;
extern char DAT_146593cb8;
extern char DAT_146593cc0;
extern char DAT_146593cd0;
extern char DAT_146593cd8;
extern char DAT_146593ce8;
extern bool DAT_146593cf0;
extern char destroy_MESource;

void BSTArrayHeapAllocator_ctor(void *object);
void BSTArrayBase_ctor(void *object);
void atexit_f(void *object);

// src: reasoned name: initializes a group of global engine objects.
void init_MESource() {
  DAT_146593ca4 = 0;
  (void)DAT_146593ca0;
  BSTArrayHeapAllocator_ctor(&DAT_146593ca8);
  BSTArrayBase_ctor(&DAT_146593cb8);
  BSTArrayHeapAllocator_ctor(&DAT_146593cc0);
  BSTArrayBase_ctor(&DAT_146593cd0);
  BSTArrayHeapAllocator_ctor(&DAT_146593cd8);
  BSTArrayBase_ctor(&DAT_146593ce8);
  DAT_146593cf0 = false;
  atexit_f(&destroy_MESource);
}
}   // namespace f4m_142b38520

// @f4 0x142b38590
// `anonymous namespace'::`dynamic initializer for 'MusicLock''   bsmusicmanager.cpp:146
namespace f4m_142b385a0 {
extern int DAT_146593c84;

void init_MusicLock()
{
    DAT_146593c84 = 0;
}
}   // namespace f4m_142b385a0

// @f4 0x142b385a0
// `anonymous namespace'::`dynamic initializer for 'MusicQueue''   bsmusicmanager.cpp:147
namespace f4m_142b385b0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_146593c88[];
extern unsigned char DAT_146593c98[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MusicQueue();

void init_MusicQueue()
{
    BSTArrayHeapAllocator_ctor(DAT_146593c88);
    BSTArrayBase_ctor(DAT_146593c98);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_146593c88;
        BSTArrayBase_InitialReserve(DAT_146593c98, &tmp, 0, 8);
    }
    atexit_f(destroy_MusicQueue);
}
}   // namespace f4m_142b385b0

// @f4 0x142b38600
// `anonymous namespace'::`dynamic initializer for 'NoMusicType''   bsmusicmanager.cpp:139
namespace f4m_142b38610 {
extern int DAT_1438a31c8;
extern unsigned char DAT_14302dca8[];
extern unsigned char DAT_1438a318c;
extern unsigned char DAT_1438a3198[];
extern unsigned char DAT_1438a31a8[];
extern unsigned char DAT_1438a31b0[];
extern unsigned char DAT_1438a31c0[];
extern void* DAT_1438a3180;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_NoMusicType();

void init_NoMusicType()
{
    BSTArrayHeapAllocator_ctor(DAT_1438a3198);
    BSTArrayBase_ctor(DAT_1438a31a8);
    BSTArrayHeapAllocator_ctor(DAT_1438a31b0);
    BSTArrayBase_ctor(DAT_1438a31c0);
    DAT_1438a3180 = DAT_14302dca8;
    DAT_1438a31c8 = 0;
    DAT_1438a318c = 0x64;
    atexit_f(destroy_NoMusicType);
}
}   // namespace f4m_142b38610

// @f4 0x142c01d60
// `anonymous namespace'::`dynamic atexit destructor for 'MESink''
namespace f4m_142c01d70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302dcf0;
extern void* DAT_1438a31d0;

void destroy_MESink_2()
{
    DAT_1438a31d0 = &DAT_14302dcf0;
}
}   // namespace f4m_142c01d70

// @f4 0x142c01d70
// `anonymous namespace'::`dynamic atexit destructor for 'MESource''
namespace f4m_142c01d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146593ca0;
void BSTEventSource_dtor(void *object);

void destroy_MESource_2() { BSTEventSource_dtor(&DAT_146593ca0); }
}   // namespace f4m_142c01d80

// @f4 0x142c01d80
// `anonymous namespace'::`dynamic atexit destructor for 'MusicQueue''
namespace f4m_142c01d90 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_146593c88;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_MusicQueue()
{
    if (DAT_146593c88.heap.data) {
        BSTArray_DestructItems(&DAT_146593c88, 0, DAT_146593c88.base.size);
        DAT_146593c88.heap.Deallocate();
        DAT_146593c88.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_146593c88.base);
    BSTArrayHeapAllocator_dtor(&DAT_146593c88.heap);
}
}   // namespace f4m_142c01d90

// @f4 0x142c01de0
// `anonymous namespace'::`dynamic atexit destructor for 'NoMusicType''
namespace f4m_142c01df0 {
extern int DAT_1438a31a8;
extern int DAT_1438a31c0;
extern unsigned char DAT_142c91538[];
extern void* DAT_1438a3180;
extern void* DAT_1438a3198;
extern void* DAT_1438a31b0;
void* BSTArray_DestructItems_2(void*, int, int);
void* BSTArray_DestructItems_3(void*, int, int);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void destroy_NoMusicType()
{
    DAT_1438a3180 = DAT_142c91538;
    if (DAT_1438a31b0 != 0)
    {
        BSTArray_DestructItems_3(&DAT_1438a31b0, 0, DAT_1438a31c0);
        BSTArrayHeapAllocator_Deallocate(&DAT_1438a31b0);
        DAT_1438a31c0 = 0;
    }
    BSTArrayBase_dtor(&DAT_1438a31c0);
    BSTArrayHeapAllocator_dtor(&DAT_1438a31b0);
    if (DAT_1438a3198 != 0)
    {
        BSTArray_DestructItems_2(&DAT_1438a3198, 0, DAT_1438a31a8);
        BSTArrayHeapAllocator_Deallocate(&DAT_1438a3198);
        DAT_1438a31a8 = 0;
    }
    BSTArrayBase_dtor(&DAT_1438a31a8);
    BSTArrayHeapAllocator_dtor(&DAT_1438a3198);
}
}   // namespace f4m_142c01df0
