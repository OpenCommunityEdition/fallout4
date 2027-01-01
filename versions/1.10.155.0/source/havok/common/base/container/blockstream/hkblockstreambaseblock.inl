#pragma once

__forceinline void hkBlockStreamBase::Block::setHeaderToZero() {
    hkVector4f *header = reinterpret_cast<hkVector4f *>(this);
    header[0] = hkVector4f::getConstant<HK_QUADREAL_0>();
    header[1] = hkVector4f::getConstant<HK_QUADREAL_0>();
}

__forceinline void *hkBlockStreamBase::Block::begin() {
    return m_data;
}

__forceinline const void *hkBlockStreamBase::Block::begin() const {
    return m_data;
}

__forceinline void *hkBlockStreamBase::Block::end() {
    return this + 1;
}

__forceinline const void *hkBlockStreamBase::Block::end() const {
    return this + 1;
}

// The number of elements is in the lower half, so that it can be decreased atomically.
__forceinline unsigned short hkBlockStreamBase::Block::getNumElements() const {
    return static_cast<unsigned short>(m_numElementsAndBytesUsed);
}

__forceinline unsigned short hkBlockStreamBase::Block::getBytesUsed() const {
    return static_cast<unsigned short>(m_numElementsAndBytesUsed >> 16);
}

__forceinline void hkBlockStreamBase::Block::setNumElements(unsigned short num) {
    m_numElementsAndBytesUsed &= 0xffff0000;
    m_numElementsAndBytesUsed |= num;
}

__forceinline void hkBlockStreamBase::Block::setBytesUsed(unsigned short bytes) {
    m_numElementsAndBytesUsed &= 0x0000ffff;
    m_numElementsAndBytesUsed |= bytes << 16;
}

__forceinline void hkBlockStreamBase::Block::atomicDecreaseElementCount(int num) {
    hkCriticalSection::atomicExchangeAdd(&m_numElementsAndBytesUsed, -num);
}
