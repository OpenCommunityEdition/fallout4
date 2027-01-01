#include "havok/cloth/setup/simcloth/hclsimclothsetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclSimClothSetupObjectTransferMotionSetupDataClass;
extern const hkClass hclSimClothSetupObjectPerInstanceCollidableClass;
extern const hkClass hclSimClothSetupObjectClass;
extern const hkClass hclTransformSetSetupObjectClass;
extern const hkClass hclCollidableClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkTypeInfo hclSimClothSetupObjectPerInstanceCollidableTypeInfo;
extern const hkClass hclSimulationSetupMeshClass;
extern const hkClass hclVertexFloatInputClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hclConstraintSetSetupObjectClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hclSimClothSetupObjectTypeInfo;

static const hkInternalClassMember hclSimClothSetupObject_TransferMotionSetupDataClass_Members[] = {
    {"transferMotionTransformSetSetup", &hclTransformSetSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::TransferMotionSetupData, m_transferMotionTransformSetSetup), 0},
    {"transferMotionTransformName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::TransferMotionSetupData, m_transferMotionTransformName), 0},
    {"transferTranslationMotion", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::TransferMotionSetupData, m_transferTranslationMotion), 0},
    {"minTranslationSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::TransferMotionSetupData, m_minTranslationSpeed), 0},
    {"maxTranslationSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::TransferMotionSetupData, m_maxTranslationSpeed), 0},
    {"minTranslationBlend", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::TransferMotionSetupData, m_minTranslationBlend), 0},
    {"maxTranslationBlend", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::TransferMotionSetupData, m_maxTranslationBlend), 0},
    {"transferRotationMotion", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::TransferMotionSetupData, m_transferRotationMotion), 0},
    {"minRotationSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::TransferMotionSetupData, m_minRotationSpeed), 0},
    {"maxRotationSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::TransferMotionSetupData, m_maxRotationSpeed), 0},
    {"minRotationBlend", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::TransferMotionSetupData, m_minRotationBlend), 0},
    {"maxRotationBlend", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::TransferMotionSetupData, m_maxRotationBlend), 0},
};

const hkClass hclSimClothSetupObjectTransferMotionSetupDataClass(
    "hclSimClothSetupObjectTransferMotionSetupData",
    0,
    sizeof(hclSimClothSetupObject::TransferMotionSetupData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimClothSetupObject_TransferMotionSetupDataClass_Members),
    12,
    0,
    0,
    0,
    0);

const hkClass &hclSimClothSetupObject::TransferMotionSetupData::staticClass() {
    return hclSimClothSetupObjectTransferMotionSetupDataClass;
}

static const hkInternalClassMember hclSimClothSetupObject_PerInstanceCollidableClass_Members[] = {
    {"collidable", &hclCollidableClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::PerInstanceCollidable, m_collidable), 0},
    {"collidingParticles", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::PerInstanceCollidable, m_collidingParticles), 0},
    {"drivingBoneName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::PerInstanceCollidable, m_drivingBoneName), 0},
    {"pinchDetectionEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::PerInstanceCollidable, m_pinchDetectionEnabled), 0},
    {"pinchDetectionPriority", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::PerInstanceCollidable, m_pinchDetectionPriority), 0},
    {"pinchDetectionRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject::PerInstanceCollidable, m_pinchDetectionRadius), 0},
};

const hkClass hclSimClothSetupObjectPerInstanceCollidableClass(
    "hclSimClothSetupObjectPerInstanceCollidable",
    0,
    sizeof(hclSimClothSetupObject::PerInstanceCollidable),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimClothSetupObject_PerInstanceCollidableClass_Members),
    6,
    0,
    0,
    0,
    3);

const hkClass &hclSimClothSetupObject::PerInstanceCollidable::staticClass() {
    return hclSimClothSetupObjectPerInstanceCollidableClass;
}

static void finishLoadedObjecthclSimClothSetupObjectPerInstanceCollidable(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimClothSetupObject::PerInstanceCollidable(f);
}

static void cleanupLoadedObjecthclSimClothSetupObjectPerInstanceCollidable(void *p) {
    static_cast<hclSimClothSetupObject::PerInstanceCollidable *>(p)->~PerInstanceCollidable();
}

