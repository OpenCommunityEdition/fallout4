#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/attributes/hkxanimatedquaternion.h"

extern const hkClass hkxAnimatedQuaternionClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxAnimatedQuaternionTypeInfo;

static const hkInternalClassMember hkxAnimatedQuaternionClass_Members[] = {
    {"quaternions", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkxAnimatedQuaternion, m_quaternions), 0},
};

const hkClass hkxAnimatedQuaternionClass(
    "hkxAnimatedQuaternion",
    &hkReferencedObjectClass,
    sizeof(hkxAnimatedQuaternion),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxAnimatedQuaternionClass_Members),
    1,
    0,
    0,
    0,
    2);

const hkClass &hkxAnimatedQuaternion::staticClass() {
    return hkxAnimatedQuaternionClass;
}

static void finishLoadedObjecthkxAnimatedQuaternion(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxAnimatedQuaternion(f);
}

static void cleanupLoadedObjecthkxAnimatedQuaternion(void *p) {
    static_cast<hkxAnimatedQuaternion *>(p)->~hkxAnimatedQuaternion();
}

static const void *getVtablehkxAnimatedQuaternion() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxAnimatedQuaternion)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxAnimatedQuaternion(f);
    return u.pointer;
}

const hkTypeInfo hkxAnimatedQuaternionTypeInfo(
    "hkxAnimatedQuaternion",
    "!hkxAnimatedQuaternion",
    finishLoadedObjecthkxAnimatedQuaternion,
    cleanupLoadedObjecthkxAnimatedQuaternion,
    getVtablehkxAnimatedQuaternion(),
    sizeof(hkxAnimatedQuaternion));
