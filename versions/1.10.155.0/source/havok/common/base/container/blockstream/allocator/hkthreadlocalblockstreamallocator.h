#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"

class hkBlockStreamAllocator;
namespace hkBlockStreamBase { struct Block; }

class hkThreadLocalBlockStreamAllocator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkThreadLocalBlockStreamAllocator(hkBlockStreamAllocator *, int);
    ~hkThreadLocalBlockStreamAllocator();
    hkBlockStreamBase::Block * blockAlloc();
    void blockFree(hkBlockStreamBase::Block *);
    void blockFreeBatch(hkBlockStreamBase::Block **, int);
    void clear();
protected:
    void checkConsistency();
public:
    int m_threadId;  // 0x0
    hkPadSpu<hkBlockStreamAllocator *> m_blockStreamAllocator;  // 0x8
    hkPadSpu<int> m_numFreeBlocks;  // 0x10
    hkBlockStreamBase::Block * m_freeBlocks[8];  // 0x18
};
