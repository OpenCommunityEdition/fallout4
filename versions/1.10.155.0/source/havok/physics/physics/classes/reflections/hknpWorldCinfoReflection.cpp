#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldcinfo.h"

extern hkClass hknpWorldCinfoClass;
extern const hkClass hknpMaterialLibraryClass;
extern const hkClass hknpMotionPropertiesLibraryClass;
extern const hkClass hknpBodyQualityLibraryClass;
extern const hkClassEnum *hknpWorldCinfoSimulationTypeEnum;
extern const hkClassEnum *hknpWorldCinfoLeavingBroadPhaseBehaviorEnum;
extern const hkClass hkAabbClass;
extern const hkClass hknpBroadPhaseConfigClass;
extern const hkClass hknpCollisionFilterClass;
extern const hkClass hknpShapeTagCodecClass;

const hkInternalClassMember hknpWorldCinfoClass_Members[] = {
    { "bodyBufferCapacity", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 0, 0 },
    { "userBodyBuffer", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, 8, 0 },
    { "motionBufferCapacity", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
    { "userMotionBuffer", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, 24, 0 },
    { "constraintBufferCapacity", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 32, 0 },
    { "userConstraintBuffer", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, 40, 0 },
    { "persistentStreamAllocator", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, 48,
        0 },
    { "materialLibrary", &hknpMaterialLibraryClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0,
        hkClassMember::FLAGS_NONE, 56, 0 },
    { "motionPropertiesLibrary", &hknpMotionPropertiesLibraryClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0,
        hkClassMember::FLAGS_NONE, 64, 0 },
    { "qualityLibrary", &hknpBodyQualityLibraryClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0,
        hkClassMember::FLAGS_NONE, 72, 0 },
    { "simulationType", 0, hknpWorldCinfoSimulationTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0,
        hkClassMember::FLAGS_NONE, 80, 0 },
    { "numSplitterCells", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 84, 0 },
    { "gravity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 96, 0 },
    { "enableContactCaching", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 112, 0 },
    { "mergeEventsBeforeDispatch", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 113, 0 },
    { "leavingBroadPhaseBehavior", 0, hknpWorldCinfoLeavingBroadPhaseBehaviorEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0,
        hkClassMember::FLAGS_NONE, 114, 0 },
    { "broadPhaseAabb", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 128, 0 },
    { "broadPhaseConfig", &hknpBroadPhaseConfigClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0,
        hkClassMember::FLAGS_NONE, 160, 0 },
    { "collisionFilter", &hknpCollisionFilterClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0,
        hkClassMember::FLAGS_NONE, 168, 0 },
    { "shapeTagCodec", &hknpShapeTagCodecClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE,
        176, 0 },
    { "collisionTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 184, 0 },
    { "relativeCollisionAccuracy", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 188, 0 },
    { "enableWeldingForDefaultObjects", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 192, 0 },
    { "enableWeldingForCriticalObjects", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 193, 0 },
    { "solverTau", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 196, 0 },
    { "solverDamp", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 200, 0 },
    { "solverIterations", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 204, 0 },
    { "solverMicrosteps", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 208, 0 },
    { "defaultSolverTimestep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 212, 0 },
    { "maxApproachSpeedForHighQualitySolver", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 216,
        0 },
    { "enableDeactivation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 220, 0 },
    { "deleteCachesOnDeactivation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 221, 0 },
    { "largeIslandSize", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 224, 0 },
    { "enableSolverDynamicScheduling", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 228, 0 },
    { "contactSolverType", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 232, 0 },
    { "unitScale", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 236, 0 },
    { "applyUnitScaleToStaticConstants", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 240, 0 },
};

const hkClass &hknpWorldCinfo::staticClass() {
    return hknpWorldCinfoClass;
}
