#pragma once
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/math/vector/hkpackedvector3.h"
#include "havok/source/physics/physics/collide/hknpcollisionflags.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

class hkSimdFloat32;
class hkVector4f;
class hknpModifierManager;
class hknpMotion;
class hknpSimulationThreadContext;
class hknpWorld;
struct hkcdManifold4;
struct hknpBodyId;
struct hknpManifold;
struct hknpManifoldCollisionCache;
struct hknpSolverInfo;
struct hknpStreamContactJacobian;

struct hknpStreamContactJacobian {
    unsigned char m_type;  // 0x0
    unsigned char m_flags;  // 0x1
    unsigned char m_numPoints;  // 0x2
    unsigned char m_frictionType;  // 0x3
    unsigned char m_modTypes;  // 0x4
    unsigned char m_manifoldType;  // 0x5
    unsigned char m_clipImpulseFraction;  // 0x6
    unsigned char m_padding0;  // 0x7
    hknpBodyId m_bodyA;  // 0x8
    hknpBodyId m_bodyB;  // 0xc
    unsigned int m_solverVelIdA;  // 0x10
    unsigned int m_solverVelIdB;  // 0x14
    float m_clipMaxImpulse;  // 0x18
    unsigned int m_padding1;  // 0x1c
    hkVector4f m_normal;  // 0x20
    hkPackedUnitVector<3> m_contactPlaneNormal;  // 0x30
    unsigned short m_padding2;  // 0x36
    hknpManifoldCollisionCache * m_manifoldCache;  // 0x38
};

struct hknpStreamContactSolverTypes {
    struct BuildConfig {
        BuildConfig();
        void initMotion(const hknpMotion * motionA, const hknpMotion * motionB);
        void initConfig(const hknpManifold & manifold, float linRecVel, float expRecVel, const hkHalf & maxImpulse, const unsigned char & clipImpulseFraction, const hkHalf & friction, const hkHalf & staticFrictionExtra, const hkHalf & frictionRhsMultiplier, hknpCollisionFlags bodyFlags, unsigned short qualityFlags, const hknpModifierManager * modManager);
        void initConfig(const hknpManifold & manifold, float linRecVel, float expRecVel, const hknpSimulationThreadContext & tc, const hknpManifoldCollisionCache & cache);
        hkVector4f m_comA;  // 0x0
        hkVector4f m_comB;  // 0x10
        hkRotationf m_orientA;  // 0x20
        hkRotationf m_orientB;  // 0x50
        hkSimdFloat32 m_linearRecoveryVel;  // 0x80
        hkSimdFloat32 m_exponentialRecoveryVel;  // 0x90
        hkHalf m_maxImpulse;  // 0xa0
        unsigned char m_clipImpulseFraction;  // 0xa2
        hkHalf m_friction;  // 0xa4
        hkHalf m_staticFrictionExtra;  // 0xa6
        hkHalf m_frictionRhsMultiplier;  // 0xa8
        hknpCollisionFlags m_bodyFlags;  // 0xac
        unsigned short m_qualityFlags;  // 0xb0
        const hknpModifierManager * m_modManager;  // 0xb8
        const hknpSimulationThreadContext * m_tc;  // 0xc0
    };
    struct BuildState {
        struct MergeFriction {
            bool m_enable;  // 0x0
            int m_numSamples;  // 0x4
            float m_sumImpulses;  // 0x8
            hkVector4f m_applNormal;  // 0x10
            hkVector4f m_applPoint;  // 0x20
            hkVector4f m_M2;  // 0x30
        };
        BuildState();
        hknpStreamContactSolverTypes::BuildState::MergeFriction m_mergeFrict;  // 0x0
    };
    struct ConstraintState {
        ConstraintState();
        void initMass(const hkVector4f & motionA, const hkVector4f & motionB);
        void initMass(const hknpMotion * motionA, const hknpMotion * motionB);
        void initState(hkVector4f & integratedFrictionRhs, float * distanceOffsets, float * prevFrameRhss, float * appliedImpulses);
        void initState(hknpManifoldCollisionCache & cache);
        hkVector4f m_invInertiaA;  // 0x0
        hkVector4f m_invInertiaB;  // 0x10
        hkVector4f * m_integratedFrictionRhs;  // 0x20
        float * m_distanceOffsets;  // 0x28
        float * m_prevFrameRhss;  // 0x30
        float * m_appliedImpulses;  // 0x38
    };
    struct JacModHdr {
        unsigned int m_bodyFlags;  // 0x0
        unsigned char m_modTypes;  // 0x4
        unsigned char m_pad1[11];  // 0x5
    };
    struct JacModSurfaceVel {
        hkVector4f m_deltaRhs;  // 0x0
    };
    struct JacModInertiaFactor {
        hkHalf m_inertiaFactorA[4];  // 0x0
        hkHalf m_inertiaFactorB[4];  // 0x8
    };
    struct JacModMfoldData {
        unsigned int m_shapeKeyA;  // 0x0
        unsigned int m_shapeKeyB;  // 0x4
        unsigned int m_pad[2];  // 0x8
    };
    typedef hknpStreamContactJacobian JacHeader;
};

struct hknpStreamContactJacobianUtil {
    typedef hknpStreamContactJacobian JacHeader;
    static hknpStreamContactSolverTypes::JacModHdr * getJacModHdr(const hknpStreamContactJacobian * jh);
    static hknpStreamContactSolverTypes::JacModSurfaceVel * getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr * jmh);
    static hknpStreamContactSolverTypes::JacModInertiaFactor * getJacModInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr * jmh);
    static hknpStreamContactSolverTypes::JacModMfoldData * getJacModMfoldData(const hknpStreamContactSolverTypes::JacModHdr * jmh);
    static void getProjVelDiff(const hknpStreamContactJacobian * jh, int numPoints, const hknpMotion & motionA, const hknpMotion & motionB, hkSimdFloat32 * dv);
    static float * getPointEffMass(hknpStreamContactJacobian * jh, int point);
    static int getPointEffMassStride();
    static float * getPointRhs(hknpStreamContactJacobian * jh, int point);
    static void scaleFriction(hknpStreamContactJacobian * jh, float effMassFactor, float rhsFactor);
    static void disableContact(hknpStreamContactJacobian * jh);
    static void setMaxImpulse(hknpStreamContactJacobian * jh, float impulse);
    static void scaleEffectiveMass(hknpStreamContactJacobian * jh, float factor);
    static void scalePenetrations(hknpStreamContactJacobian * jh, float factor);
    static void scaleAngularPart(hknpStreamContactJacobian * jh, hknpBodyId bodyId, float effMassFactor, float frictionFactor);
    static void setSurfaceVelocity(const hknpSolverInfo & si, hknpStreamContactJacobian * jh, const hkVector4f & linVel, const hkVector4f & angVel);
    static void enableSticky(hknpStreamContactJacobian * jac, bool enable);
    static void calculateContactPointsPosition(const hknpSolverInfo & si, const hknpStreamContactJacobian * jh, const hknpMotion & motionA, const hknpMotion & motionB, hkcdManifold4 * manifoldOut);
    static void calcDistances(const hknpStreamContactJacobian * jh, const hknpSolverInfo & si, float * distancesOut);
    static void setDistances(const hknpSolverInfo & si, const float * distances, hknpStreamContactJacobian * jh);
    static unsigned char getCellIndexA(const hknpWorld * world, const hknpStreamContactJacobian * jh);
    static unsigned char getCellIndexB(const hknpWorld * world, const hknpStreamContactJacobian * jh);
    static int getTotalSize(const hknpStreamContactJacobian * jac);
};
