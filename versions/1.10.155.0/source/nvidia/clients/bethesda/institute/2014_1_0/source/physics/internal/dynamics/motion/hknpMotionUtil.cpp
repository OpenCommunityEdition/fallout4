#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x141750e90
// hknpMotionUtil::calcFutureAabb   hknpmotionutil.cpp:263
namespace f4m_141750ea0 {
// src: PC_PDB_2019 0x141750ea0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_f
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_f
#define negateMask0 DAT_142dba810
#define negateMask1 DAT_142dba820

class hknpShape : public hkReferencedObject
{
public:
    virtual void vfunc_20() const {}
    virtual void vfunc_28() const {}
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const {}

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    void* m_properties;
};

class hknpBody
{
public:
    hkTransformf m_transform;                                // 0x00
    hkUint32 m_flags;                                        // 0x40
    hkUint32 m_collisionFilterInfo;                          // 0x44
    const hknpShape* m_shape;                                // 0x48
    hkAabb16 m_aabb;                                         // 0x50
    hkUint32 m_id;                                           // 0x60
    hkUint32 m_nextAttachedBodyId;                           // 0x64
    hkUint32 m_motionId;                                     // 0x68
    hkUint32 m_broadPhaseId;                                 // 0x6c
    hkUint16 m_materialId;                                   // 0x70
    hkUint8 m_qualityId;                                     // 0x72
    hkUint8 m_timAngle;                                      // 0x73
    hkUint16 m_maxTimDistance;                               // 0x74
    hkUint16 m_maxContactDistance;                           // 0x76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;     // 0x78
    hkUint16 m_radiusOfComCenteredBoundingSphere;            // 0x7c
    hkUint8 m_spuFlags;                                      // 0x7e
    hkUint8 m_shapeSizeDiv16;                                // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;            // 0x80
    unsigned __int64 m_userData;                             // 0x88
    __forceinline void getMotionToBodyRotation(hkQuaternionf& rotOut) const
    {
        m_motionToBodyRotation.unpack(&rotOut.m_vec);
    }
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;                  // 0x00
    hkQuaternionf m_orientation;                             // 0x10
    hkUint16 m_inverseInertia[4];                            // 0x20
    hkUint32 m_firstAttachedBodyId;                          // 0x28
    hkUint32 m_solverId;                                     // 0x2c
    hkUint16 m_linearVelocityCage[3];                        // 0x30
    hkUint16 m_integrationFactor;                            // 0x36
    hkUint16 m_motionPropertiesId;                           // 0x38
    hkUint16 m_maxLinearAccelerationDistancePerStep;         // 0x3a
    hkUint16 m_maxRotationToPreventTunneling;                // 0x3c
    hkUint8 m_cellIndex;                                     // 0x3e
    hkUint8 m_spaceSplitterWeight;                           // 0x3f
    hkVector4f m_linearVelocity;                             // 0x40
    hkVector4f m_angularVelocity;                            // 0x50
    hkVector4f m_previousStepLinearVelocity;                 // 0x60
    hkVector4f m_previousStepAngularVelocity;                // 0x70
};

class hknpMotionUtil
{
public:
    static __forceinline void _predictMotionTransform(
        const hknpMotion& motion,
        hkSimdFloat32Parameter deltaTime,
        hkVector4f& posOut,
        hkQuaternionf& orientationOut)
    {
        const hkVector4f linVel = motion.m_linearVelocity;
        posOut.setAddMul(motion.m_centerOfMassAndMassFactor, linVel, deltaTime);
        hkVector4f halfAngle;
        halfAngle.setMul(motion.m_angularVelocity, deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

        hkQuaternionf dQ;
        dQ.m_vec.setXYZ_W(halfAngle, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        orientationOut.setMul(motion.m_orientation, dQ);
        orientationOut.normalize();
    }

    static __forceinline void _calculateBodyTransform(
        const hknpBody& body,
        hkVector4fParameter pos,
        hkQuaternionfParameter orientation,
        hkTransformf& bodyTransformOut)
    {
        hkQuaternionf motionToBody;
        body.getMotionToBodyRotation(motionToBody);

        hkVector4f localCom;
        localCom.set(
            body.m_transform.getRotation().getColumn<0>()(3),
            body.m_transform.getRotation().getColumn<1>()(3),
            body.m_transform.getRotation().getColumn<2>()(3),
            0.0f);

        motionToBody.normalize();

        hkQuaternionf bodyOrientation;
        bodyOrientation.setMulInverse(orientation, motionToBody);

        hkVector4fUtil::convertQuaternionToRotation(bodyOrientation, bodyTransformOut.getRotation());

        hkVector4f rotatedCom;
        rotatedCom._setRotatedDir(bodyTransformOut.getRotation(), localCom);
        bodyTransformOut.getTranslation().setSub(pos, rotatedCom);
    }

    // src: PC_PDB_2019 0x141750ea0
    static void calcFutureAabb(
        const hknpBody& body,
        const hknpShape* shape,
        const hknpMotion& motion,
        const hkSimdFloat32& deltaTime,
        hkAabb* aabbOut);
};

// src: PC_PDB_2019 0x141750ea0
void hknpMotionUtil::calcFutureAabb(
    const hknpBody& body,
    const hknpShape* shape,
    const hknpMotion& motion,
    const hkSimdFloat32& deltaTime,
    hkAabb* aabbOut)
{
    hkVector4f pos;
    hkQuaternionf orientation;
    _predictMotionTransform(motion, deltaTime, pos, orientation);

    hkTransformf bodyTransform;
    _calculateBodyTransform(body, pos, orientation, bodyTransform);

    shape->calcAabb(bodyTransform, *aabbOut);
}
}   // namespace f4m_141750ea0

// @f4 0x141751140
// hknpMotionUtil::calcSweptBodyAabb   hknpmotionutil.cpp:60
namespace f4m_141751150 {
extern const hkQuadFloat32 hkIntSpaceUtil_s_aabb16Max;    // hkIntSpaceUtil::s_aabb16Max: 32767.0f in every lane
extern const hkQuadFloat32 DAT_142c67d70;    // two31, the overflow guard of hkIntVector::setConvertF32toS32

class hknpMotion;

// src: PDB 1.10.155
class __declspec(align(16)) hknpShape
{
public:
    virtual void reserved00();
    virtual void reserved01();
    virtual void reserved02();
    virtual void reserved03();
    virtual void reserved04();
    virtual void reserved05();
    virtual void calcAabb(const hkTransformf& transform, hkAabb* aabbOut) const;
};

// src: PDB 1.10.155
class __declspec(align(16)) hknpBody
{
public:
    hkTransformf m_transform;                                  // 0x00
    unsigned int m_flags;                                      // 0x40
    unsigned int m_collisionFilterInfo;                        // 0x44
    const hknpShape* m_shape;                                  // 0x48
    hkAabb16 m_aabb;                                           // 0x50
    unsigned int m_id;                                         // 0x60
    unsigned int m_nextAttachedBodyId;                         // 0x64
    unsigned int m_motionId;                                   // 0x68
    unsigned int m_broadPhaseId;                               // 0x6c
    unsigned short m_materialId;                               // 0x70
    unsigned char m_qualityId;                                 // 0x72
    unsigned char m_timAngle;                                  // 0x73
    unsigned short m_maxTimDistance;                           // 0x74
    unsigned short m_maxContactDistance;                       // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    unsigned short m_radiusOfComCenteredBoundingSphere;        // 0x7c
    unsigned char m_spuFlags;                                  // 0x7e
    unsigned char m_shapeSizeDiv16;                            // 0x7f
    unsigned long long m_motionToBodyRotation;                 // 0x80
    unsigned long long m_userData;                             // 0x88
};

// src: PDB 1.10.155
struct hknpBodyQuality
{
    int m_priority;                                    // 0x00
    unsigned int m_supportedFlags;                     // 0x04
    unsigned int m_requestedFlags;                     // 0x08
    float m_contactCachingRelativeMovementThreshold;   // 0x0c
};

// src: PDB 1.10.155
struct hkIntSpaceUtil
{
    hkVector4f m_bitOffsetLow;    // 0x00
    hkVector4f m_bitOffsetHigh;   // 0x10
    hkVector4f m_bitScale;        // 0x20
    hkVector4f m_bitScaleInv;     // 0x30
    hkAabb m_aabb;                // 0x40
};

// hknpMotionUtil::calcSweepExpansion  // src: PC_PDB_2019 0x141750d10
void hknpMotionUtil_calcSweepExpansion(const hknpBody* body, const hknpMotion& motion, const hkSimdFloat32& collisionTolerance,
                   const hknpSolverInfo& solverInfo, hkVector4f* linExpansion0Out, hkVector4f* const linExpansion1Out,
                   hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);

// hknpMotionUtil::calcFutureAabb  // src: PC_PDB_2019 0x141750ea0
void hknpMotionUtil_calcFutureAabb(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion,
                   const hkSimdFloat32& deltaTime, hkAabb* futureAabbOut);

class hknpMotionUtil
{
public:
    static void calcSweptBodyAabb(hknpBody* body, const hknpMotion& motion, const hknpBodyQuality& quality,
                                  const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                  hkIntSpaceUtil& intSpaceUtil);
};

// src: PC_PDB_2019 0x141751150
void hknpMotionUtil::calcSweptBodyAabb(hknpBody* body, const hknpMotion& motion, const hknpBodyQuality& quality,
                                      const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                      hkIntSpaceUtil& intSpaceUtil)
{
    hkSimdFloat32 anyDirectionExpansionOut;
    hkSimdFloat32 linearDirectionExpansionOut;
    hkVector4f linExpansion0Out;
    hkAabb linExpansion1Out;
    hkAabb shapeAabb;

    body->m_shape->calcAabb(body->m_transform, &shapeAabb);

    const hknpShape* shape = body->m_shape;

    hknpMotionUtil_calcSweepExpansion(body, motion, collisionTolerance, solverInfo, &linExpansion0Out, &linExpansion1Out.m_min,
                  &anyDirectionExpansionOut, &linearDirectionExpansionOut);

    hkSimdFloat32 maxContactDistance;
    maxContactDistance.setAdd(anyDirectionExpansionOut, linearDirectionExpansionOut);
    maxContactDistance.mul(solverInfo.m_distanceToLinearTim);
    maxContactDistance.storeSaturateUint16(&body->m_maxContactDistance);

    hkAabb sweptAabb;

    if ((quality.m_requestedFlags & 0x80) == 0 && (quality.m_requestedFlags & 0x20000) != 0 && body->m_timAngle > 0x12)
    {
        // Time of impact: sweep the shape's aabb along the motion.
        hkSimdFloat32 minSweepDistance;
        minSweepDistance.setFromFloat(body->m_transform.getTranslation()(3));

        hkSimdFloat32 halfTolerance;
        halfTolerance.setMul(collisionTolerance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        minSweepDistance.setMax(minSweepDistance, halfTolerance);

        hknpMotionUtil_calcFutureAabb(*body, shape, motion, solverInfo.m_deltaTime, &linExpansion1Out);

        sweptAabb.m_min.setMin(shapeAabb.m_min, linExpansion1Out.m_min);
        sweptAabb.m_max.setMax(shapeAabb.m_max, linExpansion1Out.m_max);
        sweptAabb.m_max.setAdd(sweptAabb.m_max, minSweepDistance);
        sweptAabb.m_min.setSub(sweptAabb.m_min, minSweepDistance);
    }
    else
    {
        // No sweep: the aabb grows with the linear expansion of the step.
        sweptAabb.m_max.setZero();
        sweptAabb.m_min.setZero();
        sweptAabb.m_min.setMin(sweptAabb.m_min, linExpansion0Out);
        sweptAabb.m_min.setMin(sweptAabb.m_min, linExpansion1Out.m_min);
        sweptAabb.m_min.setSub(sweptAabb.m_min, anyDirectionExpansionOut);
        sweptAabb.m_min.add(shapeAabb.m_min);

        sweptAabb.m_max.setMax(sweptAabb.m_max, linExpansion0Out);
        sweptAabb.m_max.setMax(sweptAabb.m_max, linExpansion1Out.m_min);
        sweptAabb.m_max.setAdd(sweptAabb.m_max, anyDirectionExpansionOut);
        sweptAabb.m_max.add(shapeAabb.m_max);
    }

    hkVector4f mi;
    mi.setAdd(intSpaceUtil.m_bitOffsetLow, sweptAabb.m_min);

    hkVector4f ma;
    ma.setAdd(intSpaceUtil.m_bitOffsetHigh, sweptAabb.m_max);

    mi.mul(intSpaceUtil.m_bitScale);
    ma.mul(intSpaceUtil.m_bitScale);

    hkVector4f minVal;
    minVal.setZero();

    hkVector4f maxVal;
    maxVal.m_quad = hkIntSpaceUtil_s_aabb16Max;

    mi.setMax(minVal, mi);
    ma.setMax(minVal, ma);

    mi.setMin(maxVal, mi);
    ma.setMin(maxVal, ma);

    hkIntVector imi;
    imi.m_quad = _mm_xor_si128(_mm_cvttps_epi32(mi.m_quad),
                               _mm_castps_si128(_mm_cmple_ps(DAT_142c67d70, mi.m_quad)));

    hkIntVector ima;
    ima.m_quad = _mm_xor_si128(_mm_cvttps_epi32(ma.m_quad),
                               _mm_castps_si128(_mm_cmple_ps(DAT_142c67d70, ma.m_quad)));

    ((hkIntVector&)body->m_aabb).setConvertU32ToU16(imi, ima);
}
}   // namespace f4m_141751150

// @f4 0x141751470
// hknpMotionUtil::gatherSolverVelocities   hknpmotionutil.cpp:85
namespace f4m_141751480 {
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    explicit hknpMotionId(int value) : hkHandle(value) {}
};

class hknpMotion
{
  public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    char m_bodyAndSolverState[16];
    unsigned short m_motionPropertiesId, m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;
};

struct hknpMotionProperties
{
    enum Flag
    {
    };
    typedef hkFlags<Flag, unsigned> Flags;
    unsigned m_isExclusive;
    Flags m_flags;
    float m_gravityFactor;
    char m_dampingAndDeactivation[52];
};

struct hknpMotionPropertiesLibrary
{
    char m_libraryState[40];
    hknpMotionProperties* m_buffer;
};

class hknpMotionManager
{
  public:
    void* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    char m_motionAllocationState[48];
};

class hknpWorld
{
  public:
    char m_worldBaseAndBodyManager[216];
    hknpMotionManager m_motionManager;
    char m_constraintAndCollisionState[528];
    hknpSolverInfo m_solverInfo;
    char m_worldState[352];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
};

class hknpSimulationThreadContext;
class hknpModifier
{
  public:
    struct VTable
    {
        void* precedingCallbacks[11];
        void (*modifyMotionGravity)(hknpModifier*, const hknpSimulationThreadContext&, hknpMotionId,
                                    hkVector4f&);
    };
    const VTable* vtable;
};

struct ModifierEntry
{
    unsigned m_flags;
    hknpModifier* m_modifier;
};

struct ModifierEntries
{
    unsigned m_allEnablingFlags;
    int m_numModifiers;
    ModifierEntry m_entries[8];
};

struct hknpModifierManager
{
    ModifierEntries m_modifiersPerFunction[10];
};

class hknpSimulationThreadContext
{
  public:
    hknpWorld* m_world;
    char m_shapeData[40];
    hknpModifierManager* m_modifierManager;
};

class hknpSolverVelocity
{
  public:
    union {
        struct
        {
            float m_linearVelocity[3], m_angularVelocity[3];
            hkHalf m_invInertiaTensor[3], m_invMass;
        };
        __m128 m_packed[2];
    };
};

class hknpSolverSumVelocity
{
  public:
    union {
        struct
        {
            float m_linearVelocity[3], m_angularVelocity[3];
            hknpMotionId m_originalMotionId;
            unsigned short m_motionPropertiesId;
            hkHalf m_angularSpeedLimit;
        };
        __m128 m_packed[2];
    };
};

class hknpMotionUtil
{
  public:
    static void gatherSolverVelocities(hknpSimulationThreadContext*, hknpWorld*, const hknpMotionId*, int,
                                       hknpSolverVelocity* __restrict, hknpSolverSumVelocity* __restrict);
};
// src: PC_PDB_2019 0x141751480
void hknpMotionUtil::gatherSolverVelocities(hknpSimulationThreadContext* tl, hknpWorld* world,
                                            const hknpMotionId* motionIds, int numIds,
                                            hknpSolverVelocity* __restrict solverVelsOut,
                                            hknpSolverSumVelocity* __restrict solverSumVelsOut)
{
    hknpMotion* motions = world->m_motionManager.m_motions.begin();
    const hknpMotionProperties* motionPropertiesBuffer = world->m_motionPropertiesLibrary->m_buffer;
    hknpSolverVelocity* velIt = solverVelsOut;
    hknpSolverSumVelocity* sumIt = solverSumVelsOut;
    for (int i = 0; i < numIds; ++i, ++velIt, ++sumIt)
    {
        int motionIndex = motionIds[i].value();
        if (i < numIds - 4)
            _mm_prefetch(reinterpret_cast<const char*>(&motions[motionIds[i + 8].value()]), _MM_HINT_NTA);
        const hknpMotion& motion = motions[motionIndex];
        hkVector4f linVel = motion.m_linearVelocity;
        const hknpMotionProperties& props = motionPropertiesBuffer[motion.m_motionPropertiesId];
        hkVector4f gravityVel;
        gravityVel.setMul(hkSimdFloat32::fromFloat(props.m_gravityFactor),
                          world->m_solverInfo.m_globalAccelerationPerSubStep);

        const ModifierEntries* manager = &tl->m_modifierManager->m_modifiersPerFunction[8];
        const hknpMotionProperties::Flags flags = props.m_flags;
        if (flags.anyIsSet(manager->m_allEnablingFlags))
        {
            hkVector4f gravity;
            gravity.setMul(tl->m_world->m_solverInfo.m_subStepInvDeltaTime, gravityVel);
            int k = 0;
            do
            {
                const ModifierEntry& entry = manager->m_entries[k];
                if (flags.anyIsSet(entry.m_flags))
                    entry.m_modifier->vtable->modifyMotionGravity(entry.m_modifier, *tl,
                                                                  hknpMotionId(motionIndex), gravity);
            } while (++k < manager->m_numModifiers);
            gravityVel.setMul(tl->m_world->m_solverInfo.m_subStepDeltaTime, gravity);
        }
        linVel.add(gravityVel);

        hknpSolverVelocity& vel = *velIt;
        hknpSolverSumVelocity& sum = *sumIt;
        __m128* packedSum = sum.m_packed;
        packedSum[0] = _mm_setzero_ps();
        packedSum[1] = _mm_setzero_ps();

        __m128 angular = _mm_shuffle_ps(motion.m_angularVelocity.m_quad, motion.m_angularVelocity.m_quad, 9);
        hkVector4f packed;
        hkVector4f rotated;
        rotated.m_quad = angular;
        packed.setXYZ_W(linVel, rotated);
        vel.m_packed[0] = packed.m_quad;
        rotated.store<2>(vel.m_angularVelocity + 1);
        for (int c = 0; c < 3; ++c)
            vel.m_invInertiaTensor[c] = motion.m_inverseInertia[c];
        vel.m_invMass = motion.m_inverseInertia[3];

        sum.m_motionPropertiesId = motion.m_motionPropertiesId;
        sum.m_originalMotionId = hknpMotionId(motionIndex);
        hkSimdFloat32 maxRotation = hkSimdFloat32::fromHalf(motion.m_maxRotationToPreventTunneling) *
                                    world->m_solverInfo.m_invDeltaTime;
        maxRotation.store<1, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(&sum.m_angularSpeedLimit);
    }
}
}   // namespace f4m_141751480

// @f4 0x141751720
// hknpMotionUtil::integrateMotionTransform   hknpmotionutil.cpp:149
namespace f4m_141751730 {
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
};

class hknpInternalMotionUtil
{
public:
	template <int M>
	static __forceinline void _integrateMotionTransform(hkMxVectorf<M>& linVel, hkMxVectorf<M>& angVelLocal, hkSimdFloat32Parameter deltaTime, hkMxVectorf<M>& massCenterOut, hknpMotion* __restrict * motionsInOut)
	{
		hkMxSinglef<M> halfDt(deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
		angVelLocal.mul(halfDt);
		hkMxSinglef<M> one;
		one.setConstant<HK_QUADREAL_1>();
		angVelLocal.setW(one);

		hkMxQuaternionf<M> orientation;
		orientation.gather<sizeof(hknpMotion)>(&motionsInOut[0]->m_orientation);
		orientation.setMulQ(orientation, static_cast<const hkMxQuaternionf<M>&>(angVelLocal));
		// Q14: per-lane normalize keeps the /GS- register schedule matching the game.
		for (int i = 0; i < M; ++i)
		{
			orientation.m_vec.v[i].normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();
		}

		massCenterOut.load<4>(motionsInOut[0]->m_centerOfMassAndMassFactor.getComponentAddress<0>());
		hkMxSinglef<M> dt(deltaTime);
		massCenterOut.addMul(linVel, dt);

		orientation.scatter<sizeof(hknpMotion)>(&motionsInOut[0]->m_orientation);
		massCenterOut.store(motionsInOut[0]->m_centerOfMassAndMassFactor.getComponentAddress<0>());
	}
};

class hknpMotionUtil
{
public:
	static void integrateMotionTransform(const hkVector4f& linVel, const hkVector4f& angVelLocal, const hkSimdFloat32& deltaTime, hknpMotion* __restrict motionsInOut);
};

// src: PC_PDB_2019 0x141751730
void hknpMotionUtil::integrateMotionTransform(const hkVector4f& linVel, const hkVector4f& angVelLocal, const hkSimdFloat32& deltaTime, hknpMotion* __restrict motionsInOut)
{
	hkMxVectorf<1> linVelMx;
	linVelMx.load<4>(linVel.getComponentAddress<0>());
	hkMxVectorf<1> angVelLocalMx;
	angVelLocalMx.load<4>(angVelLocal.getComponentAddress<0>());
	hkMxVectorf<1> massCenter;
	hknpInternalMotionUtil::_integrateMotionTransform<1>(linVelMx, angVelLocalMx, deltaTime, massCenter, &motionsInOut);
}
}   // namespace f4m_141751730

// @f4 0x141752730
// hknpMotionUtil::updateCellIdx   hknpmotionutil.cpp:74
namespace f4m_141752740 {
// src: PC_PDB_2019 0x141752740
// Havok/Physics/Internal/Dynamics/Motion/hknpMotionUtil.cpp: moves a motion to the space-splitter cell its
// center of mass is now in, re-registering it as active in the new cell and updating all attached bodies.

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    float m_quad[4];
};

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    unsigned int m_serialAndIndex;
    unsigned int value() const { return m_serialAndIndex; }
    bool operator!=(const hknpBodyId& other) const { return m_serialAndIndex != other.m_serialAndIndex; }
};

// src: PC_PDB_2019 (hknpMotionId)
struct hknpMotionId
{
    unsigned int m_value;
};

typedef unsigned char hknpCellIndex;

// src: Havok (hkArray, reduced)
template <typename T>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkFlags<FlagsEnum, hkUint32>)
struct hkFlags
{
    unsigned int get(unsigned int mask) const { return m_storage & mask; }
    void orWith(unsigned int mask) { m_storage |= mask; }

