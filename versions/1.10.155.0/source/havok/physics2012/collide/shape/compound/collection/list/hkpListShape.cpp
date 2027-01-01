#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"
#include "havok/physics2012/collide/shape/compound/collection/list/hkplistshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

hkpListShape::hkpListShape(hkpShape const *const *apShapeconstconst, int aiValue, hkpShapeContainer::ReferencePolicy aeReferencePolicy) :
                           hkpShapeCollection(hkcdShapeType::LIST, hkpShapeCollection::COLLECTION_LIST) {
    hkArrayUtil::_reserve(hkContainerHeapAllocator::s_alloc, &m_childInfo, 4, 32);
    setShapes(apShapeconstconst, aiValue, 0, aeReferencePolicy);
    m_enabledChildren[0] = 0xFFFFFFFF;
    m_enabledChildren[1] = 0xFFFFFFFF;
    m_enabledChildren[2] = 0xFFFFFFFF;
    m_enabledChildren[3] = 0xFFFFFFFF;
    m_enabledChildren[4] = 0xFFFFFFFF;
    m_enabledChildren[5] = 0xFFFFFFFF;
    m_enabledChildren[6] = 0xFFFFFFFF;
    m_enabledChildren[7] = 0xFFFFFFFF;
    m_flags = 0;
    m_numDisabledChildren = 0;
}

void hkpListShape::recalcAabbExtents() {
    hkAabb kAabb;
    recalcAabbExtents(kAabb);
}
