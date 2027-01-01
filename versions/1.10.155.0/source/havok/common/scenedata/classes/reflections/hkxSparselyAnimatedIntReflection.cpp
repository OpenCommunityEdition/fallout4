#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/attributes/hkxsparselyanimatedint.h"

extern const hkClass hkxSparselyAnimatedIntClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxSparselyAnimatedIntTypeInfo;

static const hkInternalClassMember hkxSparselyAnimatedIntClass_Members[] = {
    {"ints", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkxSparselyAnimatedInt, m_ints), 0},
    {"times", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkxSparselyAnimatedInt, m_times), 0},
};

const hkClass hkxSparselyAnimatedIntClass(
    "hkxSparselyAnimatedInt",
    &hkReferencedObjectClass,
    sizeof(hkxSparselyAnimatedInt),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxSparselyAnimatedIntClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkxSparselyAnimatedInt::staticClass() {
    return hkxSparselyAnimatedIntClass;
}

static void finishLoadedObjecthkxSparselyAnimatedInt(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxSparselyAnimatedInt(f);
}

static void cleanupLoadedObjecthkxSparselyAnimatedInt(void *p) {
    static_cast<hkxSparselyAnimatedInt *>(p)->~hkxSparselyAnimatedInt();
}

static const void *getVtablehkxSparselyAnimatedInt() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxSparselyAnimatedInt)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxSparselyAnimatedInt(f);
    return u.pointer;
}

const hkTypeInfo hkxSparselyAnimatedIntTypeInfo(
    "hkxSparselyAnimatedInt",
    "!hkxSparselyAnimatedInt",
    finishLoadedObjecthkxSparselyAnimatedInt,
    cleanupLoadedObjecthkxSparselyAnimatedInt,
    getVtablehkxSparselyAnimatedInt(),
    sizeof(hkxSparselyAnimatedInt));
