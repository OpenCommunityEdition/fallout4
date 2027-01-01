#include "havok/cloth/cloth/constraint/localrange/hcllocalrangeconstraintset.h"
#include "havok/cloth/cloth/constraint/localrange/hcllocalrangeconstraintset.local.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"

unsigned short NoOffsetCalc::offset(unsigned short ausValue, unsigned short ausValue2) {
    return ausValue;
}

hclLocalRangeConstraintSet::LocalConstraint::LocalConstraint() : m_particleIndex(0), m_referenceVertex(0), m_maximumDistance(3.40282e+38f),
                                                             m_maxNormalDistance(3.40282e+38f), m_minNormalDistance(-3.40282e+38f) {}

hclLocalRangeConstraintSet::~hclLocalRangeConstraintSet() {}

hkBool hclLocalRangeConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclLocalRangeConstraintSet::spuElfsSupported() const {
    return 1;
}
