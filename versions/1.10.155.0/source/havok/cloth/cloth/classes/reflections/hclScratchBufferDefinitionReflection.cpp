#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/buffer/scratchbuffer/hclscratchbufferdefinition.h"

extern const hkClass hclScratchBufferDefinitionClass;
extern const hkClass hclBufferDefinitionClass;
extern const hkTypeInfo hclScratchBufferDefinitionTypeInfo;

static const hkInternalClassMember hclScratchBufferDefinitionClass_Members[] = {
    {"triangleIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclScratchBufferDefinition, m_triangleIndices), 0},
    {"storeNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclScratchBufferDefinition, m_storeNormals), 0},
    {"storeTangentsAndBiTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclScratchBufferDefinition, m_storeTangentsAndBiTangents), 0},
};

namespace {
struct hclScratchBufferDefinition_DefaultStruct {
    int s_defaultOffsets[3];
};
const hclScratchBufferDefinition_DefaultStruct hclScratchBufferDefinition_Default = {
    {-1, -2, -2},
};
}  // namespace

const hkClass hclScratchBufferDefinitionClass(
    "hclScratchBufferDefinition",
    &hclBufferDefinitionClass,
    sizeof(hclScratchBufferDefinition),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclScratchBufferDefinitionClass_Members),
    3,
    &hclScratchBufferDefinition_Default,
    0,
    0,
    0);

const hkClass &hclScratchBufferDefinition::staticClass() {
    return hclScratchBufferDefinitionClass;
}

static void finishLoadedObjecthclScratchBufferDefinition(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclScratchBufferDefinition(f);
}

static void cleanupLoadedObjecthclScratchBufferDefinition(void *p) {
    static_cast<hclScratchBufferDefinition *>(p)->~hclScratchBufferDefinition();
}

static const void *getVtablehclScratchBufferDefinition() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclScratchBufferDefinition)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclScratchBufferDefinition(f);
    return u.pointer;
}

const hkTypeInfo hclScratchBufferDefinitionTypeInfo(
    "hclScratchBufferDefinition",
    "!hclScratchBufferDefinition",
    finishLoadedObjecthclScratchBufferDefinition,
    cleanupLoadedObjecthclScratchBufferDefinition,
    getVtablehclScratchBufferDefinition(),
    sizeof(hclScratchBufferDefinition));
