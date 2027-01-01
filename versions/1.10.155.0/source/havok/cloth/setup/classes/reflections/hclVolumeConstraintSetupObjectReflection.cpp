#include "havok/cloth/setup/constraint/volume/hclvolumeconstraintsetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclVolumeConstraintSetupObjectClass;
extern const hkClass hclSimulationSetupMeshClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclVertexFloatInputClass;
extern const hkClass hclConstraintSetSetupObjectClass;
extern const hkTypeInfo hclVolumeConstraintSetupObjectTypeInfo;

static const hkInternalClassMember hclVolumeConstraintSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraintSetupObject, m_name), 0},
    {"simulationMesh", &hclSimulationSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclVolumeConstraintSetupObject, m_simulationMesh), 0},
    {"applyToParticles", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraintSetupObject, m_applyToParticles), 0},
    {"stiffness", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraintSetupObject, m_stiffness), 0},
    {"influenceParticles", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraintSetupObject, m_influenceParticles), 0},
    {"particleWeights", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclVolumeConstraintSetupObject, m_particleWeights), 0},
};

const hkClass hclVolumeConstraintSetupObjectClass(
    "hclVolumeConstraintSetupObject",
    &hclConstraintSetSetupObjectClass,
    sizeof(hclVolumeConstraintSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclVolumeConstraintSetupObjectClass_Members),
    6,
    0,
    0,
    0,
    2);

const hkClass &hclVolumeConstraintSetupObject::staticClass() {
    return hclVolumeConstraintSetupObjectClass;
}

static void finishLoadedObjecthclVolumeConstraintSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclVolumeConstraintSetupObject(f);
}

static void cleanupLoadedObjecthclVolumeConstraintSetupObject(void *p) {
    static_cast<hclVolumeConstraintSetupObject *>(p)->~hclVolumeConstraintSetupObject();
}

static const void *getVtablehclVolumeConstraintSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclVolumeConstraintSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclVolumeConstraintSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclVolumeConstraintSetupObjectTypeInfo(
    "hclVolumeConstraintSetupObject",
    "!hclVolumeConstraintSetupObject",
    finishLoadedObjecthclVolumeConstraintSetupObject,
    cleanupLoadedObjecthclVolumeConstraintSetupObject,
    getVtablehclVolumeConstraintSetupObject(),
    sizeof(hclVolumeConstraintSetupObject));
