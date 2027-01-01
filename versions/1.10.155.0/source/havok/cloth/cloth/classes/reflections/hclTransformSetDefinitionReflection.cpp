#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/transformset/hcltransformsetdefinition.h"

extern const hkClass hclTransformSetDefinitionClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hclTransformSetDefinitionTypeInfo;

static const hkInternalClassMember hclTransformSetDefinitionClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransformSetDefinition, m_name), 0},
    {"type", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransformSetDefinition, m_type), 0},
    {"numTransforms", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransformSetDefinition, m_numTransforms), 0},
};

const hkClass hclTransformSetDefinitionClass(
    "hclTransformSetDefinition",
    &hkReferencedObjectClass,
    sizeof(hclTransformSetDefinition),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclTransformSetDefinitionClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclTransformSetDefinition::staticClass() {
    return hclTransformSetDefinitionClass;
}

static void finishLoadedObjecthclTransformSetDefinition(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclTransformSetDefinition(f);
}

static void cleanupLoadedObjecthclTransformSetDefinition(void *p) {
    static_cast<hclTransformSetDefinition *>(p)->~hclTransformSetDefinition();
}

static const void *getVtablehclTransformSetDefinition() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclTransformSetDefinition)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclTransformSetDefinition(f);
    return u.pointer;
}

const hkTypeInfo hclTransformSetDefinitionTypeInfo(
    "hclTransformSetDefinition",
    "!hclTransformSetDefinition",
    finishLoadedObjecthclTransformSetDefinition,
    cleanupLoadedObjecthclTransformSetDefinition,
    getVtablehclTransformSetDefinition(),
    sizeof(hclTransformSetDefinition));
