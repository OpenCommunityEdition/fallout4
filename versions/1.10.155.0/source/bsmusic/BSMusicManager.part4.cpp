#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <xlocale>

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
