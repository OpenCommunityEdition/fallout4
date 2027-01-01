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

