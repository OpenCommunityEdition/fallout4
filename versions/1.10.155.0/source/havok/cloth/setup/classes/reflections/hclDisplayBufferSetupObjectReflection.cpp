#include "havok/cloth/setup/buffer/display/hcldisplaybuffersetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclDisplayBufferSetupObjectClass;
extern const hkClass hclSetupMeshClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkTypeInfo hclDisplayBufferSetupObjectTypeInfo;

static const hkInternalClassMember hclDisplayBufferSetupObjectClass_Members[] = {
    {"setupMesh", &hclSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclDisplayBufferSetupObject, m_setupMesh), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclDisplayBufferSetupObject, m_name), 0},
};

const hkClass hclDisplayBufferSetupObjectClass(
    "hclDisplayBufferSetupObject",
    &hclBufferSetupObjectClass,
    sizeof(hclDisplayBufferSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclDisplayBufferSetupObjectClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclDisplayBufferSetupObject::staticClass() {
    return hclDisplayBufferSetupObjectClass;
}

static void finishLoadedObjecthclDisplayBufferSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclDisplayBufferSetupObject(f);
}

static void cleanupLoadedObjecthclDisplayBufferSetupObject(void *p) {
    static_cast<hclDisplayBufferSetupObject *>(p)->~hclDisplayBufferSetupObject();
}

static const void *getVtablehclDisplayBufferSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclDisplayBufferSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclDisplayBufferSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclDisplayBufferSetupObjectTypeInfo(
    "hclDisplayBufferSetupObject",
    "!hclDisplayBufferSetupObject",
    finishLoadedObjecthclDisplayBufferSetupObject,
    cleanupLoadedObjecthclDisplayBufferSetupObject,
    getVtablehclDisplayBufferSetupObject(),
    sizeof(hclDisplayBufferSetupObject));
