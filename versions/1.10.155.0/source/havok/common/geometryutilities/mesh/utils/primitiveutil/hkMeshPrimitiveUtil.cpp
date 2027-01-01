#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/utils/primitiveutil/hkmeshprimitiveutil.h"
#include "havok/source/common/base/container/array/hkarray.h"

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

int hkMeshPrimitiveUtil::calculateNumIndices(hkMeshSection::PrimitiveType aePrimitiveType, int aiValue) {
    switch (aePrimitiveType) {
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        return aiValue + 2;
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        return aiValue * 3;
    case hkMeshSection::PRIMITIVE_TYPE_LINE_LIST:
        return aiValue * 2;
    case hkMeshSection::PRIMITIVE_TYPE_POINT_LIST:
        return aiValue;
    }
    return 0;
}

void hkMeshPrimitiveUtil::appendTriangleIndices(const hkMeshShape *apMeshShape, int aiValue,
                                                hkArray<unsigned short, hkContainerHeapAllocator> &arArray) {
    hkMeshSection kMeshSection;
    apMeshShape->lockSection(aiValue, 1, kMeshSection);
    appendTriangleIndices(kMeshSection, arArray);
    apMeshShape->unlockSection(kMeshSection);
}

hkMergeMeshPrimitvesCalculator::hkMergeMeshPrimitvesCalculator() : m_mergedPrimitiveType(hkMeshSection::PRIMITIVE_TYPE_UNKNOWN),
                                                               m_mergedIndexType(hkMeshSection::INDEX_TYPE_UINT16),
                                                               m_numTotalPrimitives(0) {}
