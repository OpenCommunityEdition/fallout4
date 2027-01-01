#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <stdint.h>
#include <emmintrin.h>
#include <new>
#include "Setting.h"
#include "NiRefObject.h"
#include <windows.h>
#include "MemoryManager.h"
#include <atomic>
#include <stddef.h>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSSimpleList.h"
#include <stdlib.h>
#include <math.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ae53f0
// BSTArray<unsigned int,BSScrapArrayAllocator>::Insert   bstarray.inl:763
namespace f4m_141ae5400 {
// Hands out array blocks from the thread's scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase with the insert entry point (not in the shared header yet).
struct BSTArrayBaseInsert : BSTArrayBase {
    // Opens a gap of one item at index, growing the block through the functor when needed.  src: modding community
    bool BSTArrayBase_InsertUninitialized(const IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBaseInsert {
public:
    bool Insert(uint32_t aiIndex, T&& amValue);
};

// Inserts amValue at aiIndex.  src: PC_PDB_2019 0x141ae5400
template <class T, class Allocator>
bool BSTArray<T, Allocator>::Insert(uint32_t aiIndex, T&& amValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    bool inserted = this->BSTArrayBase_InsertUninitialized(functor, this->data, this->capacity, aiIndex, sizeof(T));
    if (inserted)
        new (static_cast<T*>(this->data) + aiIndex) T(static_cast<T&&>(amValue));
    return inserted;
}

template bool BSTArray<uint32_t, BSScrapArrayAllocator>::Insert(uint32_t aiIndex, uint32_t&& amValue);
}   // namespace f4m_141ae5400

// @f4 0x141ae55d0
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::MoveItems   bstarray.inl:1478
namespace f4m_141ae55e0 {
struct SmallArray_141ae55e0
{
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[8];
    };
    BSTArrayBase base;          // 0x10

    void BSTArray_MoveItems(uint32_t a, uint32_t b, uint32_t c);
};

void SmallArray_141ae55e0::BSTArray_MoveItems(uint32_t a, uint32_t b, uint32_t c)
{
    void* data = (flags & 0x80000000) ? (void*)inlineData : heapData;
    base.MoveItems(data, a, b, c, 4);
}
}   // namespace f4m_141ae55e0

// @f4 0x141ae5640
// BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141ae5650 {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmallArrayUint2PtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTSmallArrayUint2*));
}
}   // namespace f4m_141ae5650

// @f4 0x141ae7b30
// BSTList<BSGameSound *,BSTListHeapAllocator>::RemoveAt   bstlist.inl:892
namespace f4m_141ae7b40 {
struct ListNode_141ae7b40 {
    ListNode_141ae7b40* next;
    ListNode_141ae7b40* prev;
};

struct ListIter_141ae7b40 {
    ListNode_141ae7b40* node;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* a, void* b) throw();
void MemoryManager_Deallocate(void* a, void* node, int z) throw();

ListIter_141ae7b40* BSTList_RemoveAt(void* self, ListIter_141ae7b40* out, ListIter_141ae7b40* it)
{
    ListNode_141ae7b40* node = it->node;
    ListNode_141ae7b40* next = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = 0;
    node->next = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, node, 0);
    out->node = next;
    return out;
}
}   // namespace f4m_141ae7b40

// @f4 0x141ae83e0
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::RemoveFast   bstarray.inl:1146
namespace f4m_141ae83f0 {
struct BSTSmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    union {
        void* pExternal;
        unsigned int Buffer[1];
    } Buffer;
};

struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayCore Core;
    BSTArrayBase Base;
};

// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::RemoveFast  // src: PDB 1.10.155
void BSTArray_RemoveFast(BSTSmallArrayExtendedBuffer* pThis, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t uOriginalCount = aiHowMany;
    uint32_t uRemaining = pThis->Base.size - aiIndex;
    uint32_t uAvailable = uRemaining - aiHowMany;
    if (uAvailable < aiHowMany)
        aiHowMany = uAvailable;
    uint32_t uSrcIndex = pThis->Base.size - aiHowMany;

    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
        pBuffer = (void*)&pThis->Core.Buffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;

    pThis->Base.MoveItems(pBuffer, aiIndex, uSrcIndex, aiHowMany, 4u);
    pThis->Base.size -= uOriginalCount;
}
}   // namespace f4m_141ae83f0

// @f4 0x141ae84a0
// BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141ae84b0 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141ae84b0

// @f4 0x141ae8800
// BSTList<BSGameSound *,BSTListHeapAllocator>::RemoveLast   bstlist.inl:946
namespace f4m_141ae8810 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_141ae8810 {
    Node_141ae8810* prev;
    Node_141ae8810* next;
};

extern "C" void BSTList_RemoveLast(void* self)
{
    Node_141ae8810* node = *reinterpret_cast<Node_141ae8810**>(static_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 8);
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = nullptr;
    node->prev = nullptr;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, node, false);
}
}   // namespace f4m_141ae8810

// @f4 0x141aeb6e0
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141aeb6f0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_141aeb6f0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_141aeb6f0

// @f4 0x141aeb750
// BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141aeb760 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141aeb760
