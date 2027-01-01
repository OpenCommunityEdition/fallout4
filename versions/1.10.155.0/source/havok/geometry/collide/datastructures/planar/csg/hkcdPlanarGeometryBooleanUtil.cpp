#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.local.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/source/common/base/types/hkhandle.h"

hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> hkcdBspBooleanImpl::StackEntry::getNodeIdA() const {
    return hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>(m_nodeIdA);
}

hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> hkcdBspBooleanImpl::StackEntry::getNodeIdB() const {
    return hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>(m_nodeIdB);
}

hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> hkcdBspBooleanImpl::StackEntry::getParentNodeIdA() const {
    return hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>(m_parentNodeIdA);
}

hkcdBspBooleanImpl::hkcdBspBooleanImpl() : m_operandToMerge(0), m_regions(0), m_regions2d(0) {
    m_result[0] = 0;
    m_result[1] = 0;
}
