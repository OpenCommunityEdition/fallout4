#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"

void hknpBodyManager::clearPropertyFromAllBodies(unsigned short ausValue) {
    hknpBodyManager::PropertyBuffer *pPropertyBuffer;
    if (m_propertyMap.get(ausValue, &pPropertyBuffer).m_enum == HK_SUCCESS) {
        m_propertyMap.remove(ausValue);
        hknpBodyManager::PropertyBuffer::destruct(pPropertyBuffer);
    }
}

void hknpBodyManager::checkConsistency() const {}

void hknpBodyManager::ScheduledBodyChange::clear() {
    m_bodyId = 0x7FFFFFFF;
    m_pendingAddIndex = 0x7FFFFFFF;
    m_scheduledBodyFlags = 0;
}
