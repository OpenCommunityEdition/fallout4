#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;
namespace hkBlockStreamBase { class Range; }

namespace hkBlockStreamBase {

class Stream {
public:
    typedef hkThreadLocalBlockStreamAllocator Allocator;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Stream);
    Stream() {}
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
    const hkBlockStreamAllocator *getAllocator() const;
    void checkConsistency() const;
    void checkConsistencyWithGrid(const hkBlockStreamBase::Range *, int, int, bool) const;
    void checkConsistencyWithSortedRanges(const hkBlockStreamBase::Range *, int, int, bool) const;
    void checkConsistencyOfRange(const hkBlockStreamBase::Range &);
    void checkBlockOwnership(const hkBlockStreamBase::Block *) const;
protected:
    friend class Range;
    friend class Reader;
    friend class Writer;
    friend class Consumer;
    friend class RandomAccessConsumer;
    friend class Modifier;
    const hkBlockStreamBase::Block *begin() const;
    const hkBlockStreamBase::Block *last() const;
    hkBlockStreamBase::Block *beginRw();
    hkBlockStreamBase::Block *lastRw();
    hkBlockStreamBase::Block *blockAlloc(hkThreadLocalBlockStreamAllocator *);
    hkBlockStreamBase::Block *popBack(hkThreadLocalBlockStreamAllocator *);
    void freeBlockWithIndex(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Block *, int);
    hkBlockStreamAllocator *m_allocator;
    int m_numTotalElements;
    hkBlockStreamBase::Stream *m_blockStreamPpu;
    hkBool m_partiallyFreed;
    hkBool m_zeroNewBlocks;
    hkBool m_isLocked;
    hkBool m_spuWronglySentConsumedBlockStreamBack;
private:
    hkInplaceArrayAligned16<hkBlockStreamBase::Block *, 24, hkContainerHeapAllocator> m_blocks;
};

}  // namespace hkBlockStreamBase

#include "havok/common/base/container/blockstream/hkblockstreambasestream.inl"
