#pragma once
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkSimdFloat32;
class hknpBody;
class hknpMaterial;
class hknpMotion;
class hknpSimulationThreadContext;
struct hknpManifold;
struct hknpSolverInfo;
template <int T> struct hknpMxContactJacobianBase;

class hknpMxContactSolverSetup {
public:
    enum BuildJacConfig {
        BUILD_USING_CACHE,
        BUILD_NO_CACHE,
        REBUILD_WITH_CACHE,
        REBUILD_LINEAR_ONLY_WITH_CACHE,
    };
    struct BuildContactInput {
        BuildContactInput();
        float m_friction;  // 0x0
        float m_maxImpulse;  // 0x4
        float m_fractionOfClippedImpulseToApply;  // 0x8
    };
    struct BuildConfig {
        void init(const hknpMotion * motionA, const hknpMotion * motionB);
        void _init(const hknpMotion * motionA, const hknpMotion * motionB);
        void _resetAvgPoint();
        hkRotationf m_wRmotionA;  // 0x0
        hkRotationf m_wRmotionB;  // 0x30
        unsigned int m_mergeFriction;  // 0x60
        int m_numPoints;  // 0x64
        float m_previousImpulses;  // 0x68
        hkVector4f m_contactAvgPosition;  // 0x70
        hkVector4f m_contactAvgNormal;  // 0x80
        hkVector4f m_M2;  // 0x90
    };
    static void initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity);
    static void getConstants(hkSimdFloat32 & linearErrorRecoveryVelocity, hkSimdFloat32 & exponentialErrorRecoveryVelocity);
    static void buildContactJacobian(const hknpSimulationThreadContext * tl, const hknpManifold & manifold, const hknpSolverInfo & solverInfo, const hknpMxContactSolverSetup::BuildContactInput & input, const hknpBody * bodyA, const hknpMotion * motionA, const hknpMaterial * childMaterialA, const hknpBody * bodyB, const hknpMotion * motionB, const hknpMaterial * childMaterialB, hknpMxContactJacobianBase<1> * mxJacobianOut, hknpMxContactJacobianBase<1> * mxJacobianOnPpuOut, int indexOfManifoldInJacobian);
    static void buildContactJacobianWithCache(const hknpSimulationThreadContext * tl, const hknpManifold & manifold, const hknpSolverInfo & solverInfo, hknpMxContactSolverSetup::BuildConfig * buildConfig, const hknpBody * bodyA, const hknpMotion * motionA, const hknpMaterial * childMaterialA, const hknpBody * bodyB, const hknpMotion * motionB, const hknpMaterial * childMaterialB, hknpMxContactJacobianBase<1> * mxJacobianOut, hknpMxContactJacobianBase<1> * mxJacobianOnPpuOut, int indexOfManifoldInJacobian);
};
