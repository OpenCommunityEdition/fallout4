#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/cloth/cloth/utilities/constraintstiffness/hclconstraintstiffnessmodelutil.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hclConstraintStiffnessModelUtil::setStiffnessModel(hclSimClothInstance *apHclSimClothInstance,
                                                        hclConstraintStiffnessModelUtil::Type aeType, float afValue, float afValue2) {
    apHclSimClothInstance->m_constraintStiffnessModelType = aeType;
    if (aeType == NONE) {
        apHclSimClothInstance->m_slowMotionFactor = 1.0f;
        apHclSimClothInstance->m_worldSteppingFactor = 1.0f;
    } else {
        apHclSimClothInstance->m_slowMotionFactor = afValue;
        apHclSimClothInstance->m_worldSteppingFactor = afValue2;
    }
}

void hclConstraintStiffnessModelUtil::setStiffnessModel(hclClothInstance *apHclClothInstance, hclConstraintStiffnessModelUtil::Type aeType,
                                                        float afValue, float afValue2) {
    for (int i = 0; i < apHclClothInstance->m_simClothInstances.getSize(); ++i)
        setStiffnessModel(apHclClothInstance->m_simClothInstances[i], aeType, afValue, afValue2);
}
