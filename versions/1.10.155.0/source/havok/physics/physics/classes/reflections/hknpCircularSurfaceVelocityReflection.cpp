#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/dynamics/modifier/surfacevelocity/circularsurfacevelocity/hknpcircularsurfacevelocity.h"

extern hkClass hknpCircularSurfaceVelocityClass;

const hkClass &hknpCircularSurfaceVelocity::staticClass() {
    return hknpCircularSurfaceVelocityClass;
}
