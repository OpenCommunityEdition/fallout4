#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/utils/primitiveutil/hkmeshprimitiveutil.h"

hkMeshPrimitiveUtil::PrimitiveStyle hkMeshPrimitiveUtil::getPrimitiveStyle(hkMeshSection::PrimitiveType aePrimitiveType) {
    if (aePrimitiveType != hkMeshSection::PRIMITIVE_TYPE_UNKNOWN) {
        if (aePrimitiveType != hkMeshSection::PRIMITIVE_TYPE_POINT_LIST) {
            if (aePrimitiveType != hkMeshSection::PRIMITIVE_TYPE_LINE_LIST)
                return static_cast<unsigned int>(aePrimitiveType - 3) <= 1 ? PRIMITIVE_STYLE_TRIANGLE : PRIMITIVE_STYLE_UNKNOWN;
            return PRIMITIVE_STYLE_LINE;
        }
        return PRIMITIVE_STYLE_POINT;
    }
    return PRIMITIVE_STYLE_UNKNOWN;
}

hkMergeMeshPrimitvesCalculator::hkMergeMeshPrimitvesCalculator() : m_mergedPrimitiveType(hkMeshSection::PRIMITIVE_TYPE_UNKNOWN), m_mergedIndexType(hkMeshSection::INDEX_TYPE_UINT16), m_numTotalPrimitives(0) {}
