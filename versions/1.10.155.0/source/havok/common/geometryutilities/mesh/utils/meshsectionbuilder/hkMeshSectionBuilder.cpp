#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/utils/meshsectionbuilder/hkmeshsectionbuilder.h"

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
