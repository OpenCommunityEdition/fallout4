#include "havok/common/base/math/float16transform/hkfloat16transform.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkFloat16TransformClass;
extern const hkClass hkFloat16Class;
extern const hkTypeInfo hkFloat16TransformTypeInfo;

const hkInternalClassMember hkFloat16Transform::Members[] = {
    {"elements", &hkFloat16Class, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 12, 0, HK_OFFSET_OF(hkFloat16Transform, m_elements), 0},
};

const hkClass hkFloat16TransformClass(
    "hkFloat16Transform",
    0,
    sizeof(hkFloat16Transform),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkFloat16Transform::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkFloat16Transform::staticClass() {
    return hkFloat16TransformClass;
}

static void cleanupLoadedObjecthkFloat16Transform(void *p) {
    static_cast<hkFloat16Transform *>(p)->~hkFloat16Transform();
}

const hkTypeInfo hkFloat16TransformTypeInfo(
    "hkFloat16Transform",
    "!hkFloat16Transform",
    0,
    cleanupLoadedObjecthkFloat16Transform,
    0,
    sizeof(hkFloat16Transform));
