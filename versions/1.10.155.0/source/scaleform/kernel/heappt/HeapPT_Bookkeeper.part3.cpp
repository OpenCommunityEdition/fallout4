#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x14241e5c0
// Scaleform::HeapPT::Bookkeeper::Alloc   heappt_bookkeeper.cpp:94
namespace f4m_14241e5d0 {
namespace Scaleform {
namespace Heap {

struct HeapSegment {
    HeapSegment* pPrev;
    HeapSegment* pNext;
    uint64_t SelfSize;
    uint32_t SegType;
    uint32_t Alignment;
    uint64_t UseCount;
    void* pHeap;
    uint64_t DataSize;
    unsigned char* pData;
};

}  // namespace Heap

namespace HeapPT {

using Scaleform::Heap::HeapSegment;

struct AllocBitSet1 {
    uint64_t MinAlignShift;
    uint64_t MinAlignMask;

    uint64_t GetBitSetWords(uint64_t dataSize) const
    {
        uint64_t blocks = (dataSize + MinAlignMask) >> MinAlignShift;
        return (blocks + 31) >> 5;
    }
    uint64_t GetBitSetBytes(uint64_t dataSize) const
    {
        return GetBitSetWords(dataSize) * sizeof(uint32_t);
    }
    uint64_t AlignSize(uint64_t size) const
    {
        return (size + MinAlignMask) & ~MinAlignMask;
    }
    void* Alloc(uint64_t size, HeapSegment** allocSeg);
};

class Bookkeeper {
public:
    void* pSysAlloc;
    uint64_t Granularity;
    unsigned char SegmentList[0x10];
    AllocBitSet1 Allocator;
    unsigned char reserved[0x620];
    uint64_t Footprint;

