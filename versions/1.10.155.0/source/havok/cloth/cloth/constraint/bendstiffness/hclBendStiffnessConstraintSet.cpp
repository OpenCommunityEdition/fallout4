#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintset.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"

hclBendStiffnessConstraintSet::Link::Link() {
    m_weightA = 0.0f;
    m_weightB = 0.0f;
    m_weightC = 0.0f;
    m_weightD = 0.0f;
    m_bendStiffness = 1.0f;
    m_restCurvature = 0.0f;
    m_particleA = 0;
    m_particleB = 0;
    m_particleC = 0;
    m_particleD = 0;
}

hclBendStiffnessConstraintSet::hclBendStiffnessConstraintSet() :
    hclConstraintSet(HCL_CONSTRAINTSET_BEND_STIFFNESS),
    m_useRestPoseConfig(false) {
}

hkBool hclBendStiffnessConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclBendStiffnessConstraintSet::spuElfsSupported() const {
    return 1;
}
