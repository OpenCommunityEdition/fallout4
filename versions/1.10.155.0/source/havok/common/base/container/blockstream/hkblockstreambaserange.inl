#pragma once

__forceinline hkBlockStreamBase::Range::Range() : m_numElements(0) {}

__forceinline void hkBlockStreamBase::Range::clearRange() {
    m_startBlock = 0;
    m_numElements = 0;
}

__forceinline bool hkBlockStreamBase::Range::isEmpty() const {
    return m_numElements == 0;
}

// Until the end point is known, the number of elements is that of those before the range, negative.
__forceinline void hkBlockStreamBase::Range::setStartPoint(const Writer *__restrict writer) {
    const unsigned short startBlockNumElements = static_cast<unsigned short>(writer->m_currentBlockNumElems);
    const unsigned short startByteLocation = static_cast<unsigned short>(writer->m_currentByteLocation);
    int numElements = writer->m_blockStream->getTotalNumElems();
    numElements += writer->m_currentBlockNumElems;
    m_startBlock = writer->m_currentBlock;
    m_startByteLocation = startByteLocation;
    m_startBlockNumElements = startBlockNumElements;
    m_numElements = -numElements;
}

__forceinline void hkBlockStreamBase::Range::setStartPointExclusive(Writer *__restrict writer) {
    writer->setCurrentBlockFull();
    setStartPoint(writer);
}

__forceinline void hkBlockStreamBase::Range::setEndPointExclusive(Writer *__restrict writer) {
    writer->setCurrentBlockFull();
    setEndPoint(writer);
}

__forceinline void hkBlockStreamBase::Range::setEntireStream(Stream *__restrict stream) {
    const int numElements = stream->getTotalNumElems();
    const bool isEmpty = stream->isEmpty();
    Block *firstBlock = !isEmpty ? stream->beginRw() : 0;
    m_startBlock = firstBlock;
    m_startByteLocation = 0;
    m_startBlockNumElements = !isEmpty ? firstBlock->getNumElements() : 0;
    m_numElements = numElements;
}

__forceinline hkBlockStreamBase::LinkedRange::LinkedRange() : m_next(0) {}

__forceinline void hkBlockStreamBase::LinkedRange::clearRange() {
    Range::clearRange();
    m_next = 0;
}

__forceinline int hkBlockStreamBase::LinkedRange::getLinkedNumElements() const {
    int numElements = 0;
    for (const LinkedRange *range = this; range; range = range->m_next) {
        numElements += range->m_numElements;
    }
    return numElements;
}

// The range has to live as long as this one, which only points to it. An empty one becomes a copy of it.
template <class RANGE>
__forceinline void hkBlockStreamBase::LinkedRange::appendPersistentRange(RANGE *range) {
    if (m_numElements == 0) {
        *static_cast<RANGE *>(this) = *range;
    } else {
        range->m_next = m_next;
        m_next = range;
    }
}
