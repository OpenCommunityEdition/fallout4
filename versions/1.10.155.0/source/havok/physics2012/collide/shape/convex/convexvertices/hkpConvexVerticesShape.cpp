#include <xmmintrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/collide/shape/convex/convexvertices/hkpconvexverticesconnectivity.h"
#include "havok/physics2012/collide/shape/convex/convexvertices/hkpconvexverticesshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkpConvexVerticesShape::setConnectivity(const hkpConvexVerticesConnectivity *apConvexVerticesConnectivity, bool abValue) {
    if (apConvexVerticesConnectivity)
        apConvexVerticesConnectivity->addReference();
    if (m_connectivity)
        m_connectivity->removeReference();
    m_connectivity = apConvexVerticesConnectivity;
    if (abValue && apConvexVerticesConnectivity)
        sortPlanes();
}

void hkpConvexVerticesShape::getCentre(hkVector4f &arVector4f) const {
    arVector4f = m_aabbCenter;
}

const hkArray<hkVector4f, hkContainerHeapAllocator> &hkpConvexVerticesShape::getPlaneEquations() const {
    return m_planeEquations;
}