    unsigned int m_storage;
};

// src: PC_PDB_2019 (hknpBody, reduced)
struct hknpBody
{
    enum FlagsEnum
    {
        IS_ACTIVE = 0x8,
        TEMP_REBUILD_COLLISION_CACHES = 0x1000
    };

    char m_pad[0x40];
    hkFlags m_flags;                        // 0x40
    char m_pad2[0x20];
    hknpBodyId m_nextAttachedBodyId;        // 0x64
    char m_pad3[0x28];
};

// src: PC_PDB_2019 (hknpMotion, reduced)
class hknpMotion
{
public:
    const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }
    bool isActive() const { return m_solverId != 0 && m_solverId != 0x7fffffff; }

    hkVector4f m_centerOfMassAndMassFactor;     // 0x00
    char m_pad[0x18];
    hknpBodyId m_firstAttachedBodyId;           // 0x28
    unsigned int m_solverId;                    // 0x2c
    char m_pad2[0xe];
    hknpCellIndex m_cellIndex;                  // 0x3e
    unsigned char m_spaceSplitterWeight;        // 0x3f
    hkVector4f m_linearVelocity;                // 0x40
    hkVector4f m_angularVelocity;               // 0x50
    hkVector4f m_previousStepLinearVelocity;    // 0x60
    hkVector4f m_previousStepAngularVelocity;   // 0x70
};

