#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include "hknpSolverInfo.h"
#include <new>

// @f4 0x141a71070
// hkMath::quadCos   hkssemathfuncs.inl:1415
namespace f4m_141a71080 {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __declspec(align(16)) float hkMath_hkSse_cosCoeff0[4];
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __declspec(align(16)) float hkMath_hkSse_floatHalf[4];
extern __m128 hkMath_hkSse_floatOne;
extern __declspec(align(16)) float hkMath_hkSse_sinCoeff0[4];
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 hkMath_quadCos(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, value);
    __m128i two = _mm_add_epi32(hkMath_hkSse_intOne, hkMath_hkSse_intOne);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    count = _mm_add_epi32(count, hkMath_hkSse_intOne);
    count = _mm_andnot_si128(hkMath_hkSse_intOne, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(hkMath_hkSse_DP2, countF);
    __m128 stepC = _mm_mul_ps(hkMath_hkSse_DP3, countF);
    __m128 stepA = _mm_mul_ps(hkMath_hkSse_DP1, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_cosCoeff0), square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff1);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff2);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_floatOne);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_sinCoeff0), square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff1);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff2);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_141a71080

// @f4 0x141a711a0
// hkMath::cos   hkssemathfuncs.inl:2124
namespace f4m_141a711b0 {
struct VectorConstant_141a711b0
{
    union
    {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};

extern const VectorConstant_141a711b0 hkMath_hkSse_signMask;  // sign mask (-0.0f)
extern const VectorConstant_141a711b0 hkMath_hkSse_fourOverPi;  // 4 / pi
extern const VectorConstant_141a711b0 hkMath_hkSse_DP1;  // -pi/4 extended-precision part 1
extern const VectorConstant_141a711b0 hkMath_hkSse_DP2;  // -pi/4 extended-precision part 2
extern const VectorConstant_141a711b0 hkMath_hkSse_DP3;  // -pi/4 extended-precision part 3
extern const VectorConstant_141a711b0 hkMath_hkSse_floatOne;  // 1.0f
extern const VectorConstant_141a711b0 hkMath_hkSse_floatHalf;  // 0.5f
extern const VectorConstant_141a711b0 hkMath_hkSse_cosCoeff0;  // cosine coefficient 0
extern const VectorConstant_141a711b0 hkMath_hkSse_cosCoeff1;  // cosine coefficient 1
extern const VectorConstant_141a711b0 hkMath_hkSse_cosCoeff2;  // cosine coefficient 2
extern const VectorConstant_141a711b0 hkMath_hkSse_sinCoeff0;  // sine coefficient 0
extern const VectorConstant_141a711b0 hkMath_hkSse_sinCoeff1;  // sine coefficient 1
extern const VectorConstant_141a711b0 hkMath_hkSse_sinCoeff2;  // sine coefficient 2
extern const __m128i hkMath_hkSse_intOne; // integer 1

// Cosine of a scalar (Cephes-style polynomial), returned in the low lane.
__m128 hkMath_cos(float angle)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, _mm_load_ss(&angle));
    __m128 y = _mm_mul_ps(hkMath_hkSse_fourOverPi, x);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i j = _mm_add_epi32(_mm_cvttps_epi32(y), one);
    j = _mm_andnot_si128(one, j);
    y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);

    __m128i polyMask = _mm_and_si128(j, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(j, four), 29);
    polyMask = _mm_cmpeq_epi32(polyMask, _mm_setzero_si128());

    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, y), x), _mm_mul_ps(hkMath_hkSse_DP2, y)),
                   _mm_mul_ps(hkMath_hkSse_DP3, y));

    __m128 z = _mm_mul_ps(x, x);
    __m128 halfZ = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    __m128 cosPoly = _mm_mul_ps(z, hkMath_hkSse_cosCoeff0);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff1);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff2);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_sub_ps(cosPoly, halfZ);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_floatOne);

    __m128 sinPoly = _mm_mul_ps(z, hkMath_hkSse_sinCoeff0);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff1);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff2);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_mul_ps(sinPoly, x);
    sinPoly = _mm_add_ps(sinPoly, x);

    __m128 mask = _mm_castsi128_ps(polyMask);
    __m128 result = _mm_or_ps(_mm_and_ps(sinPoly, mask), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_141a711b0

// @f4 0x141a712e0
// hknpCharacterRigidBodyCinfo::hknpCharacterRigidBodyCinfo   hknpcharacterrigidbody.cpp:76
namespace f4m_141a712f0 {
// src: PC_PDB_2019 0x141a712f0

class hknpCharacterRigidBodyCinfo : public hkReferencedObject {
public:
	virtual ~hknpCharacterRigidBodyCinfo();
	hknpCharacterRigidBodyCinfo();

	hkUint32 m_collisionFilterInfo;
	const void *m_shape;
	void *m_world;
	void *m_pad40;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFloat32 m_mass;
	hkFloat32 m_dynamicFriction;
	hkFloat32 m_staticFriction;
	hkFloat32 m_weldingTolerance;
	hkInt32 m_reservedBodyId;
	hkUint8 m_additionMode;
	hkUint8 m_additionFlags;
	hkUint8 m_pad102[10];
	hkVector4f m_up;
	hkFloat32 m_maxSlope;
	hkFloat32 m_maxForce;
	hkFloat32 m_maxSpeedForSimplexSolver;
	hkFloat32 m_supportDistance;
	hkFloat32 m_hardSupportDistance;
	hkUint8 m_pad148[12];
};

struct MassPairSetter {
	volatile unsigned long long* pMass;
	MassPairSetter(hknpCharacterRigidBodyCinfo& self) : pMass(reinterpret_cast<volatile unsigned long long*>(&self.m_mass)) {}
	void operator()() const { *pMass = 0x42960000ULL; }
};

hknpCharacterRigidBodyCinfo::hknpCharacterRigidBodyCinfo()
{
	m_up.set(0.0f, 1.0f, 0.0f, 0.0f);
	m_staticFriction = 0.0f;
	m_collisionFilterInfo = 0;
	{
		MassPairSetter setter(*this);
		setter();
	}
	m_maxForce = 1000.0f;
	m_weldingTolerance = 0.1f;
	m_maxSlope = 1.0471976f;
	m_maxSpeedForSimplexSolver = 10.0f;
	m_position.setZero();
	hkVector4f qIdentity = hkVector4f::getConstant<HK_QUADREAL_0001>();
	m_orientation.m_vec = qIdentity;
	m_shape = 0;
	m_world = 0;
	m_supportDistance = 0.1f;
	m_hardSupportDistance = 0.0f;
	m_reservedBodyId = 0x7fffffff;
	m_additionMode = 2;
	m_additionFlags = 0;
}
}   // namespace f4m_141a712f0

// @f4 0x141a71f80
// hknpCharacterRigidBody::setListener   hknpcharacterrigidbody.cpp:340
namespace f4m_141a71f90 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hknpCharacterRigidBodyListener : public hkReferencedObject
{
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    void setListener(hknpCharacterRigidBodyListener* listener);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
};

// src: PC_PDB_2019 0x141a71f90
void hknpCharacterRigidBody::setListener(hknpCharacterRigidBodyListener* listener)
{
    m_listener = listener;
}
}   // namespace f4m_141a71f90

