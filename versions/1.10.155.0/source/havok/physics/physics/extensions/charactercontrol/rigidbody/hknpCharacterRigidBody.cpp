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

// @f4 0x141a721b0
// hknpCharacterRigidBody::findSupportingContacts   hknpcharacterrigidbody.cpp:434
namespace f4m_141a721c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void hknpCharacterRigidBody_findSupportingContacts(Object*, void*, void*, void*);

void hknpCharacterRigidBody_findSupportingContacts_2(Object* apArg1, void* apArg2, void* apArg3)
{
    hknpCharacterRigidBody_findSupportingContacts(apArg1, apArg2, apArg3, &apArg1->m68);
}
}   // namespace f4m_141a721c0

// @f4 0x141a721c0
// hknpCharacterRigidBody::getGround   hknpcharacterrigidbody.cpp:626
namespace f4m_141a721d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void hknpCharacterRigidBody_getGround(Object*, void*, void*, void*);

void hknpCharacterRigidBody_getGround_2(Object* apArg1, void* apArg2, void* apArg3)
{
    hknpCharacterRigidBody_getGround(apArg1, apArg2, apArg3, &apArg1->m68);
}
}   // namespace f4m_141a721d0

// @f4 0x141a721d0
// hknpCharacterRigidBody::setLinearAccelerationToMassModifier   hknpcharacterrigidbody.cpp:790
namespace f4m_141a721e0 {
// An object holding a 16-byte vector at +0x50 (its earlier fields are not known here).
struct VectorHolder
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	__m128 m_vector;  // 50

	void hknpCharacterRigidBody_setLinearAccelerationToMassModifier(const __m128& a_vector);
};

// Sets the vector.
void VectorHolder::hknpCharacterRigidBody_setLinearAccelerationToMassModifier(const __m128& a_vector)
{
	m_vector = a_vector;
}
}   // namespace f4m_141a721e0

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

// @f4 0x141a72880
// hknpCharacterRigidBody::onPostSolveSignal   hknpcharacterrigidbody.cpp:411
namespace f4m_141a72890 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141a72890;
struct Object2_141a72890;

struct Object_141a72890
{
    uint8_t pad0[0x28];
    Object2_141a72890* m28; // +0x28
};

struct Object2_141a72890
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
};


void hknpCharacterRigidBody_onPostSolveSignal(Object_141a72890* apArg1)
{
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf6(apArg1);
        return;
    }
}
}   // namespace f4m_141a72890

// @f4 0x141a728a0
// hknpCharacterRigidBody::onCollisionDetectedForwarder   hknpcharacterrigidbody.cpp:221
namespace f4m_141a728b0 {
// Same code as 0x1400d9800 (matched). Original name unknown.
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};

void hknpCharacterRigidBody_onCollisionDetectedForwarder(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_141a728b0

// @f4 0x141a73620
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::subscribe<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpEventHandlerInput const &,hknpEvent const &)>   hksignalslots.hxx:97
namespace f4m_141a73630 {
// hkSignal2_subscribe: subscribes a member function of a hknpCharacterRigidBody to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: RTTI (class name)
class __single_inheritance hknpCharacterRigidBody;

typedef hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> SignalType;
typedef void (hknpCharacterRigidBody::*SlotMethod)(const hknpEventHandlerInput&, const hknpEvent&);

template SignalType::Slot* SignalType::hkSignal2_subscribe<hknpCharacterRigidBody, SlotMethod>(hknpCharacterRigidBody* object, SlotMethod method, const char* name);
}   // namespace f4m_141a73630

