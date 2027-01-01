#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"

class Dummy;

void hknpBodyManager::rebuildBodyIdToCellIndexMap() {
    for (int i = 0; i < m_bodies.getSize(); ++i) {
        if (m_bodies[i].m_broadPhaseId + 1 && m_bodies[i].m_flags.get(8))
            m_bodyIdToCellIndexMap[i] = m_motionManager->getMotion(m_bodies[i].m_motionId).m_cellIndex;
    }
}

void hknpBodyManager::clearPropertyFromAllBodies(unsigned short ausValue) {
    hknpBodyManager::PropertyBuffer *pPropertyBuffer;
    if (m_propertyMap.get(ausValue, &pPropertyBuffer).m_enum == HK_SUCCESS) {
        m_propertyMap.remove(ausValue);
        hknpBodyManager::PropertyBuffer::destruct(pPropertyBuffer);
    }
}

void hknpBodyManager::clearAllPropertiesFromAllBodies() {
    for (Dummy *it = m_propertyMap.getIterator(); m_propertyMap.isValid(it); it = m_propertyMap.getNext(it))
        PropertyBuffer::destruct(m_propertyMap.getValue(it));
    m_propertyMap.clear();
}

void hknpBodyManager::checkConsistency() const {}

void hknpBodyManager::ScheduledBodyChange::clear() {
    m_bodyId = 0x7FFFFFFF;
    m_pendingAddIndex = 0x7FFFFFFF;
    m_scheduledBodyFlags = 0;
}
