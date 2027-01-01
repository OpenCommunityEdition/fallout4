#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"

extern const hkClass hclSimClothDataClass;
extern const hkClass hclSimClothDataLandscapeCollisionDataClass;
extern const hkClass hclSimClothDataOverridableSimulationInfoClass;
extern const hkClass hclSimClothDataParticleDataClass;
extern const hkClass hclSimClothDataCollidableTransformMapClass;
extern const hkClass hclSimClothDataCollidablePinchingDataClass;
extern const hkClass hclSimClothDataTransferMotionDataClass;
extern const hkTypeInfo hclSimClothDataLandscapeCollisionDataTypeInfo;
extern const hkTypeInfo hclSimClothDataOverridableSimulationInfoTypeInfo;
extern const hkTypeInfo hclSimClothDataParticleDataTypeInfo;
extern const hkTypeInfo hclSimClothDataCollidableTransformMapTypeInfo;
extern const hkTypeInfo hclSimClothDataCollidablePinchingDataTypeInfo;
extern const hkTypeInfo hclSimClothDataTransferMotionDataTypeInfo;
extern const hkClass hclCollidableClass;
extern const hkClass hclConstraintSetClass;
extern const hkClass hclSimClothPoseClass;
extern const hkClass hclActionClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hclSimClothDataTypeInfo;

static const hkInternalClassMember hclSimClothData_LandscapeCollisionDataClass_Members[] = {
    {"landscapeRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::LandscapeCollisionData, m_landscapeRadius), 0},
    {"enableStuckParticleDetection", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::LandscapeCollisionData, m_enableStuckParticleDetection), 0},
    {"stuckParticlesStretchFactorSq", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::LandscapeCollisionData, m_stuckParticlesStretchFactorSq), 0},
    {"pinchDetectionEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::LandscapeCollisionData, m_pinchDetectionEnabled), 0},
    {"pinchDetectionPriority", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::LandscapeCollisionData, m_pinchDetectionPriority), 0},
    {"pinchDetectionRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::LandscapeCollisionData, m_pinchDetectionRadius), 0},
};