// @f4 0x141a736b0
// hkSignal1<hknpWorld *>::subscribe<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *)>   hksignalslots.hxx:97
namespace f4m_141a736c0 {
// hkSignal1_subscribe: subscribes a member function of a hknpCharacterRigidBody to a Havok one-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the one-argument signal)
template <typename P0>
struct hkSignal1 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal1_subscribe(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;

// src: RTTI (class name)
class __single_inheritance hknpCharacterRigidBody;

typedef hkSignal1<hknpWorld*> SignalType;
typedef void (hknpCharacterRigidBody::*SlotMethod)(hknpWorld*);

template SignalType::Slot* SignalType::hkSignal1_subscribe<hknpCharacterRigidBody, SlotMethod>(hknpCharacterRigidBody* object, SlotMethod method, const char* name);
}   // namespace f4m_141a736c0

// @f4 0x141a73740
// hkSignal2<hknpWorld *,hknpStepInput const &>::subscribe<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpStepInput const &)>   hksignalslots.hxx:97
namespace f4m_141a73750 {
// hkSignal2_subscribe_2: subscribes a member function of a hknpCharacterRigidBody to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_2(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
struct hknpStepInput;

// src: RTTI (class name)
class __single_inheritance hknpCharacterRigidBody;

typedef hkSignal2<hknpWorld*, const hknpStepInput&> SignalType;
typedef void (hknpCharacterRigidBody::*SlotMethod)(hknpWorld*, const hknpStepInput&);

template SignalType::Slot* SignalType::hkSignal2_subscribe_2<hknpCharacterRigidBody, SlotMethod>(hknpCharacterRigidBody* object, SlotMethod method, const char* name);
}   // namespace f4m_141a73750

// @f4 0x141a737d0
// hkSignal2<hknpWorld *,hknpSolverData *>::subscribe<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpSolverData *)>   hksignalslots.hxx:97
namespace f4m_141a737e0 {
// hkSignal2_subscribe_3: subscribes a member function of a hknpCharacterRigidBody to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_3(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
class hknpSolverData;

// src: RTTI (class name)
class __single_inheritance hknpCharacterRigidBody;

typedef hkSignal2<hknpWorld*, hknpSolverData*> SignalType;
typedef void (hknpCharacterRigidBody::*SlotMethod)(hknpWorld*, hknpSolverData*);

template SignalType::Slot* SignalType::hkSignal2_subscribe_3<hknpCharacterRigidBody, SlotMethod>(hknpCharacterRigidBody* object, SlotMethod method, const char* name);
}   // namespace f4m_141a737e0

// @f4 0x141a73a30
// hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator>::~hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a73a40 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a73a40

// @f4 0x141a73aa0
// hkRefPtr<hknpCharacterRigidBodyListener>::~hkRefPtr<hknpCharacterRigidBodyListener>   hkrefptr.inl:61
namespace f4m_141a73ab0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141a73ab0

// @f4 0x141a73b10
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpEventHandlerInput const &,hknpEvent const &)>::operator new   hksignalslots.hxx:51
namespace f4m_141a73b20 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141a73b20

// @f4 0x141a73b40
// hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *)>::operator new   hksignalslots.hxx:51
namespace f4m_141a73b50 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal1_MemberSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141a73b50

// @f4 0x141a73b70
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpStepInput const &)>::operator new   hksignalslots.hxx:51
namespace f4m_141a73b80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_op_new_2()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141a73b80

// @f4 0x141a73ba0
// hkSignal2<hknpWorld *,hknpSolverData *>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpSolverData *)>::operator new   hksignalslots.hxx:51
namespace f4m_141a73bb0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_op_new_3()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141a73bb0

// @f4 0x141a73bd0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpEventHandlerInput const &,hknpEvent const &)>::operator delet   hksignalslots.hxx:51
namespace f4m_141a73be0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141a73be0

// @f4 0x141a73c10
// hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *)>::operator delete   hksignalslots.hxx:51
namespace f4m_141a73c20 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_MemberSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141a73c20

// @f4 0x141a73c50
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpStepInput const &)>::operator delete   hksignalslots.hxx:51
namespace f4m_141a73c60 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141a73c60

// @f4 0x141a73c90
// hkSignal2<hknpWorld *,hknpSolverData *>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpSolverData *)>::operator delete   hksignalslots.hxx:51
namespace f4m_141a73ca0 {
extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
}

// Stand-in for the thread-local block whose field 0x58 holds the allocator.
struct ThreadBlock {
    uint8_t pad[0x58];
};

// Stand-in allocator: the second virtual slot frees a block of a given size.
struct Allocator {
    virtual void Reserve();
    virtual void Commit();
    virtual void Release(void* block, uint32_t size);
};

struct ThreadState : ThreadBlock {
    Allocator* allocator;
};

// Release a thread-local block through the allocator installed for this thread.
void hkSignal2_MemberSlot_op_delete_3(void* block) {
    if (!block)
        return;

    ThreadState* state = (ThreadState*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    state->allocator->Release(block, 0x20);
}
}   // namespace f4m_141a73ca0

// @f4 0x141a73cd0
// hkSignal2<hknpWorld *,hknpSolverData *>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_141a73ce0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a73ce0

// @f4 0x141a73d10
// hknpCharacterRigidBody::operator delete   hknpcharacterrigidbody.h:90
namespace f4m_141a73d20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: Havok SDK naming (reasoned from the slot this code calls)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};

// The slot of the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The per-thread set of allocators.
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* heap;
};

// The header of a reference-counted Havok object: the vtable, then the size it was allocated with.
struct hkReferencedHeader {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// Frees an object's memory: with the size recorded in its header, or with `size` when none was recorded.
void hknpCharacterRigidBody_op_delete(hkReferencedHeader* object, size_t size)
{
    hkMemoryRouter::getInstance().heap->blockFree(
        object, static_cast<int>((object->memSize == 0xFFFF) ? size : object->memSize));
}
}   // namespace f4m_141a73d20

