#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"

extern const hkClass hclBufferDefinitionClass;
extern const hkClass hclBufferLayoutClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hclBufferDefinitionTypeInfo;

static const hkInternalClassMember hclBufferDefinitionClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBufferDefinition, m_name), 0},
    {"type", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBufferDefinition, m_type), 0},
    {"subType", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBufferDefinition, m_subType), 0},
    {"numVertices", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBufferDefinition, m_numVertices), 0},
    {"numTriangles", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBufferDefinition, m_numTriangles), 0},
    {"bufferLayout", &hclBufferLayoutClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBufferDefinition, m_bufferLayout), 0},
};

const hkClass hclBufferDefinitionClass(
    "hclBufferDefinition",
    &hkReferencedObjectClass,
    sizeof(hclBufferDefinition),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBufferDefinitionClass_Members),
    6,
    0,
    0,
    0,
    1);

const hkClass &hclBufferDefinition::staticClass() {
    return hclBufferDefinitionClass;
}

static void finishLoadedObjecthclBufferDefinition(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBufferDefinition(f);
}

static void cleanupLoadedObjecthclBufferDefinition(void *p) {
    static_cast<hclBufferDefinition *>(p)->~hclBufferDefinition();
}

static const void *getVtablehclBufferDefinition() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclBufferDefinition)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclBufferDefinition(f);
    return u.pointer;
}

const hkTypeInfo hclBufferDefinitionTypeInfo(
    "hclBufferDefinition",
    "!hclBufferDefinition",
    finishLoadedObjecthclBufferDefinition,
    cleanupLoadedObjecthclBufferDefinition,
    getVtablehclBufferDefinition(),
    sizeof(hclBufferDefinition));