// src: PC_PDB_2019 (hknpBodyManager, reduced)
class hknpBodyManager
{
public:
    char m_pad[0x10];
    hkArray<hknpBody> m_bodies;                         // 0x10
    char m_pad2[0x58];
    hkArray<hknpCellIndex> m_bodyIdToCellIndexMap;      // 0x78
};

// src: PC_PDB_2019 (hknpMotionManager, reduced)
class hknpMotionManager
{
public:
    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);
    void removeActiveMotion(hknpMotion& motion, hknpMotionId motionId);

    __forceinline void updateCellIdx(hknpMotion& motion, hknpMotionId motionId, hknpCellIndex newCellIndex)
    {
        if (newCellIndex != motion.m_cellIndex)
        {
            if (motion.isActive())
            {
                removeActiveMotion(motion, motionId);
                motion.m_cellIndex = newCellIndex;
                addActiveMotion(motion, motionId);
            }
            else
            {
                motion.m_cellIndex = newCellIndex;
            }

            const hknpBodyId firstBodyId = motion.m_firstAttachedBodyId;
            hknpBodyId bodyId = firstBodyId;
            hknpBodyManager* bodyManager = m_bodyManager;
            do
            {
                hknpBody& body = bodyManager->m_bodies[bodyId.value()];
                if (body.m_flags.get(hknpBody::IS_ACTIVE))
                {
                    bodyManager->m_bodyIdToCellIndexMap[bodyId.value()] = newCellIndex;
                }
                body.m_flags.orWith(hknpBody::TEMP_REBUILD_COLLISION_CACHES);
                bodyId = body.m_nextAttachedBodyId;
            } while (bodyId != firstBodyId);
        }
    }

    hknpBodyManager* m_bodyManager;     // 0x00
};

