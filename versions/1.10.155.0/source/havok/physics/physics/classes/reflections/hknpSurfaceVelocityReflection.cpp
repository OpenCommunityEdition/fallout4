#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics/physics/dynamics/modifier/surfacevelocity/hknpsurfacevelocity.h"

extern const hkClass hknpSurfaceVelocityClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hknpSurfaceVelocitySpaceEnumItems[] = {
    {0, "USE_LOCAL_SPACE"},
    {1, "USE_WORLD_SPACE"},
};

static const hkInternalClassEnum hknpSurfaceVelocityEnums[] = {
    {"Space", hknpSurfaceVelocitySpaceEnumItems, 2, 0, 0},
};

const hkClassEnum *hknpSurfaceVelocitySpaceEnum = reinterpret_cast<const hkClassEnum *>(&hknpSurfaceVelocityEnums[0]);

const hkClass hknpSurfaceVelocityClass(
    "hknpSurfaceVelocity",
    &hkReferencedObjectClass,
    sizeof(hknpSurfaceVelocity),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpSurfaceVelocityEnums),
    1,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hknpSurfaceVelocity::staticClass() {
    return hknpSurfaceVelocityClass;
}
