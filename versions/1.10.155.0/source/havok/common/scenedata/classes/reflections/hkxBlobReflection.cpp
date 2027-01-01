#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/blob/hkxblob.h"

extern const hkClass hkxBlobClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxBlobTypeInfo;

static const hkInternalClassMember hkxBlobClass_Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxBlob, m_data), 0},
};

const hkClass hkxBlobClass(
    "hkxBlob",
    &hkReferencedObjectClass,
    sizeof(hkxBlob),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxBlobClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkxBlob::staticClass() {
    return hkxBlobClass;
}

static void finishLoadedObjecthkxBlob(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxBlob(f);
}

static void cleanupLoadedObjecthkxBlob(void *p) {
    static_cast<hkxBlob *>(p)->~hkxBlob();
}

static const void *getVtablehkxBlob() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxBlob)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxBlob(f);
    return u.pointer;
}

const hkTypeInfo hkxBlobTypeInfo(
    "hkxBlob",
    "!hkxBlob",
    finishLoadedObjecthkxBlob,
    cleanupLoadedObjecthkxBlob,
    getVtablehkxBlob(),
    sizeof(hkxBlob));