const hkClass hclSimClothDataLandscapeCollisionDataClass(
    "hclSimClothDataLandscapeCollisionData",
    0,
    sizeof(hclSimClothData::LandscapeCollisionData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimClothData_LandscapeCollisionDataClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hclSimClothData::LandscapeCollisionData::staticClass() {
    return hclSimClothDataLandscapeCollisionDataClass;
}

static void finishLoadedObjecthclSimClothDataLandscapeCollisionData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimClothData::LandscapeCollisionData(f);
}

static void cleanupLoadedObjecthclSimClothDataLandscapeCollisionData(void *p) {
    static_cast<hclSimClothData::LandscapeCollisionData *>(p)->~LandscapeCollisionData();
}

const hkTypeInfo hclSimClothDataLandscapeCollisionDataTypeInfo(
    "hclSimClothDataLandscapeCollisionData",
    "!hclSimClothData::LandscapeCollisionData",
    finishLoadedObjecthclSimClothDataLandscapeCollisionData,
    cleanupLoadedObjecthclSimClothDataLandscapeCollisionData,
    0,
    sizeof(hclSimClothData::LandscapeCollisionData));

static const hkInternalClassMember hclSimClothData_OverridableSimulationInfoClass_Members[] = {
    {"gravity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::OverridableSimulationInfo, m_gravity), 0},
    {"globalDampingPerSecond", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::OverridableSimulationInfo, m_globalDampingPerSecond), 0},
    {"collisionTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::OverridableSimulationInfo, m_collisionTolerance), 0},
    {"subSteps", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::OverridableSimulationInfo, m_subSteps), 0},
    {"pinchDetectionEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::OverridableSimulationInfo, m_pinchDetectionEnabled), 0},
    {"landscapeCollisionEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::OverridableSimulationInfo, m_landscapeCollisionEnabled), 0},
    {"transferMotionEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::OverridableSimulationInfo, m_transferMotionEnabled), 0},
};

const hkClass hclSimClothDataOverridableSimulationInfoClass(
    "hclSimClothDataOverridableSimulationInfo",
    0,
    sizeof(hclSimClothData::OverridableSimulationInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimClothData_OverridableSimulationInfoClass_Members),
    7,
    0,
    0,
    0,
    1);

const hkClass &hclSimClothData::OverridableSimulationInfo::staticClass() {
    return hclSimClothDataOverridableSimulationInfoClass;
}

static void finishLoadedObjecthclSimClothDataOverridableSimulationInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimClothData::OverridableSimulationInfo(f);
}

static void cleanupLoadedObjecthclSimClothDataOverridableSimulationInfo(void *p) {
    static_cast<hclSimClothData::OverridableSimulationInfo *>(p)->~OverridableSimulationInfo();
}

const hkTypeInfo hclSimClothDataOverridableSimulationInfoTypeInfo(
    "hclSimClothDataOverridableSimulationInfo",
    "!hclSimClothData::OverridableSimulationInfo",
    finishLoadedObjecthclSimClothDataOverridableSimulationInfo,
    cleanupLoadedObjecthclSimClothDataOverridableSimulationInfo,
    0,
    sizeof(hclSimClothData::OverridableSimulationInfo));

static const hkInternalClassMember hclSimClothData_ParticleDataClass_Members[] = {
    {"mass", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::ParticleData, m_mass), 0},
    {"invMass", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::ParticleData, m_invMass), 0},
    {"radius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::ParticleData, m_radius), 0},
    {"friction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::ParticleData, m_friction), 0},
};

const hkClass hclSimClothDataParticleDataClass(
    "hclSimClothDataParticleData",
    0,
    sizeof(hclSimClothData::ParticleData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimClothData_ParticleDataClass_Members),
    4,
    0,
    0,
    0,
    2);

const hkClass &hclSimClothData::ParticleData::staticClass() {
    return hclSimClothDataParticleDataClass;
}

static void finishLoadedObjecthclSimClothDataParticleData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimClothData::ParticleData(f);
}

static void cleanupLoadedObjecthclSimClothDataParticleData(void *p) {
    static_cast<hclSimClothData::ParticleData *>(p)->~ParticleData();
}

const hkTypeInfo hclSimClothDataParticleDataTypeInfo(
    "hclSimClothDataParticleData",
    "!hclSimClothData::ParticleData",
    finishLoadedObjecthclSimClothDataParticleData,
    cleanupLoadedObjecthclSimClothDataParticleData,
    0,
    sizeof(hclSimClothData::ParticleData));

static const hkInternalClassMember hclSimClothData_CollidableTransformMapClass_Members[] = {
    {"transformSetIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::CollidableTransformMap, m_transformSetIndex), 0},
    {"transformIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclSimClothData::CollidableTransformMap, m_transformIndices), 0},
    {"offsets", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_MATRIX4, 0, 0, HK_OFFSET_OF(hclSimClothData::CollidableTransformMap, m_offsets), 0},
};

namespace {
struct hclSimClothDataCollidableTransformMap_DefaultStruct {
    int s_defaultOffsets[3];
    int m_transformSetIndex;
};
const hclSimClothDataCollidableTransformMap_DefaultStruct hclSimClothDataCollidableTransformMap_Default = {
    {HK_OFFSET_OF(hclSimClothDataCollidableTransformMap_DefaultStruct, m_transformSetIndex), -1, -1},
    -1,
};
}  // namespace

const hkClass hclSimClothDataCollidableTransformMapClass(
    "hclSimClothDataCollidableTransformMap",
    0,
    sizeof(hclSimClothData::CollidableTransformMap),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimClothData_CollidableTransformMapClass_Members),
    3,
    &hclSimClothDataCollidableTransformMap_Default,
    0,
    0,
    0);

const hkClass &hclSimClothData::CollidableTransformMap::staticClass() {
    return hclSimClothDataCollidableTransformMapClass;
}

static void finishLoadedObjecthclSimClothDataCollidableTransformMap(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimClothData::CollidableTransformMap(f);
}

static void cleanupLoadedObjecthclSimClothDataCollidableTransformMap(void *p) {
    static_cast<hclSimClothData::CollidableTransformMap *>(p)->~CollidableTransformMap();
}

const hkTypeInfo hclSimClothDataCollidableTransformMapTypeInfo(
    "hclSimClothDataCollidableTransformMap",
    "!hclSimClothData::CollidableTransformMap",
    finishLoadedObjecthclSimClothDataCollidableTransformMap,
    cleanupLoadedObjecthclSimClothDataCollidableTransformMap,
    0,
    sizeof(hclSimClothData::CollidableTransformMap));

static const hkInternalClassMember hclSimClothData_CollidablePinchingDataClass_Members[] = {
    {"pinchDetectionEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::CollidablePinchingData, m_pinchDetectionEnabled), 0},
    {"pinchDetectionPriority", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::CollidablePinchingData, m_pinchDetectionPriority), 0},
    {"pinchDetectionRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::CollidablePinchingData, m_pinchDetectionRadius), 0},
};

const hkClass hclSimClothDataCollidablePinchingDataClass(
    "hclSimClothDataCollidablePinchingData",
    0,
    sizeof(hclSimClothData::CollidablePinchingData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimClothData_CollidablePinchingDataClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hclSimClothData::CollidablePinchingData::staticClass() {
    return hclSimClothDataCollidablePinchingDataClass;
}

static void cleanupLoadedObjecthclSimClothDataCollidablePinchingData(void *p) {
    static_cast<hclSimClothData::CollidablePinchingData *>(p)->~CollidablePinchingData();
}

const hkTypeInfo hclSimClothDataCollidablePinchingDataTypeInfo(
    "hclSimClothDataCollidablePinchingData",
    "!hclSimClothData::CollidablePinchingData",
    0,
    cleanupLoadedObjecthclSimClothDataCollidablePinchingData,
    0,
    sizeof(hclSimClothData::CollidablePinchingData));

static const hkInternalClassMember hclSimClothData_TransferMotionDataClass_Members[] = {
    {"transformSetIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::TransferMotionData, m_transformSetIndex), 0},
    {"transformIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::TransferMotionData, m_transformIndex), 0},
    {"transferTranslationMotion", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::TransferMotionData, m_transferTranslationMotion), 0},
    {"minTranslationSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::TransferMotionData, m_minTranslationSpeed), 0},
    {"maxTranslationSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::TransferMotionData, m_maxTranslationSpeed), 0},
    {"minTranslationBlend", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::TransferMotionData, m_minTranslationBlend), 0},
    {"maxTranslationBlend", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::TransferMotionData, m_maxTranslationBlend), 0},
    {"transferRotationMotion", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::TransferMotionData, m_transferRotationMotion), 0},
    {"minRotationSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::TransferMotionData, m_minRotationSpeed), 0},
    {"maxRotationSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::TransferMotionData, m_maxRotationSpeed), 0},
    {"minRotationBlend", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::TransferMotionData, m_minRotationBlend), 0},
    {"maxRotationBlend", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData::TransferMotionData, m_maxRotationBlend), 0},
};

const hkClass hclSimClothDataTransferMotionDataClass(
    "hclSimClothDataTransferMotionData",
    0,
    sizeof(hclSimClothData::TransferMotionData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimClothData_TransferMotionDataClass_Members),
    12,
    0,
    0,
    0,
    0);

const hkClass &hclSimClothData::TransferMotionData::staticClass() {
    return hclSimClothDataTransferMotionDataClass;
}

static void finishLoadedObjecthclSimClothDataTransferMotionData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimClothData::TransferMotionData(f);
}

static void cleanupLoadedObjecthclSimClothDataTransferMotionData(void *p) {
    static_cast<hclSimClothData::TransferMotionData *>(p)->~TransferMotionData();
}

const hkTypeInfo hclSimClothDataTransferMotionDataTypeInfo(
    "hclSimClothDataTransferMotionData",
    "!hclSimClothData::TransferMotionData",
    finishLoadedObjecthclSimClothDataTransferMotionData,
    cleanupLoadedObjecthclSimClothDataTransferMotionData,
    0,
    sizeof(hclSimClothData::TransferMotionData));

static const hkInternalClassMember hclSimClothDataClass_Members[] = {
    {"simulationInfo", &hclSimClothDataOverridableSimulationInfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData, m_simulationInfo), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData, m_name), 0},
    {"particleDatas", &hclSimClothDataParticleDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSimClothData, m_particleDatas), 0},
    {"fixedParticles", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclSimClothData, m_fixedParticles), 0},
    {"triangleIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclSimClothData, m_triangleIndices), 0},
    {"triangleFlips", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hclSimClothData, m_triangleFlips), 0},
    {"totalMass", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData, m_totalMass), 0},
    {"collidableTransformMap", &hclSimClothDataCollidableTransformMapClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData, m_collidableTransformMap), 0},
    {"perInstanceCollidables", &hclCollidableClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclSimClothData, m_perInstanceCollidables), 0},
    {"staticConstraintSets", &hclConstraintSetClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclSimClothData, m_staticConstraintSets), 0},
    {"antiPinchConstraintSets", &hclConstraintSetClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclSimClothData, m_antiPinchConstraintSets), 0},
    {"simClothPoses", &hclSimClothPoseClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclSimClothData, m_simClothPoses), 0},
    {"actions", &hclActionClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclSimClothData, m_actions), 0},
    {"staticCollisionMasks", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclSimClothData, m_staticCollisionMasks), 0},
    {"perParticlePinchDetectionEnabledFlags", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_BOOL, 0, 0, HK_OFFSET_OF(hclSimClothData, m_perParticlePinchDetectionEnabledFlags), 0},
    {"collidablePinchingDatas", &hclSimClothDataCollidablePinchingDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSimClothData, m_collidablePinchingDatas), 0},
    {"minPinchedParticleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData, m_minPinchedParticleIndex), 0},
    {"maxPinchedParticleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData, m_maxPinchedParticleIndex), 0},
    {"maxCollisionPairs", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData, m_maxCollisionPairs), 0},
    {"maxParticleRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData, m_maxParticleRadius), 0},
    {"landscapeCollisionData", &hclSimClothDataLandscapeCollisionDataClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData, m_landscapeCollisionData), 0},
    {"numLandscapeCollidableParticles", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData, m_numLandscapeCollidableParticles), 0},
    {"doNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData, m_doNormals), 0},
    {"transferMotionData", &hclSimClothDataTransferMotionDataClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimClothData, m_transferMotionData), 0},
};

const hkClass hclSimClothDataClass(
    "hclSimClothData",
    &hkReferencedObjectClass,
    sizeof(hclSimClothData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimClothDataClass_Members),
    24,
    0,
    0,
    0,
    11);

const hkClass &hclSimClothData::staticClass() {
    return hclSimClothDataClass;
}

static void finishLoadedObjecthclSimClothData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimClothData(f);
}

static void cleanupLoadedObjecthclSimClothData(void *p) {
    static_cast<hclSimClothData *>(p)->~hclSimClothData();
}

static const void *getVtablehclSimClothData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclSimClothData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclSimClothData(f);
    return u.pointer;
}

const hkTypeInfo hclSimClothDataTypeInfo(
    "hclSimClothData",
    "!hclSimClothData",
    finishLoadedObjecthclSimClothData,
    cleanupLoadedObjecthclSimClothData,
    getVtablehclSimClothData(),
    sizeof(hclSimClothData));
