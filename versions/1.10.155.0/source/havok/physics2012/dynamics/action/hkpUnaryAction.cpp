#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/action/hkpunaryaction.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkpUnaryAction::~hkpUnaryAction() {
    if (m_entity) {
        m_entity->removeReference();
        m_entity = 0;
    }
}

void hkpUnaryAction::getEntities(hkArray<hkpEntity *, hkContainerHeapAllocator> &arArray) {
    arArray.pushBack(m_entity);
}
