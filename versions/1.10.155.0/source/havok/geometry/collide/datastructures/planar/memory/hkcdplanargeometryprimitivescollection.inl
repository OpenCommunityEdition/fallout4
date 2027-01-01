#pragma once
#include "havok/common/base/math/functions/hkmathfuncs.h"

// Blocks of ints in one array, with a two-level segregated fit allocator. The upper three bits of an int are marks.
namespace hkcdPlanarGeometryPrimitives {

enum CollectionBits {
    COLLECTION_ADDRESS_MASK = 0x1FFFFFFF,
    COLLECTION_PAYLOAD_END = 0x20000000,
    COLLECTION_BLOCK_END = 0x40000000,
};
static const unsigned int COLLECTION_BLOCK_FREE = 0x80000000;

// The first and the last int of a block have the mark of a free block.
template <int FREE_LIST_BITS>
inline void Collection<FREE_LIST_BITS>::Block::setAllocated() {
    unsigned int *block = reinterpret_cast<unsigned int *>(this);
    const unsigned int size = m_size;
    block[0] &= ~COLLECTION_BLOCK_FREE;
    block[size - 1] &= ~COLLECTION_BLOCK_FREE;
}

template <int FREE_LIST_BITS>
inline int Collection<FREE_LIST_BITS>::Block::isAllocated() const {
    return !isFree();
}

template <int FREE_LIST_BITS>
inline void Collection<FREE_LIST_BITS>::Block::setFree() {
    unsigned int *block = reinterpret_cast<unsigned int *>(this);
    const unsigned int size = m_size;
    block[0] |= COLLECTION_BLOCK_FREE;
    block[size - 1] |= COLLECTION_BLOCK_FREE;
}

template <int FREE_LIST_BITS>
inline int Collection<FREE_LIST_BITS>::Block::isFree() const {
    return m_prevBlockAddr & COLLECTION_BLOCK_FREE;
}

// The size is at the end, too, so that it can be found from the block after it.
template <int FREE_LIST_BITS>
inline void Collection<FREE_LIST_BITS>::Block::setSize(int size) {
    unsigned int *block = reinterpret_cast<unsigned int *>(this);
    m_size = size;
    block[size - 1] |= COLLECTION_BLOCK_END;
    block[size - 2] = size;
}

template <int FREE_LIST_BITS>
inline unsigned int Collection<FREE_LIST_BITS>::Block::getSize() const {
    return m_size;
}

template <int FREE_LIST_BITS>
inline unsigned int Collection<FREE_LIST_BITS>::Block::getPrevBlockAddress() const {
    return m_prevBlockAddr & COLLECTION_ADDRESS_MASK;
}

template <int FREE_LIST_BITS>
inline void Collection<FREE_LIST_BITS>::Block::setPrevBlockAddress(unsigned int address) {
    m_prevBlockAddr &= ~COLLECTION_ADDRESS_MASK;
    m_prevBlockAddr |= address & COLLECTION_ADDRESS_MASK;
}

template <int FREE_LIST_BITS>
inline unsigned int Collection<FREE_LIST_BITS>::Block::getNextBlockAddress() const {
    return m_nextBlockAddr;
}

template <int FREE_LIST_BITS>
inline void Collection<FREE_LIST_BITS>::Block::setNextBlockAddress(unsigned int address) {
    m_nextBlockAddr = address;
}

// The size is rounded up, so that any block of the list is large enough.
template <int FREE_LIST_BITS>
inline void Collection<FREE_LIST_BITS>::computeMapIndicesAlloc(unsigned int size, unsigned int &primaryIndex, unsigned int &secondaryIndex) const {
    const unsigned int msb = 31 - hkMath::countLeadingZeros<unsigned int>(size);
    const unsigned int numSecondaryBits = hkMath::min2<unsigned int>(msb - 2, 5);
    const unsigned int shift = msb - numSecondaryBits;
    const unsigned int granularity = 1 << shift;
    unsigned int index = size & ~(1 << msb);
    index = ((index - 1 + granularity) & ~(granularity - 1)) >> shift;
    primaryIndex = (index >> numSecondaryBits) + msb - 2;
    secondaryIndex = index & ~(1 << numSecondaryBits);
}

template <int FREE_LIST_BITS>
inline void Collection<FREE_LIST_BITS>::computeMapIndicesSearch(unsigned int size, unsigned int &primaryIndex, unsigned int &secondaryIndex) const {
    const unsigned int msb = 31 - hkMath::countLeadingZeros<unsigned int>(size);
    primaryIndex = msb - 2;
    const unsigned int numSecondaryBits = hkMath::min2<unsigned int>(msb - 2, 5);
    const unsigned int shift = msb - numSecondaryBits;
    secondaryIndex = (size & ~(1 << msb)) >> shift;
}

template <int FREE_LIST_BITS>
inline void Collection<FREE_LIST_BITS>::insert(unsigned int address) {
    Block *block = accessFreeBlock(address);
    unsigned int primaryIndex;
    unsigned int secondaryIndex;
    computeMapIndicesSearch(block->getSize(), primaryIndex, secondaryIndex);
    const unsigned int head = m_freeBlocks[primaryIndex][secondaryIndex];
    Block *headBlock = accessFreeBlock(head);
    block->setPrevBlockAddress(0);
    block->setNextBlockAddress(head);
    headBlock->setPrevBlockAddress(address);
    m_freeBlocks[primaryIndex][secondaryIndex] = address;
    m_primaryBitmap |= 1 << primaryIndex;
    m_secondaryBitmaps[primaryIndex] |= 1 << secondaryIndex;
}

template <int FREE_LIST_BITS>
inline void Collection<FREE_LIST_BITS>::remove(unsigned int address, unsigned int primaryIndex, unsigned int secondaryIndex) {
    const Block *block = getFreeBlock(address);
    const unsigned int prev = block->getPrevBlockAddress();
    const unsigned int next = block->getNextBlockAddress();
    accessFreeBlock(next)->setPrevBlockAddress(prev);
    accessFreeBlock(prev)->setNextBlockAddress(next);
    if (m_freeBlocks[primaryIndex][secondaryIndex] == address) {
        m_freeBlocks[primaryIndex][secondaryIndex] = next;
        if (!next) {
            m_secondaryBitmaps[primaryIndex] &= ~(1 << secondaryIndex);
            if (!m_secondaryBitmaps[primaryIndex]) {
                m_primaryBitmap &= ~(1 << primaryIndex);
            }
        }
    }
}

template <int FREE_LIST_BITS>
inline unsigned int Collection<FREE_LIST_BITS>::searchForSuitableBlock(unsigned int &primaryIndex, unsigned int &secondaryIndex) const {
    unsigned int secondaryMap = m_secondaryBitmaps[primaryIndex] & (~0U << secondaryIndex);
    if (!secondaryMap) {
        const unsigned int primaryMap = m_primaryBitmap & (~0U << (primaryIndex + 1));
        if (!primaryMap) {
            return 0;
        }
        primaryIndex = hkMath::countTrailingZeros(primaryMap);
        secondaryMap = m_secondaryBitmaps[primaryIndex];
    }
    secondaryIndex = hkMath::countTrailingZeros(secondaryMap);
    return m_freeBlocks[primaryIndex][secondaryIndex];
}

template <int FREE_LIST_BITS>
inline const typename Collection<FREE_LIST_BITS>::Block *Collection<FREE_LIST_BITS>::getFreeBlock(unsigned int address) const {
    return reinterpret_cast<const Block *>(&m_storage[address]);
}

template <int FREE_LIST_BITS>
inline typename Collection<FREE_LIST_BITS>::Block *Collection<FREE_LIST_BITS>::accessFreeBlock(unsigned int address) {
    return reinterpret_cast<Block *>(&m_storage[address]);
}

template <int FREE_LIST_BITS>
inline int Collection<FREE_LIST_BITS>::isPrevPhysicalBlockFree(unsigned int address) const {
    return m_storage[address - 1] & COLLECTION_BLOCK_FREE;
}

template <int FREE_LIST_BITS>
inline unsigned int Collection<FREE_LIST_BITS>::getPrevFreePhysicalBlockSize(unsigned int address) const {
    return m_storage[address - 2];
}

template <int FREE_LIST_BITS>
inline unsigned int Collection<FREE_LIST_BITS>::computeBlockSize(unsigned int address) const {
    const int *storage = m_storage.begin();
    unsigned int end = address;
    while (!(storage[end++] & COLLECTION_BLOCK_END)) {
    }
    return end - address;
}

template <int FREE_LIST_BITS>
inline unsigned int Collection<FREE_LIST_BITS>::computePayloadSize(unsigned int address) const {
    const int *storage = m_storage.begin();
    unsigned int end = address;
    while (!(storage[end++] & COLLECTION_PAYLOAD_END)) {
    }
    return end - address;
}

template <int FREE_LIST_BITS>
inline void Collection<FREE_LIST_BITS>::blockFree(unsigned int address) {
    blockFree(address, computePayloadSize(address));
}

template <int FREE_LIST_BITS>
inline unsigned int Collection<FREE_LIST_BITS>::getNextAllocatedAddress(unsigned int address) const {
    const unsigned int endAddress = m_storage.getSize() - sizeof(Block) / sizeof(int);
    do {
        const Block *block = getFreeBlock(address);
        if (block->isFree()) {
            address += block->getSize();
        } else {
            const int *storage = m_storage.begin();
            while (!(storage[address++] & COLLECTION_BLOCK_END)) {
            }
        }
    } while (address < endAddress && getFreeBlock(address)->isFree());
    return address < endAddress ? address : 0;
}

template <int FREE_LIST_BITS>
inline unsigned int Collection<FREE_LIST_BITS>::getPrevAllocatedAddress(int address) const {
    do {
        if (isPrevPhysicalBlockFree(address)) {
            address -= getPrevFreePhysicalBlockSize(address);
        } else {
            for (address -= 2; address >= 0 && !(m_storage[address] & COLLECTION_BLOCK_END); --address) {
            }
            ++address;
        }
    } while (address > 0 && getFreeBlock(address)->isFree());
    return address;
}

}  // namespace hkcdPlanarGeometryPrimitives
