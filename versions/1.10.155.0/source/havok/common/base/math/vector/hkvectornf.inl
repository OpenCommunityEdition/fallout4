#pragma once

__forceinline hkVectorNf::~hkVectorNf() {
    if (isAllocated()) {
        hkAlignedDeallocate<hkVector4f>(m_elements);
    }
}

__forceinline hkVectorNf::hkVectorNf() : m_elements(0), m_size(0), m_flags(0) {
}

__forceinline float * hkVectorNf::getElements() {
    return reinterpret_cast<float *>(m_elements);
}

__forceinline const float * hkVectorNf::getElements() const {
    return reinterpret_cast<const float *>(m_elements);
}

__forceinline float & hkVectorNf::operator[](int i) {
    return getElements()[i];
}

__forceinline const float & hkVectorNf::operator[](int i) const {
    return getElements()[i];
}

__forceinline void hkVectorNf::setSize(int size) {
    if (size != m_size) {
        _setSizeAndZeroLast(size);
    }
}

__forceinline int hkVectorNf::getNumVectors() const {
    return (m_size + 3) >> 2;
}

__forceinline hkBool hkVectorNf::isAllocated() const {
    return (m_flags & 0x80000000) ? true : false;
}

__forceinline hkVector4f * hkVectorNf::getVectors() {
    return m_elements;
}

__forceinline const hkVector4f * hkVectorNf::getVectors() const {
    return m_elements;
}
