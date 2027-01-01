#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/constraint/antipinch/hclantipinchconstraintset.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclAntiPinchConstraintSet::hclAntiPinchConstraintSet() : hclConstraintSet(HCL_CONSTRAINTSET_ANTI_PINCH) {}

hclAntiPinchConstraintSet::~hclAntiPinchConstraintSet() {}

hkReferencedObject *hclAntiPinchConstraintSet::createInstanceData(const hclSimClothInstance *apHclSimClothInstance) const {
    return new hclAntiPinchConstraintInstanceData(apHclSimClothInstance, this);
}

hkBool hclAntiPinchConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclAntiPinchConstraintSet::spuElfsSupported() const {
    return 1;
}

void hclAntiPinchConstraintSet::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    for (int i = 0; i < m_perParticleData.getSize(); ++i)
        arHclBufferUsageTracker.flagVertexRead(m_referenceMeshBufferIdx, m_perParticleData[i].m_referenceVertex,
            hclBufferUsage::COMPONENT_POSITION);
}