// @f4 0x141a721e0
// hknpCharacterRigidBody::setLinearVelocity   hknpcharacterrigidbody.cpp:741
namespace f4m_141a721f0 {
class hknpShape;
class hkBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpActionManager;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpConstraintAtomSolver;
class hknpContactConstraintSolver;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSpaceSplitter;

struct hknpBodyIdBaseDiscriminant;

struct hknpMotionIdBaseDiscriminant;

struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
};

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;                       // bit 0/1: static/dynamic (body in use), bit 3: active (guess)
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint64 uiAabb50;                      // hkAabb16 m_aabb (16 bytes), not used here
    hkUint64 uiAabb58;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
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

    hkBool32 isAddedToWorld() const { return m_broadPhaseId != 0xffffffff; }
};

class hknpBodyManager
{
public:
    class hknpWorld* m_world;
    void* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    // other body manager members, not used here
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8;
    uint64_t uiUnknownB0, uiUnknownB8, uiUnknownC0;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // holds read access for one scope (name is a guess)
    struct ReadScope
    {
        hknpThreadSafetyCheck& m_check;
        ReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadScope() { m_check.releaseReadAccess(); }
    };
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    // inertia, cage and solver fields, not used here
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;           // local space
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    void _getAngularVelocity(hkVector4f& angularVelocityOut) const
    {
        angularVelocityOut._setRotatedDir(m_orientation, m_angularVelocity);
    }
};