    void* HeapPT_Bookkeeper_Alloc(uint64_t size);

private:
    __forceinline uint64_t getHeaderSize(uint64_t dataSize) const;
    HeapSegment* allocSegment(uint64_t size);
};

uint64_t Bookkeeper::getHeaderSize(uint64_t dataSize) const
{
    uint64_t n = (dataSize + Granularity - 1) / Granularity * Granularity;
    while (n < ((Allocator.GetBitSetBytes(n) + sizeof(HeapSegment) + 31) & ~uint64_t(31)) + dataSize)
        n += Granularity;
    return n;
}

void* Bookkeeper::HeapPT_Bookkeeper_Alloc(uint64_t size)
{
    uint64_t t = Allocator.AlignSize(size < 32 ? 32 : size);

    HeapSegment* seg;
    void* ptr = Allocator.Alloc(t, &seg);
    if (ptr)
    {
        ++seg->UseCount;
        return ptr;
    }
    {
        uint64_t n = getHeaderSize(t);
        seg = allocSegment(n);
        if (!seg)
            return nullptr;

        HeapSegment* allocSeg;
        ptr = Allocator.Alloc(t, &allocSeg);
    }
    ++seg->UseCount;
    return ptr;
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace f4m_14241e5d0

// @f4 0x14241e860
// Scaleform::HeapPT::Bookkeeper::VisitMem   heappt_bookkeeper.cpp:149
namespace f4m_14241e870 {
// Walks the entries of a circular list and hands each one to a visitor, then hands over the
// trailing block, depending on the flag bits.

struct Link {
    uint64_t unk00;
    Link* next;       // +0x08
};

struct ListNode {
    Link link;
    uint8_t unk10[0x20];
    void* first;      // +0x30
    void* second;     // +0x38
};

class Visitor {
public:
    virtual void V00();
    virtual void VisitNode(ListNode* node, void* first, void* second, int kind);  // +0x08
};

struct Block {
    uint8_t unk[0x20];
};

void HeapPT_FreeBin_VisitMem(Block* block, Visitor* visitor, void* arg, int kind);

struct Collection {
    uint8_t unk00[0x10];
    Link sentinel;       // +0x10
    void* extra;         // +0x20
    uint8_t unk28[8];
    Block block;         // +0x30
    void Accept(Visitor* visitor, uint32_t flags);
};

void Collection::Accept(Visitor* visitor, uint32_t flags)
{
    if (flags & 4) {
        ListNode* it = (ListNode*)sentinel.next;
        ListNode* end = (ListNode*)&sentinel;
        while (it != end) {
            visitor->VisitNode(it, it->second, it->first, 4);
            it = (ListNode*)it->link.next;
        }
        if (flags & 8)
            HeapPT_FreeBin_VisitMem(&block, visitor, extra, 5);
    }
}
}   // namespace f4m_14241e870

// @f4 0x14241e900
// Scaleform::HeapPT::Bookkeeper::VisitSegments   heappt_bookkeeper.cpp:168
namespace f4m_14241e910 {
typedef void (*Callback5V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void HeapPT_FreeBin_VisitUnused(uint64_t, uint64_t, uint64_t, uint64_t);

void HeapPT_Bookkeeper_VisitSegments(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  for (value1 = *(int64_t *)(argument1 + 0x18); value1 != argument1 + 0x10;
      value1 = *(int64_t *)(value1 + 8)) {
    ((Callback5V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(3), (uint64_t)(0), (uint64_t)(value1), (uint64_t)(*(uint64_t *)(value1 + 0x10)));
  }
  HeapPT_FreeBin_VisitUnused((uint64_t)(argument1 + 0x30), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(0x83));
  return;
}
}   // namespace f4m_14241e910

// @f4 0x14241e990
// Scaleform::HeapPT::Bookkeeper::allocSegment   heappt_bookkeeper.cpp:50
namespace f4m_14241e9a0 {
namespace Scaleform {
namespace Heap {
struct HeapSegment {
    struct {
        void* value;
        void assign(void* p) { value = p; }
    } pPrev;
    HeapSegment* pNext;
    unsigned __int64 SelfSize;
    unsigned long SegType;
    unsigned long Alignment;
    unsigned __int64 UseCount;
    void* pHeap;
    unsigned __int64 DataSize;
    unsigned char* pData;
};
}
namespace HeapPT {
typedef struct {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Heap::HeapSegment* Alloc(unsigned __int64, unsigned int);
    virtual void Free(Heap::HeapSegment*, unsigned __int64, unsigned int);
} SysAllocPaged;
typedef struct {
    bool MapRange(void*, unsigned __int64);
    void SetSegmentInRange(unsigned __int64, unsigned __int64, Heap::HeapSegment*);
} PageTable;
typedef struct {
    unsigned __int64 shift;
    unsigned __int64 base;
    void InitSegment(Heap::HeapSegment*);
} AllocBitSet1;
typedef struct {
    Heap::HeapSegment* pNext;
    Heap::HeapSegment* pPrev;
} SegmentList;
typedef struct {
    SysAllocPaged* pSysAlloc;
    unsigned __int64 Granularity;
    SegmentList SegmentListHead;
    AllocBitSet1 Allocator;
    char padAfterAllocator[0x620];
    unsigned __int64 Footprint;
private:
    Heap::HeapSegment* allocSegment(unsigned __int64 dataSize);
} Bookkeeper;
}
}

extern "C" Scaleform::HeapPT::PageTable* Scaleform_HeapPT_GlobalPageTable;

// src: PC_PDB_2019 0x14241e9a0
Scaleform::Heap::HeapSegment* Scaleform::HeapPT::Bookkeeper::allocSegment(unsigned __int64 dataSize)
{
    Scaleform::Heap::HeapSegment* segment = pSysAlloc->Alloc(dataSize, 0x1000);
    if (!segment)
        return 0;

    segment->SelfSize = dataSize;
    segment->SegType = 8;
    segment->Alignment = 0xc;
    segment->UseCount = 0;
    segment->pHeap = 0;
    segment->DataSize = 0;
    segment->pData = 0;

    bool mapped = Scaleform_HeapPT_GlobalPageTable->MapRange(segment, dataSize);
    if (!mapped) {
        pSysAlloc->Free(segment, dataSize, 0x1000);
        return 0;
    }

    Scaleform_HeapPT_GlobalPageTable->SetSegmentInRange((unsigned __int64)segment, dataSize, segment);
    SegmentList* list = &SegmentListHead;
    unsigned __int64 tableShift = Allocator.shift;
    unsigned __int64 tableBase = Allocator.base;
    unsigned __int64 tableSize = (tableBase + dataSize) >> tableShift;
    tableSize = (tableSize + 0x1f) >> 5;
    tableSize = (tableSize * 4 + 0x5f) & ~0x1full;
    segment->DataSize = dataSize - tableSize;
    segment->pData = (unsigned char*)((char*)segment + tableSize);

    segment->pNext = list->pPrev;
    segment->pPrev.assign((void*)list);
    list->pPrev->pPrev.value = segment;
    list->pPrev = segment;
    Allocator.InitSegment(segment);
    Footprint += segment->SelfSize;
    return segment;
}
}   // namespace f4m_14241e9a0
