#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"
#include "havok/physics2012/collide/shape/hkpshapebase.h"
#include "havok/physics2012/collide/shape/query/hkprayhitcollector.h"
#include "havok/physics2012/collide/shape/query/hkpshaperaycastinput.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"

void hkpShapeBase::getAabb(const hkTransformf &arTransformf, float afValue, hkAabb &arAabb) const {}

void hkpShapeBase::castRayWithCollector(const hkpShapeRayCastInput &arShapeRayCastInput, const hkpCdBody &arCdBody,
                                        hkpRayHitCollector &arRayHitCollector) const {}

void hkpShapeBase::getSupportingVertex(const hkVector4f &arVector4f, hkcdVertex &arHkcdVertex) const {}

void hkpShapeBase::convertVertexIdsToVertices(const unsigned short *apValue, int aiValue, hkcdVertex *apHkcdVertex) const {}

void hkpShapeBase::getCentre(hkVector4f &arVector4f) const {}

int hkpShapeBase::getNumCollisionSpheres() const {
    return 0;
}

const hkSphere *hkpShapeBase::getCollisionSpheres(hkSphere *apSphere) const {
    return 0;
}

int hkpShapeBase::weldContactPoint(unsigned short *apValue, unsigned char &arValue, hkVector4f &arVector4f,
                                   const hkTransformf *apTransformf, const hkpConvexShape *apConvexShape,
                                   const hkTransformf *apTransformf2, hkVector4f &arVector4f2) const {
    return 0;
}
