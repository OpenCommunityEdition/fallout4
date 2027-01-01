#include "havok/common/base/math/swepttransform/hkswepttransformf.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkSweptTransformfClass;
extern const hkTypeInfo hkSweptTransformfTypeInfo;

static const hkInternalClassMember hkSweptTransformfClass_Members[] = {
    {"centerOfMass0", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkSweptTransformf, m_centerOfMass0), 0},
    {"centerOfMass1", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkSweptTransformf, m_centerOfMass1), 0},
    {"rotation0", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkSweptTransformf, m_rotation0), 0},
    {"rotation1", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkSweptTransformf, m_rotation1), 0},
    {"centerOfMassLocal", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkSweptTransformf, m_centerOfMassLocal), 0},
};

const hkClass hkSweptTransformfClass(
    "hkSweptTransformf",
    0,
    sizeof(hkSweptTransformf),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkSweptTransformfClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hkSweptTransformf::staticClass() {
    return hkSweptTransformfClass;
}

static void cleanupLoadedObjecthkSweptTransformf(void *p) {
    static_cast<hkSweptTransformf *>(p)->~hkSweptTransformf();
}

const hkTypeInfo hkSweptTransformfTypeInfo(
    "hkSweptTransformf",
    "!hkSweptTransformf",
    0,
    cleanupLoadedObjecthkSweptTransformf,
    0,
    sizeof(hkSweptTransformf));
