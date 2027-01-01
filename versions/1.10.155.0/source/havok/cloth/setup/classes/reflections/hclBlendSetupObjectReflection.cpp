#include "havok/cloth/setup/operator/blend/hclblendsetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBlendSetupObjectClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclVertexFloatInputClass;
extern const hkClass hclOperatorSetupObjectClass;
extern const hkTypeInfo hclBlendSetupObjectTypeInfo;

static const hkInternalClassMember hclBlendSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSetupObject, m_name), 0},
    {"A", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBlendSetupObject, m_A), 0},
    {"B", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBlendSetupObject, m_B), 0},
    {"C", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBlendSetupObject, m_C), 0},
    {"vertexSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSetupObject, m_vertexSelection), 0},
    {"blendWeights", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSetupObject, m_blendWeights), 0},
    {"mapToScurve", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSetupObject, m_mapToScurve), 0},
    {"blendNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSetupObject, m_blendNormals), 0},
    {"blendTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSetupObject, m_blendTangents), 0},
    {"blendBitangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSetupObject, m_blendBitangents), 0},
};

const hkClass hclBlendSetupObjectClass(
    "hclBlendSetupObject",
    &hclOperatorSetupObjectClass,
    sizeof(hclBlendSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBlendSetupObjectClass_Members),
    10,
    0,
    0,
    0,
    1);

const hkClass &hclBlendSetupObject::staticClass() {
    return hclBlendSetupObjectClass;
}

static void finishLoadedObjecthclBlendSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBlendSetupObject(f);
}

static void cleanupLoadedObjecthclBlendSetupObject(void *p) {
    static_cast<hclBlendSetupObject *>(p)->~hclBlendSetupObject();
}

static const void *getVtablehclBlendSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclBlendSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclBlendSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclBlendSetupObjectTypeInfo(
    "hclBlendSetupObject",
    "!hclBlendSetupObject",
    finishLoadedObjecthclBlendSetupObject,
    cleanupLoadedObjecthclBlendSetupObject,
    getVtablehclBlendSetupObject(),
    sizeof(hclBlendSetupObject));
