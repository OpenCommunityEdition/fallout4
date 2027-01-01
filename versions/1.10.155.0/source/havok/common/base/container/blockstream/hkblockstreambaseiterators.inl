#pragma once

__forceinline hkBlockStreamBase::Reader::Reader() {}

__forceinline hkBlockStreamBase::Reader::~Reader() {}

__forceinline void hkBlockStreamBase::Reader::setEmpty() {
    m_currentByteLocation = 0;
}

__forceinline int hkBlockStreamBase::Reader::getNumUnreadElementsInThisBlock() const {
    return m_numElementsToReadInThisBlock;
}

__forceinline const void *hkBlockStreamBase::Reader::advanceAndAccessNext(int thisElemSize) {
    m_numElementsToReadInThisBlock--;
    if (m_numElementsToReadInThisBlock > 0) {
        const char *next = m_currentByteLocation + thisElemSize;
        m_currentByteLocation = next;
        return next;
    }
    return advanceToNewBlock();
}

__forceinline const void *hkBlockStreamBase::Reader::access() {
    return m_currentByteLocation;
}

__forceinline int hkBlockStreamBase::Reader::getBlockBytesLeft() const {
    return static_cast<int>(static_cast<const char *>(m_currentBlock->end()) - m_currentByteLocation);
}

__forceinline hkBlockStreamBase::Writer::Writer() : m_blockStream(0) {}

__forceinline hkBlockStreamBase::Writer::~Writer() {}

__forceinline void hkBlockStreamBase::Writer::advance(int numBytes) {
    m_currentByteLocation += numBytes;
    m_currentBlockNumElems++;
}

// The next element begins a new block.
__forceinline void hkBlockStreamBase::Writer::setCurrentBlockFull() {
    if (m_currentByteLocation) {
        m_currentByteLocation = sizeof(m_currentBlock->m_data);
        allocateAndAccessNewBlock();
    }
}

__forceinline int hkBlockStreamBase::Writer::getBlockBytesLeft() const {
    return static_cast<int>(sizeof(m_currentBlock->m_data)) - m_currentByteLocation;
}

__forceinline void *hkBlockStreamBase::Writer::reserveBytes(int numBytes) {
    if (m_currentByteLocation + numBytes <= static_cast<int>(sizeof(m_currentBlock->m_data))) {
        return static_cast<char *>(m_currentBlock->begin()) + m_currentByteLocation;
    }
    return allocateAndAccessNewBlock();
}

__forceinline void *hkBlockStreamBase::Writer::advanceAndReserveNext(int thisElemSize, int maxBytesNext) {
    advance(thisElemSize);
    return reserveBytes(maxBytesNext);
}

__forceinline hkBlockStreamBase::Block *hkBlockStreamBase::Writer::getCurrentBlock() const {
    return m_currentBlock;
}

__forceinline int hkBlockStreamBase::Writer::getTotalNumElems() {
    return m_blockStream->m_numTotalElements + m_currentBlockNumElems;
}

__forceinline void hkBlockStreamBase::Writer::finalizeLastBlock(Block *__restrict currentBlock, Block *__restrict nextBlock, int numElems, int bytesUsed) {
    currentBlock->m_next = nextBlock;
    currentBlock->m_numElementsAndBytesUsed = static_cast<unsigned short>(numElems) | (static_cast<unsigned short>(bytesUsed) << 16);
    m_blockStream->m_numTotalElements += numElems;
}

__forceinline const void *hkBlockStreamBase::Consumer::consumeAndAccessNext(int thisElemSize) {
    const int numElements = m_numElementsToReadInThisBlock - 1;
    const char *next = m_currentByteLocation + thisElemSize;
    m_numElementsToReadInThisBlock = numElements;
    if (numElements > 0) {
        m_currentByteLocation = next;
        return next;
    }
    return freeAndAdvanceToNewBlock();
}

__forceinline hkBlockStreamBase::Block *hkBlockStreamBase::Consumer::getCurrentBlock() {
    return const_cast<Block *>(m_currentBlock);
}

__forceinline char *hkBlockStreamBase::Consumer::getCurrentByteLocation() {
    return const_cast<char *>(m_currentByteLocation);
}

__forceinline void hkBlockStreamBase::RandomAccessConsumer::consume(Block *block, int offset) {
    if (block == m_currentBlock) {
        m_numElementsToFreeInCurrentBlock++;
        m_debugOffset = offset;
        return;
    }
    if (m_currentBlock) {
        consumeCurrentBlock();
    }
    m_currentBlock = block;
    m_numElementsToFreeInCurrentBlock = 1;
    m_debugOffset = offset;
}

__forceinline void hkBlockStreamBase::Modifier::setToRange(const Range *range) {
    Reader::setToRange(range);
}

__forceinline void *hkBlockStreamBase::Modifier::advanceAndAccessNext(int thisElemSize) {
    m_numElementsToReadInThisBlock--;
    const char *next = m_currentByteLocation + thisElemSize;
    m_currentByteLocation = next;
    if (m_numElementsToReadInThisBlock <= 0) {
        return advanceToNewBlock();
    }
    return const_cast<char *>(next);
}

__forceinline void *hkBlockStreamBase::Modifier::batchAdvanceAndAccessNext(unsigned int count, int thisElemSize) {
    m_numElementsToReadInThisBlock -= count;
    const char *next = m_currentByteLocation + count * thisElemSize;
    m_currentByteLocation = next;
    if (m_numElementsToReadInThisBlock <= 0) {
        return advanceToNewBlock();
    }
    return const_cast<char *>(next);
}

__forceinline void *hkBlockStreamBase::Modifier::access() {
    return getCurrentByteLocation();
}

__forceinline hkBlockStreamBase::Block *hkBlockStreamBase::Modifier::getCurrentBlock() {
    return const_cast<Block *>(m_currentBlock);
}

__forceinline char *hkBlockStreamBase::Modifier::getCurrentByteLocation() {
    return const_cast<char *>(m_currentByteLocation);
}
