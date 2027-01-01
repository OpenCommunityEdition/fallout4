#pragma once
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/hknpcollisionflags.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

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
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache *m_manifoldCache;
};

struct hknpStreamContactSolverTypes {
    struct BuildConfig {
        BuildConfig();
        void initMotion(const hknpMotion *motionA, const hknpMotion *motionB);
        void initConfig(const hknpManifold &manifold, float linRecVel, float expRecVel, const hkHalf &maxImpulse, const unsigned char &clipImpulseFraction, const hkHalf &friction, const hkHalf &staticFrictionExtra, const hkHalf &frictionRhsMultiplier, hknpCollisionFlags bodyFlags, unsigned short qualityFlags, const hknpModifierManager *modManager);
        void initConfig(const hknpManifold &manifold, float linRecVel, float expRecVel, const hknpSimulationThreadContext &tc, const hknpManifoldCollisionCache &cache);
        hkVector4f m_comA;
        hkVector4f m_comB;
        hkRotationf m_orientA;
        hkRotationf m_orientB;
        hkSimdFloat32 m_linearRecoveryVel;
        hkSimdFloat32 m_exponentialRecoveryVel;
        hkHalf m_maxImpulse;
        unsigned char m_clipImpulseFraction;
        hkHalf m_friction;
        hkHalf m_staticFrictionExtra;
        hkHalf m_frictionRhsMultiplier;
        hknpCollisionFlags m_bodyFlags;
        unsigned short m_qualityFlags;
        const hknpModifierManager *m_modManager;
        const hknpSimulationThreadContext *m_tc;
    };
    struct BuildState {
        struct MergeFriction {
            bool m_enable;
            int m_numSamples;
            float m_sumImpulses;
            hkVector4f m_applNormal;
            hkVector4f m_applPoint;
            hkVector4f m_M2;
        };
        BuildState();
        BuildState::MergeFriction m_mergeFrict;
    };
    struct ConstraintState {
        ConstraintState();
        void initMass(const hkVector4f &motionA, const hkVector4f &motionB);
        void initMass(const hknpMotion *motionA, const hknpMotion *motionB);
        void initState(hkVector4f &integratedFrictionRhs, float *distanceOffsets, float *prevFrameRhss, float *appliedImpulses);
        void initState(hknpManifoldCollisionCache &cache);
        hkVector4f m_invInertiaA;
        hkVector4f m_invInertiaB;
        hkVector4f *m_integratedFrictionRhs;
        float *m_distanceOffsets;
        float *m_prevFrameRhss;
        float *m_appliedImpulses;
    };
    struct JacModHdr {
        unsigned int m_bodyFlags;
        unsigned char m_modTypes;
        unsigned char m_pad1[11];
    };
    struct JacModSurfaceVel {
        hkVector4f m_deltaRhs;
    };
    struct JacModInertiaFactor {
        hkHalf m_inertiaFactorA[4];
        hkHalf m_inertiaFactorB[4];
    };
    struct JacModMfoldData {
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned int m_pad[2];
    };
    typedef hknpStreamContactJacobian JacHeader;
};

struct hknpStreamContactJacobianUtil {
    typedef hknpStreamContactJacobian JacHeader;
    static hknpStreamContactSolverTypes::JacModHdr *getJacModHdr(const hknpStreamContactJacobian *jh);
    static hknpStreamContactSolverTypes::JacModSurfaceVel *getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr *jmh);
    static hknpStreamContactSolverTypes::JacModInertiaFactor *getJacModInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr *jmh);
    static hknpStreamContactSolverTypes::JacModMfoldData *getJacModMfoldData(const hknpStreamContactSolverTypes::JacModHdr *jmh);
    static void getProjVelDiff(const hknpStreamContactJacobian *jh, int numPoints, const hknpMotion &motionA, const hknpMotion &motionB, hkSimdFloat32 *dv);
    static float *getPointEffMass(hknpStreamContactJacobian *jh, int point);
    static int getPointEffMassStride() { return 32; }
    static float *getPointRhs(hknpStreamContactJacobian *jh, int point);
    static void scaleFriction(hknpStreamContactJacobian *jh, float effMassFactor, float rhsFactor);
    static void disableContact(hknpStreamContactJacobian *jh) { jh->m_manifoldType = 3; }
    static void setMaxImpulse(hknpStreamContactJacobian *jh, float impulse) {
        jh->m_type &= ~0x8;
        jh->m_clipMaxImpulse = impulse;
        jh->m_clipImpulseFraction = 255;
    }
    static void scaleEffectiveMass(hknpStreamContactJacobian *jh, float factor);
    static void scalePenetrations(hknpStreamContactJacobian *jh, float factor);
    static void scaleAngularPart(hknpStreamContactJacobian *jh, hknpBodyId bodyId, float effMassFactor, float frictionFactor);
    static void setSurfaceVelocity(const hknpSolverInfo &si, hknpStreamContactJacobian *jh, const hkVector4f &linVel, const hkVector4f &angVel);
    static void enableSticky(hknpStreamContactJacobian *jac, bool enable);
    static void calculateContactPointsPosition(const hknpSolverInfo &si, const hknpStreamContactJacobian *jh, const hknpMotion &motionA, const hknpMotion &motionB, hkcdManifold4 *manifoldOut);
    static void calcDistances(const hknpStreamContactJacobian *jh, const hknpSolverInfo &si, float *__restrict distancesOut);
    static void setDistances(const hknpSolverInfo &si, const float *distances, hknpStreamContactJacobian *__restrict jh);
    static unsigned char getCellIndexA(const hknpWorld *world, const hknpStreamContactJacobian *jh);
    static unsigned char getCellIndexB(const hknpWorld *world, const hknpStreamContactJacobian *jh);
    static int getTotalSize(const hknpStreamContactJacobian *jac);
};

#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolverbase.inl"
