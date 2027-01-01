#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/memory/allocator/freelist/hkfreelist.h"

hkFreeList::Block *_sortByAllocationAddress(hkFreeList::Block *headPtr) {
    if (!headPtr)
        return 0;
    hkFreeList::Block preHead;
    int insize = 1;
    hkFreeList::Block *pBlock = headPtr;
    for (;;) {
        int nmerges = 0;
        preHead.m_next = 0;
        hkFreeList::Block *tail = &preHead;
        while (pBlock) {
            ++nmerges;
            hkFreeList::Block *pOtherBlock = pBlock;
            int psize;
            for (psize = 0; psize < insize && pOtherBlock; ++psize)
                pOtherBlock = pOtherBlock->m_next;
            int qsize = insize;
            while (psize > 0 && qsize > 0 && pOtherBlock) {
                hkFreeList::Block *e;
                if (pBlock->m_elementsAlloc <= pOtherBlock->m_elementsAlloc) {
                    e = pBlock;
                    pBlock = pBlock->m_next;
                    --psize;
                } else {
                    e = pOtherBlock;
                    pOtherBlock = pOtherBlock->m_next;
                    --qsize;
                }
                tail->m_next = e;
                tail = e;
            }
            while (psize > 0) {
                tail->m_next = pBlock;
                tail = pBlock;
                pBlock = pBlock->m_next;
                --psize;
            }
            while (qsize > 0 && pOtherBlock) {
                tail->m_next = pOtherBlock;
                tail = pOtherBlock;
                pOtherBlock = pOtherBlock->m_next;
                --qsize;
            }
            pBlock = pOtherBlock;
        }
        tail->m_next = 0;
        if (nmerges <= 1)
            return preHead.m_next;
        insize *= 2;
        pBlock = preHead.m_next;
    }
}

hkFreeList::hkFreeList(unsigned __int64 aiValue, unsigned __int64 aiValue2, unsigned __int64 aiValue3,
                       hkMemoryAllocator *apMemoryAllocator, hkMemoryAllocator *apMemoryAllocator2) {
    _init(aiValue, aiValue2, aiValue3, apMemoryAllocator, apMemoryAllocator2);
}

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

void hkFreeList::init(unsigned __int64 aiValue, unsigned __int64 aiValue2, unsigned __int64 aiValue3, hkMemoryAllocator *apMemoryAllocator,
                      hkMemoryAllocator *apMemoryAllocator2) {
    freeAllMemory();
    _init(aiValue, aiValue2, aiValue3, apMemoryAllocator, apMemoryAllocator2);
}

int hkFreeList::calcNumBlocks(const hkFreeList::Block *apBlock) {
    unsigned int uiValue = 0;
    const hkFreeList::Block *pBlock = apBlock;
    for (; pBlock; ++uiValue)
        pBlock = pBlock->m_next;
    return uiValue;
}

int hkFreeList::_freeBlocks(hkFreeList::Block *cur) {
    int num = 0;
    while (cur) {
        m_totalNumElements -= cur->m_numElements;
        m_numFreeElements -= cur->m_numElements;
        ++num;
        Block *next = cur->m_next;
        if (m_blockAllocator) {
            m_elementAllocator->bufFree(cur->m_elementsAlloc, m_blockSize);
            m_blockAllocator->blockFree(cur, 32);
        } else {
            m_elementAllocator->bufFree(cur, m_blockSize);
        }
        cur = next;
    }
    return num;
}

void hkFreeList::freeAllMemory() {
    _freeBlocks(m_activeBlocks);
    m_activeBlocks = 0;
    _freeBlocks(m_freeBlocks);
    m_freeBlocks = 0;
    m_free = 0;
    m_blockSize = 0;
    m_numFreeElements = 0;
    m_totalNumElements = 0;
    m_top = 0;
    m_blockEnd = 0;
    m_lastIncrementalBlock = 0;
}

unsigned __int64 hkFreeList::_calcTotalNumElements(hkFreeList::Block *apBlock) {
    unsigned __int64 uiValue = 0;
    hkFreeList::Block *pBlock = apBlock;
    while (pBlock) {
        uiValue += pBlock->m_numElements;
        pBlock = pBlock->m_next;
    }
    return uiValue;
}

unsigned __int64 hkFreeList::_calculateBlockAllocatedSize(hkFreeList::Block *cur) const {
    unsigned __int64 total = 0;
    if (m_blockAllocator) {
        for (; cur; cur = cur->m_next) {
            total += m_blockAllocator->getAllocatedSize(cur, 32);
            total += m_elementAllocator->getAllocatedSize(cur->m_elementsAlloc, m_blockSize);
        }
    } else {
        for (; cur; cur = cur->m_next)
            total += m_elementAllocator->getAllocatedSize(cur, m_blockSize);
    }
    return total;
}

unsigned __int64 hkFreeList::_calcTotalNumElements() const {
    unsigned __int64 ui_calcTotalNumElements = _calcTotalNumElements(m_freeBlocks);
    return _calcTotalNumElements(m_activeBlocks) + ui_calcTotalNumElements;
}

int hkFreeList::freeAllFreeBlocks() {
    int i_freeBlocks = _freeBlocks(m_freeBlocks);
    m_freeBlocks = 0;
    return i_freeBlocks;
}

unsigned __int64 hkFreeList::bestBlockSize(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    if (aiValue2 <= 16)
        return aiValue + 32;
    return aiValue2 + 16 + aiValue;
}

void hkFreeList::freeAll() {
    m_numFreeElements = m_totalNumElements;
    if (m_activeBlocks) {
        m_free = 0;
        hkFreeList::Block *pActiveBlocks = m_activeBlocks;
        if (m_activeBlocks->m_next) {
            hkFreeList::Block *pActiveBlocks2 = m_activeBlocks;
            do {
                pActiveBlocks2 = pActiveBlocks2->m_next;
            } while (pActiveBlocks2->m_next);
            pActiveBlocks = pActiveBlocks2;
        }
        pActiveBlocks->m_next = m_freeBlocks;
        hkFreeList::Block *pActiveBlocks3 = m_activeBlocks;
        m_activeBlocks = 0;
        m_top = 0;
        m_blockEnd = 0;
        m_lastIncrementalBlock = 0;
        m_freeBlocks = pActiveBlocks3;
    }
}

void hkFreeList::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &arMemoryStatistics) const {
    arMemoryStatistics.m_allocated = _calculateBlockAllocatedSize(m_freeBlocks) + _calculateBlockAllocatedSize(m_activeBlocks);
    unsigned __int64 uiNumFreeElements = m_numFreeElements;
    unsigned __int64 uiTotalNumElements = m_totalNumElements;
    arMemoryStatistics.m_available = m_elementSize * uiNumFreeElements;
    arMemoryStatistics.m_inUse = (uiTotalNumElements - uiNumFreeElements) * m_elementSize;
    unsigned __int64 uiElementSize = m_elementSize;
    arMemoryStatistics.m_totalAvailable = arMemoryStatistics.m_available;
    arMemoryStatistics.m_largestBlock = uiElementSize;
}
