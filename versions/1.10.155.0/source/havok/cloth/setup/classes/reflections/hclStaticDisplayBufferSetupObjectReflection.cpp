#include "havok/cloth/setup/buffer/staticdisplay/hclstaticdisplaybuffersetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclStaticDisplayBufferSetupObjectClass;
extern const hkClass hclSetupMeshClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkTypeInfo hclStaticDisplayBufferSetupObjectTypeInfo;

static const hkInternalClassMember hclStaticDisplayBufferSetupObjectClass_Members[] = {
    {"setupMesh", &hclSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStaticDisplayBufferSetupObject, m_setupMesh), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStaticDisplayBufferSetupObject, m_name), 0},
};

const hkClass hclStaticDisplayBufferSetupObjectClass(
    "hclStaticDisplayBufferSetupObject",
    &hclBufferSetupObjectClass,
    sizeof(hclStaticDisplayBufferSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStaticDisplayBufferSetupObjectClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclStaticDisplayBufferSetupObject::staticClass() {
    return hclStaticDisplayBufferSetupObjectClass;
}

static void finishLoadedObjecthclStaticDisplayBufferSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStaticDisplayBufferSetupObject(f);
}

static void cleanupLoadedObjecthclStaticDisplayBufferSetupObject(void *p) {
    static_cast<hclStaticDisplayBufferSetupObject *>(p)->~hclStaticDisplayBufferSetupObject();
}

static const void *getVtablehclStaticDisplayBufferSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStaticDisplayBufferSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStaticDisplayBufferSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclStaticDisplayBufferSetupObjectTypeInfo(
    "hclStaticDisplayBufferSetupObject",
    "!hclStaticDisplayBufferSetupObject",
    finishLoadedObjecthclStaticDisplayBufferSetupObject,
    cleanupLoadedObjecthclStaticDisplayBufferSetupObject,
    getVtablehclStaticDisplayBufferSetupObject(),
    sizeof(hclStaticDisplayBufferSetupObject));
