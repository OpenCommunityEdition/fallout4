#pragma once
#include "scaleform/kernel/sf_list.h"

namespace Scaleform { class MemoryHeap; class MemoryHeapPT; }
namespace Scaleform { namespace Heap { struct HeapSegment; }}

namespace Scaleform {

namespace Heap {

struct HeapSegment : public Scaleform::ListNode<Scaleform::Heap::HeapSegment> {
    unsigned __int64 SelfSize;  // 0x10
    unsigned long SegType;  // 0x18
    unsigned long Alignment;  // 0x1c
    unsigned __int64 UseCount;  // 0x20
    Scaleform::MemoryHeapPT * pHeap;  // 0x28
    unsigned __int64 DataSize;  // 0x30
    unsigned char * pData;  // 0x38
};

enum HeapConstants {
    Heap_AllowTinyBlocks = 16,
    Heap_AllowDynaSize = 32,
    Heap_StarterGranularity = 0x8000,
    Heap_StarterHeaderPageSize = 0x2000,
    Heap_GranulatorHeaderPageSize = 0x2000,
    Heap_BookkeeperGranularity = 0x8000,
    Heap_Lv1_PageShift = 12,
    Heap_Lv2_PageShift = 20,
    Heap_Lv3_PageShift = 28,
    Heap_Lv4_PageShift = 40,
    Heap_Lv5_PageShift = 52,
    Heap_Lv6_PageShift = 64,
    Heap_Lv1_TableSize = 256,
    Heap_Lv2_TableSize = 256,
    Heap_Lv3_TableSize = 0x1000,
    Heap_Lv4_TableSize = 0x1000,
    Heap_Lv5_TableSize = 0x1000,
    Heap_Root_TableSize = 0x1000,
    Heap_Root_PageShift = 52,
    Heap_PageShift = 12,
    Heap_PageSize = 0x1000,
    Heap_PageMask = 0xfff,
    Heap_SegmentTiny1 = 0,
    Heap_SegmentTiny2,
    Heap_SegmentTiny3,
    Heap_SegmentTiny4,
    Heap_SegmentTiny5,
    Heap_SegmentTiny6,
    Heap_SegmentTiny7,
    Heap_SegmentTiny8,
    Heap_SegmentBookkeeper,
    Heap_SegmentSystem,
    Heap_SegmentBitSet,
    Heap_SegmentUndefined = 16,
    Heap_MinShift = 5,
    Heap_MinSize = 32,
    Heap_MinMask = 31,
    Heap_TinyBinSize = 8,
    Heap_DummyValue,
};

class MemVisitor {
public:
    enum Category {
        Cat_SysAlloc,
        Cat_SysAllocFree,
        Cat_Starter,
        Cat_StarterFree,
        Cat_Bookkeeper,
        Cat_BookkeeperFree,
        Cat_SystemDirect,
        Cat_AllocBitSet,
        Cat_AllocBitSetFree,
        Cat_AllocTiny,
        Cat_AllocTinyFree,
        Cat_DebugInfo,
        Cat_DebugInfoFree,
        Cat_DebugPagePool,
        Cat_DebugPageFree,
        Cat_DebugDataPool,
        Cat_DebugDataBusy,
        Cat_DebugDataFree,
        Cat_Other,
    };
    enum VisitingFlags {
        VF_SysAlloc = 1,
        VF_Starter,
        VF_Bookkeeper = 4,
        VF_BookkeeperFree = 8,
        VF_BookkeeperDetailed = 12,
        VF_Heap = 16,
        VF_HeapFree = 32,
        VF_HeapDetailed = 48,
        VF_DebugInfo = 64,
        VF_DebugInfoDetailed = 192,
        VF_All = -1,
    };
    virtual ~MemVisitor();
    virtual void Visit(const Scaleform::Heap::HeapSegment *, unsigned __int64, unsigned __int64, Scaleform::Heap::MemVisitor::Category) = 0;
};

class SegVisitor {
public:
    enum Seg_Category {
        Seg_SysMem = 1,
        Seg_PageMap,
        Seg_Bookkeeper,
        Seg_DebugInfo,
        Seg_Heap,
        Seg_UnusedMask = 128,
        Seg_SysMemUnused,
        Seg_PageMapUnused,
        Seg_BookkeeperUnused,
        Seg_DebugInfoUnused,
        Seg_HeapUnused,
    };
    virtual ~SegVisitor();
    virtual void Visit(unsigned int, const Scaleform::MemoryHeap *, unsigned __int64, unsigned __int64) = 0;
};

}  // namespace Heap

}  // namespace Scaleform