// src: PC_PDB_2019 (hknpDynamicSpaceSplitter)
class hknpDynamicSpaceSplitter;
// src: PC_PDB_2019 (hknpGridSpaceSplitter)
class hknpGridSpaceSplitter;

// src: PC_PDB_2019 (hknpSpaceSplitter, reduced)
class hknpSpaceSplitter
{
public:
    enum SpaceSplitterType
    {
        TYPE_SINGLE = 0,
        TYPE_DYNAMIC = 1,
        TYPE_GRID = 2
    };

    int getCellIdx(const hkVector4f& pos) const;

    char m_pad[0x18];
    SpaceSplitterType m_type;           // 0x18
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    void getCellIdxImpl(const hkVector4f& pos, int* cellIdxOut) const;
};

class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    void getCellIdxImpl(const hkVector4f& pos, int* cellIdxOut) const;
};

__forceinline int hknpSpaceSplitter::getCellIdx(const hkVector4f& pos) const
{
    int cellIdx = 0;
    if (m_type != TYPE_SINGLE)
    {
        if (m_type == TYPE_DYNAMIC)
        {
            static_cast<const hknpDynamicSpaceSplitter*>(this)->getCellIdxImpl(pos, &cellIdx);
        }
        else if (m_type == TYPE_GRID)
        {
            static_cast<const hknpGridSpaceSplitter*>(this)->getCellIdxImpl(pos, &cellIdx);
        }
    }
    return cellIdx;
}

// src: PC_PDB_2019 (hknpWorld, reduced)
class hknpWorld
{
public:
    char m_pad[0xd8];
    hknpMotionManager m_motionManager;      // 0x0d8
    char m_pad2[0x90];
    hknpSpaceSplitter* m_spaceSplitter;     // 0x170
};

// src: PC_PDB_2019 (hknpMotionUtil)
class hknpMotionUtil
{
public:
    static void updateCellIdx(hknpWorld* world, hknpMotion* motion, hknpMotionId motionId);
};

void hknpMotionUtil::updateCellIdx(hknpWorld* world, hknpMotion* motion, hknpMotionId motionId)
{
    int cellIdx = world->m_spaceSplitter->getCellIdx(motion->getCenterOfMassInWorld());
    if (cellIdx != motion->m_cellIndex)
    {
        world->m_motionManager.updateCellIdx(*motion, motionId, hknpCellIndex(cellIdx));
    }
}
}   // namespace f4m_141752740

