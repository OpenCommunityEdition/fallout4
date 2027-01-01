#pragma once

__forceinline hkBlockStreamBase::Stream::~Stream() {}

__forceinline bool hkBlockStreamBase::Stream::isEmpty() const {
    return m_numTotalElements == 0;
}

__forceinline int hkBlockStreamBase::Stream::getTotalNumElems() const {
    return m_numTotalElements;
}

__forceinline int hkBlockStreamBase::Stream::getTotalBytesAllocated() const {
    return static_cast<int>(m_blocks.getSize() * sizeof(Block));
}

__forceinline const hkBlockStreamAllocator *hkBlockStreamBase::Stream::getAllocator() const {
    return m_allocator;
}

__forceinline const hkBlockStreamBase::Block *hkBlockStreamBase::Stream::begin() const {
    return m_blocks[0];
}

__forceinline const hkBlockStreamBase::Block *hkBlockStreamBase::Stream::last() const {
    return m_blocks.back();
}

__forceinline hkBlockStreamBase::Block *hkBlockStreamBase::Stream::beginRw() {
    return m_blocks[0];
}

__forceinline hkBlockStreamBase::Block *hkBlockStreamBase::Stream::lastRw() {
    return m_blocks.back();
}

__forceinline void hkBlockStreamBase::Stream::checkBlockOwnership(const Block *) const {}
