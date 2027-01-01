#include "havok/common/base/container/blockstream/allocator/hkthreadlocalblockstreamallocator.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/types/hkbasetypes.h"

void hkThreadLocalBlockStreamAllocator::clear() {
    if (m_numFreeBlocks.val() != 0) {
        m_blockStreamAllocator->blockFreeBatch(m_freeBlocks, m_numFreeBlocks.val());
        m_numFreeBlocks = 0;
    }
}

void hkThreadLocalBlockStreamAllocator::checkConsistency() {}
