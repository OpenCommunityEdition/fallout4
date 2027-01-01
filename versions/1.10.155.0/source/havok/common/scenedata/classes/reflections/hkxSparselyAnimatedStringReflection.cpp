#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/attributes/hkxsparselyanimatedstring.h"

extern const hkClass hkxSparselyAnimatedStringClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxSparselyAnimatedStringTypeInfo;

static const hkInternalClassMember hkxSparselyAnimatedStringClass_Members[] = {
    {"strings", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkxSparselyAnimatedString, m_strings), 0},
    {"times", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkxSparselyAnimatedString, m_times), 0},
};

const hkClass hkxSparselyAnimatedStringClass(
    "hkxSparselyAnimatedString",
    &hkReferencedObjectClass,
    sizeof(hkxSparselyAnimatedString),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxSparselyAnimatedStringClass_Members),
    2,
    0,
    0,
    0,
    2);

const hkClass &hkxSparselyAnimatedString::staticClass() {
    return hkxSparselyAnimatedStringClass;
}

static void finishLoadedObjecthkxSparselyAnimatedString(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxSparselyAnimatedString(f);
}

static void cleanupLoadedObjecthkxSparselyAnimatedString(void *p) {
    static_cast<hkxSparselyAnimatedString *>(p)->~hkxSparselyAnimatedString();
}

static const void *getVtablehkxSparselyAnimatedString() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxSparselyAnimatedString)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxSparselyAnimatedString(f);
    return u.pointer;
}

const hkTypeInfo hkxSparselyAnimatedStringTypeInfo(
    "hkxSparselyAnimatedString",
    "!hkxSparselyAnimatedString",
    finishLoadedObjecthkxSparselyAnimatedString,
    cleanupLoadedObjecthkxSparselyAnimatedString,
    getVtablehkxSparselyAnimatedString(),
    sizeof(hkxSparselyAnimatedString));
