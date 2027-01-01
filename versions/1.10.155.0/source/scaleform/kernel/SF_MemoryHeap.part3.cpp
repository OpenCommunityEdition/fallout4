#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x14210e7d0
// Scaleform::MemoryHeap::MemoryHeap   sf_memoryheap.cpp:68
namespace f4m_14210e7e0 {
// Scaleform::MemoryHeap's virtual function table.
extern const void* const DAT_142eae230[];

namespace Scaleform {

typedef size_t UPInt;

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List
{
public:
    List() { Clear(); }
    void Clear() { Root.pNext = Root.pPrev = GetListRoot(); }
    T* GetListRoot() { return static_cast<T*>(&Root); }

    ListNode<B> Root;
};

class Lock
{
public:
    Lock(unsigned spinCount = 0);

    void* cs[5];
};

// The virtual function table pointer of MemoryHeap (its abstract interface is not modelled here).
struct MemoryHeapVTable
{
    MemoryHeapVTable() : vtable(DAT_142eae230) {}

    const void* const* vtable;
};

class MemoryHeap : public MemoryHeapVTable, public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        HeapDesc(unsigned flags = 0, UPInt minAlign = 16, UPInt granularity = 8 * 1024,
                 UPInt reserve = 8 * 1024, UPInt threshold = ~UPInt(0), UPInt limit = 0,
                 UPInt heapId = 0, UPInt arena = 0)
            : Flags(flags), MinAlign(minAlign), Granularity(granularity), Reserve(reserve),
              Threshold(threshold), Limit(limit), HeapId(heapId), Arena(arena) {}

        unsigned Flags;
        UPInt    MinAlign;
        UPInt    Granularity;
        UPInt    Reserve;
        UPInt    Threshold;
        UPInt    Limit;
        UPInt    HeapId;
        UPInt    Arena;
    };

    struct HeapInfo
    {
        HeapDesc    Desc;
        MemoryHeap* pParent;
        char*       pName;
    };

    MemoryHeap();

    UPInt                         SelfSize;
    volatile unsigned             RefCount;
    UPInt                         OwnerThreadId;
    void*                         pAutoRelease;
    HeapInfo                      Info;
    List<MemoryHeap, MemoryHeap>  ChildHeaps;
    Lock                          HeapLock;
    bool                          UseLocks;
    bool                          TrackDebugInfo;
};

// src: PC_PDB_2019 0x14210e7e0
MemoryHeap::MemoryHeap()
    : SelfSize(0),
      RefCount(1),
      OwnerThreadId(0),
      pAutoRelease(0),
      UseLocks(true),
      TrackDebugInfo(true)
{
    memset(&Info, 0, sizeof(Info));
}

} // namespace Scaleform
}   // namespace f4m_14210e7e0
