#pragma once

class hkAabb;
class hkIntSpaceUtil;
class hkQuaternionf;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
class hknpBody;
class hknpBodyQuality;
class hknpMotion;
class hknpShape;
class hknpSimulationThreadContext;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpBodyId;
struct hknpMotionId;
struct hknpSolverInfo;
template <class T, class U> class hkArray;

class hknpMotionUtil {
public:
    static void convertAngleToAngularTIM(const hkSimdFloat32 &, int *);
    static int convertAngleToAngularTIM(float afValue) {
        if (static_cast<int>(afValue * 510.0f * 0.31830987f + 0.5f) < 0)
            return 0;
        return static_cast<int>(afValue * 510.0f * 0.31830987f + 0.5f) > 255 ? 255 :
            static_cast<int>(afValue * 510.0f * 0.31830987f + 0.5f);
    }
    static float convertAngularTimToAngle(int aiValue) { return static_cast<float>(aiValue) * 0.006159986f; }
    static int calcAngleAndConvertToAngularTIM(const hkVector4f &a, const hkVector4f &b);
    static hkSimdFloat32 calcCosAngularTIM(int angularTIM);
    static void convertDistanceToLinearTIM(const hknpSolverInfo &solverInfo, const hkSimdFloat32 &distance, unsigned short &linearTIM);
    static void convertVelocityToLinearTIM(const hknpSolverInfo &solverInfo, const hkVector4f &linearVelocity, unsigned short &linearTIM);
    static void calcStaticBodyAabb(const hknpBody &, const hkSimdFloat32 &, hkAabb *);
    static void calcSweepExpansion(const hknpBody *body, const hknpMotion &motion, const hkSimdFloat32 &collisionTolerance, const hknpSolverInfo &solverInfo, hkVector4f *linExpansion0Out, hkVector4f *linExpansion1Out, hkSimdFloat32 *anyDirectionExpansionOut, hkSimdFloat32 *linearDirectionExpansionOut);
    static void calcFutureAabb(const hknpBody &body, const hknpShape *shape, const hknpMotion &motion, const hkSimdFloat32 &deltaTime, hkAabb *aabbOut);
    static void _sweepBodyAndCalcAabb(hknpBody *body, const hknpShape *shape, const hknpMotion &motion, const hknpBodyQuality &quality, const hkSimdFloat32 &collisionTolerance, const hknpSolverInfo &solverInfo, const hkAabb &shapeAabb, hkAabb *aabbOut);
    static void calcSweptBodyAabb(hknpBody *body, const hknpMotion &motion, const hknpBodyQuality &quality, const hkSimdFloat32 &collisionTolerance, const hknpSolverInfo &solverInfo, hkIntSpaceUtil &intSpaceUtil);
    static void _predictMotionTransform(const hkSimdFloat32 &, const hknpMotion &, hkVector4f *, hkQuaternionf *);
    static void _reconstructMotionTransform(const hkSimdFloat32 &, const hknpMotion &, hkVector4f *, hkQuaternionf *);
    static void _calculateBodyTransform(const hknpBody &, const hkVector4f &, const hkQuaternionf &, hkTransformf *);
    static void buildSolverVelocities(hknpSimulationThreadContext *tl, hknpWorld *world, const hkArray<hknpMotionId, hkContainerHeapAllocator> &solverIdToMotionId, hkArray<hknpSolverVelocity, hkContainerHeapAllocator> &solverVelocities, hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> &solverSumVelocities);
    static void gatherSolverVelocities(hknpSimulationThreadContext *tl, hknpWorld *world, const hknpMotionId *motionIds, int numIds, hknpSolverVelocity *solverVelsOut, hknpSolverSumVelocity *solverSumVelsOut);
    static void integrateMotionTransform(const hkVector4f &linVel, const hkVector4f &angVelLocal, const hkSimdFloat32 &deltaTime, hknpMotion *motionsInOut);
    static void updateBodyAfterMotionIntegration(hknpWorld *world, hknpBodyId bodyId);
    static void updateAllBodies(const hknpSimulationThreadContext *tl, const hknpBodyId *dynamicBodyIds, int numDynamicBodyIds, hknpBody *allBodies, hknpMotion *allMotions, const hknpBodyQuality *allQualities, const hknpSolverInfo &solverInfo, const hkIntSpaceUtil &intSpaceUtil);
    static void updateCellIdx(hknpWorld *world, hknpMotion *motion, hknpMotionId motionId);
    static hkSimdFloat32 calcEnergy(const hknpMotion &, const hkVector4f &, const hkSimdFloat32 &);
    static float s_cosTable[256];
};

#include "havok/physics/physics/dynamics/motion/hknpmotionutil.inl"
