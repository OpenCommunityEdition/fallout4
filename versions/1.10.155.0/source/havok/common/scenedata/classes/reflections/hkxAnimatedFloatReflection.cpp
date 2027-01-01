#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/attributes/hkxanimatedfloat.h"

extern const hkClass hkxAnimatedFloatClass;
extern const hkClassEnum *hkxAttributeHintEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxAnimatedFloatTypeInfo;

static const hkInternalClassMember hkxAnimatedFloatClass_Members[] = {
    {"floats", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkxAnimatedFloat, m_floats), 0},
    {"hint", 0, hkxAttributeHintEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxAnimatedFloat, m_hint), 0},
};

const hkClass hkxAnimatedFloatClass(
    "hkxAnimatedFloat",
    &hkReferencedObjectClass,
    sizeof(hkxAnimatedFloat),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxAnimatedFloatClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkxAnimatedFloat::staticClass() {
    return hkxAnimatedFloatClass;
}

static void finishLoadedObjecthkxAnimatedFloat(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxAnimatedFloat(f);
}

static void cleanupLoadedObjecthkxAnimatedFloat(void *p) {
    static_cast<hkxAnimatedFloat *>(p)->~hkxAnimatedFloat();
}

static const void *getVtablehkxAnimatedFloat() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxAnimatedFloat)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxAnimatedFloat(f);
    return u.pointer;
}

const hkTypeInfo hkxAnimatedFloatTypeInfo(
    "hkxAnimatedFloat",
    "!hkxAnimatedFloat",
    finishLoadedObjecthkxAnimatedFloat,
    cleanupLoadedObjecthkxAnimatedFloat,
    getVtablehkxAnimatedFloat(),
    sizeof(hkxAnimatedFloat));
