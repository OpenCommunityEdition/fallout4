#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"

extern const hkClass hkSphereClass;
extern const hkTypeInfo hkSphereTypeInfo;

const hkInternalClassMember hkSphere::Members[] = {
    {"pos", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkSphere, m_pos), 0},
};

const hkClass hkSphereClass(
    "hkSphere",
    0,
    sizeof(hkSphere),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkSphere::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkSphere::staticClass() {
    return hkSphereClass;
}

static void cleanupLoadedObjecthkSphere(void *p) {
    static_cast<hkSphere *>(p)->~hkSphere();
}

const hkTypeInfo hkSphereTypeInfo(
    "hkSphere",
    "!hkSphere",
    0,
    cleanupLoadedObjecthkSphere,
    0,
    sizeof(hkSphere));
