#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;
struct hkContainerHeapAllocator;
namespace hkBlockStreamBase { class Range; class Stream; struct Block; }

namespace hkBlockStreamBase {

class Stream {
public:
    typedef hkThreadLocalBlockStreamAllocator Allocator;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    Stream();
    Stream(hkThreadLocalBlockStreamAllocator *, bool);
    ~Stream();
    void initBlockStream(hkThreadLocalBlockStreamAllocator *, bool);
    void reset(hkThreadLocalBlockStreamAllocator *);
    void clear(hkThreadLocalBlockStreamAllocator *);
    void append(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *);
    void fixupConsumedBlocks(hkThreadLocalBlockStreamAllocator *);
    void freeAllBlocksBeforeRange(hkThreadLocalBlockStreamAllocator *, const hkBlockStreamBase::Range *);
    void moveExclusiveRangeToBack(hkThreadLocalBlockStreamAllocator *, const hkBlockStreamBase::Range *);
    bool isEmpty() const;
    int getTotalNumElems() const;
    int getTotalBytesAllocated() const;
    const hkBlockStreamAllocator * getAllocator() const;
    void checkConsistency() const;
    void checkConsistencyWithGrid(const hkBlockStreamBase::Range *, int, int, bool) const;
    void checkConsistencyWithSortedRanges(const hkBlockStreamBase::Range *, int, int, bool) const;
    void checkConsistencyOfRange(const hkBlockStreamBase::Range &);
    void checkBlockOwnership(const hkBlockStreamBase::Block *) const;
protected:
    const hkBlockStreamBase::Block * begin() const;
    const hkBlockStreamBase::Block * last() const;
    hkBlockStreamBase::Block * beginRw();
    hkBlockStreamBase::Block * lastRw();
    hkBlockStreamBase::Block * blockAlloc(hkThreadLocalBlockStreamAllocator *);
    hkBlockStreamBase::Block * popBack(hkThreadLocalBlockStreamAllocator *);
    void freeBlockWithIndex(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Block *, int);
    hkBlockStreamAllocator * m_allocator;  // 0x0
    int m_numTotalElements;  // 0x8
    hkBlockStreamBase::Stream * m_blockStreamPpu;  // 0x10
    hkBool m_partiallyFreed;  // 0x18
    hkBool m_zeroNewBlocks;  // 0x19
    hkBool m_isLocked;  // 0x1a
    hkBool m_spuWronglySentConsumedBlockStreamBack;  // 0x1b
private:
    hkInplaceArrayAligned16<hkBlockStreamBase::Block *, 24, hkContainerHeapAllocator> m_blocks;  // 0x20
};

}  // namespace hkBlockStreamBase