class hknpMotionManager
{
public:
    uint64_t uiUnknown0;                    // meaning unknown
    hkArray<hknpMotion, hkContainerHeapAllocator> motionStore;     // motion storage (name is a guess)
    // other motion manager members, not used here
    uint64_t uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40;
};

class hknpWorld : public hkReferencedObject
{
public:
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
    void activateBody(hknpBodyId bodyId);

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope readScope(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ReadScope readScope(m_threadSafetyCheck);
        return m_motionManager.motionStore[motionId.value()];
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    // hknpConstraintManager m_constraintManager, not used here
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    // hkIntSpaceUtil m_intSpaceUtil, not used here
    uint64_t uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8;
    uint64_t uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    // padding
    hkUint8 uiUnknown209;
    hkUint8 uiUnknown20A;
    hkUint8 uiUnknown20B;
    hkUint32 uiUnknown20C;
    // hkBlockStream<char> m_lastFrameContactData, not used here
    uint64_t uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238;
    uint64_t uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268;
    uint64_t uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298;
    uint64_t uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    uint64_t uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8;
    uint64_t uiUnknown300, uiUnknown308;
    hkUint32 uiUnknown310;                  // m_contactSolverType (enum)
    hkUint32 uiUnknown314;                  // padding
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    // padding or unknown
    uint64_t uiUnknown328;
    // hknpSolverInfo m_solverInfo, not used here
    uint64_t uiUnknown330, uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358;
    uint64_t uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380, uiUnknown388;
    uint64_t uiUnknown390, uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8;
    uint64_t uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0, uiUnknown3E8;
    uint64_t uiUnknown3F0, uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418;
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440, uiUnknown448;
    uint64_t uiUnknown450, uiUnknown458, uiUnknown460, uiUnknown468;
    hkBool m_enableSolverDynamicScheduling;
    // padding
    hkUint8 uiUnknown471;
    hkUint8 uiUnknown472;
    hkUint8 uiUnknown473;
    hkUint32 uiUnknown474;
    // hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities, not used here
    uint64_t uiUnknown478, uiUnknown480;
    // hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities, not used here
    uint64_t uiUnknown488, uiUnknown490;
    hkBool m_deactivationEnabled;
    // padding
    hkUint8 uiUnknown499;
    hkUint8 uiUnknown49A;
    hkUint8 uiUnknown49B;
    hkUint32 uiUnknown49C;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    // padding
    hkUint8 uiUnknown4A9;
    hkUint8 uiUnknown4AA;
    hkUint8 uiUnknown4AB;
    hkUint32 uiUnknown4AC;
    // hknpWorldSignals m_signals, not used here
    uint64_t uiUnknown4B0, uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8;
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508;
    uint64_t uiUnknown510, uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538;
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568;
    uint64_t uiUnknown570, uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    hkUint64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    // hkBitField m_dirtyMaterials, not used here
    uint64_t uiUnknown5E0, uiUnknown5E8, uiUnknown5F0;
    // hkBitField m_dirtyQualities, not used here
    uint64_t uiUnknown5F8, uiUnknown600, uiUnknown608;
    // hknpShapeManager m_shapeManager, not used here
    uint64_t uiUnknown610, uiUnknown618, uiUnknown620, uiUnknown628, uiUnknown630;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    // padding
    hkUint8 uiUnknown659;
    hkUint8 uiUnknown65A;
    hkUint8 uiUnknown65B;
    hkUint32 uiUnknown65C;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    hkUint32 uiUnknown670;                  // m_simulationStage (enum)
    hkUint32 uiUnknown674;                  // padding
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    hkUint8 uiUnknown688;                   // m_simulationType (enum)
    hkBool m_mergeEventsBeforeDispatch;
    hkUint8 uiUnknown68A;                   // m_leavingBroadPhaseBehavior (enum)
    // padding
    hkUint8 uiUnknown68B;
    hkUint32 uiUnknown68C;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    void setLinearVelocity(const hkVector4f& newVel, const hkSimdFloat32& timestep, hkBool forceActivate);
    void setLinearAccelerationToMassModifier(const hkVector4f& newAcc);

    hknpBodyId m_bodyId;
    const hknpShape* m_shape;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141a721f0
void hknpCharacterRigidBody::setLinearVelocity(const hkVector4f& newVel, const hkSimdFloat32& timestep, hkBool forceActivate)
{
    const hknpMotion& motion = m_world->getMotion(m_world->getBody(m_bodyId).m_motionId);

    if (!newVel.allEqual<3>(motion.m_linearVelocity, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        {
            hkVector4f currentAcc;
            currentAcc.setSub(newVel, motion.m_linearVelocity);
            currentAcc.mul(timestep.reciprocal());
            setLinearAccelerationToMassModifier(currentAcc);
        }
        {
            hkVector4f angVel;
            motion._getAngularVelocity(angVel);
            m_world->setBodyVelocity(m_bodyId, newVel, angVel);
        }
    }
    else if (forceActivate)
    {
        m_world->activateBody(m_bodyId);
    }
}
}   // namespace f4m_141a721f0

// @f4 0x141a724d0
// hknpCharacterRigidBody::setPosition   hknpcharacterrigidbody.cpp:778
namespace f4m_141a724e0 {
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* self);
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* self);
extern "C" void hknpWorld_setBodyTransform(void* self, uint32_t a, void* b, uint32_t c);

struct Cls_141a724e0 {
    uint8_t unk00[0x10];
    int32_t unk10;
    uint8_t unk14[0xc];
    void* unk20;
};

struct Sub_141a724e0 {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void hknpCharacterRigidBody_setPosition(Cls_141a724e0* self, void* src)
{
    Sub_141a724e0* sub = static_cast<Sub_141a724e0*>(self->unk20);
    int64_t idx = self->unk10;
    hknpThreadSafetyCheck_acquireReadAccess(reinterpret_cast<uint8_t*>(sub) + 0x690);
    uint8_t* base = static_cast<uint8_t*>(sub->unk20);
    uint8_t* elem = base + (idx + idx * 8) * 0x10;
    hknpThreadSafetyCheck_releaseReadAccess(reinterpret_cast<uint8_t*>(sub) + 0x690);
    uint8_t buf[0x40];
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(elem));
    _mm_store_ps(reinterpret_cast<float*>(buf), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(buf + 0x10), v1);
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(buf + 0x20), v2);
    __m128 v3 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(buf + 0x30), v3);
    __m128 v4 = _mm_load_ps(reinterpret_cast<const float*>(src));
    _mm_store_ps(reinterpret_cast<float*>(buf + 0x30), v4);
    hknpWorld_setBodyTransform(self->unk20, static_cast<uint32_t>(self->unk10), buf, 1);
}
}   // namespace f4m_141a724e0

