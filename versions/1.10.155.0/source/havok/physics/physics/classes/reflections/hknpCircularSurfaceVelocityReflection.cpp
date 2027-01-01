#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/modifier/surfacevelocity/circularsurfacevelocity/hknpcircularsurfacevelocity.h"

extern const hkClass hknpCircularSurfaceVelocityClass;
extern const hkClass hknpSurfaceVelocityClass;
extern const hkTypeInfo hknpCircularSurfaceVelocityTypeInfo;

static const hkInternalClassMember hknpCircularSurfaceVelocityClass_Members[] = {
    {"velocityIsLocalSpace", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCircularSurfaceVelocity, m_velocityIsLocalSpace), 0},
    {"pivot", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCircularSurfaceVelocity, m_pivot), 0},
    {"angularVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCircularSurfaceVelocity, m_angularVelocity), 0},
};

const hkClass hknpCircularSurfaceVelocityClass(
    "hknpCircularSurfaceVelocity",
    &hknpSurfaceVelocityClass,
    sizeof(hknpCircularSurfaceVelocity),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpCircularSurfaceVelocityClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpCircularSurfaceVelocity::staticClass() {
    return hknpCircularSurfaceVelocityClass;
}

static void finishLoadedObjecthknpCircularSurfaceVelocity(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpCircularSurfaceVelocity(f);
}

static void cleanupLoadedObjecthknpCircularSurfaceVelocity(void *p) {
    static_cast<hknpCircularSurfaceVelocity *>(p)->~hknpCircularSurfaceVelocity();
}

static const void *getVtablehknpCircularSurfaceVelocity() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpCircularSurfaceVelocity)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpCircularSurfaceVelocity(f);
    return u.pointer;
}

const hkTypeInfo hknpCircularSurfaceVelocityTypeInfo(
    "hknpCircularSurfaceVelocity",
    "!hknpCircularSurfaceVelocity",
    finishLoadedObjecthknpCircularSurfaceVelocity,
    cleanupLoadedObjecthknpCircularSurfaceVelocity,
    getVtablehknpCircularSurfaceVelocity(),
    sizeof(hknpCircularSurfaceVelocity));
