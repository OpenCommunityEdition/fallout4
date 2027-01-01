#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknplinearsurfacevelocity.h"

extern hkClass hknpLinearSurfaceVelocityClass;

const hkClass &hknpLinearSurfaceVelocity::staticClass() {
    return hknpLinearSurfaceVelocityClass;
}
