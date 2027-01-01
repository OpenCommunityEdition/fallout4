#include "havok/cloth/cloth/collide/shape/pointcontactplanes/hclpointcontactplanesshape.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/buffer/hclvectorbuffer.h"
#include "havok/source/cloth/cloth/collide/collisiontriangles/hclcollisionconvexes.h"
#include "havok/source/cloth/cloth/collide/collisiontriangles/hclcollisiontriangles.h"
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

bool hclSimClothInstance::isPinchDetectionRequired() const {
    int count = 0;
    for (int i = 0; i < m_instanceCollidables.getSize(); ++i) {
        if (m_instanceCollidables[i] && m_simClothData->m_collidablePinchingDatas[i].m_pinchDetectionEnabled)
            ++count;
    }
    for (int j = 0; j < m_worldCollidables.getSize(); ++j) {
        const hclCollidable *member = m_worldCollidables[j];
        if (member && member->m_pinchDetectionEnabled)
            ++count;
    }
    if (getSimulationInfo().m_landscapeCollisionEnabled) {
        if ((m_landscapeTriangles && m_landscapeTriangles->m_triangles.getSize()) || (m_landscapeConvexes
            && m_landscapeConvexes->m_convexes.getSize())) {
            if (m_simClothData->m_numLandscapeCollidableParticles > 0 && m_landscapePlanes)
                ++count;
        }
    }
    return count > 1;
}

void hclSimClothInstance::addLandscapeCollision(hclCollisionTriangles *landscapeTriangles, hclCollisionConvexes *landscapeConvexes) {
    hclPointContactPlanesShape *shape = new hclPointContactPlanesShape;
    m_landscapePlanes = new hclCollidable(shape);
    shape->removeReference();
    if (m_simClothData->m_simulationInfo.m_pinchDetectionEnabled && m_simClothData->m_landscapeCollisionData.m_pinchDetectionEnabled) {
        m_landscapePlanes->m_pinchDetectionEnabled = m_simClothData->m_landscapeCollisionData.m_pinchDetectionEnabled;
        m_landscapePlanes->m_pinchDetectionPriority = m_simClothData->m_landscapeCollisionData.m_pinchDetectionPriority;
        m_landscapePlanes->m_pinchDetectionRadius = m_simClothData->m_landscapeCollisionData.m_pinchDetectionRadius;
    }
    m_landscapeTriangles = landscapeTriangles;
    m_landscapeConvexes = landscapeConvexes;
    enableCollisionAabbsUpdate(true);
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