// @f4 0x141752d50
// `anonymous namespace'::zeroSolverVelocities   hknpmotionutil.cpp:43
namespace f4m_141752d60 {
struct SolverVelocity_141752d60
{
    __m128 unk00; 
    __m128 unk10; 
};

// src: PC_PDB_2019 0x141752d60
void zeroSolverVelocities_f(SolverVelocity_141752d60* solverVelsOut, SolverVelocity_141752d60* solverSumVelsOut, int numPadding)
{
    SolverVelocity_141752d60* vel = solverVelsOut;
    SolverVelocity_141752d60* sum = solverSumVelsOut;
    for (int i = 0; i < numPadding; ++i)
    {
        (&vel->unk10)[-1] = _mm_setzero_ps();
        (&vel->unk10)[0] = _mm_setzero_ps();
        (&sum->unk10)[-1] = _mm_setzero_ps();
        (&sum->unk10)[0] = _mm_setzero_ps();
        ++vel;
        ++sum;
    }
}
}   // namespace f4m_141752d60

// @f4 0x141752ea0
// hknpInternalMotionUtil::_integrateMotionTransform<1>   hknpinternalmotionutil.inl:17
#pragma push_macro("g_vectorfConstants")
namespace f4m_141752eb0 {
extern "C" {
extern const __m128 g_vectorfConstants_f[];
}
#define g_vectorfConstants g_vectorfConstants_f

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    uint8_t _pad20[96];
};

class hknpInternalMotionUtil {
public:
    template <int N>
    static void _integrateMotionTransform(
        hkMxVector<N>& linVel,
        hkMxVector<N>& angVel,
        const hkSimdFloat32& deltaTime,
        hkMxVector<N>& massCenterOut,
        hknpMotion* __restrict* motionsInOut);
};

// src: PC_PDB_2019 0x141752eb0
template <>
void hknpInternalMotionUtil::_integrateMotionTransform<1>(
    hkMxVector<1>& linVel,
    hkMxVector<1>& angVel,
    const hkSimdFloat32& deltaTime,
    hkMxVector<1>& massCenterOut,
    hknpMotion* __restrict* motionsInOut) {
    enum {
        kMassCenterOffset = 0,
        kOrientationOffset = 16
    };

    hkSimdFloat32 halfDeltaTime = deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();

    hkMxQuaternion<1> dq;
    dq.setMul(angVel, hkMxSinglef<1>(halfDeltaTime));

    hkMxSinglef<1> h;
    h.setConstant<HK_QUADREAL_1>();
    dq.setW(h);

    hkMxQuaternion<1> orientation;
    orientation.gatherWithOffset<kOrientationOffset>((const void**)motionsInOut);
    orientation.setMulQ(orientation, dq);
    orientation.normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();

    massCenterOut.gatherWithOffset<kMassCenterOffset>((const void**)motionsInOut);
    massCenterOut.addMul(linVel, hkMxSinglef<1>(deltaTime));

    orientation.scatterWithOffset<kOrientationOffset>((void**)motionsInOut);
    massCenterOut.scatterWithOffset<kMassCenterOffset>((void**)motionsInOut);
}
}   // namespace f4m_141752eb0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141752fa0
// hknpInternalMotionUtil::_updateBodies<1>   hknpinternalmotionutil.inl:214
namespace f4m_141752fb0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

struct hknpBodyIdBaseDiscriminant;
struct hknpSolverIdDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpWorld;
struct hknpMaterial;
struct hknpMotionProperties;
struct hknpModifierManager;
struct hknpShapeTagCodec;

// src: PC_PDB_2019
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PC_PDB_2019
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
};

// src: PC_PDB_2019
struct __declspec(align(16)) hkAabb16
{
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;

    __forceinline void operator=(const hkAabb16& other)
    {
        hkIntVector v;
        v.load<4>((const hkUint32*)&other);
        v.store<4>((hkUint32*)this);
    }

    __forceinline hkBool32 isValid() const
    {
        return m_max[0] > m_min[0] && m_max[1] > m_min[1] && m_max[2] > m_min[2];
    }

    __forceinline hkBool32 isEqual(const hkAabb16& other) const
    {
        hkUint16 diff = hkUint16((other.m_min[0] - m_min[0]) | (other.m_min[1] - m_min[1]) | (other.m_min[2] - m_min[2]) |
                                 (m_max[0] - other.m_max[0]) | (m_max[1] - other.m_max[1]) | (m_max[2] - other.m_max[2]));
        return !diff;
    }

    __forceinline hkBool32 contains(const hkAabb16& other) const
    {
        hkUint32 diff = hkUint16(other.m_min[0] - m_min[0]) | hkUint16(other.m_min[1] - m_min[1]) | hkUint16(other.m_min[2] - m_min[2]) |
                        hkUint16(m_max[0] - other.m_max[0]) | hkUint16(m_max[1] - other.m_max[1]) | hkUint16(m_max[2] - other.m_max[2]);
        return ~diff & 0x8000;
    }
};

// src: PC_PDB_2019
class hkIntSpaceUtil
{
public:
    __forceinline void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
    {
        hkVector4f mi;
        mi.setAdd(m_bitOffsetLow, aabbF.m_min);
        hkVector4f ma;
        ma.setAdd(m_bitOffsetHigh, aabbF.m_max);
        mi.mul(m_bitScale);
        ma.mul(m_bitScale);

        hkVector4f zero;
        zero.setZero();
        static const __declspec(align(16)) hkFloat32 maxValF[4] = { 32767.0f, 32767.0f, 32767.0f, 32767.0f };
        hkVector4f maxVal;
        maxVal.load<4>(maxValF);
        mi.setMax(zero, mi);
        ma.setMax(zero, ma);
        mi.setMin(maxVal, mi);
        ma.setMin(maxVal, ma);

        hkIntVector imi;
        imi.setConvertF32toS32(mi);
        hkIntVector ima;
        ima.setConvertF32toS32(ma);
        hkIntVector result;
        result.setConvertU32ToU16(imi, ima);
        result.store<4>((hkUint32*)&aabbOut);
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

// src: PC_PDB_2019
class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
};

// src: PC_PDB_2019
enum hknpCollisionFlagsEnum
{
    HKNP_COLLISION_FLAG_DIRTY_AABB = 0x1000
};

// src: PC_PDB_2019
class hknpBody
{
public:
    hkTransformf m_transform;
    hkFlags<hknpCollisionFlagsEnum, unsigned int> m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;

    __forceinline const hkAabb16& getAabb() const { return m_aabb; }
    __forceinline void setAabb(const hkAabb16& aabb) { m_aabb = aabb; }
    __forceinline void markAabbDirty() { m_flags.orWith(HKNP_COLLISION_FLAG_DIRTY_AABB); }
};

// src: PC_PDB_2019
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019
class hknpBodyQuality
{
public:
    enum FlagsEnum
    {
        FLAG_0x80 = 0x80,
        FLAG_0x20000 = 0x20000
    };

    int m_priority;
    hkFlags<FlagsEnum, unsigned int> m_supportedFlags;
    hkFlags<FlagsEnum, unsigned int> m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};

// src: PC_PDB_2019
struct hknpBodyCommand
{
    __forceinline hknpBodyCommand(hknpBodyId bodyId, hkUint16 secondaryType)
    {
        m_sizePaddedTo16 = 16;
        m_filterBits = 0;
        m_primaryType = 3;
        m_secondaryType = secondaryType;
        m_bodyId = bodyId;
    }

    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
    hkUint16 m_padding;
    hknpBodyId m_bodyId;
};

// src: PC_PDB_2019
class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    virtual void exec(const hknpBodyCommand& command);
};

