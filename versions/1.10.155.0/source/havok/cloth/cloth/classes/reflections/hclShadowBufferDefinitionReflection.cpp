#include "havok/cloth/cloth/buffer/shadow/hclshadowbufferdefinition.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclShadowBufferDefinitionClass;
extern const hkClass hclBufferDefinitionClass;
extern const hkTypeInfo hclShadowBufferDefinitionTypeInfo;

static const hkInternalClassMember hclShadowBufferDefinitionClass_Members[] = {
    {"triangleIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclShadowBufferDefinition, m_triangleIndices), 0},
    {"shadowPositions", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclShadowBufferDefinition, m_shadowPositions), 0},
    {"shadowNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclShadowBufferDefinition, m_shadowNormals), 0},
    {"shadowTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclShadowBufferDefinition, m_shadowTangents), 0},
    {"shadowBiTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclShadowBufferDefinition, m_shadowBiTangents), 0},
};

const hkClass hclShadowBufferDefinitionClass(
    "hclShadowBufferDefinition",
    &hclBufferDefinitionClass,
    sizeof(hclShadowBufferDefinition),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclShadowBufferDefinitionClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hclShadowBufferDefinition::staticClass() {
    return hclShadowBufferDefinitionClass;
}

static void finishLoadedObjecthclShadowBufferDefinition(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclShadowBufferDefinition(f);
}

static void cleanupLoadedObjecthclShadowBufferDefinition(void *p) {
    static_cast<hclShadowBufferDefinition *>(p)->~hclShadowBufferDefinition();
}

static const void *getVtablehclShadowBufferDefinition() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclShadowBufferDefinition)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclShadowBufferDefinition(f);
    return u.pointer;
}

const hkTypeInfo hclShadowBufferDefinitionTypeInfo(
    "hclShadowBufferDefinition",
    "!hclShadowBufferDefinition",
    finishLoadedObjecthclShadowBufferDefinition,
    cleanupLoadedObjecthclShadowBufferDefinition,
    getVtablehclShadowBufferDefinition(),
    sizeof(hclShadowBufferDefinition));
