#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/utils/meshsectionbuilder/hkmeshsectionbuilder.h"
#include "havok/common/geometryutilities/mesh/utils/primitiveutil/hkmeshprimitiveutil.h"

bool hkMeshSectionBuilder::canConcatPrimitives(hkMeshSection::PrimitiveType aePrimitiveType,
                                               hkMeshSection::PrimitiveType aePrimitiveType2) {
    if (aePrimitiveType2 == aePrimitiveType)
        return true;
    hkMeshPrimitiveUtil::PrimitiveStyle ePrimitiveStyle = hkMeshPrimitiveUtil::getPrimitiveStyle(aePrimitiveType2);
    if (ePrimitiveStyle == hkMeshPrimitiveUtil::PRIMITIVE_STYLE_UNKNOWN)
        return false;
    return ePrimitiveStyle == hkMeshPrimitiveUtil::getPrimitiveStyle(aePrimitiveType);
}

hkResult hkMeshSectionBuilder::concatPrimitives(hkMeshSection::PrimitiveType aePrimitiveType, const unsigned short *apValue, int aiValue,
                                                int aiValue2) {
    hkResult k_makeConcatable = _makeConcatable(aePrimitiveType);
    if (k_makeConcatable.m_enum != HK_SUCCESS)
        return hkResult(k_makeConcatable.m_enum);
    return _concatPrimitives(aePrimitiveType, apValue, aiValue, aiValue2);
}

hkResult hkMeshSectionBuilder::concatPrimitives(hkMeshSection::PrimitiveType aePrimitiveType, const unsigned int *apValue, int aiValue,
                                                int aiValue2) {
    hkResult k_makeConcatable = _makeConcatable(aePrimitiveType);
    if (k_makeConcatable.m_enum != HK_SUCCESS)
        return hkResult(k_makeConcatable.m_enum);
    return _concatPrimitives(aePrimitiveType, apValue, aiValue, aiValue2);
}
