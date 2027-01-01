#include "havok/cloth/cloth/buffer/staticshadow/hclstaticshadowbufferdefinition.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclStaticShadowBufferDefinitionClass;
extern const hkClass hclBufferDefinitionClass;
extern const hkTypeInfo hclStaticShadowBufferDefinitionTypeInfo;

static const hkInternalClassMember hclStaticShadowBufferDefinitionClass_Members[] = {
    {"staticPositions", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hclStaticShadowBufferDefinition, m_staticPositions), 0},
    {"staticNormals", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hclStaticShadowBufferDefinition, m_staticNormals), 0},
    {"staticTangents", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hclStaticShadowBufferDefinition, m_staticTangents), 0},
    {"staticBiTangents", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hclStaticShadowBufferDefinition, m_staticBiTangents), 0},
    {"triangleIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclStaticShadowBufferDefinition, m_triangleIndices), 0},
};

const hkClass hclStaticShadowBufferDefinitionClass(
    "hclStaticShadowBufferDefinition",
    &hclBufferDefinitionClass,
    sizeof(hclStaticShadowBufferDefinition),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStaticShadowBufferDefinitionClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hclStaticShadowBufferDefinition::staticClass() {
    return hclStaticShadowBufferDefinitionClass;
}

static void finishLoadedObjecthclStaticShadowBufferDefinition(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStaticShadowBufferDefinition(f);
}

static void cleanupLoadedObjecthclStaticShadowBufferDefinition(void *p) {
    static_cast<hclStaticShadowBufferDefinition *>(p)->~hclStaticShadowBufferDefinition();
}

static const void *getVtablehclStaticShadowBufferDefinition() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStaticShadowBufferDefinition)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStaticShadowBufferDefinition(f);
    return u.pointer;
}

const hkTypeInfo hclStaticShadowBufferDefinitionTypeInfo(
    "hclStaticShadowBufferDefinition",
    "!hclStaticShadowBufferDefinition",
    finishLoadedObjecthclStaticShadowBufferDefinition,
    cleanupLoadedObjecthclStaticShadowBufferDefinition,
    getVtablehclStaticShadowBufferDefinition(),
    sizeof(hclStaticShadowBufferDefinition));
