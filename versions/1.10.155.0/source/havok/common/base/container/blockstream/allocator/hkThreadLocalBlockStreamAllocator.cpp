#include "havok/common/base/container/blockstream/allocator/hkthreadlocalblockstreamallocator.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkBlockStreamBase::Block *hkThreadLocalBlockStreamAllocator::blockAlloc() {
    int count = m_numFreeBlocks.val();
    if (count > 0) {
        --count;
        m_numFreeBlocks.ref() = count;
        return m_freeBlocks[count];
    }
    m_blockStreamAllocator.val()->blockAllocBatch(m_freeBlocks, 6);
    m_numFreeBlocks.ref() = 5;
    return m_freeBlocks[5];
}

void hkThreadLocalBlockStreamAllocator::clear() {
    if (m_numFreeBlocks.val() != 0) {
        m_blockStreamAllocator->blockFreeBatch(m_freeBlocks, m_numFreeBlocks.val());
        m_numFreeBlocks = 0;
    }
}

void hkThreadLocalBlockStreamAllocator::checkConsistency() {}

void hkThreadLocalBlockStreamAllocator::blockFreeBatch(hkBlockStreamBase::Block **blocks, int nblocks) {
    if (nblocks >= 6) {
        m_blockStreamAllocator.val()->blockFreeBatch(blocks, nblocks);
        return;
    }
    int numFree = m_numFreeBlocks.val();
    if (numFree + nblocks >= 8) {
        int n = numFree > 6 ? 6 : numFree;
        numFree -= n;
        m_blockStreamAllocator.val()->blockFreeBatch(&m_freeBlocks[numFree], n);
        m_numFreeBlocks.ref() = numFree;
    }
    for (int i = 0; i < nblocks; ++i)
        m_freeBlocks[m_numFreeBlocks.val() + i] = blocks[i];
    m_numFreeBlocks += nblocks;
}
