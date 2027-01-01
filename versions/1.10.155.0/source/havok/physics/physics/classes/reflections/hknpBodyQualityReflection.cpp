#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/body/hknpbodyquality.h"

extern const hkClass hknpBodyQualityClass;
extern const hkClassEnum *hknpBodyQualityFlagsEnumEnum;
extern const hkTypeInfo hknpBodyQualityTypeInfo;

static const hkInternalClassEnumItem hknpBodyQualityFlagsEnumEnumItems[] = {
    {1, "DROP_MANIFOLD_CACHE"},
    {2, "FORCE_GSK_EXECUTION"},
    {4, "FORCE_GSK_SINGLE_POINT_MANIFOLD"},
    {8, "ALLOW_INTERIOR_TRIANGLE_COLLISIONS"},
    {16, "ENABLE_SILHOUETTE_MANIFOLDS"},
    {64, "USE_HIGHER_QUALITY_CONTACT_SOLVING"},
    {128, "ENABLE_NEIGHBOR_WELDING"},
    {256, "ENABLE_MOTION_WELDING"},
    {512, "ENABLE_TRIANGLE_WELDING"},
    {896, "ANY_WELDING"},
    {1024, "ENABLE_CONTACT_CACHING"},
    {2048, "REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD"},
    {4096, "FORCE_LINEAR_ONLY_COLLISION_LOOK_AHEAD"},
    {8192, "ENABLE_FRICTION_ESTIMATION"},
    {65536, "FIRST_NON_CACHABLE_FLAG"},
    {65536, "CLIP_ANGULAR_VELOCITY"},
    {131072, "USE_DISCRETE_AABB_EXPANSION"},
    {262144, "MERGE_FRICTION_JACOBIANS"},
};

static const hkInternalClassEnum hknpBodyQualityEnums[] = {
    {"FlagsEnum", hknpBodyQualityFlagsEnumEnumItems, 18, 0, 0},
};

const hkClassEnum *hknpBodyQualityFlagsEnumEnum = reinterpret_cast<const hkClassEnum *>(&hknpBodyQualityEnums[0]);

static const hkInternalClassMember hknpBodyQualityClass_Members[] = {
    {"priority", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyQuality, m_priority), 0},
    {"supportedFlags", 0, hknpBodyQualityFlagsEnumEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hknpBodyQuality, m_supportedFlags), 0},
    {"requestedFlags", 0, hknpBodyQualityFlagsEnumEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hknpBodyQuality, m_requestedFlags), 0},
    {"contactCachingRelativeMovementThreshold", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyQuality, m_contactCachingRelativeMovementThreshold), 0},
};

const hkClass hknpBodyQualityClass(
    "hknpBodyQuality",
    0,
    sizeof(hknpBodyQuality),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpBodyQualityEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hknpBodyQualityClass_Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hknpBodyQuality::staticClass() {
    return hknpBodyQualityClass;
}

static void cleanupLoadedObjecthknpBodyQuality(void *p) {
    static_cast<hknpBodyQuality *>(p)->~hknpBodyQuality();
}

const hkTypeInfo hknpBodyQualityTypeInfo(
    "hknpBodyQuality",
    "!hknpBodyQuality",
    0,
    cleanupLoadedObjecthknpBodyQuality,
    0,
    sizeof(hknpBodyQuality));
