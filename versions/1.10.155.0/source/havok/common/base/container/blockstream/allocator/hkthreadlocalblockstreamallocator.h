#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkBlockStreamAllocator;
namespace hkBlockStreamBase { struct Block; }

class hkThreadLocalBlockStreamAllocator {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkThreadLocalBlockStreamAllocator);
    hkThreadLocalBlockStreamAllocator(hkBlockStreamAllocator *blockStreamAllocator, int threadId) : m_threadId(threadId), m_blockStreamAllocator(blockStreamAllocator), m_numFreeBlocks(0) {

    }

    ~hkThreadLocalBlockStreamAllocator() { clear(); }
    hkBlockStreamBase::Block *blockAlloc();
    void blockFree(hkBlockStreamBase::Block *);
    void blockFreeBatch(hkBlockStreamBase::Block **, int);
    void clear();
protected:
    void checkConsistency();
public:
    int m_threadId;
    hkPadSpu<hkBlockStreamAllocator *> m_blockStreamAllocator;
    hkPadSpu<int> m_numFreeBlocks;
    hkBlockStreamBase::Block *m_freeBlocks[8];
};
