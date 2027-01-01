#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/source/common/base/types/hkbasetypes.h"

bool hkVertexFormat_orderComponents(const hkVertexFormat::Element &, const hkVertexFormat::Element &);

void hkVertexFormat::Element::getText(hkStringBuf &arStringBuf) const {
    arStringBuf.printf("%s(%i) %s(%i)", hkVertexFormat::s_usageText[m_usage], m_subUsage, hkVertexFormat::s_typeText[m_dataType],
        m_numValues);
}

hkVertexFormat::hkVertexFormat() : m_numElements(0) {}

hkVertexFormat::hkVertexFormat(const hkVertexFormat &arVertexFormat) {
    set(arVertexFormat);
}

void hkVertexFormat::operator=(const hkVertexFormat &arVertexFormat) {
    set(arVertexFormat);
}

bool hkVertexFormat::operator==(const hkVertexFormat &rhs) const {
    if (m_numElements != rhs.m_numElements)
        return false;
    for (int i = 0; i < m_numElements; ++i) {
        if (!(m_elements[i].m_dataType.val() == rhs.m_elements[i].m_dataType.val()
            && m_elements[i].m_numValues == rhs.m_elements[i].m_numValues
            && m_elements[i].m_usage.val() == rhs.m_elements[i].m_usage.val()
            && m_elements[i].m_subUsage == rhs.m_elements[i].m_subUsage && m_elements[i].m_flags == rhs.m_elements[i].m_flags))
            return false;
    }
    return true;
}

void hkVertexFormat::makeCanonicalOrder() {
    if (isCanonicalOrder())
        return;
    int n = m_numElements;
    if (n <= 1)
        return;
    hkAlgorithm::quickSortRecursive<Element, bool (__cdecl *)(Element const &, Element const &)>(m_elements, 0, n - 1,
        hkVertexFormat_orderComponents);
}

void hkVertexFormat::addElement(const hkVertexFormat::Element &data) {
    if (m_numElements < 32) {
        unsigned int b = data.m_subUsage;
        unsigned int a = data.m_usage.val();
        if (findElementIndex(static_cast<ComponentUsage>(a), b) < 0) {
            __int64 idx = m_numElements;
            Element kElement = data;
            m_elements[idx] = kElement;
            ++m_numElements;
        }
    }
}

hkVertexFormat::SharingType hkVertexFormat::calculateSharingType() const {
    int count = m_numElements;
    int iValue = 0;
    int flagged = iValue;
    __int64 remaining = count;
    if (count > 0) {
        const hkFlags<HintFlags, unsigned char> *pFlags = &m_elements[0].m_flags;
        do {
            if (pFlags->get(8))
                ++flagged;
            pFlags += 8;
            --remaining;
        } while (remaining);
        if (flagged)
            iValue = flagged != count ? 2 : 1;
    }
    return static_cast<SharingType>(iValue);
}
