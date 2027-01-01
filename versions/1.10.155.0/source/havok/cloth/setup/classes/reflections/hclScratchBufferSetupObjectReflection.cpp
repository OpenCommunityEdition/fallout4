#include "havok/cloth/setup/buffer/scratchbuffer/hclscratchbuffersetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclScratchBufferSetupObjectClass;
extern const hkClass hclSetupMeshClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkTypeInfo hclScratchBufferSetupObjectTypeInfo;

static const hkInternalClassMember hclScratchBufferSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclScratchBufferSetupObject, m_name), 0},
    {"setupMesh", &hclSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclScratchBufferSetupObject, m_setupMesh), 0},
    {"storeNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclScratchBufferSetupObject, m_storeNormals), 0},
    {"storeTangentsAndBiTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclScratchBufferSetupObject, m_storeTangentsAndBiTangents), 0},
    {"storeTriangles", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclScratchBufferSetupObject, m_storeTriangles), 0},
};

const hkClass hclScratchBufferSetupObjectClass(
    "hclScratchBufferSetupObject",
    &hclBufferSetupObjectClass,
    sizeof(hclScratchBufferSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclScratchBufferSetupObjectClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hclScratchBufferSetupObject::staticClass() {
    return hclScratchBufferSetupObjectClass;
}

static void finishLoadedObjecthclScratchBufferSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclScratchBufferSetupObject(f);
}

static void cleanupLoadedObjecthclScratchBufferSetupObject(void *p) {
    static_cast<hclScratchBufferSetupObject *>(p)->~hclScratchBufferSetupObject();
}

static const void *getVtablehclScratchBufferSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclScratchBufferSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclScratchBufferSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclScratchBufferSetupObjectTypeInfo(
    "hclScratchBufferSetupObject",
    "!hclScratchBufferSetupObject",
    finishLoadedObjecthclScratchBufferSetupObject,
    cleanupLoadedObjecthclScratchBufferSetupObject,
    getVtablehclScratchBufferSetupObject(),
    sizeof(hclScratchBufferSetupObject));