const hkTypeInfo hclSimClothSetupObjectPerInstanceCollidableTypeInfo(
    "hclSimClothSetupObjectPerInstanceCollidable",
    "!hclSimClothSetupObject::PerInstanceCollidable",
    finishLoadedObjecthclSimClothSetupObjectPerInstanceCollidable,
    cleanupLoadedObjecthclSimClothSetupObjectPerInstanceCollidable,
    0,
    sizeof(hclSimClothSetupObject::PerInstanceCollidable));

const hkInternalClassMember hclSimClothSetupObject::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_name), 0},
    {"simulationMesh", &hclSimulationSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_simulationMesh), 0},
    {"collidableTransformSet", &hclTransformSetSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_collidableTransformSet), 0},
    {"gravity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_gravity), 0},
    {"globalDampingPerSecond", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_globalDampingPerSecond), 0},
    {"doNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_doNormals), 0},
    {"specifyDensity", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_specifyDensity), 0},
    {"vertexDensity", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_vertexDensity), 0},
    {"rescaleMass", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_rescaleMass), 0},
    {"totalMass", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_totalMass), 0},
    {"particleMass", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_particleMass), 0},
    {"particleRadius", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_particleRadius), 0},
    {"particleFriction", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_particleFriction), 0},
    {"fixedParticles", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_fixedParticles), 0},
    {"enablePinchDetection", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_enablePinchDetection), 0},
    {"pinchDetectionEnabledParticles", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_pinchDetectionEnabledParticles), 0},
    {"toAnimPeriod", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_toAnimPeriod), 0},
    {"toSimPeriod", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_toSimPeriod), 0},
    {"drivePinchedParticlesToReferenceMesh", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_drivePinchedParticlesToReferenceMesh), 0},
    {"pinchReferenceBufferSetup", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_pinchReferenceBufferSetup), 0},
    {"collisionTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_collisionTolerance), 0},
    {"landscapeCollisionParticleSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_landscapeCollisionParticleSelection), 0},
    {"landscapeCollisionParticleRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_landscapeCollisionParticleRadius), 0},
    {"enableStuckParticleDetection", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_enableStuckParticleDetection), 0},
    {"stuckParticlesStretchFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_stuckParticlesStretchFactor), 0},
    {"enableLandscapePinchDetection", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_enableLandscapePinchDetection), 0},
    {"landscapePinchDetectionPriority", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_landscapePinchDetectionPriority), 0},
    {"landscapePinchDetectionRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_landscapePinchDetectionRadius), 0},
    {"enableTransferMotion", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_enableTransferMotion), 0},
    {"transferMotionSetupData", &hclSimClothSetupObjectTransferMotionSetupDataClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_transferMotionSetupData), 0},
    {"constraintSetSetups", &hclConstraintSetSetupObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_constraintSetSetups), 0},
    {"perInstanceCollidables", &hclSimClothSetupObjectPerInstanceCollidableClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSimClothSetupObject, m_perInstanceCollidables), 0},
    {"orderMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hclSimClothSetupObject, m_orderMap), 0},
};

const hkClass hclSimClothSetupObjectClass(
    "hclSimClothSetupObject",
    &hkReferencedObjectClass,
    sizeof(hclSimClothSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimClothSetupObject::Members),
    33,
    0,
    0,
    0,
    5);

const hkClass &hclSimClothSetupObject::staticClass() {
    return hclSimClothSetupObjectClass;
}

static void finishLoadedObjecthclSimClothSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimClothSetupObject(f);
}

static void cleanupLoadedObjecthclSimClothSetupObject(void *p) {
    static_cast<hclSimClothSetupObject *>(p)->~hclSimClothSetupObject();
}

static const void *getVtablehclSimClothSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclSimClothSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclSimClothSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclSimClothSetupObjectTypeInfo(
    "hclSimClothSetupObject",
    "!hclSimClothSetupObject",
    finishLoadedObjecthclSimClothSetupObject,
    cleanupLoadedObjecthclSimClothSetupObject,
    getVtablehclSimClothSetupObject(),
    sizeof(hclSimClothSetupObject));
