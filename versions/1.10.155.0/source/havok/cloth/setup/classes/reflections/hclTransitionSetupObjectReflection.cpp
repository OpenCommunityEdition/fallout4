#include "havok/cloth/setup/constraint/transition/hcltransitionsetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclTransitionSetupObjectClass;
extern const hkClass hclSimulationSetupMeshClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclVertexFloatInputClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hclConstraintSetSetupObjectClass;
extern const hkTypeInfo hclTransitionSetupObjectTypeInfo;

static const hkInternalClassMember hclTransitionSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionSetupObject, m_name), 0},
    {"simulationMesh", &hclSimulationSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclTransitionSetupObject, m_simulationMesh), 0},
    {"vertexSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionSetupObject, m_vertexSelection), 0},
    {"toAnimDelay", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionSetupObject, m_toAnimDelay), 0},
    {"toSimDelay", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionSetupObject, m_toSimDelay), 0},
    {"toSimMaxDistance", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionSetupObject, m_toSimMaxDistance), 0},
    {"toAnimPeriod", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionSetupObject, m_toAnimPeriod), 0},
    {"toSimPeriod", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclTransitionSetupObject, m_toSimPeriod), 0},
    {"referenceBufferSetup", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclTransitionSetupObject, m_referenceBufferSetup), 0},
};

const hkClass hclTransitionSetupObjectClass(
    "hclTransitionSetupObject",
    &hclConstraintSetSetupObjectClass,
    sizeof(hclTransitionSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclTransitionSetupObjectClass_Members),
    9,
    0,
    0,
    0,
    0);

const hkClass &hclTransitionSetupObject::staticClass() {
    return hclTransitionSetupObjectClass;
}

static void finishLoadedObjecthclTransitionSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclTransitionSetupObject(f);
}

static void cleanupLoadedObjecthclTransitionSetupObject(void *p) {
    static_cast<hclTransitionSetupObject *>(p)->~hclTransitionSetupObject();
}

static const void *getVtablehclTransitionSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclTransitionSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclTransitionSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclTransitionSetupObjectTypeInfo(
    "hclTransitionSetupObject",
    "!hclTransitionSetupObject",
    finishLoadedObjecthclTransitionSetupObject,
    cleanupLoadedObjecthclTransitionSetupObject,
    getVtablehclTransitionSetupObject(),
    sizeof(hclTransitionSetupObject));
