#include "havok/cloth/setup/constraint/boneplanes/hclboneplanessetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBonePlanesSetupObjectPerParticlePlaneClass;
extern const hkClass hclBonePlanesSetupObjectGlobalPlaneClass;
extern const hkClass hclBonePlanesSetupObjectPerParticleAngleClass;
extern const hkClass hclBonePlanesSetupObjectClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclVertexFloatInputClass;
extern const hkTypeInfo hclBonePlanesSetupObjectPerParticlePlaneTypeInfo;
extern const hkTypeInfo hclBonePlanesSetupObjectGlobalPlaneTypeInfo;
extern const hkTypeInfo hclBonePlanesSetupObjectPerParticleAngleTypeInfo;
extern const hkClass hclSimulationSetupMeshClass;
extern const hkClass hclTransformSetSetupObjectClass;
extern const hkClass hclConstraintSetSetupObjectClass;
extern const hkTypeInfo hclBonePlanesSetupObjectTypeInfo;

static const hkInternalClassMember hclBonePlanesSetupObject_PerParticlePlaneClass_Members[] = {
    {"transformName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticlePlane, m_transformName), 0},
    {"particles", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticlePlane, m_particles), 0},
    {"directionBoneSpace", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticlePlane, m_directionBoneSpace), 0},
    {"allowedDistance", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticlePlane, m_allowedDistance), 0},
    {"stiffness", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticlePlane, m_stiffness), 0},
};

const hkClass hclBonePlanesSetupObjectPerParticlePlaneClass(
    "hclBonePlanesSetupObjectPerParticlePlane",
    0,
    sizeof(hclBonePlanesSetupObject::PerParticlePlane),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBonePlanesSetupObject_PerParticlePlaneClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hclBonePlanesSetupObject::PerParticlePlane::staticClass() {
    return hclBonePlanesSetupObjectPerParticlePlaneClass;
}

static void finishLoadedObjecthclBonePlanesSetupObjectPerParticlePlane(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBonePlanesSetupObject::PerParticlePlane(f);
}

static void cleanupLoadedObjecthclBonePlanesSetupObjectPerParticlePlane(void *p) {
    static_cast<hclBonePlanesSetupObject::PerParticlePlane *>(p)->~PerParticlePlane();
}

const hkTypeInfo hclBonePlanesSetupObjectPerParticlePlaneTypeInfo(
    "hclBonePlanesSetupObjectPerParticlePlane",
    "!hclBonePlanesSetupObject::PerParticlePlane",
    finishLoadedObjecthclBonePlanesSetupObjectPerParticlePlane,
    cleanupLoadedObjecthclBonePlanesSetupObjectPerParticlePlane,
    0,
    sizeof(hclBonePlanesSetupObject::PerParticlePlane));

static const hkInternalClassMember hclBonePlanesSetupObject_GlobalPlaneClass_Members[] = {
    {"transformName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::GlobalPlane, m_transformName), 0},
    {"particles", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::GlobalPlane, m_particles), 0},
    {"planeEquationBoneSpace", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::GlobalPlane, m_planeEquationBoneSpace), 0},
    {"allowedPenetration", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::GlobalPlane, m_allowedPenetration), 0},
    {"stiffness", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::GlobalPlane, m_stiffness), 0},
};

const hkClass hclBonePlanesSetupObjectGlobalPlaneClass(
    "hclBonePlanesSetupObjectGlobalPlane",
    0,
    sizeof(hclBonePlanesSetupObject::GlobalPlane),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBonePlanesSetupObject_GlobalPlaneClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hclBonePlanesSetupObject::GlobalPlane::staticClass() {
    return hclBonePlanesSetupObjectGlobalPlaneClass;
}

static void finishLoadedObjecthclBonePlanesSetupObjectGlobalPlane(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBonePlanesSetupObject::GlobalPlane(f);
}

static void cleanupLoadedObjecthclBonePlanesSetupObjectGlobalPlane(void *p) {
    static_cast<hclBonePlanesSetupObject::GlobalPlane *>(p)->~GlobalPlane();
}

const hkTypeInfo hclBonePlanesSetupObjectGlobalPlaneTypeInfo(
    "hclBonePlanesSetupObjectGlobalPlane",
    "!hclBonePlanesSetupObject::GlobalPlane",
    finishLoadedObjecthclBonePlanesSetupObjectGlobalPlane,
    cleanupLoadedObjecthclBonePlanesSetupObjectGlobalPlane,
    0,
    sizeof(hclBonePlanesSetupObject::GlobalPlane));

static const hkInternalClassMember hclBonePlanesSetupObject_PerParticleAngleClass_Members[] = {
    {"transformName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticleAngle, m_transformName), 0},
    {"particlesMaxAngle", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticleAngle, m_particlesMaxAngle), 0},
    {"particlesMinAngle", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticleAngle, m_particlesMinAngle), 0},
    {"originBoneSpace", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticleAngle, m_originBoneSpace), 0},
    {"axisBoneSpace", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticleAngle, m_axisBoneSpace), 0},
    {"minAngle", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticleAngle, m_minAngle), 0},
    {"maxAngle", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticleAngle, m_maxAngle), 0},
    {"stiffness", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject::PerParticleAngle, m_stiffness), 0},
};

