#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/constraint/transition/hcltransitionconstraintset.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hclTransitionConstraintInstanceData::transitionToSimulation() {
    m_state = STATE_TO_SIMULATION;
    m_time = 0.0f;
}

void hclTransitionConstraintInstanceData::forceAnimate() {
    int numParticles = m_maxDistance.getSize();
    m_state = STATE_ANIMATED;
    m_time = 0.0f;
    m_maxDistance._setSize(hkContainerHeapAllocator::s_alloc, numParticles, 3.40282e+38f);
}

void hclTransitionConstraintInstanceData::step(float afValue) {
    switch (m_state) {
    case STATE_TO_SIMULATION:
        m_time = afValue + m_time;
        if (m_time > m_owner->m_toSimPlusDelayPeriod)
            m_state = static_cast<hclTransitionConstraintInstanceData::State>(m_state - 3);
        break;
    case STATE_TO_ANIMATION:
        m_time = afValue + m_time;
        if (m_time > m_owner->m_toAnimPlusDelayPeriod)
            m_state = STATE_ANIMATED;
        break;
    }
}

hclTransitionConstraintSet::hclTransitionConstraintSet() :
    hclConstraintSet(HCL_CONSTRAINTSET_TRANSITION) {
}

hclTransitionConstraintSet::~hclTransitionConstraintSet() {
}

hkReferencedObject *hclTransitionConstraintSet::createInstanceData(const hclSimClothInstance *apHclSimClothInstance) const {
    return new hclTransitionConstraintInstanceData(apHclSimClothInstance, this);
}

hkBool hclTransitionConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclTransitionConstraintSet::spuElfsSupported() const {
    return 1;
}

void hclTransitionConstraintSet::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    for (int i = 0; i < m_perParticleData.getSize(); ++i)
        arHclBufferUsageTracker.flagVertexRead(m_referenceMeshBufferIdx, m_perParticleData[i].m_referenceVertex,
            hclBufferUsage::COMPONENT_POSITION);
}
