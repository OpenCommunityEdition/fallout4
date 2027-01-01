#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/buffer/hclvectorbuffer.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBuffer *hclSimClothInstance::createPreviousPositionsPlug() {
    hclBuffer *pCreateCurrentPositionsPlug = createCurrentPositionsPlug();
    pCreateCurrentPositionsPlug->m_positions.m_bufferStart = &m_particlePositionsPrevious[0];
    pCreateCurrentPositionsPlug->m_normals.m_bufferStart = 0;
    pCreateCurrentPositionsPlug->m_normals.m_numElements = 0;
    pCreateCurrentPositionsPlug->m_normals.m_stride = 0;
    return pCreateCurrentPositionsPlug;
}

void hclSimClothInstance::addAction(const hclAction *apHclAction) {
    apHclAction->addReference();
    m_actions.pushBack(apHclAction);
}

void hclSimClothInstance::enableCollisionAabbsUpdate(bool abValue) {
    m_updateCollisionAabbs = abValue;
}

void hclSimClothInstance::removeLandscapeCollision() {
    m_landscapePlanes->removeReference();
    m_landscapePlanes = 0;
    m_landscapeTriangles = 0;
    m_landscapeConvexes = 0;
    enableCollisionAabbsUpdate(false);
}

const hclSimClothData::OverridableSimulationInfo &hclSimClothInstance::getSimulationInfo() const {
    if (!m_overriddenSimulationInfo)
        return m_simClothData->m_simulationInfo;
    return *m_overriddenSimulationInfo;
}
