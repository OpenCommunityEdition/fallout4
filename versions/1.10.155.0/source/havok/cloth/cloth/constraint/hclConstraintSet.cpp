#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hclConstraintSet::hclConstraintSet(hclConstraintSetType aeHclConstraintSetType) : m_name("Unnamed"), m_type(aeHclConstraintSetType) {}

hclConstraintSet::~hclConstraintSet() {
}

hkReferencedObject *hclConstraintSet::createInstanceData(const hclSimClothInstance *apHclSimClothInstance) const {
    return 0;
}

unsigned int hclConstraintSet::spuElfsSupported() const {
    return 0;
}

hkBool hclConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

void hclConstraintSet::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {}

void hclConstraintSet::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}
