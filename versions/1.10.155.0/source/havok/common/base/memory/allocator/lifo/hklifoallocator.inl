#pragma once
#include "havok/common/base/container/array/hkarray.h"

class hkLifoAllocator::Implementation {
public:
    struct NonLifoFree {
        void *start;
        void *end;
        int slabIndex;
    };
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    Implementation();
    hkArrayBase<NonLifoFree> m_nonLifoFrees;
    hkArrayBase<void *> m_slabPtrs;
    int m_numExternalAllocations;
};

inline void *hkLifoAllocator::fastBlockAlloc(int numBytesIn) {
    int numBytes = (numBytesIn + 15) & ~15;
    void *cur = m_cur;
    void *next = static_cast<char *>(cur) + numBytes;
    if (numBytes <= m_slabSize && next <= m_end) {
        m_cur = next;
        return cur;
    }
    return allocateFromNewSlab(numBytes);
}

inline void hkLifoAllocator::fastBlockFree(void *p, int numBytesIn) {
    int numBytes = (numBytesIn + 15) & ~15;
    if (numBytesIn <= m_slabSize && static_cast<char *>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
        m_cur = p;
    } else {
        slowBlockFree(p, numBytes);
    }
}
