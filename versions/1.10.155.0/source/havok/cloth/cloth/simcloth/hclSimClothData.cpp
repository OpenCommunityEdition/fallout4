#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclSimClothData::ParticleData::ParticleData() : m_mass(1.0f), m_invMass(1.0f), m_radius(0.0f), m_friction(0.5f) {}

void hclSimClothData::ParticleData::setMass(float afValue) {
    m_mass = afValue;
    m_invMass = afValue != 0.0f ? 1.0f / afValue : 0;
}

hclSimClothData::CollidableTransformMap::CollidableTransformMap() : m_transformSetIndex(-1) {}

hclSimClothInstance *hclSimClothData::createInstance(const hkTransformf &arTransformf) const {
    return new hclSimClothInstance(this, arTransformf);
}

void hclSimClothData::addAction(const hclAction *apHclAction) {
    apHclAction->addReference();
    m_actions.pushBack(apHclAction);
}

void hclSimClothData::enableTransferMotion(hclSimClothData::TransferMotionData &arTransferMotionData) {
    m_simulationInfo.m_transferMotionEnabled = true;
    m_transferMotionData = arTransferMotionData;
}

void hclSimClothData::disableTransferMotion() {
    if (m_simulationInfo.m_transferMotionEnabled)
        m_simulationInfo.m_transferMotionEnabled = false;
}