// src: PC_PDB_2019
struct __declspec(align(16)) hknpInplaceTriangleShape
{
    hkUint8 m_storage[240];
};

// src: PC_PDB_2019
class hknpSimulationThreadContext
{
public:
    __forceinline void execCommand(const hknpBodyCommand& command) const { m_commandWriter->exec(command); }

    hkPadSpu<hknpWorld*> m_world;
    hkPadSpu<const hknpBodyQuality*> m_qualities;
    hkPadSpu<hkUint32> m_numQualities;
    hkPadSpu<const hknpMaterial*> m_materials;
    hkPadSpu<hkUint32> m_numMaterials;
    hkPadSpu<const hknpMotionProperties*> m_motionProperties;
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    hkPadSpu<const hknpShapeTagCodec*> m_shapeTagCodec;
    int m_contactSolverType;
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    hkPadSpu<void*> m_triangleShapePrototypes[2];
    hkPadSpu<void*> m_deactivationData;
    hkPadSpu<void*> m_solverStepInfo;
    hkPadSpu<void*> m_deactivationStepInfo;
    hkPadSpu<void*> m_cellIdxToGlobalSolverId;
    hkPadSpu<void*> m_spaceSplitterData;
    hkPadSpu<bool> m_useHeapMemoryForJacobians;
    hkPadSpu<void*> m_tempAllocator;
    hkPadSpu<void*> m_heapAllocator;
    hkPadSpu<void*> m_jacobianAllocator;
    void* m_jacInjectors[3];
    hkUint8 m_commandBlockStream[256];
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
};

// src: PC_PDB_2019
class hknpMotionUtil
{
public:
    static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
                                   const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                   hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out,
                                   hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);

    static void calcFutureAabb(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion,
                               const hkSimdFloat32& deltaTime, hkAabb* futureAabbOut);

    static __forceinline void _sweepBodyAndCalcAabb(hknpBody* body, const hknpShape* shape,
                                                    const hknpMotion& motion, const hknpBodyQuality& quality,
                                                    const hkSimdFloat32& collisionTolerance,
                                                    const hknpSolverInfo& solverInfo,
                                                    const hkAabb& shapeAabb, hkAabb* sweptAabbOut)
    {
        hkVector4f linExpansion0;
        hkVector4f linExpansion1;
        hkSimdFloat32 anyDirectionExpansion;
        hkSimdFloat32 linearDirectionExpansion;
        // Q14: scoped outputs let futureAabb reuse the linExpansion stack slot
        {
            hkVector4f le0;
            hkVector4f le1;
            calcSweepExpansion(body, motion, collisionTolerance, solverInfo,
                               &le0, &le1, &anyDirectionExpansion, &linearDirectionExpansion);
            linExpansion0 = le0;
            linExpansion1 = le1;
        }
        ((anyDirectionExpansion + linearDirectionExpansion) * solverInfo.m_distanceToLinearTim)
            .storeSaturateUint16(&body->m_maxContactDistance);

        if (quality.m_requestedFlags.anyIsSet(hknpBodyQuality::FLAG_0x80))
        {
            hkSimdFloat32 halfLen = linExpansion0.length<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkVector4f halfLin;
            halfLin.setMul(linExpansion0, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            hkVector4f eMax;
            eMax.setAdd(halfLin, halfLen);
            hkVector4f eMin;
            eMin.setSub(halfLin, halfLen);
            eMax.setMax(eMax, linExpansion1);
            eMin.setMin(eMin, linExpansion1);
            eMax.setAdd(eMax, anyDirectionExpansion);
            eMin.setSub(eMin, anyDirectionExpansion);
            sweptAabbOut->m_max.setAdd(eMax, shapeAabb.m_max);
            sweptAabbOut->m_min.setAdd(eMin, shapeAabb.m_min);
        }
        else if (quality.m_requestedFlags.anyIsSet(hknpBodyQuality::FLAG_0x20000) &&
                 body->m_timAngle > 18)
        {
            hkSimdFloat32 lookAhead = hkSimdFloat32::fromFloat(body->m_transform.getTranslation()(3));
            hkSimdFloat32 halfTolerance = collisionTolerance;
            halfTolerance.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            lookAhead.setMax(lookAhead, halfTolerance);

            hkAabb futureAabb;
            calcFutureAabb(*body, shape, motion, solverInfo.m_deltaTime, &futureAabb);
            sweptAabbOut->m_min.setMin(shapeAabb.m_min, futureAabb.m_min);
            sweptAabbOut->m_max.setMax(shapeAabb.m_max, futureAabb.m_max);
            sweptAabbOut->m_max.setAdd(sweptAabbOut->m_max, lookAhead);
            sweptAabbOut->m_min.setSub(sweptAabbOut->m_min, lookAhead);
            return;
        }

        sweptAabbOut->m_max.setZero();
        sweptAabbOut->m_min = sweptAabbOut->m_max;
        sweptAabbOut->m_max.setMax(sweptAabbOut->m_max, linExpansion0);
        sweptAabbOut->m_max.setMax(sweptAabbOut->m_max, linExpansion1);
        sweptAabbOut->m_min.setMin(sweptAabbOut->m_min, linExpansion0);
        sweptAabbOut->m_min.setMin(sweptAabbOut->m_min, linExpansion1);
        sweptAabbOut->m_max.setAdd(sweptAabbOut->m_max, anyDirectionExpansion);
        sweptAabbOut->m_min.setSub(sweptAabbOut->m_min, anyDirectionExpansion);
        sweptAabbOut->m_min.add(shapeAabb.m_min);
        sweptAabbOut->m_max.add(shapeAabb.m_max);
    }
};

static const __declspec(align(16)) hkFloat32 hknpMotionUtil_piTo512[4] = { 162.33804321289062f, 162.33804321289062f, 162.33804321289062f, 162.33804321289062f };
static const __declspec(align(16)) hkFloat32 hknpMotionUtil_nearlyOne[4] = { 0.999f, 0.999f, 0.999f, 0.999f };
static const __declspec(align(16)) hkFloat32 hknpMotionUtil_max255[4] = { 255.0f, 255.0f, 255.0f, 255.0f };

namespace hknpInternalMotionUtilFunctions
{
    template <int NUM_BODIES>
    static __forceinline void calcMxAngDeltaU8(const hknpSolverInfo& solverInfo,
                                               const hkMxVectorf<NUM_BODIES>& deltaAngle,
                                               const hknpBody** bodies,
                                               hkIntVector* timAnglesOut,
                                               hkVector4f* angDistOut)
    {
        hkVector4f radii;
        radii.setZero();
        radii.load<1>(&bodies[0]->m_radiusOfComCenteredBoundingSphere);

        hkMxRealf<NUM_BODIES> angLenSqMx;
        deltaAngle.template lengthSquared<3>(angLenSqMx);

        hkVector4f angLenSq;
        angLenSq.setZero();
        angLenSqMx.storePacked(angLenSq);
        angLenSq.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());

        hkVector4f angLen;
        angLen.setSqrtInverse(angLenSq);
        angLen.mul(angLenSq);

        angDistOut->setMul(angLen, radii);

        hkVector4f timAngleF;
        timAngleF.setMul(angLen, *(const hkVector4f*)hknpMotionUtil_piTo512);
        timAngleF.add(*(const hkVector4f*)hknpMotionUtil_nearlyOne);
        timAngleF.setMin(timAngleF, *(const hkVector4f*)hknpMotionUtil_max255);
        timAnglesOut->setConvertF32toU32(timAngleF);
    }
}

