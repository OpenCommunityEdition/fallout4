#include "havok/cloth/setup/operator/updatevertexframes/hclupdatevertexframessetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclUpdateVertexFramesSetupObjectClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclOperatorSetupObjectClass;
extern const hkTypeInfo hclUpdateVertexFramesSetupObjectTypeInfo;

static const hkInternalClassMember hclUpdateVertexFramesSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateVertexFramesSetupObject, m_name), 0},
    {"buffer", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclUpdateVertexFramesSetupObject, m_buffer), 0},
    {"vertexSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateVertexFramesSetupObject, m_vertexSelection), 0},
    {"updateNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateVertexFramesSetupObject, m_updateNormals), 0},
    {"updateTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateVertexFramesSetupObject, m_updateTangents), 0},
    {"updateBiTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateVertexFramesSetupObject, m_updateBiTangents), 0},
};

const hkClass hclUpdateVertexFramesSetupObjectClass(
    "hclUpdateVertexFramesSetupObject",
    &hclOperatorSetupObjectClass,
    sizeof(hclUpdateVertexFramesSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclUpdateVertexFramesSetupObjectClass_Members),
    6,
    0,
    0,
    0,
    2);

const hkClass &hclUpdateVertexFramesSetupObject::staticClass() {
    return hclUpdateVertexFramesSetupObjectClass;
}

static void finishLoadedObjecthclUpdateVertexFramesSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclUpdateVertexFramesSetupObject(f);
}

static void cleanupLoadedObjecthclUpdateVertexFramesSetupObject(void *p) {
    static_cast<hclUpdateVertexFramesSetupObject *>(p)->~hclUpdateVertexFramesSetupObject();
}

static const void *getVtablehclUpdateVertexFramesSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclUpdateVertexFramesSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclUpdateVertexFramesSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclUpdateVertexFramesSetupObjectTypeInfo(
    "hclUpdateVertexFramesSetupObject",
    "!hclUpdateVertexFramesSetupObject",
    finishLoadedObjecthclUpdateVertexFramesSetupObject,
    cleanupLoadedObjecthclUpdateVertexFramesSetupObject,
    getVtablehclUpdateVertexFramesSetupObject(),
    sizeof(hclUpdateVertexFramesSetupObject));
