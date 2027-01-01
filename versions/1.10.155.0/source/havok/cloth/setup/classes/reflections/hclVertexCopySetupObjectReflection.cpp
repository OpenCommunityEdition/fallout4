#include "havok/cloth/setup/operator/vertexcopy/hclvertexcopysetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclVertexCopySetupObjectClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hclOperatorSetupObjectClass;
extern const hkTypeInfo hclVertexCopySetupObjectTypeInfo;

static const hkInternalClassMember hclVertexCopySetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVertexCopySetupObject, m_name), 0},
    {"inputBufferSetupObject", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclVertexCopySetupObject, m_inputBufferSetupObject), 0},
    {"outputBufferSetupObject", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclVertexCopySetupObject, m_outputBufferSetupObject), 0},
    {"copyNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVertexCopySetupObject, m_copyNormals), 0},
};

const hkClass hclVertexCopySetupObjectClass(
    "hclVertexCopySetupObject",
    &hclOperatorSetupObjectClass,
    sizeof(hclVertexCopySetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclVertexCopySetupObjectClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclVertexCopySetupObject::staticClass() {
    return hclVertexCopySetupObjectClass;
}

static void finishLoadedObjecthclVertexCopySetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclVertexCopySetupObject(f);
}

static void cleanupLoadedObjecthclVertexCopySetupObject(void *p) {
    static_cast<hclVertexCopySetupObject *>(p)->~hclVertexCopySetupObject();
}

static const void *getVtablehclVertexCopySetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclVertexCopySetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclVertexCopySetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclVertexCopySetupObjectTypeInfo(
    "hclVertexCopySetupObject",
    "!hclVertexCopySetupObject",
    finishLoadedObjecthclVertexCopySetupObject,
    cleanupLoadedObjecthclVertexCopySetupObject,
    getVtablehclVertexCopySetupObject(),
    sizeof(hclVertexCopySetupObject));