// src: PC_PDB_2019
class hknpInternalMotionUtilFunctions2
{
public:
    template <int NUM_BODIES>
    static __forceinline void updateBodyTransforms(const hknpSolverInfo* __restrict solverInfo,
                                                   hknpBody* __restrict const bodies[NUM_BODIES],
                                                   const hknpShape* __restrict const shapes[NUM_BODIES],
                                                   const hknpMotion* __restrict const motions[NUM_BODIES],
                                                   const hkMxVectorf<NUM_BODIES>& linVel,
                                                   const hkMxVectorf<NUM_BODIES>& angVel)
    {
        hkMxSinglef<NUM_BODIES> dt;
        dt.setSimdReal(solverInfo->m_deltaTime);

        hkMxVectorf<NUM_BODIES> deltaAngle;
        deltaAngle.setMul(angVel, dt);

        hkIntVector timAnglesV;
        hkVector4f angDist;
        hknpInternalMotionUtilFunctions::calcMxAngDeltaU8<NUM_BODIES>(*solverInfo, deltaAngle, (const hknpBody**)bodies, &timAnglesV, &angDist);
        __declspec(align(16)) hkUint32 timAngles[4];
        timAnglesV.store<4>(timAngles);

        hkMxRealf<NUM_BODIES> linVelSqMx;
        linVel.template lengthSquared<3>(linVelSqMx);
        hkVector4f linLenSq;
        linLenSq.setZero();
        linVelSqMx.storePacked(linLenSq);
        linLenSq.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());

        hkVector4f linLen;
        linLen.setSqrtInverse(linLenSq);
        linLen.mul(linLenSq);

        hkVector4f dist;
        dist.setMul(linLen, solverInfo->m_deltaTime);
        dist.add(angDist);
        dist.mul(solverInfo->m_distanceToLinearTim);
        dist.add(*(const hkVector4f*)hknpMotionUtil_nearlyOne);
        hkIntVector distI;
        distI.setConvertF32toS32(dist);
        hkIntVector zero;
        zero.setZero();
        distI.setMaxS32(zero, distI);
        hkIntVector maxLinearTim = hkIntVector::getConstant<HK_QUADINT_FFFF>();
        distI.setMinS32(maxLinearTim, distI);
        __declspec(align(16)) hkUint32 linearTims[4];
        distI.store<4>(linearTims);

        hkSimdFloat32 comX = bodies[0]->m_transform.getColumn<0>().getW();
        const hkUint32 comOff = offsetof(hknpMotion, m_centerOfMassAndMassFactor);
        hkMxVectorf<NUM_BODIES> coms;
        coms.template gatherWithOffset<comOff>((const void**)motions);
        const hkUint32 orientOff = offsetof(hknpMotion, m_orientation);
        hkMxQuaternionf<NUM_BODIES> motionOrientations;
        motionOrientations.template gatherWithOffset<orientOff>((const void**)motions);
        const hkUint32 mtbOff = offsetof(hknpBody, m_motionToBodyRotation);
        hkMxQuaternionf<NUM_BODIES> motionToBody;
        hkMxVectorUtil::gatherUnpackPackedUnitVectorWithOffset<NUM_BODIES, mtbOff>((const void**)bodies, motionToBody);
        motionToBody.template normalize<4, HK_ACC_FULL, HK_SQRT_SET_ZERO>();

        hkMxQuaternionf<NUM_BODIES> bodyOrientations;
        bodyOrientations.setMulInverseQ(motionOrientations, motionToBody);

        hkSimdFloat32 comY = bodies[0]->m_transform.getColumn<1>().getW();
        hkSimdFloat32 comZ = bodies[0]->m_transform.getColumn<2>().getW();
        hkMxVectorf<NUM_BODIES> comLocal;
        hkVector4f cl;
        cl.set(comX, comY, comZ, comZ);
        comLocal.template setVector<0>(cl);

        hkTransformf newTransforms[NUM_BODIES];
        bodyOrientations.template convertAndScatter<sizeof(hkTransformf)>(&newTransforms[0].getRotation());

        hkMxVectorf<NUM_BODIES> rotatedCom;
        hkMxVectorUtil::rotateDirection(newTransforms, comLocal, rotatedCom);
        hkMxVectorf<NUM_BODIES> translations;
        translations.setSub(coms, rotatedCom);

        if (shapes[0])
        {
            hknpBody* b = bodies[0];
            hkVector4f c0;
            c0.setXYZ_W(newTransforms[0].getColumn<0>(), b->m_transform.getColumn<0>());
            hkVector4f c1;
            c1.setXYZ_W(newTransforms[0].getColumn<1>(), b->m_transform.getColumn<1>());
            hkVector4f c2;
            c2.setXYZ_W(newTransforms[0].getColumn<2>(), b->m_transform.getColumn<2>());
            hkVector4f c3;
            c3.setXYZ_W(translations.template getVector<0>(), b->m_transform.getColumn<3>());
            b->m_transform.getRotation().setCols(c0, c1, c2);
            b->m_transform.setTranslation(c3);
            b->m_timAngle = hkUint8(timAngles[0]);
            b->m_maxTimDistance = hkUint16(linearTims[0]);
        }
    }
};

// src: PC_PDB_2019
class hknpInternalMotionUtil
{
public:
    template <unsigned int NUM_BODIES>
    static void _updateBodies(const hknpSimulationThreadContext* tl, const int* bodyIndices,
                              hknpBody* __restrict* const bodies,
                              const hknpShape* __restrict* const shapes,
                              const hknpMotion* __restrict* const motions,
                              const hknpBodyQuality* __restrict* const qualities,
                              const hknpSolverInfo& solverInfo, const hkIntSpaceUtil& intSpaceUtil);
};

// src: PC_PDB_2019 0x141752fb0
template <>
void hknpInternalMotionUtil::_updateBodies<1>(const hknpSimulationThreadContext* tl, const int* bodyIndices,
                                              hknpBody* __restrict* const bodies,
                                              const hknpShape* __restrict* const shapes,
                                              const hknpMotion* __restrict* const motions,
                                              const hknpBodyQuality* __restrict* const qualities,
                                              const hknpSolverInfo& solverInfo, const hkIntSpaceUtil& intSpaceUtil)
{
    hkMxVectorf<1> linVel;
    const hkUint32 prevLinOff = offsetof(hknpMotion, m_previousStepLinearVelocity);
    linVel.gatherWithOffset<prevLinOff>((const void**)motions);
    hkMxVectorf<1> angVel;
    const hkUint32 prevAngOff = offsetof(hknpMotion, m_previousStepAngularVelocity);
    angVel.gatherWithOffset<prevAngOff>((const void**)motions);

    hknpInternalMotionUtilFunctions2::updateBodyTransforms<1>(&solverInfo, bodies, shapes, motions, linVel, angVel);

    hkAabb shapeAabbs[1];
    for (int i = 0; i < 1; ++i)
    {
        const hknpShape* shape = shapes[i];
        if (shape)
        {
            shape->calcAabb(bodies[i]->m_transform, shapeAabbs[i]);
            hkAabb newAabb;
            hknpMotionUtil::_sweepBodyAndCalcAabb(bodies[i], shape, *motions[i], *qualities[i],
                                                  solverInfo.m_collisionTolerance, solverInfo,
                                                  shapeAabbs[i], &newAabb);
            hknpBody* b = bodies[i];
            hkAabb16 newAabb16;
            intSpaceUtil.convertAabb(newAabb, newAabb16);
            if (!newAabb16.isValid() && tl)
            {
                tl->execCommand(hknpBodyCommand(b->m_id, 0xc));
            }
            if (!b->getAabb().isEqual(newAabb16))
            {
                hkAabb16 shapeAabb16;
                intSpaceUtil.convertAabb(shapeAabbs[i], shapeAabb16);
                if (!b->getAabb().contains(shapeAabb16) && tl)
                {
                    tl->execCommand(hknpBodyCommand(b->m_id, 0xe));
                }
                b->markAabbDirty();
                b->setAabb(newAabb16);
            }
        }
    }
}
}   // namespace f4m_141752fb0

