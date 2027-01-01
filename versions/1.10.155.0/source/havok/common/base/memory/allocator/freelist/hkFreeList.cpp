#include "havok/source/common/base/memory/allocator/freelist/hkfreelist.h"

hkFreeList::hkFreeList() {
    m_free = 0;
    m_activeBlocks = 0;
    m_freeBlocks = 0;
    m_blockSize = 0;
    m_align = 0;
    m_top = 0;
    m_blockEnd = 0;
    m_numFreeElements = 0;
    m_totalNumElements = 0;
    m_blockAllocator = 0;
    m_elementAllocator = 0;
    m_elementSize = 0;
}