const hkClass hclBonePlanesSetupObjectPerParticleAngleClass(
    "hclBonePlanesSetupObjectPerParticleAngle",
    0,
    sizeof(hclBonePlanesSetupObject::PerParticleAngle),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBonePlanesSetupObject_PerParticleAngleClass_Members),
    8,
    0,
    0,
    0,
    0);

const hkClass &hclBonePlanesSetupObject::PerParticleAngle::staticClass() {
    return hclBonePlanesSetupObjectPerParticleAngleClass;
}

static void finishLoadedObjecthclBonePlanesSetupObjectPerParticleAngle(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBonePlanesSetupObject::PerParticleAngle(f);
}

static void cleanupLoadedObjecthclBonePlanesSetupObjectPerParticleAngle(void *p) {
    static_cast<hclBonePlanesSetupObject::PerParticleAngle *>(p)->~PerParticleAngle();
}

const hkTypeInfo hclBonePlanesSetupObjectPerParticleAngleTypeInfo(
    "hclBonePlanesSetupObjectPerParticleAngle",
    "!hclBonePlanesSetupObject::PerParticleAngle",
    finishLoadedObjecthclBonePlanesSetupObjectPerParticleAngle,
    cleanupLoadedObjecthclBonePlanesSetupObjectPerParticleAngle,
    0,
    sizeof(hclBonePlanesSetupObject::PerParticleAngle));

static const hkInternalClassMember hclBonePlanesSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject, m_name), 0},
    {"simulationMesh", &hclSimulationSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject, m_simulationMesh), 0},
    {"transformSetSetup", &hclTransformSetSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject, m_transformSetSetup), 0},
    {"perParticlePlanes", &hclBonePlanesSetupObjectPerParticlePlaneClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject, m_perParticlePlanes), 0},
    {"globalPlanes", &hclBonePlanesSetupObjectGlobalPlaneClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject, m_globalPlanes), 0},
    {"perParticleAngle", &hclBonePlanesSetupObjectPerParticleAngleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject, m_perParticleAngle), 0},
    {"angleSpecifiedInDegrees", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBonePlanesSetupObject, m_angleSpecifiedInDegrees), 0},
};

const hkClass hclBonePlanesSetupObjectClass(
    "hclBonePlanesSetupObject",
    &hclConstraintSetSetupObjectClass,
    sizeof(hclBonePlanesSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBonePlanesSetupObjectClass_Members),
    7,
    0,
    0,
    0,
    1);

const hkClass &hclBonePlanesSetupObject::staticClass() {
    return hclBonePlanesSetupObjectClass;
}

static void finishLoadedObjecthclBonePlanesSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBonePlanesSetupObject(f);
}

static void cleanupLoadedObjecthclBonePlanesSetupObject(void *p) {
    static_cast<hclBonePlanesSetupObject *>(p)->~hclBonePlanesSetupObject();
}

static const void *getVtablehclBonePlanesSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclBonePlanesSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclBonePlanesSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclBonePlanesSetupObjectTypeInfo(
    "hclBonePlanesSetupObject",
    "!hclBonePlanesSetupObject",
    finishLoadedObjecthclBonePlanesSetupObject,
    cleanupLoadedObjecthclBonePlanesSetupObject,
    getVtablehclBonePlanesSetupObject(),
    sizeof(hclBonePlanesSetupObject));
