#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"

int hkpConvexShape::weldContactPoint(unsigned short *apValue, unsigned char &arValue, hkVector4f &arVector4f,
                                     const hkTransformf *apTransformf, const hkpConvexShape *apConvexShape,
                                     const hkTransformf *apTransformf2, hkVector4f &arVector4f2) const {
    return 2;
}
