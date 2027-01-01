#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknplinearsurfacevelocity.h"

extern const hkClass hknpLinearSurfaceVelocityClass;
extern const hkClassEnum *hknpSurfaceVelocitySpaceEnum;
extern const hkClassEnum *hknpLinearSurfaceVelocityProjectMethodEnum;
extern const hkClass hknpSurfaceVelocityClass;
extern const hkTypeInfo hknpLinearSurfaceVelocityTypeInfo;

static const hkInternalClassEnumItem hknpLinearSurfaceVelocityProjectMethodEnumItems[] = {
    {0, "VELOCITY_PROJECT"},
    {1, "VELOCITY_RESCALE"},
};

static const hkInternalClassEnum hknpLinearSurfaceVelocityEnums[] = {
    {"ProjectMethod", hknpLinearSurfaceVelocityProjectMethodEnumItems, 2, 0, 0},
};

const hkClassEnum *hknpLinearSurfaceVelocityProjectMethodEnum = reinterpret_cast<const hkClassEnum *>(&hknpLinearSurfaceVelocityEnums[0]);

static const hkInternalClassMember hknpLinearSurfaceVelocityClass_Members[] = {
    {"space", 0, hknpSurfaceVelocitySpaceEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpLinearSurfaceVelocity, m_space), 0},
    {"projectMethod", 0, hknpLinearSurfaceVelocityProjectMethodEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpLinearSurfaceVelocity, m_projectMethod), 0},
    {"maxVelocityScale", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpLinearSurfaceVelocity, m_maxVelocityScale), 0},
    {"velocityMeasurePlane", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpLinearSurfaceVelocity, m_velocityMeasurePlane), 0},
    {"velocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpLinearSurfaceVelocity, m_velocity), 0},
};

const hkClass hknpLinearSurfaceVelocityClass(
    "hknpLinearSurfaceVelocity",
    &hknpSurfaceVelocityClass,
    sizeof(hknpLinearSurfaceVelocity),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpLinearSurfaceVelocityEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hknpLinearSurfaceVelocityClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hknpLinearSurfaceVelocity::staticClass() {
    return hknpLinearSurfaceVelocityClass;
}

static void finishLoadedObjecthknpLinearSurfaceVelocity(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpLinearSurfaceVelocity(f);
}

static void cleanupLoadedObjecthknpLinearSurfaceVelocity(void *p) {
    static_cast<hknpLinearSurfaceVelocity *>(p)->~hknpLinearSurfaceVelocity();
}

static const void *getVtablehknpLinearSurfaceVelocity() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpLinearSurfaceVelocity)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpLinearSurfaceVelocity(f);
    return u.pointer;
}

const hkTypeInfo hknpLinearSurfaceVelocityTypeInfo(
    "hknpLinearSurfaceVelocity",
    "!hknpLinearSurfaceVelocity",
    finishLoadedObjecthknpLinearSurfaceVelocity,
    cleanupLoadedObjecthknpLinearSurfaceVelocity,
    getVtablehknpLinearSurfaceVelocity(),
    sizeof(hknpLinearSurfaceVelocity));
