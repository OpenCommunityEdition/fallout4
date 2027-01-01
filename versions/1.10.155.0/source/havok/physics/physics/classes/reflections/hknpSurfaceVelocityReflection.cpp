#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/modifier/surfacevelocity/hknpsurfacevelocity.h"

extern hkClass hknpSurfaceVelocityClass;

const hkClass &hknpSurfaceVelocity::staticClass() {
    return hknpSurfaceVelocityClass;
}
