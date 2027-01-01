#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/material/hkxtextureinplace.h"

extern const hkClass hkxTextureInplaceClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxTextureInplaceTypeInfo;

static const hkInternalClassMember hkxTextureInplaceClass_Members[] = {
    {"fileType", 0, 0, hkClassMember::TYPE_CHAR, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hkxTextureInplace, m_fileType), 0},
    {"data", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxTextureInplace, m_data), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxTextureInplace, m_name), 0},
    {"originalFilename", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxTextureInplace, m_originalFilename), 0},
};

const hkClass hkxTextureInplaceClass(
    "hkxTextureInplace",
    &hkReferencedObjectClass,
    sizeof(hkxTextureInplace),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxTextureInplaceClass_Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hkxTextureInplace::staticClass() {
    return hkxTextureInplaceClass;
}

static void finishLoadedObjecthkxTextureInplace(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxTextureInplace(f);
}

static void cleanupLoadedObjecthkxTextureInplace(void *p) {
    static_cast<hkxTextureInplace *>(p)->~hkxTextureInplace();
}

static const void *getVtablehkxTextureInplace() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxTextureInplace)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxTextureInplace(f);
    return u.pointer;
}

const hkTypeInfo hkxTextureInplaceTypeInfo(
    "hkxTextureInplace",
    "!hkxTextureInplace",
    finishLoadedObjecthkxTextureInplace,
    cleanupLoadedObjecthkxTextureInplace,
    getVtablehkxTextureInplace(),
    sizeof(hkxTextureInplace));
