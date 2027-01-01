#include "havok/cloth/setup/operator/vertexgather/hclvertexgathersetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclVertexGatherSetupObjectClass;
extern const hkClassEnum *hclVertexGatherSetupObjectDirectionEnum;
extern const hkClass hclSimClothBufferSetupObjectClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hclOperatorSetupObjectClass;
extern const hkTypeInfo hclVertexGatherSetupObjectTypeInfo;

static const hkInternalClassEnumItem hclVertexGatherSetupObjectDirectionEnumItems[] = {
    {0, "SIMULATION_TO_DISPLAY"},
    {1, "DISPLAY_TO_SIMULATION"},
};

static const hkInternalClassEnum hclVertexGatherSetupObjectEnums[] = {
    {"Direction", hclVertexGatherSetupObjectDirectionEnumItems, 2, 0, 0},
};

const hkClassEnum *hclVertexGatherSetupObjectDirectionEnum = reinterpret_cast<const hkClassEnum *>(&hclVertexGatherSetupObjectEnums[0]);

static const hkInternalClassMember hclVertexGatherSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVertexGatherSetupObject, m_name), 0},
    {"direction", 0, hclVertexGatherSetupObjectDirectionEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclVertexGatherSetupObject, m_direction), 0},
    {"simulationBuffer", &hclSimClothBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclVertexGatherSetupObject, m_simulationBuffer), 0},
    {"simulationParticleSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVertexGatherSetupObject, m_simulationParticleSelection), 0},
    {"displayBuffer", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclVertexGatherSetupObject, m_displayBuffer), 0},
    {"displayVertexSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVertexGatherSetupObject, m_displayVertexSelection), 0},
    {"gatherAllThreshold", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVertexGatherSetupObject, m_gatherAllThreshold), 0},
    {"gatherNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVertexGatherSetupObject, m_gatherNormals), 0},
};

const hkClass hclVertexGatherSetupObjectClass(
    "hclVertexGatherSetupObject",
    &hclOperatorSetupObjectClass,
    sizeof(hclVertexGatherSetupObject),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclVertexGatherSetupObjectEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclVertexGatherSetupObjectClass_Members),
    8,
    0,
    0,
    0,
    0);

const hkClass &hclVertexGatherSetupObject::staticClass() {
    return hclVertexGatherSetupObjectClass;
}

static void finishLoadedObjecthclVertexGatherSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclVertexGatherSetupObject(f);
}

static void cleanupLoadedObjecthclVertexGatherSetupObject(void *p) {
    static_cast<hclVertexGatherSetupObject *>(p)->~hclVertexGatherSetupObject();
}

static const void *getVtablehclVertexGatherSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclVertexGatherSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclVertexGatherSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclVertexGatherSetupObjectTypeInfo(
    "hclVertexGatherSetupObject",
    "!hclVertexGatherSetupObject",
    finishLoadedObjecthclVertexGatherSetupObject,
    cleanupLoadedObjecthclVertexGatherSetupObject,
    getVtablehclVertexGatherSetupObject(),
    sizeof(hclVertexGatherSetupObject));
