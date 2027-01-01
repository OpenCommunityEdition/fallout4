#include "havok/common/base/math/qtransform/hkqtransformf.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkQTransformfClass;
extern const hkTypeInfo hkQTransformfTypeInfo;

static const hkInternalClassMember hkQTransformfClass_Members[] = {
    {"rotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkQTransformf, m_rotation), 0},
    {"translation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkQTransformf, m_translation), 0},
};

const hkClass hkQTransformfClass(
    "hkQTransformf",
    0,
    sizeof(hkQTransformf),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkQTransformfClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkQTransformf::staticClass() {
    return hkQTransformfClass;
}

static void finishLoadedObjecthkQTransformf(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkQTransformf(f);
}

static void cleanupLoadedObjecthkQTransformf(void *p) {
    static_cast<hkQTransformf *>(p)->~hkQTransformf();
}

const hkTypeInfo hkQTransformfTypeInfo(
    "hkQTransformf",
    "!hkQTransformf",
    finishLoadedObjecthkQTransformf,
    cleanupLoadedObjecthkQTransformf,
    0,
    sizeof(hkQTransformf));
