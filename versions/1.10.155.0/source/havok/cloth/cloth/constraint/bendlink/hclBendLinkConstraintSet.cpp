#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintset.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBendLinkConstraintSet::Link::Link() : m_particleA(0), m_particleB(0), m_bendMinLength(0.0f), m_stretchMaxLength(0.0f),
                                     m_bendStiffness(1.0f), m_stretchStiffness(1.0f) {}

hclBendLinkConstraintSet::hclBendLinkConstraintSet() : hclConstraintSet(HCL_CONSTRAINTSET_BEND_LINK) {}

hkBool hclBendLinkConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclBendLinkConstraintSet::spuElfsSupported() const {
    return 1;
}
