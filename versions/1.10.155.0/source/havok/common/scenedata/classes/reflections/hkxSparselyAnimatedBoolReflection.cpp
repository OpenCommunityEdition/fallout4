#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/attributes/hkxsparselyanimatedbool.h"

extern const hkClass hkxSparselyAnimatedBoolClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxSparselyAnimatedBoolTypeInfo;

static const hkInternalClassMember hkxSparselyAnimatedBoolClass_Members[] = {
    {"bools", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_BOOL, 0, 0, HK_OFFSET_OF(hkxSparselyAnimatedBool, m_bools), 0},
    {"times", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkxSparselyAnimatedBool, m_times), 0},
};

const hkClass hkxSparselyAnimatedBoolClass(
    "hkxSparselyAnimatedBool",
    &hkReferencedObjectClass,
    sizeof(hkxSparselyAnimatedBool),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxSparselyAnimatedBoolClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkxSparselyAnimatedBool::staticClass() {
    return hkxSparselyAnimatedBoolClass;
}

static void finishLoadedObjecthkxSparselyAnimatedBool(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxSparselyAnimatedBool(f);
}

static void cleanupLoadedObjecthkxSparselyAnimatedBool(void *p) {
    static_cast<hkxSparselyAnimatedBool *>(p)->~hkxSparselyAnimatedBool();
}

static const void *getVtablehkxSparselyAnimatedBool() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxSparselyAnimatedBool)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxSparselyAnimatedBool(f);
    return u.pointer;
}

const hkTypeInfo hkxSparselyAnimatedBoolTypeInfo(
    "hkxSparselyAnimatedBool",
    "!hkxSparselyAnimatedBool",
    finishLoadedObjecthkxSparselyAnimatedBool,
    cleanupLoadedObjecthkxSparselyAnimatedBool,
    getVtablehkxSparselyAnimatedBool(),
    sizeof(hkxSparselyAnimatedBool));