// @f4 0x141754130
// hkArrayBase<hknpSolverSumVelocity>::_setSize   hkarray.inl:310
namespace f4m_141754140 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x141754140 (void hkArrayBase<class hknpSolverSumVelocity>::_setSize(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hknpSolverSumVelocity
{
    uint8_t unknown000[0x20];
};

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    
        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

template void hkArrayBase<hknpSolverSumVelocity>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141754140

// @f4 0x141754190
// hkArrayBase<hknpSolverVelocity>::_setSize   hkarray.inl:310
namespace f4m_1417541a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417541a0 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417541a0
template <>
void hkArrayBase<Elem_1417541a0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417541a0)));
    }
    m_size = n;
}
}   // namespace f4m_1417541a0

// @f4 0x1417548b0
// hknpSpaceSplitter::getCellIdx   hknpspacesplitter.inl:22
namespace f4m_1417548c0 {
// src: PC_PDB_2019 0x1417548c0
class hkVector4f;

// src: RTTI
class hknpSpaceSplitter
{
public:
    int getCellIdx(hkVector4f const& pos) const;

    char pad00[0x18];
    unsigned int m_type;
};

// src: PC_PDB_2019 0x1417779c0
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    void getCellIdxImpl(hkVector4f const& pos, int* res) const;  // src: PC_PDB_2019 0x1417779c0
};

// src: PC_PDB_2019 0x141777810
class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    void getCellIdxImpl(hkVector4f const& pos, int* res) const;  // src: PC_PDB_2019 0x141777810
};

// src: PC_PDB_2019 0x1417548c0
int hknpSpaceSplitter::getCellIdx(hkVector4f const& pos) const
{
    int res = 0;
    if (m_type == 0)
    {
        // A single cell: every position maps to cell zero.
        res = 0;
    }
    else if (m_type == 1)
    {
        static_cast<hknpDynamicSpaceSplitter const*>(this)->getCellIdxImpl(pos, &res);
    }
    else if (m_type == 2)
    {
        static_cast<hknpGridSpaceSplitter const*>(this)->getCellIdxImpl(pos, &res);
    }
    return res;
}
}   // namespace f4m_1417548c0

// @f4 0x141754bb0
// hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141754bc0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141754bc0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141754bc0 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141754bc0
template <>
void hkArray<Elem_141754bc0, Alloc_141754bc0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141754bc0::get(), this, newCap, static_cast<int>(sizeof(Elem_141754bc0)));
    }
    m_size = n;
}
}   // namespace f4m_141754bc0

// @f4 0x141754c10
// hkArray<hknpSolverVelocity,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141754c20 {
class hkMemoryAllocator;
struct hkResult { hkResult() {} int m_enum; };
struct hknpSolverVelocity { float v[8]; };

struct hkArrayUtil
{
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void reserve(int n)
	{
		const int capacity = getCapacity();
		if (capacity < n) {
			const int cap2 = 2 * capacity;
			const int newSize = (n < cap2) ? cap2 : n;
			hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
		}
	}
	void setSize(int size);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141754c20
template <>
void hkArray<hknpSolverVelocity, hkContainerHeapAllocator>::setSize(int size)
{
	reserve(size);
	m_size = size;
}
}   // namespace f4m_141754c20

// @f4 0x141754d40
// hknpMotionManager::updateCellIdx   hknpmotionmanager.inl:88
namespace f4m_141754d50 {
// Havok: moves a motion to another grid cell, re-registering it if it is active and marking its attached bodies.

typedef unsigned char hkUint8;
typedef unsigned int hkUint32;
typedef hkUint32 hkBool32;

// src: Havok (class name)
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
struct hknpBodyId {
    hknpBodyId() {}
    explicit hknpBodyId(hkUint32 serialAndIndex) : m_serialAndIndex(serialAndIndex) {}

    hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;  // src: Havok
};

// src: Havok (class name)
class hknpBody {
public:
    enum FlagsEnum {
        IS_ACTIVE = 1 << 3  // src: Havok
    };

    hkBool32 isActive() const { return m_flags & IS_ACTIVE; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    hkUint32 m_flags;  // src: Havok
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
    hknpBodyId m_nextAttachedBodyId;  // src: reasoned name
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

// src: Havok (class name)
class hknpBodyManager {
public:
    uint64_t unk00;
    uint64_t unk08;
    hkArray<hknpBody> m_bodies;  // src: reasoned name
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    hkArray<hkUint8> m_bodyCellIndices;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
struct hknpMotionId {
    hkUint32 m_serialAndIndex;  // src: Havok
};

// src: PC_PDB_2019 (class name)
class hknpMotion {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    hknpBodyId m_firstAttachedBodyId;  // src: reasoned name
    hkUint32 m_solverId;               // src: reasoned name
    uint64_t unk30;
    uint32_t unk38;
    uint16_t unk3C;
    hkUint8 m_cellIndex;  // src: reasoned name
    hkUint8 unk3F;
};

// src: PC_PDB_2019 (class name)
class hknpMotionManager {
public:
    // src: PC_PDB_2019 0x14175fd10
    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);
    // src: PC_PDB_2019 0x14175fd80
    void removeActiveMotion(hknpMotion& motion, hknpMotionId motionId);

    void updateCellIdx(hknpMotion& motion, hknpMotionId motionId, hkUint8 newCellIndex);

    hknpBodyManager* m_bodyManager;  // src: reasoned name
};

// src: PC_PDB_2019 0x141754d50
void hknpMotionManager::updateCellIdx(hknpMotion& motion, hknpMotionId motionId, hkUint8 newCellIndex)
{
    if (newCellIndex != motion.m_cellIndex) {
        if (motion.m_solverId != 0 && motion.m_solverId != 0x7fffffff) {
            removeActiveMotion(motion, motionId);
            motion.m_cellIndex = newCellIndex;
            addActiveMotion(motion, motionId);
        } else {
            motion.m_cellIndex = newCellIndex;
        }

        hknpBodyManager* bodyManager = m_bodyManager;
        hknpBodyId firstBodyId = motion.m_firstAttachedBodyId;
        hknpBodyId bodyId = firstBodyId;
        do {
            hknpBody& body = bodyManager->m_bodies[bodyId.value()];
            if (body.isActive()) {
                bodyManager->m_bodyCellIndices[bodyId.value()] = newCellIndex;
            }
            body.m_flags |= 0x1000;
            bodyId = body.m_nextAttachedBodyId;
        } while (bodyId.value() != firstBodyId.value());
    }
}
}   // namespace f4m_141754d50
