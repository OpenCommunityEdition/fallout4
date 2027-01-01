#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include <functional>
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <type_traits>
#include <float.h>
#include <utility>
#include <stdarg.h>
#include <stdio.h>
#include <vector>

// @f4 0x14029e430
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::Allocate<BSDismember::DismembermentData::InitParams>   bstobjectarena.h:169
namespace f4m_14029e440 {
void* BSTObjectArena_Reserve_2();
void BSDismember_DismembermentData_ctor(void*, void*);

void BSTObjectArena_Allocate(void*, void* object)
{
    void* result = BSTObjectArena_Reserve_2();
    if (result != 0) {
        BSDismember_DismembermentData_ctor(result, object);
    }
}
}   // namespace f4m_14029e440

// @f4 0x1402a09f0
// BSDismember::DismembermentData::`scalar deleting destructor'
namespace f4m_1402a0a00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSDismember_DismembermentData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSDismember_DismembermentData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSDismember_DismembermentData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402a0a00

// @f4 0x1402a1250
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::ClearFront   bstobjectarena.h:346
namespace f4m_1402a1260 {
struct ScrapHeap;
struct WorkBlock;

struct WorkRecord
{
    std::aligned_storage<0x347170, 8>::type recordState;
};

struct WorkRecordPool
{
    ScrapHeap* heap;
    WorkBlock* firstBlock;
    WorkBlock** tailLink;
    WorkBlock* currentBlock;
    WorkBlock* freeBlocks;
    WorkRecord* nextRecord;
    WorkRecord* firstRecord;
    uint32_t recordCount;

    void BSTObjectArena_ClearFront_3(bool releaseBlock);
};

void BSDismember_DismembermentData_dtor(WorkRecord* record);
void BSTObjectArena_RemoveHeadPage_2(WorkRecordPool* pool, bool releaseBlock);

void WorkRecordPool::BSTObjectArena_ClearFront_3(bool releaseBlock)
{
    BSDismember_DismembermentData_dtor(firstRecord);
    WorkRecord* firstBlockRecord = reinterpret_cast<WorkRecord*>(firstBlock);
    ++firstRecord;
    if (firstRecord >= firstBlockRecord + 1)
        BSTObjectArena_RemoveHeadPage_2(this, releaseBlock);
    --recordCount;
}
}   // namespace f4m_1402a1260

// @f4 0x1402a1860
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::PageEnd   bstobjectarena.h:66
namespace f4m_1402a1870 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_3(Obj* self) { return (Obj*)((char*)self + 0x347170); }
}   // namespace f4m_1402a1870

// @f4 0x1402a1920
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::QEmpty   bstobjectarena.h:157
namespace f4m_1402a1930 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_3();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_3()
{
    return flags == 0;
}
}   // namespace f4m_1402a1930

// @f4 0x1402a1b70
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1402a1b80 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void ScrapHeap_Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->ScrapHeap_Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSDismember::DismembermentData (3436912 bytes, read from the page size).  src: reasoned
struct BSDismember_DismembermentDataItem {
    uint8_t bytes[0x347170];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSDismember_DismembermentDataItem, BSTObjectArenaScrapAlignAlloc<16>, 1>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_1402a1b80

// @f4 0x1402a1c80
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::Reserve   bstobjectarena.h:72
namespace f4m_1402a1c90 {
struct ScrapHeap;
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, size_t alignment);

struct WorkRecord
{
    uint8_t storage[0x347170];
};

struct WorkBlock
{
    WorkRecord record;
    WorkBlock* next;
};

struct WorkRecordPool
{
    ScrapHeap* heap;
    WorkBlock* firstBlock;
    WorkBlock** tailLink;
    WorkBlock* currentBlock;
    WorkBlock* freeBlocks;
    WorkRecord* nextRecord;
    WorkRecord* firstRecord;
    uint32_t recordCount;

    WorkRecord* BSTObjectArena_Reserve_2();
};

WorkRecord* WorkRecordPool::BSTObjectArena_Reserve_2()
{
    if (!currentBlock || nextRecord == &currentBlock->record + 1)
    {
        WorkBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = static_cast<WorkBlock*>(ScrapHeap_Allocate(heap, sizeof(WorkBlock), 16));

        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }

        currentBlock = block;
        nextRecord = reinterpret_cast<WorkRecord*>(block);
        if (!firstRecord)
            firstRecord = nextRecord;
    }

    WorkRecord* result = nextRecord;
    ++recordCount;
    nextRecord = reinterpret_cast<WorkRecord*>(reinterpret_cast<uintptr_t>(result) + sizeof(WorkRecord));
    return result;
}
}   // namespace f4m_1402a1c90
