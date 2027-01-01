#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/physics2012/dynamics/action/hkpunaryaction.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkpUnaryAction::getEntities(hkArray<hkpEntity *, hkContainerHeapAllocator> &arArray) {
    arArray.pushBack(m_entity);
}
