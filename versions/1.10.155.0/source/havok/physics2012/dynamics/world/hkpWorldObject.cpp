#include <windows.h>
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

hkWorldOperation::Result hkpWorldObject::setShape(const hkpShape *apShape) {
    return hkWorldOperation::DONE;
}

hkWorldOperation::Result hkpWorldObject::updateShape(hkpShapeModifier *apShapeModifier) {
    return hkWorldOperation::DONE;
}

void hkpWorldObject::lockProperty(unsigned int auiValue) {
    if (m_world && m_world->m_propertyMasterLock)
        EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_world->m_propertyMasterLock));
}

void hkpWorldObject::unlockProperty(unsigned int auiValue) {
    if (m_world && m_world->m_propertyMasterLock)
        LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_world->m_propertyMasterLock));
}

void hkpWorldObject::markForWriteImpl() {}

void hkpWorldObject::checkReadWrite() {}

void hkpWorldObject::checkReadOnly() const {}
