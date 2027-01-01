#include "havok/cloth/setup/constraint/stretchlink/hclstretchlinksetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclStretchLinkSetupObjectClass;
extern const hkClass hclSimulationSetupMeshClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclVertexFloatInputClass;
extern const hkClass hclConstraintSetSetupObjectClass;
extern const hkTypeInfo hclStretchLinkSetupObjectTypeInfo;

static const hkInternalClassMember hclStretchLinkSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkSetupObject, m_name), 0},
    {"simulationMesh", &hclSimulationSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStretchLinkSetupObject, m_simulationMesh), 0},
    {"movableParticlesSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkSetupObject, m_movableParticlesSelection), 0},
    {"fixedParticlesSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkSetupObject, m_fixedParticlesSelection), 0},
    {"rigidFactor", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkSetupObject, m_rigidFactor), 0},
    {"stiffness", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkSetupObject, m_stiffness), 0},
    {"stretchDirection", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkSetupObject, m_stretchDirection), 0},
    {"useStretchDirection", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkSetupObject, m_useStretchDirection), 0},
    {"useMeshTopology", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkSetupObject, m_useMeshTopology), 0},
    {"allowDynamicLinks", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkSetupObject, m_allowDynamicLinks), 0},
    {"useTopologicalStretchDistance", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStretchLinkSetupObject, m_useTopologicalStretchDistance), 0},
};

const hkClass hclStretchLinkSetupObjectClass(
    "hclStretchLinkSetupObject",
    &hclConstraintSetSetupObjectClass,
    sizeof(hclStretchLinkSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStretchLinkSetupObjectClass_Members),
    11,
    0,
    0,
    0,
    2);

const hkClass &hclStretchLinkSetupObject::staticClass() {
    return hclStretchLinkSetupObjectClass;
}

static void finishLoadedObjecthclStretchLinkSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStretchLinkSetupObject(f);
}

static void cleanupLoadedObjecthclStretchLinkSetupObject(void *p) {
    static_cast<hclStretchLinkSetupObject *>(p)->~hclStretchLinkSetupObject();
}

static const void *getVtablehclStretchLinkSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStretchLinkSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStretchLinkSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclStretchLinkSetupObjectTypeInfo(
    "hclStretchLinkSetupObject",
    "!hclStretchLinkSetupObject",
    finishLoadedObjecthclStretchLinkSetupObject,
    cleanupLoadedObjecthclStretchLinkSetupObject,
    getVtablehclStretchLinkSetupObject(),
    sizeof(hclStretchLinkSetupObject));
