#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/material/hkxtexturefile.h"

extern const hkClass hkxTextureFileClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxTextureFileTypeInfo;

static const hkInternalClassMember hkxTextureFileClass_Members[] = {
    {"filename", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxTextureFile, m_filename), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxTextureFile, m_name), 0},
    {"originalFilename", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxTextureFile, m_originalFilename), 0},
};

const hkClass hkxTextureFileClass(
    "hkxTextureFile",
    &hkReferencedObjectClass,
    sizeof(hkxTextureFile),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxTextureFileClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkxTextureFile::staticClass() {
    return hkxTextureFileClass;
}

static void finishLoadedObjecthkxTextureFile(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxTextureFile(f);
}

static void cleanupLoadedObjecthkxTextureFile(void *p) {
    static_cast<hkxTextureFile *>(p)->~hkxTextureFile();
}

static const void *getVtablehkxTextureFile() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxTextureFile)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxTextureFile(f);
    return u.pointer;
}

const hkTypeInfo hkxTextureFileTypeInfo(
    "hkxTextureFile",
    "!hkxTextureFile",
    finishLoadedObjecthkxTextureFile,
    cleanupLoadedObjecthkxTextureFile,
    getVtablehkxTextureFile(),
    sizeof(hkxTextureFile));