// @f4 0x141a725b0
// hknpCharacterRigidBody::onPreCollideSignal   hknpcharacterrigidbody.cpp:736
namespace f4m_141a725c0 {
// Same code as 0x141f6acc0 (matched). Original name unknown.
struct Obj {
    char m_pad_0x0[0x70];
    int m_value;
};

void hknpCharacterRigidBody_onPreCollideSignal(Obj* self) { self->m_value = 0; }
}   // namespace f4m_141a725c0

// @f4 0x141a73fb0
// hknpCharacterRigidBody::`scalar deleting destructor'
namespace f4m_141a73fc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCharacterRigidBody_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a73fc0(hkObj* self, uint32_t flags) {
    hknpCharacterRigidBody_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a73fc0

// @f4 0x141a742c0
// hknpPaddedManifold<0>::init   hknpmanifold.inl:94
namespace f4m_141a742d0 {
extern "C" {
extern __declspec(align(16)) const __m128 DAT_143828470;
extern __declspec(align(16)) const __m128 DAT_143828480;
}

struct Vec4_141a742d0 { __m128 m_quad; };

struct hknpPaddedManifold0
{
    int m_numPoints;                           // 0x00
    float m_minimumDistance;                   // 0x04
    unsigned char pad08[8];                    // 0x08
    Vec4_141a742d0 m_normal;                       // 0x10
    unsigned char pad20[0x10];                 // 0x20
    float m_distances[4];                      // 0x30
    Vec4_141a742d0 m_positions[4];                 // 0x40
    Vec4_141a742d0 m_gskPosition;                  // 0x80
    unsigned char m_manifoldType;              // 0x90
    unsigned char pad91[1];                    // 0x91
    unsigned char m_isNewSurface;              // 0x92
    unsigned char m_isNewManifold;             // 0x93
    int m_numVerticesOfQuad;                   // 0x94
    const void* m_materialB;                   // 0x98
    unsigned int m_shapeKeyA;                  // 0xa0
    unsigned int m_shapeKeyB;                  // 0xa4
    void* m_collisionCache;                    // 0xa8
    void* m_collisionCacheInMainMemory;        // 0xb0
    unsigned char padB8[0x28];                 // 0xb8
    Vec4_141a742d0 m_invInertiaAndMassFactorA;     // 0xe0
    Vec4_141a742d0 m_invInertiaAndMassFactorB;     // 0xf0

