#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/action/hkpbinaryaction.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkpBinaryAction::_referenceBodies() {
    if (m_entityA)
        m_entityA->addReference();
    if (m_entityB)
        m_entityB->addReference();
}

void hkpBinaryAction::getEntities(hkArray<hkpEntity *, hkContainerHeapAllocator> &arArray) {
    arArray.pushBack(m_entityA);
    arArray.pushBack(m_entityB);
}
