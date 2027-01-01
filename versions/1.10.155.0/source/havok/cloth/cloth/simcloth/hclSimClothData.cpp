#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclSimClothData::ParticleData::ParticleData() :
    m_mass(1.0f),
    m_invMass(1.0f),
    m_radius(0.0f),
    m_friction(0.5f) {
}

void hclSimClothData::ParticleData::setMass(float afValue) {
    m_mass = afValue;
    m_invMass = afValue != 0.0f ? 1.0f / afValue : 0;
}

hclSimClothData::CollidableTransformMap::CollidableTransformMap() :
    m_transformSetIndex(-1) {
}

hclSimClothData::LandscapeCollisionData::LandscapeCollisionData() :
    m_landscapeRadius(0.05f),
    m_enableStuckParticleDetection(false),
    m_stuckParticlesStretchFactorSq(9.0f),
    m_pinchDetectionEnabled(false),
    m_pinchDetectionPriority(0),
    m_pinchDetectionRadius(0.0f) {
}

hclSimClothData::TransferMotionData::TransferMotionData() :
    m_transformSetIndex(0),
    m_transformIndex(0),
    m_transferTranslationMotion(false),
    m_minTranslationSpeed(0.0f),
    m_maxTranslationSpeed(0.0f),
    m_minTranslationBlend(0.0f),
    m_maxTranslationBlend(1.0f),
    m_transferRotationMotion(false),
    m_minRotationSpeed(0.0f),
    m_maxRotationSpeed(0.0f),
    m_minRotationBlend(0.0f),
    m_maxRotationBlend(1.0f) {
}

hclSimClothData::hclSimClothData(const char *name, int numParticles) : m_name(name), m_totalMass(0.0f), m_maxCollisionPairs(0),
    m_numLandscapeCollidableParticles(0), m_doNormals(false) {
    m_particleDatas.setSize(numParticles);
    m_staticCollisionMasks.setSize(numParticles, 0);
    m_perParticlePinchDetectionEnabledFlags.setSize(numParticles, hkBool(false));
}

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