// @f4 0x141a73d70
// hkRefPtr<hknpCharacterRigidBodyListener>::operator=   hkrefptr.inl:109
namespace f4m_141a73d80 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141a73d80

// @f4 0x141a73e70
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpEventHandlerInput const &,hknpEvent const &)>::`scalar deleti
namespace f4m_141a73e80 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpCharacterRigidBody; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpCharacterRigidBody(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141a73e80

// @f4 0x141a73eb0
// hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *)>::`scalar deleting destructor'
namespace f4m_141a73ec0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal1_MemberSlot_scalar_deleting_destructor(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141a73ec0

// @f4 0x141a73ef0
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpStepInput const &)>::`scalar deleting destructor'
namespace f4m_141a73f00 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_destructor(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141a73f00

// @f4 0x141a73f30
// hkSignal2<hknpWorld *,hknpSolverData *>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpSolverData *)>::`scalar deleting destructor'
namespace f4m_141a73f40 {
// Deleting destructor of the hkSignal2 member slot that calls a hknpCharacterRigidBody handler: resets the object to
// hkSlot and returns its 32 bytes to the thread's Havok heap when asked to.  The derived class is a stand-in for the
// hkSignal2<...>::MemberSlot<...> specialisation.  src: RTTI (hkSlot)

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* a_memory, int32_t a_numBytes);
};

struct hkMemoryRouter
{
	uint64_t unk00;              // 00
	uint64_t unk08;              // 08
	uint64_t unk10;              // 10
	uint64_t unk18;              // 18
	uint64_t unk20;              // 20
	uint64_t unk28;              // 28
	uint64_t unk30;              // 30
	uint64_t unk38;              // 38
	uint64_t unk40;              // 40
	uint64_t unk48;              // 48
	uint64_t unk50;              // 50
	hkMemoryAllocator* heap;     // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router

class hkSlot  // src: RTTI
{
public:
	virtual ~hkSlot() {}

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
};

template <class Owner>
class hkMemberSlot : public hkSlot
{
public:
	hkMemberSlot() {}

	static void operator delete(void* a_memory, size_t a_size)
	{
		static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(a_memory, (int32_t)a_size);
	}
};

class hknpCharacterRigidBody;  // src: RTTI

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template hkMemberSlot<hknpCharacterRigidBody>::hkMemberSlot();
}   // namespace f4m_141a73f40

// @f4 0x141a73f70
// hkSignal2<hknpWorld *,hknpSolverData *>::Slot::`scalar deleting destructor'
namespace f4m_141a73f80 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpSolverDataSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpSolverDataSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141a73f80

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

// @f4 0x141a74010
// hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a74020 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a74020

// @f4 0x141a74070
// hkArrayBase<hkSurfaceConstraintInfo>::_expandOne   hkarray.inl:361
namespace f4m_141a74080 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141a74080

// @f4 0x141a740c0
// hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_pushBack   hkarray.inl:274
namespace f4m_141a740d0 {
// Havok's memory allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// A 64-byte item of four SIMD vectors (a 4x4 matrix or transform).
struct Matrix4_141a740d0 {
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
    __m128 m_col3;
};

// Havok's dynamic array base with the allocator passed in.
struct Matrix4Array_141a740d0 {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArrayBase_pushBack(hkMemoryAllocator& a_allocator, const Matrix4_141a740d0& a_item);

    Matrix4_141a740d0* m_data;  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// Appends a copy of a_item, growing the storage through the allocator first when the array is full.
void Matrix4Array_141a740d0::hkArrayBase_pushBack(hkMemoryAllocator& a_allocator, const Matrix4_141a740d0& a_item)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(&a_allocator, this, sizeof(Matrix4_141a740d0));
    new (m_data + m_size) Matrix4_141a740d0(a_item);
    m_size++;
}
}   // namespace f4m_141a740d0

// @f4 0x141a74130
// hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_reserve   hkarray.inl:76
namespace f4m_141a74140 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a74140