    void init(const Vec4_141a742d0& normal, const Vec4_141a742d0& position, float distance);
};

// src: PC_PDB_2019 0x141a742d0
void hknpPaddedManifold0::init(const Vec4_141a742d0& normal, const Vec4_141a742d0& position, float distance)
{
    __m128 fill = DAT_143828470;
    __m128* current = reinterpret_cast<__m128*>(this);
    for (int index = 15; index >= 0; --index)
    {
        __m128* destination = current;
        ++current;
        *destination = fill;
    }

    int* numPoints = &m_numPoints;
    m_isNewSurface = 1;
    m_isNewManifold = 1;
    m_shapeKeyA = 0xFFFFFFFF;
    m_shapeKeyB = 0xFFFFFFFF;
    m_invInertiaAndMassFactorA.m_quad = DAT_143828480;
    m_invInertiaAndMassFactorB.m_quad = DAT_143828480;
    *numPoints = 1;

    m_distances[0] = distance;
    m_distances[1] = distance;
    m_distances[2] = distance;
    m_distances[3] = distance;
    m_minimumDistance = distance;

    __m128 positionQuad = position.m_quad;
    m_positions[0].m_quad = positionQuad;
    m_positions[1].m_quad = positionQuad;
    m_positions[2].m_quad = positionQuad;
    m_positions[3].m_quad = positionQuad;
    m_normal.m_quad = normal.m_quad;
}
}   // namespace f4m_141a742d0

// @f4 0x141a74350
// hknpPaddedManifold<0>::initCommon   hknpmanifold.inl:45
namespace f4m_141a74360 {
extern const __m128 DAT_143828470;
extern const __m128 DAT_143828480;

union Blk_141a74360 {
    __m128 slot[16];
    struct {
        uint8_t pad0[0x92];
        bool enabledA;
        bool enabledB;
        uint8_t pad1[0xc];
        uint64_t key;
        uint8_t pad2[0x38];
        __m128 colorA;
        __m128 colorB;
    };
};

extern "C" void hknpPaddedManifold_initCommon(Blk_141a74360* self)
{
    const __m128 zero = DAT_143828470;
    __m128* p = self->slot;
    for (int i = 15; i >= 0; --i)
        _mm_store_ps((float*)p++, zero);
    self->enabledA = true;
    self->enabledB = true;
    self->key = (uint64_t)-1;
    self->colorA = DAT_143828480;
    self->colorB = DAT_143828480;
}
}   // namespace f4m_141a74360

// @f4 0x141a743a0
// hknpManifoldProcessedEvent::involvesTriggerMaterial   hknpcollideevents.inl:39
namespace f4m_141a743b0 {
struct Record_141a743b0 {
    char unk00[0x24];
    unsigned int flags;  // 24
};

struct View_141a743b0 {
    char unk00[0x20];
    Record_141a743b0* record;  // 20
};

// src: reasoned; the record flag bit 21 (0x200000). Name unknown.
unsigned int hknpManifoldProcessedEvent_involvesTriggerMaterial(const View_141a743b0* view)
{
    return view->record->flags & 0x200000;
}
}   // namespace f4m_141a743b0
