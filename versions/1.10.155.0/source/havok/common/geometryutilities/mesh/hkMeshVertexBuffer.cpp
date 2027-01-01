#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