// @f4 0x141a74180
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpEventHandlerInput const &,hknpEvent const &)>::call   hksignalslots.hxx:58
namespace f4m_141a74190 {
struct Object_141a74190
{
    void hkSignal2_MemberSlot_call();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141a74190::hkSignal2_MemberSlot_call()
{
    callback(context);
}
}   // namespace f4m_141a74190

// @f4 0x141a74190
// hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *)>::call   hksignalslots.hxx:58
namespace f4m_141a741a0 {
struct Object_141a741a0
{
    void hkSignal1_MemberSlot_call();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141a741a0::hkSignal1_MemberSlot_call()
{
    callback(context);
}
}   // namespace f4m_141a741a0

// @f4 0x141a741a0
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpStepInput const &)>::call   hksignalslots.hxx:58
namespace f4m_141a741b0 {
struct Object_141a741b0
{
    void hkSignal2_MemberSlot_call_2();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141a741b0::hkSignal2_MemberSlot_call_2()
{
    callback(context);
}
}   // namespace f4m_141a741b0

// @f4 0x141a741b0
// hkSignal2<hknpWorld *,hknpSolverData *>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpSolverData *)>::call   hksignalslots.hxx:58
namespace f4m_141a741c0 {
struct Object_141a741c0
{
    void hkSignal2_MemberSlot_call_3();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141a741c0::hkSignal2_MemberSlot_call_3()
{
    callback(context);
}
}   // namespace f4m_141a741c0

// @f4 0x141a741c0
// hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::clear   hkarray.inl:90
namespace f4m_141a741d0 {
// hkArrayBase_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a741d0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear();
};

void Object_141a741d0::hkArrayBase_clear()
{
    value = 0;
}
}   // namespace f4m_141a741d0

// @f4 0x141a741d0
// hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a741e0 {
// src: reasoned name unknown; kept as the placeholder.

// Allocator interface whose fifth virtual releases a block of a given byte size.
struct Allocator141a741e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

// Array of 64-byte elements; the top bit of the capacity marks storage it does not own.
struct Array141a741e0 {
    void* data;
    uint32_t size;
    uint32_t capacity;

    void FreeBuffer() {
        if (!(capacity & 0x80000000)) {
            reinterpret_cast<Allocator141a741e0*>(hkContainerHeapAllocator_s_alloc)->Deallocate(data, (capacity & 0x3fffffff) * 64);
        }
        data = 0;
        capacity = 0x80000000;
    }

    void hkArray_clearAndDeallocate();
};

// Empties the array and releases its buffer when it owns one.
void Array141a741e0::hkArray_clearAndDeallocate()
{
    size = 0;
    FreeBuffer();
}
}   // namespace f4m_141a741e0

// @f4 0x141a74230
// hkArray<hkSurfaceConstraintInfo,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141a74240 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t d[8]; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_141a74240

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

// @f4 0x141a743b0
// hknpCharacterRigidBody::isActive   hknpcharacterrigidbody.inl:14
namespace f4m_141a743c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xc];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x478];
    Object4* m4a0; // +0x4a0
    uint8_t pad4a8[0x1e8];
    unsigned char m690; // +0x690
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x37];
    int m78; // +0x78
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object5
{
    uint8_t pad0[0x59];
    unsigned char m59; // +0x59
};

struct Object6
{
    unsigned char m0; // +0x0
};

void hknpThreadSafetyCheck_acquireReadAccess(void*, void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

void* hknpCharacterRigidBody_isActive(Object* apArg1, Object6* apArg2)
{
    Object2* value = apArg1->m20;
    __int64 value2 = (__int64)apArg1->m10;
    hknpThreadSafetyCheck_acquireReadAccess(&apArg1->m20->m690, apArg2);
    Object3* value3 = (Object3*)((uint8_t*)value->m20 + (value2 * 144));
    hknpThreadSafetyCheck_releaseReadAccess(&value->m690);
    if ((value3->m40 & 8) == 0)
    {
        Object5* sub = (Object5*)((void**)apArg1->m20->m4a0->m18)[(__int64)value3->m78];
        if (sub->m59 != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
        apArg2->m0 = 0;
    }
    else
    {
        apArg2->m0 = 1;
    }
    return apArg2;
}
}   // namespace f4m_141a743c0

// @f4 0x141a74460
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpEventHandlerInput const &,hknpEvent const &)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141a74470 {
int hkSignal2_MemberSlot_matchMethod(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a74470

// @f4 0x141a74480
// hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141a74490 {
int hkSignal1_MemberSlot_matchMethod(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a74490

// @f4 0x141a744a0
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpStepInput const &)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141a744b0 {
int hkSignal2_MemberSlot_matchMethod_2(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a744b0

// @f4 0x141a744c0
// hkSignal2<hknpWorld *,hknpSolverData *>::MemberSlot<hknpCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpSolverData *)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141a744d0 {
int hkSignal2_MemberSlot_matchMethod_3(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a744d0

// @f4 0x141a744e0
// hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a744f0 {
struct Matrix
{
    __m128 columns[4];
};

struct MatrixArray
{
    Matrix* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct HeapAllocator;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(HeapAllocator* allocator, MatrixArray* array, uint32_t elementSize);

void hkArray_pushBack(MatrixArray* array, const Matrix& value)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(Matrix));
    }
    new (array->entries + array->count) Matrix(value);
    ++array->count;
}
}   // namespace f4m_141a744f0

// @f4 0x141a74550
// hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141a74560 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a74560
