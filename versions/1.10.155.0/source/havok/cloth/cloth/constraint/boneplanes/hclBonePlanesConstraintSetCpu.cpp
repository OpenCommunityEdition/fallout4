#include "havok/cloth/cloth/constraint/boneplanes/hclboneplanesconstraintset.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBonePlanesConstraintSet::hclBonePlanesConstraintSet() :
    hclConstraintSet(HCL_CONSTRAINTSET_BONE_PLANES) {
}

hclBonePlanesConstraintSet::~hclBonePlanesConstraintSet() {
}

hkBool hclBonePlanesConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclBonePlanesConstraintSet::spuElfsSupported() const {
    return 1;
}

void hclBonePlanesConstraintSet::getTransformSetUsage(hclTransformSetUsageTracker &tracker) const {
    int n = m_bonePlanes.getSize();
    const BonePlane *entry = m_bonePlanes.begin();
    for (int i = 0; i < n; ++i, ++entry)
        tracker.flagTransformRead(m_transformSetIndex, entry->m_transformIndex, hclTransformSetUsage::COMPONENT_INVTRANSPOSE);
}
