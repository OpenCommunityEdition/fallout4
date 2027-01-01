#include <xmmintrin.h>
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvectornf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

hkVectorNf::hkVectorNf(int size) : m_size(size), m_flags(0) {
    if (size > 0) {
        int numVecs = size + 3 >> 2;
        m_elements = static_cast<hkVector4f *>(hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(), numVecs * 16, 16));
        m_elements[numVecs - 1].setZero();
        m_flags = -2147483648;
    }
}

hkVectorNf::hkVectorNf(const float *v, int size) : m_size(size), m_flags(0) {
    if (size > 0) {
        int numVecs = getNumVectors();
        m_elements = static_cast<hkVector4f *>(hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(), numVecs * 16, 16));
        _setValues(m_elements, v, size);
        m_flags = -2147483648;
    }
}

void hkVectorNf::set(const float *apValue, int aiValue) {
    _setSize(aiValue);
    if (aiValue > 0)
        _setValues(m_elements, apValue, aiValue);
}

void hkVectorNf::setSizeAndZero(int aiValue) {
    _setSize(aiValue);
    setZero();
}

void hkVectorNf::operator=(const hkVectorNf &source) {
    _setSize(source.m_size);
    hkVector4f *out = m_elements;
    int count = source.m_size;
    hkVector4f *in = source.m_elements;
    hkVector4f *end = &out[static_cast<__int64>(count + 3) >> 2];
    while (out != end) {
        __m128 k__m = in->m_quad;
        hkVector4f *current = out;
        ++out;
        current->m_quad = k__m;
        ++in;
    }
}

hkSimdFloat32 hkVectorNf::length() const {
    return const_cast<hkVectorNf *>(this)->lengthSquared().sqrt();
}

void hkVectorNf::setSub(const hkVectorNf &a, const hkVectorNf &b) {
    if (a.m_size != m_size)
        _setSizeAndZeroLast(a.m_size);
    hkVector4f *dst = m_elements;
    hkVector4f *srcA = a.m_elements;
    hkVector4f *srcB = b.m_elements;
    hkVector4f *end = &m_elements[m_size + 3 >> 2];
    for (; dst < end; dst++, srcA++, srcB++)
        dst->setSub(*srcA, *reinterpret_cast<const hkSimdFloat32 *>(srcB));
}

void hkVectorNf::setAdd(const hkVectorNf &a, const hkVectorNf &b) {
    if (a.m_size != m_size)
        _setSizeAndZeroLast(a.m_size);
    hkVector4f *dst = m_elements;
    hkVector4f *srcA = a.m_elements;
    hkVector4f *srcB = b.m_elements;
    hkVector4f *end = &m_elements[m_size + 3 >> 2];
    for (; dst < end; dst++, srcA++, srcB++)
        dst->setAdd(*srcA, *reinterpret_cast<const hkSimdFloat32 *>(srcB));
}
