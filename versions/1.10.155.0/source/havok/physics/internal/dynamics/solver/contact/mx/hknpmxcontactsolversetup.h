#pragma once
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpManifoldCollisionCache;
class hknpSolverSumVelocity;
class hkSimdFloat32;
class hknpBody;
class hknpMaterial;
class hknpMotion;
class hknpSimulationThreadContext;
struct hknpManifold;
struct hknpSolverInfo;
template <int SIZE> struct hknpMxContactJacobianBase;

class hknpMxContactSolverSetup {
public:
    enum BuildJacConfig {
        BUILD_USING_CACHE,
        BUILD_NO_CACHE,
        REBUILD_WITH_CACHE,
        REBUILD_LINEAR_ONLY_WITH_CACHE,
    };
    struct BuildContactInput {
        BuildContactInput() : m_friction(0.5f), m_maxImpulse(0.5f), m_fractionOfClippedImpulseToApply(1.0f) {}
        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };
    struct BuildConfig {
        void init(const hknpMotion *motionA, const hknpMotion *motionB);
        void _init(const hknpMotion *motionA, const hknpMotion *motionB);
        void _resetAvgPoint();
        hkRotationf m_wRmotionA;
        hkRotationf m_wRmotionB;
        unsigned int m_mergeFriction;
        int m_numPoints;
        float m_previousImpulses;
        hkVector4f m_contactAvgPosition;
        hkVector4f m_contactAvgNormal;
        hkVector4f m_M2;
    };
    template <int N>
    static void _buildContactJacobianForSingleManifold(const hknpSimulationThreadContext *, const hknpSolverInfo &, const hknpManifoldCollisionCache *, const hknpManifold *, BuildConfig *__restrict, const hknpCdBodyBase &, const hknpSolverSumVelocity *, const hknpCdBodyBase &, const hknpSolverSumVelocity *, hknpMxContactJacobianBase<1> *__restrict, hknpMxContactJacobianBase<1> *__restrict, int);
    template <int N>
    static void buildContactJacobianForSingleManifold(const hknpSimulationThreadContext *, const hknpSolverInfo &, const hknpManifoldCollisionCache *, const hknpManifold *, BuildConfig *__restrict, const hknpCdBody &, const hknpSolverSumVelocity *, const hknpCdBody &, const hknpSolverSumVelocity *, hknpMxContactJacobianBase<1> *__restrict, hknpMxContactJacobianBase<1> *__restrict, int);
    static void initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity);
    static void getConstants(hkSimdFloat32 &linearErrorRecoveryVelocity, hkSimdFloat32 &exponentialErrorRecoveryVelocity);
    static void buildContactJacobian(const hknpSimulationThreadContext *tl, const hknpManifold &manifold, const hknpSolverInfo &solverInfo, const BuildContactInput &input, const hknpBody *bodyA, const hknpMotion *motionA, const hknpMaterial *childMaterialA, const hknpBody *bodyB, const hknpMotion *motionB, const hknpMaterial *childMaterialB, hknpMxContactJacobianBase<1> *mxJacobianOut, hknpMxContactJacobianBase<1> *mxJacobianOnPpuOut, int indexOfManifoldInJacobian);
    static void buildContactJacobianWithCache(const hknpSimulationThreadContext *tl, const hknpManifold &manifold, const hknpSolverInfo &solverInfo, BuildConfig *buildConfig, const hknpBody *bodyA, const hknpMotion *motionA, const hknpMaterial *childMaterialA, const hknpBody *bodyB, const hknpMotion *motionB, const hknpMaterial *childMaterialB, hknpMxContactJacobianBase<1> *mxJacobianOut, hknpMxContactJacobianBase<1> *mxJacobianOnPpuOut, int indexOfManifoldInJacobian);
};

#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.inl"
