#include <xmmintrin.h>
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"
#include "havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h"
#include "havok/physics/internal/collide/shape/composite/compound/static/hknpstaticcompoundshapeinternals.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"

void hknpStaticCompoundShape::getInstanceAabb(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, hkAabb &aabbOut) const {
    m_boundingVolumeData->m_aabbTree.getNodeAabb(m_instances[instanceId].getTransform().getColumn<3>().getInt24W(), aabbOut);
}

hknpShapeKeyMask *hknpStaticCompoundShape::createShapeKeyMask() const {
    return new hknpStaticCompoundShapeKeyMask(this);
}
