#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x1417a9110
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_1417a9120 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1417a9120

// @f4 0x1417a9130
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_1417a9140 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_1417a9140

// @f4 0x1417a9160
// hkMath::prefetch128   hkssemathfuncs.inl:639
namespace f4m_1417a9170 {
// src: PC_PDB_2019 0x1417a9170
// src: Havok Content Tools 2012.1.0

namespace hkMath
{
    // Non-temporal prefetch hint for the cache line holding the given address.
    void prefetch128(const void* p)
    {
        _mm_prefetch((const char*)p, _MM_HINT_NTA);
    }
}
}   // namespace f4m_1417a9170

// @f4 0x1417a9170
// hkMath::quadFabs   hkssemathfuncs.inl:691
namespace f4m_1417a9180 {
// src: PC_PDB_2019 0x1417a9180

__m128 hkMath_quadFabs(void* self)
{
    __m128i v = _mm_load_si128((const __m128i*)self);
    v = _mm_srli_epi32(_mm_slli_epi32(v, 1), 1);
    return _mm_castsi128_ps(v);
}
}   // namespace f4m_1417a9180

// @f4 0x1417a9190
// hkHalf8Util::unpackSecond   hkssehalf8futil.inl:65
namespace f4m_1417a91a0 {
// src: Havok (a 16-bit float)
class hkHalf16 {
public:
    uint16_t m_value;
};

// src: Havok (four floats in one SSE register)
class hkVector4f {
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (hkHalf8Util: packs eight halves into 16 bytes and back)
class hkHalf8Util {
public:
    static void unpackSecond(const hkHalf16* packedHalf8, hkVector4f& v1);
};

// The upper four halves as floats: each half moved into the top 16 bits of a float.
// src: PC_PDB_2019 0x1417a91a0
void hkHalf8Util::unpackSecond(const hkHalf16* packedHalf8, hkVector4f& v1) {
    __m128i r = _mm_unpackhi_epi16(_mm_setzero_si128(), *(const __m128i*)packedHalf8);
    v1.m_quad = _mm_castsi128_ps(r);
}
}   // namespace f4m_1417a91a0

// @f4 0x1417a91b0
// hkHalf8Util::unpackInterleaved   hkssehalf8futil.inl:139
namespace f4m_1417a91c0 {
class hkVector4f_141997c40 { public: __m128 m_quad; };
class hkIntVector_141997c40 { public: __m128i m_quad; };

// addr: 0x141997c40
// src: reasoned from instruction sequence matching
void hkHalf8Util_unpackInterleaved(const hkIntVector_141997c40& v, hkVector4f_141997c40& hi, hkVector4f_141997c40& lo) {
    __m128i t1 = _mm_srli_epi32(v.m_quad, 16);
    __m128i t0 = _mm_slli_epi32(v.m_quad, 16);
    t1 = _mm_slli_epi32(t1, 16);
    lo.m_quad = _mm_castsi128_ps(t0);
    hi.m_quad = _mm_castsi128_ps(t1);
}
}   // namespace f4m_1417a91c0

// @f4 0x1417a91e0
// hkHalf8Util::unpackFirstInterleaved   hkssehalf8futil.inl:129
namespace f4m_1417a91f0 {
void hkHalf8Util_unpackFirstInterleaved(const __m128i* src, __m128i* dst)
{
    __m128i value = _mm_load_si128(src);
    value = _mm_srli_epi32(value, 16);
    value = _mm_slli_epi32(value, 16);
    _mm_store_ps((float*)dst, _mm_castsi128_ps(value));
}
}   // namespace f4m_1417a91f0

// @f4 0x1417a9200
// hkHalf8Util::unpackSecondInterleaved   hkssehalf8futil.inl:134
namespace f4m_1417a9210 {
// src: PC_PDB_2019 0x1417a9210
// hkHalf8Util::unpackSecondInterleaved
// Moves the odd half-float lanes of an interleaved half vector into the low halves
// of the destination words.

namespace hkHalf8Util
{
    void unpackSecondInterleaved(__m128i const& packedHalf8, __m128& v1)
    {
        v1 = _mm_castsi128_ps(_mm_slli_epi32(packedHalf8, 16));
    }
}
}   // namespace f4m_1417a9210

// @f4 0x1417a9220
// hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateInverseDirectionH   hkmxvectorfutil.inl:1390
namespace f4m_1417a9230 {
// hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateInverseDirectionH
// Rotates the three directions of vIn by the inverse of the rotation part
// of the 4x3 matrix, storing the three results in vOut.
// src: PC_PDB_2019 0x1417a9230
void hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateInverseDirectionH(const hkMxVectorf<4>& mat, const hkMxVectorf<3>& vIn, hkMxVectorf<3>& vOut)
{
    hkVector4f m0, m1, m2;

    mat.getVector<0>(m0);
    mat.getVector<1>(m1);
    mat.getVector<2>(m2);
    {
        const hkQuadFloat32 tempLow = _mm_unpacklo_ps(m0.m_quad, m1.m_quad);
        const hkQuadFloat32 tempHigh = _mm_shuffle_ps(_mm_unpackhi_ps(m0.m_quad, m1.m_quad), m2.m_quad, 0xE4);
        m0.m_quad = _mm_movelh_ps(tempLow, m2.m_quad);
        m1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m0.m_quad, tempLow), m2.m_quad, 0xD4);
        m2.m_quad = tempHigh;
    }

    hkVector4f in0, in1, in2;
    {
        vIn.getVector<0>(in0);
        vIn.getVector<1>(in1);
        vIn.getVector<2>(in2);
    }

    hkVector4f xb, yb, zb;
    hkVector4f out;
    {
        xb.setBroadcast<0>(in0);
        yb.setBroadcast<1>(in0);
        zb.setBroadcast<2>(in0);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<0>(out);
    }
    {
        xb.setBroadcast<0>(in1);
        yb.setBroadcast<1>(in1);
        zb.setBroadcast<2>(in1);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<1>(out);
    }
    {
        xb.setBroadcast<0>(in2);
        yb.setBroadcast<1>(in2);
        zb.setBroadcast<2>(in2);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<2>(out);
    }
}
}   // namespace f4m_1417a9230

// @f4 0x1417a9350
// hknpMxContactSolver::stepJacobianBatch   hknpmxcontactsolver.cpp:35
namespace f4m_1417a9360 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hknpSimulationThreadContext;
struct hknpManifoldCollisionCache;
struct hknpCdBodyBase;
struct hknpManifold;
struct hknpContactJacobian;
struct hknpStreamContactJacobian;

struct hknpBodyId
{
	hkUint32 m_value;
};

class hkCommand
{
public:
	hkUint16 m_sizePaddedTo16;
	hkUint8 m_filterBits;
	hkUint8 m_primaryType;
	hkUint16 m_secondaryType;
};

class hkBlockStreamCommandWriter
{
public:
	virtual ~hkBlockStreamCommandWriter();
	virtual void beginWrite();
	virtual void endWrite();
	virtual void flush();
	virtual void exec(const hkCommand& command);
};

// Contact cache the solver reports the applied impulses into.
struct hknpManifoldCollisionCache
{
	hkUint8 m_pad0[0xb];
	hkUint8 m_propertiesOffsetDiv16;
	hkUint8 m_pad1[0x15 - 0xc];
	hkUint8 m_propertyKeysUsed;
	hkUint8 m_pad2[0x18 - 0x16];
	hkUint32 m_propertyOffsets;
	hkUint32 m_pad3;
	hkHalf m_frictionRhsMultiplier;

	__forceinline hkFloat32* getImpulsesApplied()
	{
		const int hasExtra = m_propertyKeysUsed & 1;
		const int propertySize = HK_NEXT_MULTIPLE_OF(16, (m_propertyOffsets & 0xf) * 4) * (1 - hasExtra);
		return reinterpret_cast<hkFloat32*>(reinterpret_cast<char*>(this) + (propertySize + (m_propertiesOffsetDiv16 + hasExtra * 4) * 16));
	}
};

namespace hknpContactJacobianTypes
{
	struct HeaderData
	{
		hkUint32 m_solverVelIdA;
		hkUint32 m_solverVelIdB;
		hknpBodyId m_bodyIdA;
		hknpBodyId m_bodyIdB;
		hkUint32 m_shapeKeyA;
		hkUint32 m_shapeKeyB;
		hkUint8 m_cellIndexA;
		hkUint8 m_cellIndexB;
		hkUint8 m_manifoldType;
		hkUint8 m_isLinkFlipped;
		hkUint8 m_numContactPoints;
		hkUint8 m_enableFriction;
		hkUint8 m_fractionOfClippedImpulseToApply;
		hkUint8 m_pad3;
		hkUint32 m_enabledModifiers;
		hkUint32 m_pad4;
		hknpManifoldCollisionCache* m_manifoldCache;
	};

	template <int MXLENGTH>
	struct ContactPointData
	{
		hkMxHalf8<MXLENGTH> m_angular;
		hkFloat32 m_effectiveMass[MXLENGTH];
		hkFloat32 m_rhs[MXLENGTH];
		hkFloat32 m_pad[2 * MXLENGTH];
	};
}

struct hknpContactFrictionJacobian
{
	hkFloat32 m_frictionEffMass[3];
	hkFloat32 m_frictionRadius;
	hkFloat32 m_frictionRhs[3];
	hkFloat32 m_maxFrictionImpulse;
	hkHalf m_deltaFrictionRhs[4];
	hkUint64 m_pad;
	hkHalf m_friction01Lin0[8];
	hkHalf m_friction0Ang01[8];
	hkHalf m_friction1Ang01[8];
	hkHalf m_frictionAngularAng01[8];
};

namespace hknpMxContactJacobianPacking
{
	// Unpacks the angular rows of four manifolds: every row holds one component of all of them.
	// Q14: INFERRED: only the four-manifold branch of unpackContactPointAngular calls it, and the row layout is an assumption. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
	__forceinline void unpack(const hkMxVectorf<3>& rows, hkVector4f* __restrict v0, hkVector4f* __restrict v1)
	{
		hkMatrix4f packed; rows.storeTransposed4(packed);
		hkHalf8Util::unpackInterleaved(packed.getColumn<0>(), &v0[0], &v1[0]);
		hkHalf8Util::unpackInterleaved(packed.getColumn<1>(), &v0[1], &v1[1]);
		hkHalf8Util::unpackInterleaved(packed.getColumn<2>(), &v0[2], &v1[2]);
		hkHalf8Util::unpackInterleaved(packed.getColumn<3>(), &v0[3], &v1[3]);
	}
}

template <int MXLENGTH>
struct hknpMxContactJacobianBase
{
	hknpContactJacobianTypes::HeaderData m_manifoldData[MXLENGTH];
	hkUint8 m_disableNegImpulseClip;
	hkUint8 m_useIncreasedIterations;
	hkUint8 m_maxNumContactPoints;
	hkUint8 m_executeLastIterationOnly;
	hkFloat32 m_maxImpulsePerStep[MXLENGTH];
	__declspec(align(16)) hkFloat32 m_massChangerData[MXLENGTH];
	hkVector4f m_linear0[MXLENGTH];
	hknpContactJacobianTypes::ContactPointData<MXLENGTH> m_contactPointData[4];
	hknpContactFrictionJacobian m_friction[MXLENGTH];

	__forceinline static int getSizeOfJacobian() { return sizeof(hknpMxContactJacobianBase<MXLENGTH>); }

	__forceinline void unpackContactPointAngular(int pointIndex, hkMxVectorf<MXLENGTH>& angA, hkMxVectorf<MXLENGTH>& angB) const
	{
		if (MXLENGTH == 1)
		{
			m_contactPointData[pointIndex].m_angular.unpack(angA, angB);
		}
		else
		{
			// Q14: INFERRED: the angular rows of four manifolds. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
			hknpMxContactJacobianPacking::unpack(reinterpret_cast<const hkMxVectorf<3>&>(m_contactPointData[pointIndex].m_angular), angA.m_vec.v, angB.m_vec.v);
		}
	}
};

struct hknpContactSolverTemp
{
	hkFloat32 m_impulseApplied[4];
};

// Velocity of one body as the solver keeps it: linear and angular in 6 floats, then the packed inverse inertia and mass.
class hknpSolverVelocity
{
public:
	hkFloat32 m_linearVelocity[3];
	hkFloat32 m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;

	__forceinline void getLinearVelocity(hkVector4f& v) const { v.load<4>(m_linearVelocity); }
	__forceinline void getAngularVelocity(hkVector4f& v) const { v.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity); v.zeroComponent(3); }
	__forceinline void getInvInertia(hkVector4f& v) const
	{
		hkHalf8Util::unpackSecond(*reinterpret_cast<const hkVector4f*>(&m_angularVelocity[1]), v);
	}
	__forceinline void setVelocity(hkVector4fParameter linVel, hkVector4fParameter angVel)
	{
		hkVector4f angYZX; angYZX.setPermutation<hkVectorPermutation::YZXX>(angVel);
		reinterpret_cast<hkVector4f*>(m_linearVelocity)->setXYZ_W(linVel, angYZX);
		angYZX.store<2>(&m_angularVelocity[1]);
	}
};

struct hknpSolverStep
{
	enum { FIRST_ITERATION = 1, LAST_ITERATION = 2 };

	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline hkBool32 isFirstIteration() const { return m_flags & FIRST_ITERATION; }
	__forceinline hkBool32 isLastIteration() const { return m_flags & LAST_ITERATION; }
};

template <int MXLENGTH>
struct SolverVelocityPointers
{
	const hknpMxContactJacobianBase<MXLENGTH>* m_jac;
	hkPadSpu<hknpSolverVelocity*> m_solverVel[2];
	hknpSolverVelocity* m_solverVelA[MXLENGTH];
	hknpSolverVelocity* m_solverVelB[MXLENGTH];
	hkUint32 m_isAnyDynamicB;

	__forceinline SolverVelocityPointers() : m_isAnyDynamicB(0) {}

	template <int I>
	__forceinline void exec()
	{
		const int isLinkFlipped = m_jac->m_manifoldData[I].m_isLinkFlipped;
		m_solverVelA[I] = m_solverVel[isLinkFlipped] + m_jac->m_manifoldData[I].m_solverVelIdA;
		m_solverVelB[I] = m_solverVel[1 - isLinkFlipped] + m_jac->m_manifoldData[I].m_solverVelIdB;
		m_isAnyDynamicB |= m_jac->m_manifoldData[I].m_solverVelIdB;
	}
};

struct hknpEventType
{
	enum Enum { MANIFOLD_STATUS = 1, CONTACT_IMPULSE = 3, CONTACT_IMPULSE_CLIPPED = 4 };
};

// Event of the physics engine: a command of the event dispatcher.
struct hknpEvent : public hkCommand
{
	__forceinline hknpEvent(hknpEventType::Enum type, int sizeInBytes)
	{
		m_filterBits = 0;
		m_primaryType = 3;
		m_secondaryType = hkUint16(type);
		m_sizePaddedTo16 = hkUint16(HK_NEXT_MULTIPLE_OF(16, sizeInBytes));
	}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
	hknpBodyId m_bodyIds[2];

	__forceinline hknpBinaryBodyEvent(hknpEventType::Enum type, int sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpEvent(type, sizeInBytes)
	{
		m_bodyIds[0] = bodyIdA;
		m_bodyIds[1] = bodyIdB;
	}
};

// Event of the contact solver about one manifold.
struct hknpContactSolverEvent : public hknpBinaryBodyEvent
{
	const void* m_contactJacobian;
	hkUint8 m_manifoldIndex;
	hkUint8 m_contactSolverType;

	hknpContactSolverEvent(hknpEventType::Enum type, int sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpBinaryBodyEvent(type, sizeInBytes, bodyIdA, bodyIdB)
	{
		m_contactJacobian = 0;
		m_manifoldIndex = 0;
		m_contactSolverType = 2;
	}
};

struct hknpInternalCommand
{
	enum Type { MOTION_WELD_TOI = 3 };
};

// Internal command sent when the solver clipped the impulse of a time-of-impact manifold.
struct hknpMotionWeldTOICommand : public hknpContactSolverEvent
{
	__forceinline hknpMotionWeldTOICommand(hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpContactSolverEvent(hknpEventType::Enum(hknpInternalCommand::MOTION_WELD_TOI), sizeof(hknpMotionWeldTOICommand), bodyIdA, bodyIdB)
	{
		m_primaryType = 2;
	}
};

class hknpModifier
{
public:
	struct ContactSolverCallbackInput
	{
		const void* m_jacobian;
		const void* m_jacobianPpu;
		hknpManifoldCollisionCache* m_manifoldCache;
		int m_manifoldIndex;
		hkBool32 m_wasClipped;
	};

	virtual ~hknpModifier();
	// only the table slots of the next four matter here: their parameters are left out
	virtual void getEnabledFunctions();
	virtual void manifoldCreatedCallback();
	virtual void manifoldProcessCallback();
	virtual void manifoldDestroyedCallback();
	virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
		const hknpManifoldCollisionCache* cache, const hknpManifold* manifold, hknpContactJacobian* jacobian, int manifoldIndex);
	virtual void postContactJacobianReused(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
		hknpManifoldCollisionCache* cache, hknpStreamContactJacobian* jacobian);
	virtual void postContactSolve(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, hkFloat32 frictionFactor);
	virtual void postContactImpulseClipped(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input, const hkFloat32& sumImpulsesUnclipped, const hkFloat32& sumImpulses);
};

class hknpModifierManager
{
public:
	enum FunctionType { FUNCTION_POST_CONTACT_SOLVE = 4, FUNCTION_POST_CONTACT_IMPULSE_CLIPPED = 5 };

	struct ModifierEntry
	{
		hkUint32 m_enablingFlags;
		hknpModifier* m_modifier;
	};
	struct ModifierEntries
	{
		hkUint32 m_allEnablingFlags;
		int m_numModifiers;
		ModifierEntry m_entries[8];
	};

	__forceinline hkBool32 isEnabled(FunctionType type, hkFlags<FunctionType, hkUint32> flags) const { return flags.anyIsSet(m_modifiersPerFunction[type].m_allEnablingFlags); }

	ModifierEntries m_modifiersPerFunction[6];
};

class hknpSimulationThreadContext
{
public:
	hkPadSpu<void*> m_world;
	hkPadSpu<const void*> m_qualities;
	hkPadSpu<hkUint32> m_numQualities;
	hkPadSpu<const void*> m_materials;
	hkPadSpu<hkUint32> m_numMaterials;
	hkPadSpu<const void*> m_motionProperties;
	hkPadSpu<hknpModifierManager*> m_modifierManager;
	hkUint8 m_pad[0x3a0 - 0x38];
	hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;

	__forceinline void execCommand(const hkCommand& command) const { m_commandWriter->exec(command); }
};

// Velocities, masses and accumulated impulses of the bodies of one Mx contact jacobian, which holds one or four manifolds.
// A contact value (rhs, impulse, activity) holds one number per manifold: manifold k uses component k, vector k and element k of temps.
template <int MXLENGTH, int DYNAMIC_B>
struct VelocitiesForContactPoints
{
	const hknpMxContactJacobianBase<MXLENGTH>* m_jac;
	// Q14: INFERRED: 8 bytes lie between m_jac and m_temps. This function never uses them; the name and the type of the member are not known.
	int m_jacobianId;
	hknpContactSolverTemp* m_temps;
	hkMxVectorf<MXLENGTH> m_linear0;
	hkMxVectorf<MXLENGTH> m_linVelA;
	hkMxVectorf<MXLENGTH> m_angVelA;
	hkMxVectorf<MXLENGTH> m_invInertiaA;
	hkMxVectorf<MXLENGTH> m_linVelB;
	hkMxVectorf<MXLENGTH> m_angVelB;
	hkMxVectorf<MXLENGTH> m_invInertiaB;
	hkSimdFloat32 m_sumImpulses;
	hkSimdFloat32 m_sumImpulsesUnclipped;

	enum { IS_DYNAMIC_B = DYNAMIC_B };

	__forceinline VelocitiesForContactPoints(const hknpMxContactJacobianBase<MXLENGTH>* jac, hknpContactSolverTemp* temps) : m_jac(jac), m_temps(temps) {}

	__forceinline void zeroSumImpulses()
	{
		m_sumImpulses.setZero();
		m_sumImpulsesUnclipped.setZero();
	}


	template <int CALC_MAX_DV, int USE_MASK>
	void calculateAndApplyNormalForces(int pointIndex, const hkVector4fComparison* __restrict mask, hkVector4f* __restrict maxDv);
};

namespace hknpContactSolverFunctions
{
	// Velocity change a contact point still needs along the normal.
	template <int MXLENGTH, int DYNAMIC_B>
	__forceinline void calcDv(const hkMxVectorf<MXLENGTH>& linear0, const hkMxVectorf<MXLENGTH>& angA, const hkMxVectorf<MXLENGTH>& angB,
		const hkMxVectorf<MXLENGTH>& linVelA, const hkMxVectorf<MXLENGTH>& linVelB, const hkMxVectorf<MXLENGTH>& angVelA, const hkMxVectorf<MXLENGTH>& angVelB,
		hkSimdFloat32Parameter rhs, hkSimdFloat32& dv)
	{
		hkMxVectorf<MXLENGTH> linVel;
		hkMxVectorf<MXLENGTH> relVel;
		if (DYNAMIC_B)
		{
			linVel.setSub(linVelA, linVelB);
			hkMxVectorf<MXLENGTH> relVelB; relVelB.setMul(angVelB, angB);
			relVel.setAddMul(relVelB, angVelA, angA);
		}
		else
		{
			linVel = linVelA;
			relVel.setMul(angVelA, angA);
		}
		relVel.addMul(linear0, linVel);
		hkVector4f dotsF4; relVel.horizontalAdd<3>(dotsF4);
		hkSimdFloat32 dots; dots.m_real = dotsF4.m_quad;
		dv = rhs - dots;
	}


	// Clips the impulse of a contact point against zero and against the largest impulse of the manifold.
	template <int MXLENGTH>
	__forceinline void clipImpulse(const hknpMxContactJacobianBase<MXLENGTH>* __restrict jac, hkSimdFloat32Parameter impulseApplied, hkSimdFloat32& impulse, hkSimdFloat32& sumImpulsesUnclipped)
	{
		hkVector4fComparison noClip; noClip.set((hkVector4ComparisonMask::Mask)((-(int)jac->m_disableNegImpulseClip) & 0xf));
		hkSimdFloat32 minImpulse; minImpulse = -impulseApplied;
		minImpulse.setSelect(noClip, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), minImpulse);
		impulse.setMax(minImpulse, impulse);
		sumImpulsesUnclipped.add(impulse);

		hkVector4f maxImpulseF4; maxImpulseF4.load<MXLENGTH, HK_IO_NATIVE_ALIGNED>(jac->m_maxImpulsePerStep);
		hkSimdFloat32 maxImpulse; maxImpulse = maxImpulseF4.getComponent<0>();
		// Q14: INFERRED: component k is the largest impulse of manifold k. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
		if (MXLENGTH > 1)
		{
			maxImpulse.m_real = maxImpulseF4.m_quad;
		}
		const hkVector4fComparison isClipped = maxImpulse.less(impulse);
		if (isClipped.anyIsSet())
		{
			hkSimdFloat32 fraction; fraction.setFromUint8(jac->m_manifoldData[0].m_fractionOfClippedImpulseToApply);
			// Q14: INFERRED: component k is the clip fraction of manifold k. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
			if (MXLENGTH > 1)
			{
				hkSimdFloat32 fraction1; fraction1.setFromUint8(jac->m_manifoldData[(MXLENGTH > 1) ? 1 : 0].m_fractionOfClippedImpulseToApply);
				hkSimdFloat32 fraction2; fraction2.setFromUint8(jac->m_manifoldData[(MXLENGTH > 2) ? 2 : 0].m_fractionOfClippedImpulseToApply);
				hkSimdFloat32 fraction3; fraction3.setFromUint8(jac->m_manifoldData[(MXLENGTH > 3) ? 3 : 0].m_fractionOfClippedImpulseToApply);
				hkVector4f fractions; fractions.set(fraction, fraction1, fraction2, fraction3);
				fraction.m_real = fractions.m_quad;
			}
			impulse.setSelect(isClipped, fraction * hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>() * maxImpulse, impulse);
		}
	}

	// Applies the impulse of a contact point to the velocities of both bodies.
	template <int MXLENGTH>
	__forceinline void applyImpulseAB(hkSimdFloat32Parameter impulse, const hkMxVectorf<MXLENGTH>& linear0, const hkMxVectorf<MXLENGTH>& angA, const hkMxVectorf<MXLENGTH>& angB,
		const hkMxVectorf<MXLENGTH>& invInertiaA, const hkMxVectorf<MXLENGTH>& invInertiaB,
		hkMxVectorf<MXLENGTH>& linVelA, hkMxVectorf<MXLENGTH>& linVelB, hkMxVectorf<MXLENGTH>& angVelA, hkMxVectorf<MXLENGTH>& angVelB)
	{
		hkMxVectorf<MXLENGTH> impulses; impulses.setAll(impulse);
		// Q14: INFERRED: vector k holds the impulse of manifold k in all components. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
		if (MXLENGTH > 1)
		{
			hkVector4f impulseF4; impulseF4.m_quad = impulse.m_real;
			impulses.m_vec.v[0].setBroadcast<0>(impulseF4);
			impulses.m_vec.v[(MXLENGTH > 1) ? 1 : 0].setBroadcast<1>(impulseF4);
			impulses.m_vec.v[(MXLENGTH > 2) ? 2 : 0].setBroadcast<2>(impulseF4);
			impulses.m_vec.v[(MXLENGTH > 3) ? 3 : 0].setBroadcast<3>(impulseF4);
		}
		hkMxVectorf<MXLENGTH> dAngA; dAngA.setMul(impulses, invInertiaA);
		hkMxVectorf<MXLENGTH> dAngB; dAngB.setMul(impulses, invInertiaB);
		hkMxVectorf<MXLENGTH> dLinA; dLinA.setScalarBroadcast<3>(dAngA);
		hkMxVectorf<MXLENGTH> dLinB; dLinB.setScalarBroadcast<3>(dAngB);
		dLinA.mul(linear0);
		dLinB.mul(linear0);
		dAngA.mul(angA);
		dAngB.mul(angB);
		linVelA.setAdd(linVelA, dLinA);
		linVelB.setSub(linVelB, dLinB);
		angVelA.setAdd(angVelA, dAngA);
		angVelB.setAdd(angVelB, dAngB);
	}

	// Applies the impulse of a contact point to body A only.
	template <int MXLENGTH>
	__forceinline void applyImpulseA(hkSimdFloat32Parameter impulse, const hkMxVectorf<MXLENGTH>& linear0, const hkMxVectorf<MXLENGTH>& angA,
		const hkMxVectorf<MXLENGTH>& invInertiaA, hkMxVectorf<MXLENGTH>& linVelA, hkMxVectorf<MXLENGTH>& angVelA)
	{
		hkMxVectorf<MXLENGTH> impulses; impulses.setAll(impulse);
		// Q14: INFERRED: vector k holds the impulse of manifold k in all components. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
		if (MXLENGTH > 1)
		{
			hkVector4f impulseF4; impulseF4.m_quad = impulse.m_real;
			impulses.m_vec.v[0].setBroadcast<0>(impulseF4);
			impulses.m_vec.v[(MXLENGTH > 1) ? 1 : 0].setBroadcast<1>(impulseF4);
			impulses.m_vec.v[(MXLENGTH > 2) ? 2 : 0].setBroadcast<2>(impulseF4);
			impulses.m_vec.v[(MXLENGTH > 3) ? 3 : 0].setBroadcast<3>(impulseF4);
		}
		hkMxVectorf<MXLENGTH> dAngA; dAngA.setMul(impulses, invInertiaA);
		hkMxVectorf<MXLENGTH> dLinA; dLinA.setScalarBroadcast<3>(dAngA);
		dLinA.mul(linear0);
		dAngA.mul(angA);
		linVelA.setAdd(linVelA, dLinA);
		angVelA.setAdd(angVelA, dAngA);
	}
}

template <int MXLENGTH, int DYNAMIC_B>
template <int CALC_MAX_DV, int USE_MASK>
__forceinline void VelocitiesForContactPoints<MXLENGTH, DYNAMIC_B>::calculateAndApplyNormalForces(int pointIndex, const hkVector4fComparison* __restrict mask, hkVector4f* __restrict maxDv)
{
	hkMxVectorf<MXLENGTH> angA, angB;
	m_jac->unpackContactPointAngular(pointIndex, angA, angB);
	hkSimdFloat32 rhs; rhs.load<1>(m_jac->m_contactPointData[pointIndex].m_rhs);
	// Q14: INFERRED: component k is the right hand side of manifold k. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
	if (MXLENGTH > 1)
	{
		hkVector4f rhsF4; rhsF4.load<MXLENGTH>(m_jac->m_contactPointData[pointIndex].m_rhs);
		rhs.m_real = rhsF4.m_quad;
	}
	hkSimdFloat32 dv;
	hknpContactSolverFunctions::calcDv<MXLENGTH, DYNAMIC_B>(m_linear0, angA, angB, m_linVelA, m_linVelB, m_angVelA, m_angVelB, rhs, dv);
	hkSimdFloat32 impulseApplied; impulseApplied.load<1>(&m_temps->m_impulseApplied[pointIndex]);
	// Q14: INFERRED: component k is the impulse applied so far of manifold k, from its own temps. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
	if (MXLENGTH > 1)
	{
		hkSimdFloat32 impulse1; impulse1.load<1>(&m_temps[1].m_impulseApplied[pointIndex]);
		hkSimdFloat32 impulse2; impulse2.load<1>(&m_temps[2].m_impulseApplied[pointIndex]);
		hkSimdFloat32 impulse3; impulse3.load<1>(&m_temps[3].m_impulseApplied[pointIndex]);
		hkVector4f impulses; impulses.set(impulseApplied, impulse1, impulse2, impulse3);
		impulseApplied = hkSimdFloat32::convert(impulses.m_quad);
	}
	hkSimdFloat32 activity; activity.setMax(dv, impulseApplied);
	// Q14: INFERRED: manifolds the mask leaves out count as not active. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
	if (USE_MASK && MXLENGTH > 1)
	{
		activity.zeroIfFalse(*mask);
	}
	hkBool32 isActive = activity.isGreaterZero();
	// Q14: INFERRED: the point is solved if it is active in any of the manifolds. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
	if (MXLENGTH > 1)
	{
		hkVector4f activityF4; activityF4.m_quad = activity.m_real;
		isActive = activityF4.greaterZero().anyIsSet();
	}
	if (isActive)
	{
		if (CALC_MAX_DV)
		{
			hkVector4f dvF4; dvF4.setAll(dv);
			maxDv->setMax(*maxDv, dvF4);
		}
		hkSimdFloat32 effMass; effMass.load<1>(m_jac->m_contactPointData[pointIndex].m_effectiveMass);
		// Q14: INFERRED: component k is the effective mass of manifold k. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
		if (MXLENGTH > 1)
		{
			hkVector4f effMassF4; effMassF4.load<MXLENGTH>(m_jac->m_contactPointData[pointIndex].m_effectiveMass);
			effMass.m_real = effMassF4.m_quad;
		}
		hkSimdFloat32 impulse; impulse.setMul(effMass, dv);
		hknpContactSolverFunctions::clipImpulse<MXLENGTH>(m_jac, impulseApplied, impulse, m_sumImpulsesUnclipped);
		m_sumImpulses.add(impulse);
		if (DYNAMIC_B)
		{
			hknpContactSolverFunctions::applyImpulseAB<MXLENGTH>(impulse, m_linear0, angA, angB, m_invInertiaA, m_invInertiaB, m_linVelA, m_linVelB, m_angVelA, m_angVelB);
		}
		else
		{
			hknpContactSolverFunctions::applyImpulseA<MXLENGTH>(impulse, m_linear0, angA, m_invInertiaA, m_linVelA, m_angVelA);
		}
		const hkSimdFloat32 newImpulse = impulse + impulseApplied;
		newImpulse.store<1>(&m_temps->m_impulseApplied[pointIndex]);
		// Q14: INFERRED: component k goes back to the temps of manifold k. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
		if (MXLENGTH > 1)
		{
			hkVector4f newImpulses; newImpulses.m_quad = newImpulse.m_real;
			newImpulses.getComponent<1>().store<1>(&m_temps[1].m_impulseApplied[pointIndex]);
			newImpulses.getComponent<2>().store<1>(&m_temps[2].m_impulseApplied[pointIndex]);
			newImpulses.getComponent<3>().store<1>(&m_temps[3].m_impulseApplied[pointIndex]);
		}
	}
}

// Calls exec<0> to exec<N - 1> of an operation, one per lane of an Mx element.
template <int N>
struct hkMxLoop
{
	template <typename Operation>
	static __forceinline void exec(Operation& operation)
	{
		hkMxLoop<N - 1>::exec(operation);
		operation.template exec<N - 1>();
	}
};

template <>
struct hkMxLoop<0>
{
	template <typename Operation>
	static __forceinline void exec(Operation& operation) {}
};

template <int MXLENGTH>
struct LoadVelocities
{
	hknpSolverVelocity* const* m_solverVel;
	hkMxVectorf<MXLENGTH>* m_linVel;
	hkMxVectorf<MXLENGTH>* m_angVel;
	hkMxVectorf<MXLENGTH>* m_invInertia;

	__forceinline LoadVelocities(hknpSolverVelocity* const* solverVel, hkMxVectorf<MXLENGTH>* linVel, hkMxVectorf<MXLENGTH>* angVel, hkMxVectorf<MXLENGTH>* invInertia)
		: m_solverVel(solverVel), m_linVel(linVel), m_angVel(angVel), m_invInertia(invInertia) {}

	template <int I>
	__forceinline void exec()
	{
		m_solverVel[I]->getLinearVelocity(m_linVel->m_vec.v[I]);
		m_solverVel[I]->getAngularVelocity(m_angVel->m_vec.v[I]);
		m_solverVel[I]->getInvInertia(m_invInertia->m_vec.v[I]);
	}
};

template <int MXLENGTH>
struct SaveVelocities
{
	hknpSolverVelocity* const* m_solverVel;
	const hkMxVectorf<MXLENGTH>* m_linVel;
	const hkMxVectorf<MXLENGTH>* m_angVel;

	__forceinline SaveVelocities(hknpSolverVelocity* const* solverVel, const hkMxVectorf<MXLENGTH>* linVel, const hkMxVectorf<MXLENGTH>* angVel)
		: m_solverVel(solverVel), m_linVel(linVel), m_angVel(angVel) {}

	template <int I>
	__forceinline void exec()
	{
		m_solverVel[I]->setVelocity(m_linVel->m_vec.v[I], m_angVel->m_vec.v[I]);
	}
};

template <int MXLENGTH>
__forceinline void getVelocities(hknpSolverVelocity* const* solverVel, hkMxVectorf<MXLENGTH>& linVel, hkMxVectorf<MXLENGTH>& angVel, hkMxVectorf<MXLENGTH>& invInertia)
{
	LoadVelocities<MXLENGTH> load(solverVel, &linVel, &angVel, &invInertia);
	hkMxLoop<MXLENGTH>::exec(load);
}

template <int MXLENGTH>
__forceinline void setVelocities(const hkMxVectorf<MXLENGTH>& linVel, const hkMxVectorf<MXLENGTH>& angVel, hknpSolverVelocity* const* solverVel)
{
	SaveVelocities<MXLENGTH> save(solverVel, &linVel, &angVel);
	hkMxLoop<MXLENGTH>::exec(save);
}

// Exports the solved impulses back into the contact caches.
template <int MXLENGTH>
struct ExportRhs
{
	const hknpMxContactJacobianBase<MXLENGTH>* m_jac;
	hknpContactSolverTemp* m_temps;
	hkVector4f m_frictionFactor;
	hkFloat32* m_impulsesOut[MXLENGTH];
	hkHalf* m_frictionOut[MXLENGTH];

	template <int I>
	__forceinline void exec()
	{
		if (m_jac->m_manifoldData[I].m_manifoldCache)
		{
			hkFloat32* __restrict impulsesOut = m_impulsesOut[I];
			hkVector4f factor; factor.setBroadcast<I>(m_frictionFactor);
			hkVector4f impulses; impulses.load<4>(m_temps[I].m_impulseApplied);
			impulses.store<4>(impulsesOut);
			factor.store<1, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(m_frictionOut[I]);
		}
	}
};

namespace hknpContactSolverFunctions
{
	// Error of the three friction rows (two linear, one angular): the right hand side minus the current velocity along each row.
	template <int I, typename VELOCITIES>
	__forceinline void calcFrictionImpulse3(const hknpContactFrictionJacobian* __restrict jac, const hknpSolverStep& solverStep, const VELOCITIES& vel, hkVector4f& dv)
	{
		hkVector4f ang0A, ang0B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &ang0A, &ang0B);
		hkVector4f ang1A, ang1B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &ang1A, &ang1B);
		hkVector4f ang2A, ang2B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &ang2A, &ang2B);

		hkVector4f d0; d0.setMul(ang0A, vel.m_angVelA.template getVector<I>());
		hkVector4f d1; d1.setMul(ang1A, vel.m_angVelA.template getVector<I>());
		hkVector4f d2; d2.setMul(ang2A, vel.m_angVelA.template getVector<I>());

		hkVector4f lin0, lin1; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0, &lin1);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			d0.addMul(ang0B, vel.m_angVelB.template getVector<I>());
			d1.addMul(ang1B, vel.m_angVelB.template getVector<I>());
			d2.addMul(ang2B, vel.m_angVelB.template getVector<I>());

			hkVector4f linVel; linVel.setSub(vel.m_linVelA.template getVector<I>(), vel.m_linVelB.template getVector<I>());
			d0.addMul(lin0, linVel);
			d1.addMul(lin1, linVel);
		}
		else
		{
			d0.addMul(lin0, vel.m_linVelA.template getVector<I>());
			d1.addMul(lin1, vel.m_linVelA.template getVector<I>());
		}

		// d0, d1, d2 hold the products of one row each: transpose them, then add the columns.
		{
			const hkQuadFloat32 tmp = _mm_unpacklo_ps(d0.m_quad, d1.m_quad);
			const hkQuadFloat32 columnTmp = _mm_shuffle_ps(_mm_unpackhi_ps(d0.m_quad, d1.m_quad), d2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
			d0.m_quad = _mm_movelh_ps(tmp, d2.m_quad);
			d1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(d0.m_quad, tmp), d2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
			d2.m_quad = columnTmp;
		}
		hkVector4f dots; dots.setAdd(d0, d1);
		dots.add(d2);

		hkVector4f rhs; rhs.load<4>(jac->m_frictionRhs);
		hkVector4f deltaRhs; deltaRhs.load<4>(jac->m_deltaFrictionRhs);
		rhs.addMul(solverStep.m_intregratePositionFactor, deltaRhs);
		dv.setSub(rhs, dots);
	}

	// Applies the three friction impulses (two linear, one angular) to the velocities of the bodies.
	// solverStep and temps are parameters of the original function; it does not use them.
	template <int I, typename VELOCITIES>
	__forceinline void applyFrictionImpulse3(const hknpContactFrictionJacobian* __restrict jac, const hknpSolverStep& solverStep, VELOCITIES& vel, const hkVector4f& impulse, hknpContactSolverTemp* temps)
	{
		hkVector4f invInertiaB, dLin0B, dAng0B, linVelB, angVelB, dLin1B, dAng1B, dAng2B;
		hkVector4f lin0, lin1; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0, &lin1);
		hkVector4f ang0A, ang0B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &ang0A, &ang0B);
		hkVector4f invInertiaA; vel.m_invInertiaA.template getVector<I>(invInertiaA);
		hkVector4f dAng0A; dAng0A.setMul(invInertiaA, ang0A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			vel.m_invInertiaB.template getVector<I>(invInertiaB);
			dLin0B.setMul(invInertiaB.getComponent<3>(), lin0);
		}
		hkVector4f dLin0A; dLin0A.setMul(invInertiaA.getComponent<3>(), lin0);
		hkVector4f linVelA; vel.m_linVelA.template getVector<I>(linVelA);
		const hkSimdFloat32 impulse0 = impulse.getComponent<0>();
		linVelA.addMul(impulse0, dLin0A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dAng0B.setMul(invInertiaB, ang0B);
		}
		hkVector4f angVelA; vel.m_angVelA.template getVector<I>(angVelA);
		angVelA.addMul(impulse0, dAng0A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			vel.m_linVelB.template getVector<I>(linVelB);
			linVelB.subMul(impulse0, dLin0B);
			vel.m_angVelB.template getVector<I>(angVelB);
			angVelB.addMul(impulse0, dAng0B);
		}
		hkVector4f ang1A, ang1B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &ang1A, &ang1B);
		hkVector4f dAng1A; dAng1A.setMul(invInertiaA, ang1A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dLin1B.setMul(invInertiaB.getComponent<3>(), lin1);
		}
		hkVector4f dLin1A; dLin1A.setMul(invInertiaA.getComponent<3>(), lin1);
		const hkSimdFloat32 impulse1 = impulse.getComponent<1>();
		linVelA.addMul(impulse1, dLin1A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dAng1B.setMul(invInertiaB, ang1B);
		}
		angVelA.addMul(impulse1, dAng1A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			linVelB.subMul(impulse1, dLin1B);
			angVelB.addMul(impulse1, dAng1B);
		}
		hkVector4f ang2A, ang2B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &ang2A, &ang2B);
		hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jac->m_frictionRadius);
		const hkSimdFloat32 impulse2 = impulse.getComponent<2>();
		const hkSimdFloat32 angImpulse = impulse2 * frictionRadius;
		hkVector4f dAng2A; dAng2A.setMul(invInertiaA, ang2A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dAng2B.setMul(invInertiaB, ang2B);
		}
		angVelA.addMul(angImpulse, dAng2A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			angVelB.addMul(angImpulse, dAng2B);
		}
		vel.m_linVelA.template setVector<I>(linVelA);
		vel.m_angVelA.template setVector<I>(angVelA);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			vel.m_linVelB.template setVector<I>(linVelB);
			vel.m_angVelB.template setVector<I>(angVelB);
		}
	}

	// Solves the friction of manifold I and applies it. manifoldIndex is a parameter of the original function; it does not use it.
	template <int I, typename VELOCITIES, typename EXPORT_RHS>
	__forceinline void calculateAndApplyFriction(VELOCITIES& vel, const hknpContactFrictionJacobian* __restrict jac, const hknpSolverStep& solverStep,
		hknpContactSolverTemp* __restrict temps, int manifoldIndex, EXPORT_RHS& exportRhs)
	{
		if (!vel.m_jac->m_manifoldData[I].m_enableFriction)
		{
			exportRhs.m_frictionFactor(I) = 0.0f;
			return;
		}
		hkSimdFloat32 maxFriction; maxFriction.load<1>(&jac->m_maxFrictionImpulse);
		if (maxFriction <= hkSimdFloat32::getConstant<HK_QUADREAL_0>())
		{
			exportRhs.m_frictionFactor(I) = 0.0f;
			return;
		}

		hkVector4f dv; calcFrictionImpulse3<I, VELOCITIES>(jac, solverStep, vel, dv);
		hkVector4f effMass; effMass.load<4>(jac->m_frictionEffMass);
		hkVector4f impulse; impulse.setMul(effMass, dv);

		const hkSimdFloat32 maxFrictionSqr = maxFriction * maxFriction;
		if (impulse.lengthSquared<3>() > maxFrictionSqr)
		{
			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jac->m_frictionRadius);
			hkSimdFloat32 angError = dv.getComponent<2>();
			angError.mul(frictionRadius);
			const hkSimdFloat32 angErrorSqr = angError * angError;
			const hkSimdFloat32 linErrorLengthSqr = dv.lengthSquared<2>();
			const hkSimdFloat32 linErrorSqr = linErrorLengthSqr * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
			hkSimdFloat32 errorRatio;
			errorRatio.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linErrorSqr, angErrorSqr);
			hkSimdFloat32 errorRatioMin;
			errorRatioMin.setMin(errorRatio, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			hkSimdFloat32 linShare;
			linShare.setMax(errorRatioMin, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
			const hkSimdFloat32 linImpulseSqr = impulse.lengthSquared<2>();
			hkSimdFloat32 angImpulse = impulse.getComponent<2>();
			const hkSimdFloat32 invLinImpulse = linImpulseSqr.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			const hkSimdFloat32 angPart = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - linShare;
			hkSimdFloat32 angShare;
			angShare.setMax(angPart, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
			hkSimdFloat32 maxLinImpulse = linShare;
			maxLinImpulse.mul(maxFriction);
			hkSimdFloat32 maxAngImpulse = angShare;
			maxAngImpulse.mul(maxFriction);
			const hkSimdFloat32 linScale = maxLinImpulse * invLinImpulse;
			hkSimdFloat32 linFactor;
			linFactor.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linScale);
			angImpulse.setAbs(angImpulse);
			hkSimdFloat32 angScale;
			angScale.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngImpulse, angImpulse);
			hkSimdFloat32 angFactor;
			angFactor.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angScale);
			hkVector4f factors; factors.set(linFactor, linFactor, angFactor, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			impulse.mul(factors);

			if (solverStep.isLastIteration())
			{
				hkSimdFloat32 minFactor; minFactor.setMin(linFactor, angFactor);
				hkSimdFloat32 maxFactor; maxFactor.setMax(linFactor, angFactor);
				const hkSimdFloat32 scaledFactor = minFactor * hkSimdFloat32::getConstant<HK_QUADREAL_15>();
				hkSimdFloat32 frictionFactor; frictionFactor.setMin(scaledFactor, maxFactor);
				frictionFactor.store<1>(&exportRhs.m_frictionFactor(I));
			}
			else
			{
				exportRhs.m_frictionFactor(I) = 0.0f;
			}
		}
		else
		{
			exportRhs.m_frictionFactor(I) = 1.0f;
		}

		applyFrictionImpulse3<I, VELOCITIES>(jac, solverStep, vel, impulse, temps);
	}
}

// Calls the enabled modifiers after the contact solve of one manifold.
__forceinline void firePostContactSolve(const hknpSimulationThreadContext& tl, hkUint32 enabledModifiers, const hknpModifier::ContactSolverCallbackInput& input, hknpContactSolverTemp* temps, const hkFloat32& frictionFactor)
{
	const hknpModifierManager::ModifierEntries& entries = tl.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE];
	int m = 0;
	do
	{
		if (entries.m_entries[m].m_enablingFlags & enabledModifiers)
		{
			entries.m_entries[m].m_modifier->postContactSolve(tl, input, *reinterpret_cast<const hkVector4f*>(temps->m_impulseApplied), frictionFactor);
		}
	} while (++m < entries.m_numModifiers);
}

// Solves the contact points and the friction of one Mx contact jacobian. jacPpu is a parameter of the original function; it does not use it.
template <int MXLENGTH, int DYNAMIC_B>
__forceinline void solveMxContactJacobian(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
	SolverVelocityPointers<MXLENGTH>& solverVelPtr, const hknpMxContactJacobianBase<MXLENGTH>* jac, const hknpMxContactJacobianBase<MXLENGTH>* jacPpu,
	hknpContactSolverTemp* __restrict temps)
{
	VelocitiesForContactPoints<MXLENGTH, DYNAMIC_B> cp(jac, temps);
	getVelocities<MXLENGTH>(solverVelPtr.m_solverVelA, cp.m_linVelA, cp.m_angVelA, cp.m_invInertiaA);
	if (DYNAMIC_B)
	{
		getVelocities<MXLENGTH>(solverVelPtr.m_solverVelB, cp.m_linVelB, cp.m_angVelB, cp.m_invInertiaB);
	}

	hkVector4f one; one = hkVector4f::getConstant<HK_QUADREAL_1>();
	// Q14: redundant: the load on the next line overwrites all of mc. The zero only shapes the generated code.
	hkVector4f mc; mc.setZero();
	mc.load<MXLENGTH>(jac->m_massChangerData);
	{
		hkVector4f factor; factor.setAdd(one, mc);
		hkMxRealf<MXLENGTH> massFactor; massFactor.setBroadcast(factor);
		cp.m_invInertiaA.mul(massFactor);
	}
	if (DYNAMIC_B)
	{
		hkVector4f factor; factor.setSub(one, mc);
		hkMxRealf<MXLENGTH> massFactor; massFactor.setBroadcast(factor);
		cp.m_invInertiaB.mul(massFactor);
	}

	cp.m_linear0.moveLoad(jac->m_linear0);
	cp.zeroSumImpulses();
	hkMath::prefetch128(hkAddByteOffsetConst(temps, 128));

	const int numContactPoints = jac->m_maxNumContactPoints;
	for (int i = 0; i < numContactPoints; i++)
	{
		cp.calculateAndApplyNormalForces<0, 0>(i, 0, 0);
	}

	ExportRhs<MXLENGTH> exporter;
	hknpContactSolverFunctions::calculateAndApplyFriction<0>(cp, &cp.m_jac->m_friction[0], solverStep, temps, 0, exporter);
	// Q14: INFERRED: the friction of manifolds 1 to 3, one friction jacobian each. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
	if (MXLENGTH > 1)
	{
		hknpContactSolverFunctions::calculateAndApplyFriction<(MXLENGTH > 1) ? 1 : 0>(cp, &cp.m_jac->m_friction[1], solverStep, temps, 1, exporter);
		hknpContactSolverFunctions::calculateAndApplyFriction<(MXLENGTH > 2) ? 2 : 0>(cp, &cp.m_jac->m_friction[2], solverStep, temps, 2, exporter);
		hknpContactSolverFunctions::calculateAndApplyFriction<(MXLENGTH > 3) ? 3 : 0>(cp, &cp.m_jac->m_friction[3], solverStep, temps, 3, exporter);
	}

	if (cp.m_jac->m_useIncreasedIterations)
	{
		hkVector4fComparison mask; mask.set<hkVector4ComparisonMask::MASK_XYZW>();
		for (int iteration = 0; iteration < 16; iteration++)
		{
			hkVector4f maxDv; maxDv.setZero();
			for (int i = 0; i < numContactPoints; i++)
			{
				cp.calculateAndApplyNormalForces<1, 1>(i, &mask, &maxDv);
			}
			const hkSimdFloat32 threshold = hkSimdFloat32::fromFloat(solverInfo->m_maxApproachSpeedForHighQualitySolver);
			const hkSimdFloat32 largestDv = maxDv.horizontalMax<MXLENGTH>();
			if (largestDv < threshold)
			{
				break;
			}
		}
	}

	setVelocities<MXLENGTH>(cp.m_linVelA, cp.m_angVelA, solverVelPtr.m_solverVelA);
	if (DYNAMIC_B)
	{
		setVelocities<MXLENGTH>(cp.m_linVelB, cp.m_angVelB, solverVelPtr.m_solverVelB);
	}

	if (solverStep.isLastIteration())
	{
		exporter.m_jac = cp.m_jac;
		exporter.m_temps = cp.m_temps;
		hkUint32 enabledModifiers = 0;
		for (int i = 0; i < MXLENGTH; i++)
		{
			hknpManifoldCollisionCache* cache = jac->m_manifoldData[i].m_manifoldCache;
			enabledModifiers |= cp.m_jac->m_manifoldData[i].m_enabledModifiers;
			if (cache)
			{
				exporter.m_impulsesOut[i] = cache->getImpulsesApplied();
				exporter.m_frictionOut[i] = &cache->m_frictionRhsMultiplier;
			}
			else
			{
				exporter.m_impulsesOut[i] = 0;
				exporter.m_frictionOut[i] = 0;
			}
		}

		const int clippedMask = cp.m_sumImpulses.less(cp.m_sumImpulsesUnclipped).getMask();
		if (clippedMask)
		{
			hknpModifier::ContactSolverCallbackInput callbackInput;
			callbackInput.m_jacobian = cp.m_jac;
			callbackInput.m_jacobianPpu = cp.m_jac;
			callbackInput.m_wasClipped = 1;
			for (int i = 0; i < MXLENGTH; i++)
			{
				if (clippedMask & (1 << i))
				{
					callbackInput.m_manifoldIndex = i;
					const hknpContactJacobianTypes::HeaderData& manifold = cp.m_jac->m_manifoldData[i];
					if (manifold.m_manifoldType == 2)
					{
						hknpMotionWeldTOICommand command(manifold.m_bodyIdA, manifold.m_bodyIdB);
						command.m_contactJacobian = callbackInput.m_jacobian;
						command.m_manifoldIndex = hkUint8(callbackInput.m_manifoldIndex);
						command.m_contactSolverType = 1;
						tl.execCommand(command);
					}
					callbackInput.m_manifoldCache = cp.m_jac->m_manifoldData[i].m_manifoldCache;
					const hkFlags<hknpModifierManager::FunctionType, hkUint32> modifierFlags = manifold.m_enabledModifiers;
					if (tl.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED].m_allEnablingFlags & modifierFlags.get())
					{
						__declspec(align(16)) hkFloat32 sumImpulsesUnclippedF4[MXLENGTH];
						__declspec(align(16)) hkFloat32 sumImpulsesF4[MXLENGTH];
						if (MXLENGTH == 1)
						{
							cp.m_sumImpulses.store<1>(sumImpulsesF4);
							cp.m_sumImpulsesUnclipped.store<1>(sumImpulsesUnclippedF4);
						}
						else
						{
							// Q14: INFERRED: element k is the sum of manifold k. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
							hkVector4f sumsF4; sumsF4.m_quad = cp.m_sumImpulses.m_real;
							sumsF4.store<MXLENGTH>(sumImpulsesF4);
							sumsF4.m_quad = cp.m_sumImpulsesUnclipped.m_real;
							sumsF4.store<MXLENGTH>(sumImpulsesUnclippedF4);
						}
						const hknpModifierManager::ModifierEntries& entries = tl.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED];
						int m = 0;
						do
						{
							if (entries.m_entries[m].m_enablingFlags & modifierFlags.get())
							{
								entries.m_entries[m].m_modifier->postContactImpulseClipped(tl, callbackInput, sumImpulsesUnclippedF4[i], sumImpulsesF4[i]);
							}
						} while (++m < entries.m_numModifiers);
					}
				}
			}
		}

		for (int i = 0; i < MXLENGTH; i++)
		{
			if (tl.m_modifierManager->isEnabled(hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE, enabledModifiers))
			{
				hknpModifier::ContactSolverCallbackInput callbackInput;
				callbackInput.m_jacobian = cp.m_jac;
				callbackInput.m_jacobianPpu = cp.m_jac;
				callbackInput.m_wasClipped = clippedMask != 0;
				callbackInput.m_manifoldIndex = i;
				callbackInput.m_manifoldCache = cp.m_jac->m_manifoldData[i].m_manifoldCache;
				firePostContactSolve(tl, enabledModifiers, callbackInput, cp.m_temps + i, exporter.m_frictionFactor(i));
			}
		}

		hkMxLoop<MXLENGTH>::exec(exporter);
	}
}

class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase
{
	class Block;

	class Range
	{
	public:
		Block* m_startBlock;
		hkUint16 m_startByteLocation;
		hkUint16 m_startBlockNumElements;
		int m_numElements;
	};

	class LinkedRange : public Range
	{
	public:
		LinkedRange* m_next;
		hkUint64 m_pad;
	};

	class Reader
	{
	public:
		void setToRange(const Range* range);

		template <typename T>
		__forceinline const T* access() const { return reinterpret_cast<const T*>(m_currentByteLocation); }

		template <typename T>
		__forceinline const T* advanceAndAccessNext(int size)
		{
			m_numElementsToReadInThisBlock--;
			if (m_numElementsToReadInThisBlock > 0)
			{
				const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, size);
				m_currentByteLocation = nextLocation;
				return reinterpret_cast<const T*>(nextLocation);
			}
			return static_cast<const T*>(advanceToNewBlock());
		}

		template <typename T>
		__forceinline const T* advanceAndAccessNext() { return advanceAndAccessNext<T>(T::getSizeOfJacobian()); }

	protected:
		const void* advanceToNewBlock();

		const Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};

	class Modifier : public Reader
	{
	public:
		__forceinline void* access() { return const_cast<char*>(m_currentByteLocation); }

		__forceinline void* advanceAndAccessNext(int size)
		{
			m_currentByteLocation = hkAddByteOffsetConst(m_currentByteLocation, size);
			m_numElementsToReadInThisBlock--;
			if (m_numElementsToReadInThisBlock > 0)
			{
				return const_cast<char*>(m_currentByteLocation);
			}
			return advanceToNewBlock();
		}

	protected:
		void* advanceToNewBlock();

		hkThreadLocalBlockStreamAllocator* m_allocator;
	};
}

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	hkUint8 m_solverId;
};

class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hkUint64 m_solveStateInfo[2];
};

class hknpMxContactSolver
{
public:
	template <int MXLENGTH>
	static void _stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
		hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* __restrict jacobians, const hkBlockStreamBase::Range* __restrict tempsRange);

	static void stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
		hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* jacobians, const hkBlockStreamBase::Range* temps);
};

template <int MXLENGTH>
__forceinline void hknpMxContactSolver::_stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
	hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* __restrict jacobians, const hkBlockStreamBase::Range* __restrict tempsRange)
{
	hkBlockStreamBase::Reader jacIterator;
	jacIterator.setToRange(jacobians);
	hkBlockStreamBase::Modifier tempsModifier;
	tempsModifier.setToRange(tempsRange);

	const hknpMxContactJacobianBase<MXLENGTH>* jac = jacIterator.access<hknpMxContactJacobianBase<MXLENGTH> >();
	SolverVelocityPointers<MXLENGTH> solverVelPtr;
	solverVelPtr.m_solverVel[0] = solverVelAStream;
	solverVelPtr.m_solverVel[1] = solverVelBStream;

	hknpContactSolverTemp* temps = static_cast<hknpContactSolverTemp*>(tempsModifier.access());
	while (jac)
	{
		if (solverStep.isFirstIteration())
		{
			for (int i = 0; i < MXLENGTH; i++)
			{
				hkVector4f::getConstant<HK_QUADREAL_0>().store<4>(temps[i].m_impulseApplied);
			}
		}
		const hknpMxContactJacobianBase<MXLENGTH>* nextJac = jacIterator.advanceAndAccessNext<hknpMxContactJacobianBase<MXLENGTH> >();
		if (solverStep.isLastIteration() || !(jac->m_executeLastIterationOnly & 1))
		{
			solverVelPtr.m_jac = jac;
			hkMxLoop<MXLENGTH>::exec(solverVelPtr);
			if (solverVelPtr.m_isAnyDynamicB)
			{
				solveMxContactJacobian<MXLENGTH, 1>(tl, solverInfo, solverStep, solverVelPtr, solverVelPtr.m_jac, solverVelPtr.m_jac, temps);
			}
			else
			{
				solveMxContactJacobian<MXLENGTH, 0>(tl, solverInfo, solverStep, solverVelPtr, solverVelPtr.m_jac, solverVelPtr.m_jac, temps);
			}
		}
		jac = nextJac;
		temps = static_cast<hknpContactSolverTemp*>(tempsModifier.advanceAndAccessNext(MXLENGTH * sizeof(hknpContactSolverTemp)));
	}
}

// src: PC_PDB_2019 0x1417a9360
void hknpMxContactSolver::stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
	hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* jacobians, const hkBlockStreamBase::Range* temps)
{
	_stepJacobianBatch<1>(tl, solverInfo, solverStep, solverVelAStream, solverVelBStream, jacobians, temps);
}
}   // namespace f4m_1417a9360

// @f4 0x1417aad10
// hknpMxContactSolver::createInjectors   hknpmxcontactsolver.cpp:130
namespace f4m_1417aad20 {
struct AllocatorVtable_1417aad20 {
    void* slot0;
    void* slot1;
    void* slot2;
    void* (*unk18)(void* self, uint32_t* size);
};

struct Object_1417aad20 {
    AllocatorVtable_1417aad20* vtable;
};

extern Object_1417aad20 hkContainerHeapAllocator_s_alloc;

void hknpMxContactSolver_createInjectors(void* unused, int count, void** out)
{
    uint32_t size = (uint32_t)count * 0x8e0;
    void* block = hkContainerHeapAllocator_s_alloc.vtable->unk18(&hkContainerHeapAllocator_s_alloc, &size);

    for (int i = 0; i < count; ++i) {
        out[i] = block;
        block = (uint8_t*)block + 0x8e0;
    }
}
}   // namespace f4m_1417aad20

// @f4 0x1417aad80
// hknpMxContactSolver::destroyInjectors   hknpmxcontactsolver.cpp:147
namespace f4m_1417aad90 {
struct Object_1417aad20;

struct AllocatorVtable_1417aad90 {
    void* unk00;                                               
    void* unk08;                                               
    void* unk10;                                               
    void* unk18;                                               
    void (*unk20)(void* self, void* context, uint32_t size);    
};

struct Allocator_1417aad90 {
    AllocatorVtable_1417aad90* vtable;                         
};

extern Object_1417aad20 hkContainerHeapAllocator_s_alloc;

struct Object_1417aad90 {
    void* data;                                                
    uint64_t unk08;                                            
    uint64_t unk10;                                            
    uint64_t unk18;                                            
};

void hknpMxContactSolver_destroyInjectors(void* context, Object_1417aad90* buffer, int count)
{
    (*reinterpret_cast<Allocator_1417aad90*>(&hkContainerHeapAllocator_s_alloc)).vtable->unk20(reinterpret_cast<Allocator_1417aad90*>(&hkContainerHeapAllocator_s_alloc), buffer->data, (uint32_t)(count * 0x8e0));

    uint64_t* words = (uint64_t*)buffer;
    for (int i = 0; i < count; ++i)
        words[i] = 0;
}
}   // namespace f4m_1417aad90

// @f4 0x1417aadd0
// hknpMxContactSolver::bindInjectors   hknpmxcontactsolver.cpp:162
namespace f4m_1417aade0 {
void hknpMxContactSolver_bindInjectors(uint64_t argument1,int64_t argument2,uint64_t *argument3,int argument4)
{
  int64_t value1;
  uint64_t value2;
  int64_t value3;

  value3 = (int64_t)argument4;
  if (0 < argument4) {
    argument2 = argument2 - (int64_t)argument3;
    do {
      value1 = *(int64_t *)(argument2 + (int64_t)argument3);
      value2 = *argument3;
      argument3 = argument3 + 1;
      *(uint64_t *)(value1 + 0x810) = value2;
      *(uint64_t *)(value1 + 0x800) = 0;
      value3 = value3 + -1;
    } while (value3 != 0);
  }
  return;
}
}   // namespace f4m_1417aade0

// @f4 0x1417aae10
// hknpMxContactSolver::flushInjectors   hknpmxcontactsolver.cpp:171
namespace f4m_1417aae20 {
struct hknpCsContactJacInjector
{
    struct __declspec(align(16)) Entry
    {
        hkUint32 m_key;
        hkUint32 m_jacobianState[3];
    };

    void removeFrontEntries(int count)
    {
        const int size = m_numEntries;
        Entry* source = m_entries;
        int i = 0;
        for (; i < count; ++i, ++source)
            source->m_key = 0;

        Entry* destination = m_entries;
        for (; i < size; ++i, ++destination, ++source)
            *destination = *source;
        m_numEntries = size - count;
    }

    Entry m_entries[128];
    int m_jacobianWriteIndex;
    int m_numEntries;
};

class hknpMxContactSolver
{
public:
    virtual void flushInjectors(hknpCsContactJacInjector** injectors, int numInjectors);
};

// src: PC_PDB_2019 0x1417aae20
void hknpMxContactSolver::flushInjectors(hknpCsContactJacInjector** injectors, int numInjectors)
{
    for (hkLong i = 0; i < numInjectors; ++i) {
        hknpCsContactJacInjector& injector = *injectors[i];
        if (injector.m_numEntries != 0)
            injector.removeFrontEntries(injector.m_numEntries);
    }
}
}   // namespace f4m_1417aae20

// @f4 0x1417aaec0
// hknpMxContactSolver::initInjector   hknpmxcontactsolver.cpp:180
namespace f4m_1417aaed0 {
class hknpBody;

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
};

struct hknpMxContactSolverSetup
{
    // Field names below are guesses; offsets come from the out-of-line copy of _init.
    struct BuildConfig
    {
        hkRotationf rotationA;
        hkRotationf rotationB;
        hkUint32 uiUnknown60;   // meaning unknown
        hkUint32 uiUnknown64;   // meaning unknown
        hkUint32 uiUnknown68;   // meaning unknown
        hkVector4f vectorUnknown70;   // meaning unknown
        hkVector4f vectorUnknown80;   // meaning unknown
        hkVector4f vectorUnknown90;   // meaning unknown

        __forceinline void _init(const hknpMotion* motionA, const hknpMotion* motionB)
        {
            uiUnknown60 = 0;
            hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionA->m_orientation, rotationA);
            hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionB->m_orientation, rotationB);
            uiUnknown64 = 1;
            uiUnknown68 = 0;
            vectorUnknown70.setZero();
            vectorUnknown90.setZero();
            vectorUnknown80.setZero();
        }
    };
};

struct hknpCsContactJacInjector
{
};

// Injector used by the Mx solver (name guessed; 0x8e0 bytes per createInjectors).
struct hknpMxContactJacInjector : public hknpCsContactJacInjector
{
    // A real buffer: flushInjectors walks these 16-byte entries up to the count at 0x804.
    hkVector4f entries[128];
    hkUint32 uiUnknown800;   // meaning unknown
    hkInt32 iEntryCount;     // name guessed
    hkUint64 uiUnknown808;   // meaning unknown
    hkUint64 uiUnknown810;   // meaning unknown
    hkUint64 uiUnknown818;   // meaning unknown
    hkUint32 uiUnknown820;   // meaning unknown
    hkUint32 uiUnknown824;   // meaning unknown
    hkUint32 uiUnknown828;   // meaning unknown
    hkUint32 uiUnknown82C;   // meaning unknown
    hkUint64 uiUnknown830;   // meaning unknown
    hkUint64 uiUnknown838;   // meaning unknown
    hknpMxContactSolverSetup::BuildConfig config;
};

class hknpContactConstraintSolver
{
};

class hknpMxContactSolver : public hknpContactConstraintSolver
{
public:
    virtual void initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA, const hknpBody* bodyA,
                              const hknpMotion* motionB, const hknpBody* bodyB);
};

// src: PC_PDB_2019 0x1417aaed0
void hknpMxContactSolver::initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA,
                                       const hknpBody* bodyA, const hknpMotion* motionB, const hknpBody* bodyB)
{
    hknpMxContactJacInjector* mxInjector = static_cast<hknpMxContactJacInjector*>(injector);
    mxInjector->config._init(motionA, motionB);
    mxInjector->uiUnknown820 = 0;
}
}   // namespace f4m_1417aaed0

// @f4 0x1417ab020
// hknpMxContactSolver::setMergeFriction   hknpmxcontactsolver.cpp:187
namespace f4m_1417ab030 {
struct Object;

struct Object
{
    uint8_t pad0[0x8a0];
    int m8a0; // +0x8a0
};


void hknpMxContactSolver_setMergeFriction(void* apArg1, Object* apArg2, int apArg3)
{
    apArg2->m8a0 = apArg3;
}
}   // namespace f4m_1417ab030

// @f4 0x1417ac6c0
// hknpMxContactSolver::initConstants   hknpmxcontactsolver.cpp:227
namespace f4m_1417ac6d0 {
// src: PC_PDB_2019 0x1417ac6d0
// hknpMxContactSolver, virtual function slot 14 (RTTI): forwards the two
// solver constants to the shared setup helper.

class hknpMxContactSolverSetup
{
public:
    static void initConstants(float a, float b);
};

extern "C" void hknpMxContactSolver_initConstants(void* self, float a, float b)
{
    hknpMxContactSolverSetup::initConstants(a, b);
}
}   // namespace f4m_1417ac6d0

// @f4 0x1417ac6e0
// hknpMxContactSolver::hintUsingSameBodies   hknpmxcontactsolver.cpp:232
namespace f4m_1417ac6f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpCsContactJacInjector
{
    uint8_t unknown000[0x800];
    uint32_t unknown800;
    uint8_t unknown804[0x4];
    uint32_t unknown808;
};

struct hknpMxContactSolver;

void hknpMxContactSolver_hintUsingSameBodies(hknpMxContactSolver* object, hknpCsContactJacInjector* injector)
{
    injector->unknown800 = injector->unknown808 + 1;
}
}   // namespace f4m_1417ac6f0

// @f4 0x1417ac700
// hknpMxContactSolver::resetHintUsingSameBodies   hknpmxcontactsolver.cpp:238
namespace f4m_1417ac710 {
struct Object;

struct Object
{
    uint8_t pad0[0x800];
    int m800; // +0x800
};


void hknpMxContactSolver_resetHintUsingSameBodies(void* apArg1, Object* apArg2)
{
    apArg2->m800 = 0;
}
}   // namespace f4m_1417ac710

// @f4 0x1417ac720
// hknpMxContactSolver::moveCrossGridRanges   hknpmxcontactsolver.cpp:279
namespace f4m_1417ac730 {
extern const uint8_t hknpSpaceSplitter_s_cellPairToLinkIdlookup[];

class hknpSimulationThreadContext;

class hkBlockStreamBase {
public:
    class Range {
    public:
        __declspec(align(16)) uint8_t m_header[0x0c];
        int m_numElements;
        Range* m_next;
        uint8_t m_rest[0x38];

        bool isEmpty() const { return m_numElements == 0; }
    };

    class Reader {
    public:
        void setToRange(const Range* range);

        uint8_t m_state[0x08];
        const uint8_t* m_current;
        uint8_t m_rest[0x10];
    };

    class Writer {
    public:
        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= 0xfe0) {
                return m_currentBlock + 0x20 + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:

        uint8_t m_block[0x08];
        uint8_t* m_currentBlock;
        int m_currentByteLocation;
        int m_numElements;
    };
};

class hknpCsContactJacRange : public hkBlockStreamBase::Range {
};

class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    uint8_t m_solveStateInfo[8];
};

class hknpCsContactJacGrid {
public:
    hknpCsContactJacRange* m_entries;
};

class hknpContactConstraintSolver {
public:
    virtual ~hknpContactConstraintSolver() {}
};

class hknpMxContactSolver : public hknpContactConstraintSolver {
public:
    virtual void moveCrossGridRanges(hknpSimulationThreadContext* tc,
                                     const hkArrayBase<const hknpCsContactJacRange*>& crossGridJacobianRanges,
                                     hknpCsContactJacWriter* fixedWriter, hknpCsContactJacGrid* fixedGrid,
                                     hknpCsContactJacWriter* movingWriter, hknpCsContactJacGrid* movingGrid);
};

// src: PC_PDB_2019 0x1417ac730
void hknpMxContactSolver::moveCrossGridRanges(hknpSimulationThreadContext* tc,
                                              const hkArrayBase<const hknpCsContactJacRange*>& crossGridJacobianRanges,
                                              hknpCsContactJacWriter* fixedWriter, hknpCsContactJacGrid* fixedGrid,
                                              hknpCsContactJacWriter* movingWriter, hknpCsContactJacGrid* movingGrid)
{
    for (int i = 0; i < crossGridJacobianRanges.getSize(); i++) {
        const hknpCsContactJacRange* range = crossGridJacobianRanges[i];
        if (range->isEmpty()) {
            continue;
        }

        hkBlockStreamBase::Reader jacReader;
        jacReader.setToRange(range);

        const uint8_t* jac = jacReader.m_current;
        int linkA = jac[0x18];
        int linkB = jac[0x19];

        hknpCsContactJacWriter* jacWriter = fixedWriter;
        hknpCsContactJacGrid* jacGrid = fixedGrid;
        int linkIdx;
        if (linkA == 0xff) {
            linkIdx = linkB;
        } else if (linkB == 0xff) {
            linkIdx = linkA;
        } else {
            jacWriter = movingWriter;
            jacGrid = movingGrid;
            linkIdx = hknpSpaceSplitter_s_cellPairToLinkIdlookup[((linkB + 1) & 0xff) * 17 + ((linkA + 1) & 0xff)];
        }

        if (range->isEmpty()) {
            continue;
        }

        hknpCsContactJacRange& entry = jacGrid->m_entries[linkIdx];
        if (entry.isEmpty()) {
            entry = *range;
        } else {
            hknpCsContactJacRange* dst = static_cast<hknpCsContactJacRange*>(jacWriter->reserve(0x50));
            *dst = *range;
            if (entry.isEmpty()) {
                entry = *dst;
            } else {
                dst->m_next = entry.m_next;
                entry.m_next = dst;
            }
            jacWriter->m_currentByteLocation += 0x50;
            jacWriter->m_numElements++;
        }
    }
}
}   // namespace f4m_1417ac730

// @f4 0x1417acc10
// hknpMxContactSolver::allocateTemps   hknpmxcontactsolver.cpp:88
namespace f4m_1417acc20 {
class hkBlockStreamAllocator;

// src: Havok 2014.1.0 SDK
namespace hkBlockStreamBase
{
    class Block;
    struct Stream
    {
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    public:
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;

        void batchReserveAndAdvance(int numReservations, int numBytesPerReservation);
    };

    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;

        void setStartPoint(const Writer* __restrict writer)
        {
            Block* currentBlock = writer->m_currentBlock;
            unsigned short startByteLocation = static_cast<unsigned short>(writer->m_currentByteLocation);
            unsigned short startBlockNumElements = static_cast<unsigned short>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = currentBlock;
            m_startByteLocation = startByteLocation;
            m_startBlockNumElements = startBlockNumElements;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict writer);
    };

    struct LinkedRange : Range
    {
        LinkedRange* m_next;
    };
}

// src: PC_PDB_2019 0x1417acc20
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    unsigned char m_solverId;
};

class hknpCsContactJacRange : public hknpCsJacRange
{
public:
    hkBlockStreamBase::Range m_tempRange;
};

class hknpCsUint8Writer : public hkBlockStreamBase::Writer {};

class hknpMxContactSolver
{
public:
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange,
                                          hknpCsUint8Writer** writers);
};

void f_2_Impl_allocateTemps(hknpCsContactJacRange*, hknpCsUint8Writer*);

// src: PC_PDB_2019 0x1417acc20
hknpCsJacRange* hknpMxContactSolver::allocateTemps(
    hknpCsJacRange* jacRange, hknpCsUint8Writer** writers)
{
    hknpCsUint8Writer* writer = writers[0];
    const unsigned char solverId = jacRange->m_solverId;
    hknpCsContactJacRange* range = static_cast<hknpCsContactJacRange*>(jacRange);
    auto allocator = &f_2_Impl_allocateTemps;
    do
    {
        if (allocator)
        {
            range->m_tempRange.setStartPoint(writer);

            writer->batchReserveAndAdvance(range->m_numElements, 16);
            range->m_tempRange.setEndPoint(writer);
        }
        range = static_cast<hknpCsContactJacRange*>(range->m_next);
    } while (range && range->m_solverId == solverId);
    return range;
}

}   // namespace f4m_1417acc20

// @f4 0x1417accc0
// hknpMxContactSolver::solveJacobians   hknpmxcontactsolver.cpp:50
namespace f4m_1417accd0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hknpSimulationThreadContext;
struct hknpManifoldCollisionCache;

struct hknpBodyId
{
	hkUint32 m_value;
};

struct hkCommand
{
	hkUint16 m_sizePaddedTo16;
	hkUint8 m_filterBits;
	hkUint8 m_primaryType;
	hkUint16 m_secondaryType;
};

class hkBlockStreamCommandWriter
{
public:
	virtual ~hkBlockStreamCommandWriter();
	virtual void beginWrite();
	virtual void endWrite();
	virtual void flush();
	virtual void exec(const hkCommand& command);
};

// Contact cache the solver reports the applied impulses into; only the fields used here are named.
struct hknpManifoldCollisionCache
{
	hkUint8 m_pad0[0xb];
	hkUint8 m_propertiesOffsetDiv16;
	hkUint8 m_pad1[0x15 - 0xc];
	hkUint8 m_propertyKeysUsed;
	hkUint8 m_pad2[0x18 - 0x16];
	hkUint32 m_propertyOffsets;
	hkUint32 m_pad3;
	hkHalf m_frictionRhsMultiplier;

	__forceinline hkFloat32* getImpulsesApplied()
	{
		const int hasExtra = m_propertyKeysUsed & 1;
		const int propertySize = HK_NEXT_MULTIPLE_OF(16, (m_propertyOffsets & 0xf) * 4) * (1 - hasExtra);
		return reinterpret_cast<hkFloat32*>(reinterpret_cast<char*>(this) + (propertySize + (m_propertiesOffsetDiv16 + hasExtra * 4) * 16));
	}
};

namespace hknpContactJacobianTypes
{
	struct HeaderData
	{
		hkUint32 m_solverVelIdA;
		hkUint32 m_solverVelIdB;
		hknpBodyId m_bodyIdA;
		hknpBodyId m_bodyIdB;
		hkUint32 m_shapeKeyA;
		hkUint32 m_shapeKeyB;
		hkUint8 m_cellIndexA;
		hkUint8 m_cellIndexB;
		hkUint8 m_manifoldType;
		hkUint8 m_isLinkFlipped;
		hkUint8 m_numContactPoints;
		hkUint8 m_enableFriction;
		hkUint8 m_fractionOfClippedImpulseToApply;
		hkUint8 m_pad3;
		hkUint32 m_enabledModifiers;
		hkUint32 m_pad4;
		hknpManifoldCollisionCache* m_manifoldCache;
	};

	template <int MXLENGTH>
	struct ContactPointData
	{
		hkMxHalf8<MXLENGTH> m_angular;
		hkFloat32 m_effectiveMass[MXLENGTH];
		hkFloat32 m_rhs[MXLENGTH];
		hkFloat32 m_pad[2 * MXLENGTH];
	};
}

struct hknpContactFrictionJacobian
{
	hkFloat32 m_frictionEffMass[3];
	hkFloat32 m_frictionRadius;
	hkFloat32 m_frictionRhs[3];
	hkFloat32 m_maxFrictionImpulse;
	hkHalf m_deltaFrictionRhs[4];
	hkUint64 m_pad;
	hkHalf m_friction01Lin0[8];
	hkHalf m_friction0Ang01[8];
	hkHalf m_friction1Ang01[8];
	hkHalf m_frictionAngularAng01[8];
};

namespace hknpMxContactJacobianPacking
{
	// Unpacks the angular rows of four manifolds: every row holds one component of all of them.
	__forceinline void unpack(const hkMxVectorf<3>& rows, hkVector4f* __restrict v0, hkVector4f* __restrict v1)
	{
		hkMatrix4f packed; rows.storeTransposed4(packed);
		hkHalf8Util::unpackInterleaved(packed.getColumn<0>(), &v0[0], &v1[0]);
		hkHalf8Util::unpackInterleaved(packed.getColumn<1>(), &v0[1], &v1[1]);
		hkHalf8Util::unpackInterleaved(packed.getColumn<2>(), &v0[2], &v1[2]);
		hkHalf8Util::unpackInterleaved(packed.getColumn<3>(), &v0[3], &v1[3]);
	}
}

template <int MXLENGTH>
struct hknpMxContactJacobianBase
{
	hknpContactJacobianTypes::HeaderData m_manifoldData[MXLENGTH];
	hkUint8 m_disableNegImpulseClip;
	hkUint8 m_useIncreasedIterations;
	hkUint8 m_maxNumContactPoints;
	hkUint8 m_executeLastIterationOnly;
	hkFloat32 m_maxImpulsePerStep[MXLENGTH];
	__declspec(align(16)) hkFloat32 m_massChangerData[MXLENGTH];
	hkVector4f m_linear0[MXLENGTH];
	hknpContactJacobianTypes::ContactPointData<MXLENGTH> m_contactPointData[4];
	hknpContactFrictionJacobian m_friction[MXLENGTH];

	__forceinline static int getSizeOfJacobian() { return sizeof(hknpMxContactJacobianBase<MXLENGTH>); }

	__forceinline void unpackContactPointAngular(int pointIndex, hkMxVectorf<MXLENGTH>& angA, hkMxVectorf<MXLENGTH>& angB) const
	{
		if (MXLENGTH == 1)
		{
			m_contactPointData[pointIndex].m_angular.unpack(angA, angB);
		}
		else
		{
			// Q14: INFERRED: the packed rows of four manifolds (MXLENGTH = 4); never runs here, the game only instantiates MXLENGTH = 1.
			hknpMxContactJacobianPacking::unpack(reinterpret_cast<const hkMxVectorf<3>&>(m_contactPointData[pointIndex].m_angular), angA.m_vec.v, angB.m_vec.v);
		}
	}
};

struct hknpContactSolverTemp
{
	hkFloat32 m_impulseApplied[4];
};

// Clears the impulses of MXLENGTH manifolds.
template <int MXLENGTH>
struct ClearTemps
{
	static __forceinline void exec(hknpContactSolverTemp* temps)
	{
		ClearTemps<MXLENGTH - 1>::exec(temps);
		hkVector4f::getConstant<HK_QUADREAL_0>().store<4>(temps[MXLENGTH - 1].m_impulseApplied);
	}
};

template <>
struct ClearTemps<1>
{
	static __forceinline void exec(hknpContactSolverTemp* temps) { hkVector4f::getConstant<HK_QUADREAL_0>().store<4>(temps->m_impulseApplied); }
};

// The temps of manifold i of a jacobian with MXLENGTH manifolds.
template <int MXLENGTH>
struct TempsOfManifold
{
	static __forceinline hknpContactSolverTemp* get(hknpContactSolverTemp* temps, int i) { return temps + i; }
};

template <>
struct TempsOfManifold<1>
{
	static __forceinline hknpContactSolverTemp* get(hknpContactSolverTemp* temps, int i) { return temps; }
};

// Velocity of one body as the solver keeps it: linear and angular in 6 floats, then the packed inverse inertia and mass.
class hknpSolverVelocity
{
public:
	hkFloat32 m_linearVelocity[3];
	hkFloat32 m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;

	__forceinline void getLinearVelocity(hkVector4f& v) const { v.load<4>(m_linearVelocity); }
	__forceinline void getAngularVelocity(hkVector4f& v) const { v.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity); v.zeroComponent(3); }
	__forceinline void getInvInertia(hkVector4f& v) const
	{
		hkHalf8Util::unpackSecond(*reinterpret_cast<const hkVector4f*>(&m_angularVelocity[1]), v);
	}
	__forceinline void setVelocity(hkVector4fParameter linVel, hkVector4fParameter angVel)
	{
		hkVector4f angYZX; angYZX.setPermutation<hkVectorPermutation::YZXX>(angVel);
		reinterpret_cast<hkVector4f*>(m_linearVelocity)->setXYZ_W(linVel, angYZX);
		angYZX.store<2>(&m_angularVelocity[1]);
	}
};

struct hknpSolverStep
{
	enum { FIRST_ITERATION = 1, LAST_ITERATION = 2 };

	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline hkBool32 isFirstIteration() const { return m_flags & FIRST_ITERATION; }
	__forceinline hkBool32 isLastIteration() const { return m_flags & LAST_ITERATION; }
};

template <int MXLENGTH>
struct SolverVelocityPointers
{
	const hknpMxContactJacobianBase<MXLENGTH>* m_jac;
	hkPadSpu<hknpSolverVelocity*> m_solverVel[2];
	hknpSolverVelocity* m_solverVelA[MXLENGTH];
	hknpSolverVelocity* m_solverVelB[MXLENGTH];
	hkUint32 m_isAnyDynamicB;

	__forceinline SolverVelocityPointers() : m_isAnyDynamicB(0) {}

	template <int I>
	__forceinline void exec()
	{
		const int isLinkFlipped = m_jac->m_manifoldData[I].m_isLinkFlipped;
		m_solverVelA[I] = m_solverVel[isLinkFlipped] + m_jac->m_manifoldData[I].m_solverVelIdA;
		m_solverVelB[I] = m_solverVel[1 - isLinkFlipped] + m_jac->m_manifoldData[I].m_solverVelIdB;
		m_isAnyDynamicB |= m_jac->m_manifoldData[I].m_solverVelIdB;
	}
};

struct hknpEventType
{
	enum Enum { MANIFOLD_STATUS = 1, CONTACT_IMPULSE = 3, CONTACT_IMPULSE_CLIPPED = 4 };
};

// Event of the contact solver about one manifold.
struct hknpContactSolverEvent : public hkCommand
{
	hknpBodyId m_bodyIds[2];
	const void* m_contactJacobian;
	hkUint8 m_manifoldIndex;
	hkUint8 m_contactSolverType;

	hknpContactSolverEvent(hknpEventType::Enum type, int size, hknpBodyId bodyIdA, hknpBodyId bodyIdB)
	{
		m_filterBits = 0;
		m_primaryType = 3;
		m_secondaryType = hkUint16(type);
		m_sizePaddedTo16 = hkUint16(HK_NEXT_MULTIPLE_OF(16, size));
		m_bodyIds[0] = bodyIdA;
		m_bodyIds[1] = bodyIdB;
		m_contactJacobian = 0;
		m_manifoldIndex = 0;
		m_contactSolverType = 2;
	}
};

struct hknpInternalCommand
{
	enum Type { MOTION_WELD_TOI = 3 };
};

// Internal command sent when the solver clipped the impulse of a time-of-impact manifold.
struct hknpMotionWeldTOICommand : public hknpContactSolverEvent
{
	__forceinline hknpMotionWeldTOICommand(hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpContactSolverEvent(hknpEventType::Enum(hknpInternalCommand::MOTION_WELD_TOI), sizeof(hknpMotionWeldTOICommand), bodyIdA, bodyIdB)
	{
		m_primaryType = 2;
	}
};

class hknpModifier
{
public:
	struct ContactSolverCallbackInput
	{
		const void* m_jacobian;
		const void* m_jacobianPpu;
		hknpManifoldCollisionCache* m_manifoldCache;
		int m_manifoldIndex;
		hkBool32 m_wasClipped;
	};

	virtual ~hknpModifier();
	// Only the table slots of the next six matter here: their parameters are left out.
	virtual int getEnabledFunctions();
	virtual void manifoldCreatedCallback();
	virtual void manifoldProcessCallback();
	virtual void manifoldDestroyedCallback();
	virtual void postContactJacobianSetup();
	virtual void postContactJacobianReused();
	virtual void postContactSolve(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, hkFloat32 frictionFactor);
	virtual void postContactImpulseClipped(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input, const hkFloat32& sumImpulsesUnclipped, const hkFloat32& sumImpulses);
};

struct hknpModifierManager
{
	enum FunctionType { FUNCTION_POST_CONTACT_SOLVE = 4, FUNCTION_POST_CONTACT_IMPULSE_CLIPPED = 5 };

	struct ModifierEntry
	{
		hkUint32 m_enabledFlags;
		hknpModifier* m_modifier;
	};
	struct ModifierEntries
	{
		hkUint32 m_enabledFlags;
		int m_numModifiers;
		ModifierEntry m_entries[8];
	};

	__forceinline hkBool32 isEnabled(FunctionType type, hkFlags<FunctionType, hkUint32> flags) const { return flags.anyIsSet(m_modifiersPerFunction[type].m_enabledFlags); }

	ModifierEntries m_modifiersPerFunction[6];
};

class hknpSimulationThreadContext
{
public:
	hkPadSpu<void*> m_world;
	hkPadSpu<const void*> m_qualities;
	hkPadSpu<hkUint32> m_numQualities;
	hkPadSpu<const void*> m_materials;
	hkPadSpu<hkUint32> m_numMaterials;
	hkPadSpu<const void*> m_motionProperties;
	hkPadSpu<hknpModifierManager*> m_modifierManager;
	hkUint8 m_pad[0x3a0 - 0x38];
	hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;

	__forceinline void execCommand(const hkCommand& command) const { m_commandWriter->exec(command); }
};

// Velocities, masses and accumulated impulses of the bodies of one Mx contact jacobian.
// The contact values (rhs, impulse, activity) hold one number per manifold, manifold k in component k, and temps holds one element per manifold.
template <int MXLENGTH, int DYNAMIC_B>
struct VelocitiesForContactPoints
{
	const hknpMxContactJacobianBase<MXLENGTH>* m_jac;
	int m_jacobianId;	// Q14: INFERRED: a member with this place and size; it is not used in this function
	hknpContactSolverTemp* m_temps;
	hkMxVectorf<MXLENGTH> m_linear0;
	hkMxVectorf<MXLENGTH> m_linVelA;
	hkMxVectorf<MXLENGTH> m_angVelA;
	hkMxVectorf<MXLENGTH> m_invInertiaA;
	hkMxVectorf<MXLENGTH> m_linVelB;
	hkMxVectorf<MXLENGTH> m_angVelB;
	hkMxVectorf<MXLENGTH> m_invInertiaB;
	hkSimdFloat32 m_sumImpulses;
	hkSimdFloat32 m_sumImpulsesUnclipped;

	enum { IS_DYNAMIC_B = DYNAMIC_B };

	__forceinline VelocitiesForContactPoints(const hknpMxContactJacobianBase<MXLENGTH>* jac, hknpContactSolverTemp* temps) : m_jac(jac), m_temps(temps) {}

	__forceinline void zeroSumImpulses()
	{
		m_sumImpulses.setZero();
		m_sumImpulsesUnclipped.setZero();
	}

	template <int CALC_MAX_DV, int USE_MASK>
	void calculateAndApplyNormalForces(int pointIndex, const hkVector4fComparison* __restrict mask, hkVector4f* __restrict maxDv);
};

// Adds the three components of every vector: the sum of vector k goes to component k.
template <int MXLENGTH>
struct AddComponents
{
	static __forceinline void exec(const hkMxVectorf<MXLENGTH>& v, hkSimdFloat32& sums)
	{
		hkVector4f sumsF4; v.template horizontalAdd<3>(sumsF4);
		sums.m_real = sumsF4.m_quad;
	}
};

template <>
struct AddComponents<1>
{
	static __forceinline void exec(const hkMxVectorf<1>& v, hkSimdFloat32& sums) { sums = v.m_vec.v[0].horizontalAdd<3>(); }
};

namespace hknpContactSolverFunctions
{
	// Velocity change a contact point still needs along the normal.
	template <int MXLENGTH, int DYNAMIC_B>
	__forceinline void calcDv(const hkMxVectorf<MXLENGTH>& linear0, const hkMxVectorf<MXLENGTH>& angA, const hkMxVectorf<MXLENGTH>& angB,
		const hkMxVectorf<MXLENGTH>& linVelA, const hkMxVectorf<MXLENGTH>& linVelB, const hkMxVectorf<MXLENGTH>& angVelA, const hkMxVectorf<MXLENGTH>& angVelB,
		hkSimdFloat32Parameter rhs, hkSimdFloat32& dv)
	{
		hkMxVectorf<MXLENGTH> linVel;
		hkMxVectorf<MXLENGTH> relVel;
		if (DYNAMIC_B)
		{
			linVel.setSub(linVelA, linVelB);
			hkMxVectorf<MXLENGTH> relVelB; relVelB.setMul(angVelB, angB);
			relVel.setAddMul(relVelB, angVelA, angA);
		}
		else
		{
			linVel = linVelA;
			relVel.setMul(angVelA, angA);
		}
		relVel.addMul(linear0, linVel);
		hkSimdFloat32 dots; AddComponents<MXLENGTH>::exec(relVel, dots);
		dv = rhs - dots;
	}


	// Clips the impulse of a contact point against zero and against the largest impulse of the manifold.
	template <int MXLENGTH>
	__forceinline void clipImpulse(const hknpMxContactJacobianBase<MXLENGTH>* __restrict jac, hkSimdFloat32Parameter impulseApplied, hkSimdFloat32& impulse, hkSimdFloat32& sumImpulsesUnclipped)
	{
		hkVector4fComparison noClip; noClip.set((hkVector4ComparisonMask::Mask)((-(int)jac->m_disableNegImpulseClip) & 0xf));
		hkSimdFloat32 minImpulse; minImpulse = -impulseApplied;
		minImpulse.setSelect(noClip, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), minImpulse);
		impulse.setMax(minImpulse, impulse);
		sumImpulsesUnclipped.add(impulse);

		hkVector4f maxImpulseF4; maxImpulseF4.load<MXLENGTH>(jac->m_maxImpulsePerStep);
		hkSimdFloat32 maxImpulse; maxImpulse = maxImpulseF4.getComponent<0>();
		// Q14: INFERRED: the largest impulses of manifolds 1 to 3; never runs here, the game only instantiates MXLENGTH = 1.
		if (MXLENGTH > 1)
		{
			maxImpulse.m_real = maxImpulseF4.m_quad;
		}
		const hkVector4fComparison isClipped = maxImpulse.less(impulse);
		if (isClipped.anyIsSet())
		{
			hkSimdFloat32 fraction; fraction.setFromUint8(jac->m_manifoldData[0].m_fractionOfClippedImpulseToApply);
			// Q14: INFERRED: the clip fractions of manifolds 1 to 3; never runs here, the game only instantiates MXLENGTH = 1.
			if (MXLENGTH > 1)
			{
				hkSimdFloat32 fraction1; fraction1.setFromUint8(jac->m_manifoldData[(MXLENGTH > 1) ? 1 : 0].m_fractionOfClippedImpulseToApply);
				hkSimdFloat32 fraction2; fraction2.setFromUint8(jac->m_manifoldData[(MXLENGTH > 2) ? 2 : 0].m_fractionOfClippedImpulseToApply);
				hkSimdFloat32 fraction3; fraction3.setFromUint8(jac->m_manifoldData[(MXLENGTH > 3) ? 3 : 0].m_fractionOfClippedImpulseToApply);
				hkVector4f fractions; fractions.set(fraction, fraction1, fraction2, fraction3);
				fraction.m_real = fractions.m_quad;
			}
			impulse.setSelect(isClipped, fraction * hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>() * maxImpulse, impulse);
		}
	}

	// Applies the impulse of a contact point to the velocities of both bodies.
	template <int MXLENGTH>
	__forceinline void applyImpulseAB(hkSimdFloat32Parameter impulse, const hkMxVectorf<MXLENGTH>& linear0, const hkMxVectorf<MXLENGTH>& angA, const hkMxVectorf<MXLENGTH>& angB,
		const hkMxVectorf<MXLENGTH>& invInertiaA, const hkMxVectorf<MXLENGTH>& invInertiaB,
		hkMxVectorf<MXLENGTH>& linVelA, hkMxVectorf<MXLENGTH>& linVelB, hkMxVectorf<MXLENGTH>& angVelA, hkMxVectorf<MXLENGTH>& angVelB)
	{
		hkMxVectorf<MXLENGTH> impulses; impulses.setAll(impulse);
		// Q14: INFERRED: the impulses of manifolds 1 to 3, component k for vector k; never runs here, the game only instantiates MXLENGTH = 1.
		if (MXLENGTH > 1)
		{
			hkVector4f impulseF4; impulseF4.m_quad = impulse.m_real;
			hkVector4f laneImpulse;
			laneImpulse.setBroadcast<3>(impulseF4); impulses.template setVector<(MXLENGTH > 3) ? 3 : 0>(laneImpulse);
			laneImpulse.setBroadcast<2>(impulseF4); impulses.template setVector<(MXLENGTH > 2) ? 2 : 0>(laneImpulse);
			laneImpulse.setBroadcast<1>(impulseF4); impulses.template setVector<(MXLENGTH > 1) ? 1 : 0>(laneImpulse);
			laneImpulse.setBroadcast<0>(impulseF4); impulses.template setVector<0>(laneImpulse);
		}
		hkMxVectorf<MXLENGTH> dAngA; dAngA.setMul(impulses, invInertiaA);
		hkMxVectorf<MXLENGTH> dAngB; dAngB.setMul(impulses, invInertiaB);
		hkMxVectorf<MXLENGTH> dLinA; dLinA.setScalarBroadcast<3>(dAngA);
		hkMxVectorf<MXLENGTH> dLinB; dLinB.setScalarBroadcast<3>(dAngB);
		dLinA.mul(linear0);
		dLinB.mul(linear0);
		dAngA.mul(angA);
		dAngB.mul(angB);
		linVelA.setAdd(linVelA, dLinA);
		linVelB.setSub(linVelB, dLinB);
		angVelA.setAdd(angVelA, dAngA);
		angVelB.setAdd(angVelB, dAngB);
	}

	// Applies the impulse of a contact point to body A only.
	template <int MXLENGTH>
	__forceinline void applyImpulseA(hkSimdFloat32Parameter impulse, const hkMxVectorf<MXLENGTH>& linear0, const hkMxVectorf<MXLENGTH>& angA, const hkMxVectorf<MXLENGTH>& angB,
		const hkMxVectorf<MXLENGTH>& invInertiaA, hkMxVectorf<MXLENGTH>& linVelA, hkMxVectorf<MXLENGTH>& angVelA)
	{
		hkMxVectorf<MXLENGTH> impulses; impulses.setAll(impulse);
		// Q14: INFERRED: the impulses of manifolds 1 to 3, component k for vector k; never runs here, the game only instantiates MXLENGTH = 1.
		if (MXLENGTH > 1)
		{
			hkVector4f impulseF4; impulseF4.m_quad = impulse.m_real;
			hkVector4f laneImpulse;
			laneImpulse.setBroadcast<3>(impulseF4); impulses.template setVector<(MXLENGTH > 3) ? 3 : 0>(laneImpulse);
			laneImpulse.setBroadcast<2>(impulseF4); impulses.template setVector<(MXLENGTH > 2) ? 2 : 0>(laneImpulse);
			laneImpulse.setBroadcast<1>(impulseF4); impulses.template setVector<(MXLENGTH > 1) ? 1 : 0>(laneImpulse);
			laneImpulse.setBroadcast<0>(impulseF4); impulses.template setVector<0>(laneImpulse);
		}
		hkMxVectorf<MXLENGTH> dAngA; dAngA.setMul(impulses, invInertiaA);
		hkMxVectorf<MXLENGTH> dLinA; dLinA.setScalarBroadcast<3>(dAngA);
		dLinA.mul(linear0);
		dAngA.mul(angA);
		linVelA.setAdd(linVelA, dLinA);
		angVelA.setAdd(angVelA, dAngA);
	}
}

template <int MXLENGTH, int DYNAMIC_B>
template <int CALC_MAX_DV, int USE_MASK>
__forceinline void VelocitiesForContactPoints<MXLENGTH, DYNAMIC_B>::calculateAndApplyNormalForces(int pointIndex, const hkVector4fComparison* __restrict mask, hkVector4f* __restrict maxDv)
{
	hkMxVectorf<MXLENGTH> angA, angB;
	m_jac->unpackContactPointAngular(pointIndex, angA, angB);
	hkSimdFloat32 rhs; rhs.load<1>(m_jac->m_contactPointData[pointIndex].m_rhs);
	// Q14: INFERRED: the right hand sides of manifolds 1 to 3; never runs here, the game only instantiates MXLENGTH = 1.
	if (MXLENGTH > 1)
	{
		hkVector4f rhsF4; rhsF4.load<MXLENGTH>(m_jac->m_contactPointData[pointIndex].m_rhs);
		rhs.m_real = rhsF4.m_quad;
	}
	hkSimdFloat32 dv;
	hknpContactSolverFunctions::calcDv<MXLENGTH, DYNAMIC_B>(m_linear0, angA, angB, m_linVelA, m_linVelB, m_angVelA, m_angVelB, rhs, dv);
	hkSimdFloat32 impulseApplied; impulseApplied.load<1>(&m_temps->m_impulseApplied[pointIndex]);
	// Q14: INFERRED: the impulses applied so far of manifolds 1 to 3; never runs here, the game only instantiates MXLENGTH = 1.
	if (MXLENGTH > 1)
	{
		hkSimdFloat32 impulse1; impulse1.load<1>(&m_temps[1].m_impulseApplied[pointIndex]);
		hkSimdFloat32 impulse2; impulse2.load<1>(&m_temps[2].m_impulseApplied[pointIndex]);
		hkSimdFloat32 impulse3; impulse3.load<1>(&m_temps[3].m_impulseApplied[pointIndex]);
		hkVector4f impulses; impulses.set(impulseApplied, impulse1, impulse2, impulse3);
		impulseApplied = hkSimdFloat32::convert(impulses.m_quad);
	}
	hkSimdFloat32 activity; activity.setMax(dv, impulseApplied);
	// Q14: INFERRED: leaves out the manifolds that mask does not select; never runs here, the game only instantiates MXLENGTH = 1.
	if (USE_MASK && MXLENGTH > 1)
	{
		activity.zeroIfFalse(*mask);
	}
	hkBool32 isActive = activity.isGreaterZero();
	// Q14: INFERRED: active if one of the manifolds is; never runs here, the game only instantiates MXLENGTH = 1.
	if (MXLENGTH > 1)
	{
		hkVector4f activityF4; activityF4.m_quad = activity.m_real;
		isActive = activityF4.greaterZero().anyIsSet();
	}
	if (isActive)
	{
		if (CALC_MAX_DV)
		{
			hkVector4f dvF4; dvF4.setAll(dv);
			maxDv->setMax(*maxDv, dvF4);
		}
		hkSimdFloat32 effMass; effMass.load<1>(m_jac->m_contactPointData[pointIndex].m_effectiveMass);
		// Q14: INFERRED: the effective masses of manifolds 1 to 3; never runs here, the game only instantiates MXLENGTH = 1.
		if (MXLENGTH > 1)
		{
			hkVector4f effMassF4; effMassF4.load<MXLENGTH>(m_jac->m_contactPointData[pointIndex].m_effectiveMass);
			effMass.m_real = effMassF4.m_quad;
		}
		hkSimdFloat32 impulse; impulse.setMul(effMass, dv);
		hknpContactSolverFunctions::clipImpulse<MXLENGTH>(m_jac, impulseApplied, impulse, m_sumImpulsesUnclipped);
		m_sumImpulses.add(impulse);
		if (DYNAMIC_B)
		{
			hknpContactSolverFunctions::applyImpulseAB<MXLENGTH>(impulse, m_linear0, angA, angB, m_invInertiaA, m_invInertiaB, m_linVelA, m_linVelB, m_angVelA, m_angVelB);
		}
		else
		{
			hknpContactSolverFunctions::applyImpulseA<MXLENGTH>(impulse, m_linear0, angA, angB, m_invInertiaA, m_linVelA, m_angVelA);
		}
		const hkSimdFloat32 newImpulse = impulse + impulseApplied;
		newImpulse.store<1>(&m_temps->m_impulseApplied[pointIndex]);
		// Q14: INFERRED: the new impulses of manifolds 1 to 3; never runs here, the game only instantiates MXLENGTH = 1.
		if (MXLENGTH > 1)
		{
			hkVector4f newImpulses; newImpulses.m_quad = newImpulse.m_real;
			newImpulses.getComponent<1>().store<1>(&m_temps[1].m_impulseApplied[pointIndex]);
			newImpulses.getComponent<2>().store<1>(&m_temps[2].m_impulseApplied[pointIndex]);
			newImpulses.getComponent<3>().store<1>(&m_temps[3].m_impulseApplied[pointIndex]);
		}
	}
}

// Calls exec<0> to exec<N - 1> of an operation, one per lane of an Mx element.
template <int N>
struct hkMxLoop
{
	template <typename Operation>
	static __forceinline void exec(Operation& operation)
	{
		hkMxLoop<N - 1>::exec(operation);
		operation.template exec<N - 1>();
	}
};

template <>
struct hkMxLoop<0>
{
	template <typename Operation>
	static __forceinline void exec(Operation& operation) {}
};

template <int MXLENGTH>
struct LoadVelocities
{
	hknpSolverVelocity* const* m_solverVel;
	hkMxVectorf<MXLENGTH>* m_linVel;
	hkMxVectorf<MXLENGTH>* m_angVel;
	hkMxVectorf<MXLENGTH>* m_invInertia;

	__forceinline LoadVelocities(hknpSolverVelocity* const* solverVel, hkMxVectorf<MXLENGTH>* linVel, hkMxVectorf<MXLENGTH>* angVel, hkMxVectorf<MXLENGTH>* invInertia)
		: m_solverVel(solverVel), m_linVel(linVel), m_angVel(angVel), m_invInertia(invInertia) {}

	template <int I>
	__forceinline void exec()
	{
		m_solverVel[I]->getLinearVelocity(m_linVel->m_vec.v[I]);
		m_solverVel[I]->getAngularVelocity(m_angVel->m_vec.v[I]);
		m_solverVel[I]->getInvInertia(m_invInertia->m_vec.v[I]);
	}
};

template <int MXLENGTH>
struct SaveVelocities
{
	hknpSolverVelocity* const* m_solverVel;
	const hkMxVectorf<MXLENGTH>* m_linVel;
	const hkMxVectorf<MXLENGTH>* m_angVel;

	__forceinline SaveVelocities(hknpSolverVelocity* const* solverVel, const hkMxVectorf<MXLENGTH>* linVel, const hkMxVectorf<MXLENGTH>* angVel)
		: m_solverVel(solverVel), m_linVel(linVel), m_angVel(angVel) {}

	template <int I>
	__forceinline void exec()
	{
		m_solverVel[I]->setVelocity(m_linVel->m_vec.v[I], m_angVel->m_vec.v[I]);
	}
};

template <int MXLENGTH>
__forceinline void getVelocities(hknpSolverVelocity* const* solverVel, hkMxVectorf<MXLENGTH>& linVel, hkMxVectorf<MXLENGTH>& angVel, hkMxVectorf<MXLENGTH>& invInertia)
{
	LoadVelocities<MXLENGTH> load(solverVel, &linVel, &angVel, &invInertia);
	hkMxLoop<MXLENGTH>::exec(load);
}

template <int MXLENGTH>
__forceinline void setVelocities(const hkMxVectorf<MXLENGTH>& linVel, const hkMxVectorf<MXLENGTH>& angVel, hknpSolverVelocity* const* solverVel)
{
	SaveVelocities<MXLENGTH> save(solverVel, &linVel, &angVel);
	hkMxLoop<MXLENGTH>::exec(save);
}

// Exports the solved impulses back into the contact caches.
template <int MXLENGTH>
struct ExportRhs
{
	const hknpMxContactJacobianBase<MXLENGTH>* m_jac;
	hknpContactSolverTemp* m_temps;
	hkVector4f m_frictionFactor;
	hkFloat32* m_impulsesOut[MXLENGTH];
	hkHalf* m_frictionOut[MXLENGTH];

	template <int I>
	__forceinline void exec()
	{
		if (m_jac->m_manifoldData[I].m_manifoldCache)
		{
			hkFloat32* __restrict impulsesOut = m_impulsesOut[I];
			hkVector4f factor; factor.setBroadcast<I>(m_frictionFactor);
			hkVector4f impulses; impulses.load<4>(m_temps[I].m_impulseApplied);
			impulses.store<4>(impulsesOut);
			factor.store<1, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(m_frictionOut[I]);
		}
	}
};

namespace hknpContactSolverFunctions
{
	// Error of the three friction rows (two linear, one angular): the right hand side minus the current velocity along each row.
	template <int I, typename VELOCITIES>
	__forceinline void calcFrictionImpulse3(const hknpContactFrictionJacobian* __restrict jac, const hknpSolverStep& solverStep, const VELOCITIES& vel, hkVector4f& dv)
	{
		hkVector4f ang0A, ang0B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &ang0A, &ang0B);
		hkVector4f ang1A, ang1B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &ang1A, &ang1B);
		hkVector4f ang2A, ang2B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &ang2A, &ang2B);

		hkVector4f d0; d0.setMul(ang0A, vel.m_angVelA.template getVector<I>());
		hkVector4f d1; d1.setMul(ang1A, vel.m_angVelA.template getVector<I>());
		hkVector4f d2; d2.setMul(ang2A, vel.m_angVelA.template getVector<I>());

		hkVector4f lin0, lin1; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0, &lin1);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			d0.addMul(ang0B, vel.m_angVelB.template getVector<I>());
			d1.addMul(ang1B, vel.m_angVelB.template getVector<I>());
			d2.addMul(ang2B, vel.m_angVelB.template getVector<I>());

			hkVector4f linVel; linVel.setSub(vel.m_linVelA.template getVector<I>(), vel.m_linVelB.template getVector<I>());
			d0.addMul(lin0, linVel);
			d1.addMul(lin1, linVel);
		}
		else
		{
			d0.addMul(lin0, vel.m_linVelA.template getVector<I>());
			d1.addMul(lin1, vel.m_linVelA.template getVector<I>());
		}

		// d0, d1, d2 hold the products of one row each: transpose them, then add the columns.
		{
			const hkQuadFloat32 tmp = _mm_unpacklo_ps(d0.m_quad, d1.m_quad);
			const hkQuadFloat32 columnTmp = _mm_shuffle_ps(_mm_unpackhi_ps(d0.m_quad, d1.m_quad), d2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
			d0.m_quad = _mm_movelh_ps(tmp, d2.m_quad);
			d1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(d0.m_quad, tmp), d2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
			d2.m_quad = columnTmp;
		}
		hkVector4f dots; dots.setAdd(d0, d1);
		dots.add(d2);

		hkVector4f rhs; rhs.load<4>(jac->m_frictionRhs);
		hkVector4f deltaRhs; deltaRhs.load<4>(jac->m_deltaFrictionRhs);
		rhs.addMul(solverStep.m_intregratePositionFactor, deltaRhs);
		dv.setSub(rhs, dots);
	}

	// Applies the three friction impulses (two linear, one angular) to the velocities of the bodies.
	template <int I, typename VELOCITIES>
	__forceinline void applyFrictionImpulse3(const hknpContactFrictionJacobian* jac, VELOCITIES& vel, const hkVector4f& impulse)
	{
		// Q14: the lines for body B stand between the lines for body A in the order of the game's instructions; the order in the original source is not known.
		hkVector4f invInertiaB, dLin0B, dAng0B, linVelB, angVelB, dLin1B, dAng1B, dAng2B;
		hkVector4f lin0, lin1; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0, &lin1);
		hkVector4f ang0A, ang0B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &ang0A, &ang0B);
		hkVector4f invInertiaA; vel.m_invInertiaA.template getVector<I>(invInertiaA);
		hkVector4f dAng0A; dAng0A.setMul(invInertiaA, ang0A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			vel.m_invInertiaB.template getVector<I>(invInertiaB);
			dLin0B.setMul(invInertiaB.getComponent<3>(), lin0);
		}
		hkVector4f dLin0A; dLin0A.setMul(invInertiaA.getComponent<3>(), lin0);
		hkVector4f linVelA; vel.m_linVelA.template getVector<I>(linVelA);
		const hkSimdFloat32 impulse0 = impulse.getComponent<0>();
		linVelA.addMul(impulse0, dLin0A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dAng0B.setMul(invInertiaB, ang0B);
		}
		hkVector4f angVelA; vel.m_angVelA.template getVector<I>(angVelA);
		angVelA.addMul(impulse0, dAng0A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			vel.m_linVelB.template getVector<I>(linVelB);
			linVelB.subMul(impulse0, dLin0B);
			vel.m_angVelB.template getVector<I>(angVelB);
			angVelB.addMul(impulse0, dAng0B);
		}
		hkVector4f ang1A, ang1B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &ang1A, &ang1B);
		hkVector4f dAng1A; dAng1A.setMul(invInertiaA, ang1A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dLin1B.setMul(invInertiaB.getComponent<3>(), lin1);
		}
		hkVector4f dLin1A; dLin1A.setMul(invInertiaA.getComponent<3>(), lin1);
		const hkSimdFloat32 impulse1 = impulse.getComponent<1>();
		linVelA.addMul(impulse1, dLin1A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dAng1B.setMul(invInertiaB, ang1B);
		}
		angVelA.addMul(impulse1, dAng1A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			linVelB.subMul(impulse1, dLin1B);
			angVelB.addMul(impulse1, dAng1B);
		}
		hkVector4f ang2A, ang2B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &ang2A, &ang2B);
		hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jac->m_frictionRadius);
		const hkSimdFloat32 impulse2 = impulse.getComponent<2>();
		const hkSimdFloat32 angImpulse = impulse2 * frictionRadius;
		hkVector4f dAng2A; dAng2A.setMul(invInertiaA, ang2A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dAng2B.setMul(invInertiaB, ang2B);
		}
		angVelA.addMul(angImpulse, dAng2A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			angVelB.addMul(angImpulse, dAng2B);
		}
		vel.m_linVelA.template setVector<I>(linVelA);
		vel.m_angVelA.template setVector<I>(angVelA);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			vel.m_linVelB.template setVector<I>(linVelB);
			vel.m_angVelB.template setVector<I>(angVelB);
		}
	}

	template <int I, typename VELOCITIES, typename EXPORT_RHS>
	__forceinline void calculateAndApplyFriction(VELOCITIES& vel, const hknpContactFrictionJacobian* __restrict jac, const hknpSolverStep& solverStep, EXPORT_RHS& exportRhs)
	{
		if (!vel.m_jac->m_manifoldData[I].m_enableFriction)
		{
			exportRhs.m_frictionFactor(I) = 0.0f;
			return;
		}
		hkSimdFloat32 maxFriction; maxFriction.load<1>(&jac->m_maxFrictionImpulse);
		if (maxFriction <= hkSimdFloat32::getConstant<HK_QUADREAL_0>())
		{
			exportRhs.m_frictionFactor(I) = 0.0f;
			return;
		}

		hkVector4f dv; calcFrictionImpulse3<I, VELOCITIES>(jac, solverStep, vel, dv);
		hkVector4f effMass; effMass.load<4>(jac->m_frictionEffMass);
		hkVector4f impulse; impulse.setMul(effMass, dv);

		const hkSimdFloat32 maxFrictionSqr = maxFriction * maxFriction;
		if (impulse.lengthSquared<3>() > maxFrictionSqr)
		{
			// Q14: the angular error, and below the two largest impulses, are copied first and then multiplied in place; one product each would say the same.
			const hkSimdFloat32 angErrorZ = dv.getComponent<2>();
			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jac->m_frictionRadius);
			hkSimdFloat32 angError = angErrorZ;
			angError.mul(frictionRadius);
			const hkSimdFloat32 angErrorSqr = angError * angError;
			const hkSimdFloat32 linErrorLengthSqr = dv.lengthSquared<2>();
			const hkSimdFloat32 linErrorSqr = linErrorLengthSqr * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
			hkSimdFloat32 errorRatio;
			errorRatio.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linErrorSqr, angErrorSqr);
			hkSimdFloat32 errorRatioMin;
			errorRatioMin.setMin(errorRatio, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			hkSimdFloat32 linShare;
			linShare.setMax(errorRatioMin, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
			const hkSimdFloat32 linImpulseSqr = impulse.lengthSquared<2>();
			hkSimdFloat32 angImpulse = impulse.getComponent<2>();
			const hkSimdFloat32 invLinImpulse = linImpulseSqr.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			const hkSimdFloat32 angPart = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - linShare;
			hkSimdFloat32 angShare;
			angShare.setMax(angPart, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
			hkSimdFloat32 maxLinImpulse = linShare;
			maxLinImpulse.mul(maxFriction);
			hkSimdFloat32 maxAngImpulse = angShare;
			maxAngImpulse.mul(maxFriction);
			const hkSimdFloat32 linScale = maxLinImpulse * invLinImpulse;
			hkSimdFloat32 linFactor;
			linFactor.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linScale);
			angImpulse.setAbs(angImpulse);
			hkSimdFloat32 angScale;
			angScale.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngImpulse, angImpulse);
			hkSimdFloat32 angFactor;
			angFactor.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angScale);
			hkVector4f factors; factors.set(linFactor, linFactor, angFactor, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			impulse.mul(factors);

			if (solverStep.isLastIteration())
			{
				hkSimdFloat32 minFactor; minFactor.setMin(linFactor, angFactor);
				hkSimdFloat32 maxFactor; maxFactor.setMax(linFactor, angFactor);
				const hkSimdFloat32 scaledFactor = minFactor * hkSimdFloat32::getConstant<HK_QUADREAL_15>();
				hkSimdFloat32 frictionFactor; frictionFactor.setMin(scaledFactor, maxFactor);
				frictionFactor.store<1>(&exportRhs.m_frictionFactor(I));
			}
			else
			{
				exportRhs.m_frictionFactor(I) = 0.0f;
			}
		}
		else
		{
			exportRhs.m_frictionFactor(I) = 1.0f;
		}

		applyFrictionImpulse3<I, VELOCITIES>(jac, vel, impulse);
	}
}

// Calls the enabled modifiers after the contact solve of one manifold.
__forceinline void firePostContactSolve(const hknpSimulationThreadContext& tl, hkUint32 enabledModifiers, const hknpModifier::ContactSolverCallbackInput& input, hknpContactSolverTemp* temps, const hkFloat32& frictionFactor)
{
	const hknpModifierManager::ModifierEntries& entries = tl.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE];
	int m = 0;
	do
	{
		if (entries.m_entries[m].m_enabledFlags & enabledModifiers)
		{
			entries.m_entries[m].m_modifier->postContactSolve(tl, input, *reinterpret_cast<const hkVector4f*>(temps->m_impulseApplied), frictionFactor);
		}
	} while (++m < entries.m_numModifiers);
}

// Solves one Mx contact jacobian: normal impulses, friction and, on the last iteration, the callbacks and the export of the impulses.
// Q14: INFERRED: jacPpu, the jacobian in main memory. Both callers pass the same pointer twice and nothing reads it here.
template <int MXLENGTH, int DYNAMIC_B>
__forceinline void solveMxContactJacobian(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
	SolverVelocityPointers<MXLENGTH>& solverVelPtr, const hknpMxContactJacobianBase<MXLENGTH>* jac, const hknpMxContactJacobianBase<MXLENGTH>* jacPpu,
	hknpContactSolverTemp* __restrict temps)
{
	VelocitiesForContactPoints<MXLENGTH, DYNAMIC_B> cp(jac, temps);
	hknpSolverVelocity* const* solverVelA = solverVelPtr.m_solverVelA;
	hknpSolverVelocity* const* solverVelB = solverVelPtr.m_solverVelB;
	getVelocities<MXLENGTH>(solverVelA, cp.m_linVelA, cp.m_angVelA, cp.m_invInertiaA);
	if (DYNAMIC_B)
	{
		getVelocities<MXLENGTH>(solverVelB, cp.m_linVelB, cp.m_angVelB, cp.m_invInertiaB);
	}

	hkVector4f mc; mc.setZero();
	mc.load<MXLENGTH>(jac->m_massChangerData);
	hkVector4f one; one = hkVector4f::getConstant<HK_QUADREAL_1>();
	{
		hkVector4f factor; factor.setAdd(one, mc);
		hkMxRealf<MXLENGTH> massFactor; massFactor.setBroadcast(factor);
		cp.m_invInertiaA.mul(massFactor);
	}
	if (DYNAMIC_B)
	{
		hkVector4f factor; factor.setSub(one, mc);
		hkMxRealf<MXLENGTH> massFactor; massFactor.setBroadcast(factor);
		cp.m_invInertiaB.mul(massFactor);
	}

	cp.m_linear0.moveLoad(jac->m_linear0);
	cp.zeroSumImpulses();
	hkMath::prefetch128(hkAddByteOffsetConst(temps, 128));

	const int numContactPoints = jac->m_maxNumContactPoints;
	int pointIndex;	// Q14: one counter for both loops over the contact points; the original may declare one in each loop
	for (pointIndex = 0; pointIndex < numContactPoints; pointIndex++)
	{
		cp.calculateAndApplyNormalForces<0, 0>(pointIndex, 0, 0);
	}

	// Q14: INFERRED: all manifolds are selected; only the code for more than one manifold reads the mask.
	hkVector4fComparison mask; mask.set<hkVector4ComparisonMask::MASK_XYZW>();
	ExportRhs<MXLENGTH> exporter;
	hknpContactSolverFunctions::calculateAndApplyFriction<0>(cp, &cp.m_jac->m_friction[0], solverStep, exporter);
	// Q14: INFERRED: the friction of manifolds 1 to 3, written for MXLENGTH = 4; never runs here, the game only instantiates MXLENGTH = 1.
	if (MXLENGTH > 1)
	{
		hknpContactSolverFunctions::calculateAndApplyFriction<(MXLENGTH > 1) ? 1 : 0>(cp, &cp.m_jac->m_friction[1], solverStep, exporter);
		hknpContactSolverFunctions::calculateAndApplyFriction<(MXLENGTH > 2) ? 2 : 0>(cp, &cp.m_jac->m_friction[2], solverStep, exporter);
		hknpContactSolverFunctions::calculateAndApplyFriction<(MXLENGTH > 3) ? 3 : 0>(cp, &cp.m_jac->m_friction[3], solverStep, exporter);
	}

	if (cp.m_jac->m_useIncreasedIterations)
	{
		for (int iteration = 0; iteration < 16; iteration++)
		{
			hkVector4f maxDv; maxDv.setZero();
			for (pointIndex = 0; pointIndex < numContactPoints; pointIndex++)
			{
				cp.calculateAndApplyNormalForces<1, 1>(pointIndex, &mask, &maxDv);
			}
			const hkSimdFloat32 threshold = hkSimdFloat32::fromFloat(solverInfo->m_maxApproachSpeedForHighQualitySolver);
			if (maxDv.horizontalMax<MXLENGTH>() < threshold)
			{
				break;
			}
		}
	}

	setVelocities<MXLENGTH>(cp.m_linVelA, cp.m_angVelA, solverVelA);
	if (DYNAMIC_B)
	{
		setVelocities<MXLENGTH>(cp.m_linVelB, cp.m_angVelB, solverVelB);
	}

	if (solverStep.isLastIteration())
	{
		exporter.m_jac = cp.m_jac;
		exporter.m_temps = cp.m_temps;
		hkUint32 enabledModifiers = 0;
		for (int i = 0; i < MXLENGTH; i++)
		{
			hknpManifoldCollisionCache* cache = jac->m_manifoldData[i].m_manifoldCache;
			enabledModifiers |= cp.m_jac->m_manifoldData[i].m_enabledModifiers;
			if (cache)
			{
				exporter.m_impulsesOut[i] = cache->getImpulsesApplied();
				exporter.m_frictionOut[i] = &cache->m_frictionRhsMultiplier;
			}
			else
			{
				exporter.m_impulsesOut[i] = 0;
				exporter.m_frictionOut[i] = 0;
			}
		}

		const int clippedMask = cp.m_sumImpulses.less(cp.m_sumImpulsesUnclipped).getMask();
		if (clippedMask)
		{
			hknpModifier::ContactSolverCallbackInput callbackInput;
			callbackInput.m_jacobian = cp.m_jac;
			callbackInput.m_jacobianPpu = cp.m_jac;
			callbackInput.m_wasClipped = 1;
			for (int i = 0; i < MXLENGTH; i++)
			{
				if (clippedMask & (1 << i))
				{
					callbackInput.m_manifoldIndex = i;
					const hknpContactJacobianTypes::HeaderData& manifold = cp.m_jac->m_manifoldData[i];
					if (manifold.m_manifoldType == 2)
					{
						hknpMotionWeldTOICommand command(manifold.m_bodyIdA, manifold.m_bodyIdB);
						command.m_contactJacobian = callbackInput.m_jacobian;
						command.m_manifoldIndex = hkUint8(callbackInput.m_manifoldIndex);
						command.m_contactSolverType = 1;
						tl.execCommand(command);
					}
					callbackInput.m_manifoldCache = cp.m_jac->m_manifoldData[i].m_manifoldCache;
					const hkFlags<hknpModifierManager::FunctionType, hkUint32> modifierFlags = manifold.m_enabledModifiers;
					if (tl.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED].m_enabledFlags & modifierFlags.get())
					{
						__declspec(align(16)) hkFloat32 sumImpulsesUnclippedF4[MXLENGTH];
						__declspec(align(16)) hkFloat32 sumImpulsesF4[MXLENGTH];
						cp.m_sumImpulses.store<MXLENGTH>(sumImpulsesF4);
						cp.m_sumImpulsesUnclipped.store<MXLENGTH>(sumImpulsesUnclippedF4);
						const hknpModifierManager::ModifierEntries& entries = tl.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED];
						int m = 0;
						do
						{
							if (entries.m_entries[m].m_enabledFlags & modifierFlags.get())
							{
								entries.m_entries[m].m_modifier->postContactImpulseClipped(tl, callbackInput, sumImpulsesUnclippedF4[i], sumImpulsesF4[i]);
							}
						} while (++m < entries.m_numModifiers);
					}
				}
			}
		}

		for (int i = 0; i < MXLENGTH; i++)
		{
			if (tl.m_modifierManager->isEnabled(hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE, enabledModifiers))
			{
				hknpModifier::ContactSolverCallbackInput callbackInput;
				callbackInput.m_jacobian = cp.m_jac;
				callbackInput.m_jacobianPpu = cp.m_jac;
				callbackInput.m_wasClipped = clippedMask != 0;
				callbackInput.m_manifoldIndex = i;
				callbackInput.m_manifoldCache = cp.m_jac->m_manifoldData[i].m_manifoldCache;
			firePostContactSolve(tl, enabledModifiers, callbackInput, TempsOfManifold<MXLENGTH>::get(cp.m_temps, i), exporter.m_frictionFactor(i));
			}
		}

		hkMxLoop<MXLENGTH>::exec(exporter);
	}
}

class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase
{
	class Block;

	class Range
	{
	public:
		Block* m_startBlock;
		hkUint16 m_startByteLocation;
		hkUint16 m_startBlockNumElements;
		int m_numElements;
	};

	class LinkedRange : public Range
	{
	public:
		LinkedRange* m_next;
		hkUint64 m_pad;
	};

	class Reader
	{
	public:
		void setToRange(const Range* range);

		__forceinline const void* access() const { return m_currentByteLocation; }
		template <typename T>
		__forceinline const T* access() const { return reinterpret_cast<const T*>(m_currentByteLocation); }

		template <typename T>
		__forceinline const T* advanceAndAccessNext(int size)
		{
			m_numElementsToReadInThisBlock--;
			if (m_numElementsToReadInThisBlock > 0)
			{
				const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, size);
				m_currentByteLocation = nextLocation;
				return reinterpret_cast<const T*>(nextLocation);
			}
			return static_cast<const T*>(advanceToNewBlock());
		}

		template <typename T>
		__forceinline const T* advanceAndAccessNext() { return advanceAndAccessNext<T>(T::getSizeOfJacobian()); }

	protected:
		const void* advanceToNewBlock();

		const Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};

	class Modifier : public Reader
	{
	public:
		__forceinline void* access() { return const_cast<char*>(m_currentByteLocation); }

		__forceinline void* advanceAndAccessNext(int size)
		{
			m_currentByteLocation = hkAddByteOffsetConst(m_currentByteLocation, size);
			m_numElementsToReadInThisBlock--;
			if (m_numElementsToReadInThisBlock > 0)
			{
				return const_cast<char*>(m_currentByteLocation);
			}
			return advanceToNewBlock();
		}

	protected:
		void* advanceToNewBlock();

		hkThreadLocalBlockStreamAllocator* m_allocator;
	};
}

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	hkUint8 m_solverId;
	hkUint8 m_pad1[15];
};

class hknpCsContactJacRange : public hknpCsJacRange	// Q14: in the original hknpCsJacAndTempsRange stands between the two and holds m_tempsRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
	hkUint64 m_solveStateInfo[2];
};

class hknpSpaceSplitter;
class hknpBody;
class hknpMotion;
class hknpBodyQuality;
class hknpMotionProperties;
struct hknpIdxRange;
class hkBlockStreamAllocator;
class hknpSimulationContext;
struct hknpSolverData;
class hkIntSpaceUtil;
class hknpCsAbstractJacGrid;
class hknpSolverSumVelocity;
class hknpDeactivationState;
class hknpConstraint;

class hknpSolverStepInfo
{
public:
	hkPadSpu<hkBlockStreamAllocator*> m_tempAllocator;
	hkPadSpu<hkBlockStreamAllocator*> m_heapAllocator;
	hknpSimulationContext* m_simulationContext;
	hknpSolverData* m_solverData;
	hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;
	hkPadSpu<const hknpSolverInfo*> m_solverInfo;
	hkPadSpu<const hknpSpaceSplitter*> m_spaceSplitter;
	hkPadSpu<const hkIntSpaceUtil*> m_intSpaceUtil;
	hkPadSpu<hknpIdxRange*> m_motionGridEntriesStart;
	hkPadSpu<hknpBody*> m_bodies;
	hkPadSpu<hknpMotion*> m_motions;
	hkPadSpu<const hknpBodyQuality*> m_qualities;
	hkPadSpu<hknpSolverVelocity*> m_solverVelocities;
	hkPadSpu<const hknpConstraint*> m_constraints;
	hkPadSpu<hknpCsAbstractJacGrid*> m_jacGrids[3];
	hkPadSpu<hknpSolverSumVelocity*> m_solverSumVelocities;
	hkPadSpu<hknpDeactivationState*> m_deactivationStates;
	hkPadSpu<const hknpMotionProperties*> m_motionProperties;
	hkPadSpu<unsigned int> m_numMotionProperties;
	hkPadSpu<const hknpBodyId*> m_dynamicBodyIds;
	hkPadSpu<unsigned int> m_numDynamicBodyIds;
	hkPadSpu<unsigned int*> m_numBodyChunksUpdated;
	unsigned int m_numBodyChunksUpdatedVar;
};

class hknpCsUint8Writer;

// Q14: the base class is inferred from the size and the table slots
class hknpConstraintSolver : public hkReferencedObject
{
public:
	virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** tempsWriter);
	virtual const hknpCsJacRange* solveJacobians(const hknpSimulationThreadContext& tl, const hknpSolverStepInfo& stepInfo, const hknpSolverStep& solverStep, const hknpCsJacRange* jacRange,
		hknpSolverVelocity* __restrict solverVelA, hknpSolverVelocity* __restrict solverVelB, const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB) = 0;

	// Steps every range of the list that belongs to the same solver, returns the first range of another solver.
	template <typename JacRangeType, typename StepFunction>
	__forceinline static const hknpCsJacRange* iterateSolveJacobians(StepFunction stepFunction, const hknpSimulationThreadContext& tl, const hknpSolverStepInfo& stepInfo, const hknpSolverStep& solverStep, const hknpCsJacRange* jacRange,
		hknpSolverVelocity* __restrict solverVelA, hknpSolverVelocity* __restrict solverVelB, const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB)
	{
		const hkUint8 solverId = jacRange->m_solverId;
		do
		{
			if (stepFunction)
			{
				const JacRangeType* range = static_cast<const JacRangeType*>(jacRange);
				stepFunction(tl, stepInfo, solverStep, range, solverVelA, solverVelB, motionEntryA, motionEntryB);
			}
			// Q14: named on its own; the name is our choice
			const hknpCsJacRange* nextRange = static_cast<const hknpCsJacRange*>(jacRange->m_next);
			jacRange = nextRange;
		} while (jacRange && jacRange->m_solverId == solverId);
		return jacRange;
	}
};

class hknpContactConstraintSolver : public hknpConstraintSolver
{
};

class hknpMxContactSolver : public hknpContactConstraintSolver
{
public:
	virtual const hknpCsJacRange* solveJacobians(const hknpSimulationThreadContext& tl, const hknpSolverStepInfo& stepInfo, const hknpSolverStep& solverStep, const hknpCsJacRange* jacRange,
		hknpSolverVelocity* __restrict solverVelA, hknpSolverVelocity* __restrict solverVelB, const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB);

	template <int MXLENGTH>
	static void _stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
		hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* __restrict jacobians, const hkBlockStreamBase::Range* __restrict tempsRange);

	static void stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
		hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* jacobians, const hkBlockStreamBase::Range* tempsRange);

	// Q14: the real name of this step function is not known.
	static void f_8_Impl_solveJacobians(const hknpSimulationThreadContext& tl, const hknpSolverStepInfo& stepInfo, const hknpSolverStep& solverStep, const hknpCsContactJacRange* jacRange,
		hknpSolverVelocity* __restrict solverVelA, hknpSolverVelocity* __restrict solverVelB, const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB);
};

template <int MXLENGTH>
__forceinline void hknpMxContactSolver::_stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
	hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* __restrict jacobians, const hkBlockStreamBase::Range* __restrict tempsRange)
{
	hkBlockStreamBase::Reader jacIterator;
	jacIterator.setToRange(jacobians);
	hkBlockStreamBase::Modifier tempsModifier;
	tempsModifier.setToRange(tempsRange);

	const hknpMxContactJacobianBase<MXLENGTH>* jac = jacIterator.access<hknpMxContactJacobianBase<MXLENGTH> >();
	SolverVelocityPointers<MXLENGTH> solverVelPtr;
	solverVelPtr.m_solverVel[0] = solverVelAStream;
	solverVelPtr.m_solverVel[1] = solverVelBStream;

	hknpContactSolverTemp* temps = static_cast<hknpContactSolverTemp*>(tempsModifier.access());
	while (jac)
	{
		if (solverStep.isFirstIteration())
		{
			ClearTemps<MXLENGTH>::exec(temps);
		}
		const hknpMxContactJacobianBase<MXLENGTH>* nextJac = jacIterator.advanceAndAccessNext<hknpMxContactJacobianBase<MXLENGTH> >();
		if (solverStep.isLastIteration() || !(jac->m_executeLastIterationOnly & 1))
		{
			solverVelPtr.m_jac = jac;	// m_isAnyDynamicB is not cleared: after the first dynamic body B every jacobian takes the first branch
			hkMxLoop<MXLENGTH>::exec(solverVelPtr);
			if (solverVelPtr.m_isAnyDynamicB)
			{
				solveMxContactJacobian<MXLENGTH, 1>(tl, solverInfo, solverStep, solverVelPtr, solverVelPtr.m_jac, solverVelPtr.m_jac, temps);
			}
			else
			{
				solveMxContactJacobian<MXLENGTH, 0>(tl, solverInfo, solverStep, solverVelPtr, solverVelPtr.m_jac, solverVelPtr.m_jac, temps);
			}
		}
		jac = nextJac;
		temps = static_cast<hknpContactSolverTemp*>(tempsModifier.advanceAndAccessNext(MXLENGTH * sizeof(hknpContactSolverTemp)));
	}
}

__forceinline void hknpMxContactSolver::stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
	hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* jacobians, const hkBlockStreamBase::Range* tempsRange)
{
	_stepJacobianBatch<1>(tl, solverInfo, solverStep, solverVelAStream, solverVelBStream, jacobians, tempsRange);
}

__forceinline void hknpMxContactSolver::f_8_Impl_solveJacobians(const hknpSimulationThreadContext& tl, const hknpSolverStepInfo& stepInfo, const hknpSolverStep& solverStep, const hknpCsContactJacRange* jacRange,
	hknpSolverVelocity* __restrict solverVelA, hknpSolverVelocity* __restrict solverVelB, const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB)
{
	const hkBlockStreamBase::Range* tempsRange = &jacRange->m_tempsRange;
	stepJacobianBatch(tl, stepInfo.m_solverInfo, solverStep, solverVelA, solverVelB, jacRange, tempsRange);
}

extern "C" void hknpCheckKeycode();
extern "C" void hknpProcessFlyingColors(hkBool& flyingColors);
extern hkBool DAT_145b06db3;

// src: PC_PDB_2019 0x1417accd0
const hknpCsJacRange* hknpMxContactSolver::solveJacobians(const hknpSimulationThreadContext& tl, const hknpSolverStepInfo& stepInfo, const hknpSolverStep& solverStep, const hknpCsJacRange* jacRange,
	hknpSolverVelocity* __restrict solverVelA, hknpSolverVelocity* __restrict solverVelB, const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB)
{
	if (!DAT_145b06db3)
	{
		hknpCheckKeycode();
		hknpProcessFlyingColors(DAT_145b06db3);
		if (!DAT_145b06db3)
		{
			return 0;
		}
	}
	// Q14: the cast is not needed, iterateSolveJacobians takes the base class and casts each range itself.
	const hknpCsContactJacRange* contactRange = static_cast<const hknpCsContactJacRange*>(jacRange);
	const hknpCsJacRange* nextRange = iterateSolveJacobians<hknpCsContactJacRange>(&f_8_Impl_solveJacobians, tl, stepInfo, solverStep, contactRange, solverVelA, solverVelB, motionEntryA, motionEntryB);
	return nextRange;
}
}   // namespace f4m_1417accd0

// @f4 0x1417b00f0
// `hknpMxContactSolver::allocateTemps'::`2'::Impl::allocateTemps   hknpmxcontactsolver.cpp:92
namespace f4m_1417b0100 {
// src: PC_PDB_2019 0x1417b0100
// hknpMxContactSolver::allocateTemps'::`2'::Impl::allocateTemps(jacobianRange, writer)


struct Base_1417b0100
{
	unsigned char m_auPad00[0x08];
	int           m_i8;           // +0x08
};

struct Writer_1417b0100
{
	Base_1417b0100* m_pBase0;     // +0x00
	void*           m_pData8;     // +0x08
	int             m_i10;        // +0x10
	int             m_i14;        // +0x14
};

struct Range_1417b0100
{
	void*          m_pData0;      // +0x00
	unsigned short m_u8;          // +0x08
	unsigned short m_uA;          // +0x0a
	int            m_iC;          // +0x0c
};

struct C_1417b0100
{
	unsigned char   m_auPad000[0x0c];
	int             m_iC;         // +0x0c
	unsigned char   m_auPad010[0x20];
	Range_1417b0100 m_range30;    // +0x30
};

extern "C" void hkBlockStreamBase_Writer_batchReserveAndAdvance(Writer_1417b0100* apWriter, int aiValue, int aiCount);
extern "C" void hkBlockStreamBase_Range_setEndPoint(Range_1417b0100* apRange, const Writer_1417b0100* apWriter);

// The range head keeps only the low words of the writer's two 32-bit counters.
void f_2_Impl_allocateTemps(C_1417b0100* apThis, Writer_1417b0100* apWriter)
{
	void* pData = apWriter->m_pData8;
	unsigned short uWord10 = (unsigned short)apWriter->m_i10;
	unsigned short uWord14 = (unsigned short)apWriter->m_i14;
	int iCount = -(apWriter->m_pBase0->m_i8 + apWriter->m_i14);

	Range_1417b0100& kRange = apThis->m_range30;
	kRange.m_pData0 = pData;
	kRange.m_u8 = uWord10;
	kRange.m_uA = uWord14;
	kRange.m_iC = iCount;

	hkBlockStreamBase_Writer_batchReserveAndAdvance(apWriter, apThis->m_iC, 16);

	hkBlockStreamBase_Range_setEndPoint(&apThis->m_range30, apWriter);
}
}   // namespace f4m_1417b0100

// @f4 0x1417b02e0
// hknpContactSolverSetup_setRhsSubLastVelocity<4,1>   hknpmxcontactsolversetup.inl:370
namespace f4m_1417b02f0 {
// src: PC_PDB_2019 0x1417b02f0

// Q14: hknpContactSolverSetup_setRhsSubLastVelocity<4,1>; that name belongs to its twin 0x14191f8f0 (one name, one address).
void hknpContactSolverSetup_setRhsSubLastVelocity_f(
    const hkVector4f& linear0,
    const hkMxVectorf<4>& angular0,
    const hkMxVectorf<4>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkMxSinglef<4> aLast;
    aLast.setVector(mALastAngularVelocity);

    hkMxSinglef<4> bLast;
    bLast.setVector(mBLastAngularVelocity);

    hkMxVectorf<4> b;
    b.setMul(angular1, bLast);

    hkMxVectorf<4> c;
    c.setAddMul(b, angular0, aLast);

    hkVector4f vel;
    vel.setSub(mALastLinearVelocity, mBLastLinearVelocity);

    hkMxSinglef<4> v;
    v.setVector(vel);

    hkMxSinglef<4> l0;
    l0.setVector(linear0);

    c.addMul(v, l0);

    hkVector4f sc;
    c.horizontalAdd<3>(sc);
    updatedRhs.setAdd(sc, rhs);
}
}   // namespace f4m_1417b02f0

// @f4 0x1417b03d0
// hknpContactSolverSetup_buildFrictionJacobian<0>   hknpmxcontactsolversetup.inl:61
namespace f4m_1417b03e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkBlockStreamBase
{
    struct Block;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpSolverIdDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterial;

// src: PDB 1.10.155 (class, bases, members and size)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class, bases, members and size)
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class, members, the method and its parameter name, and size)
class hknpMotion
{
public:
    void getInverseInertiaLocal(hkVector4f& invInertiaOut) const { invInertiaOut.load<4>(m_inverseInertia); }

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
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PDB 1.10.155 (class, members, the method and size)
struct hkcdManifold4
{
    hkSimdFloat32 getMinimumDistance() const { return hkSimdFloat32::fromFloat(m_minimumDistance); }

    int m_numPoints;
    float m_minimumDistance;
    unsigned int unk08;
    unsigned int unk0c;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpManifoldCollisionCache
{
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned char m_type;
    unsigned char m_sizeDiv16;
    unsigned short unk0a;
    unsigned short m_linearTim;
    unsigned short m_qualityFlagsOrTriggerFlags;
    unsigned char m_vertexIds[4];
    unsigned char m_dimAb;
    unsigned char m_propertyKeysUsed;
    unsigned short m_shapeBmaterialId;
    unsigned int m_propertyOffsets;
    unsigned int unk1c;
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    unsigned char m_solverInfoFlags;
    int m_collisionFlags;
    void* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    unsigned int unk3c;
    hkVector4f m_integratedFrictionRhs;
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpManifold : public hkcdManifold4
{
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    unsigned __int64 unkb8;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

// src: PDB 1.10.155 (class, the nested class, members and size)
class hknpMxContactSolverSetup
{
public:
    struct BuildConfig
    {
        hkRotationf m_wRmotionA;
        hkRotationf m_wRmotionB;
        unsigned int m_mergeFriction;
        int m_numPoints;
        float m_previousImpulses;
        unsigned int unk6c;
        hkVector4f m_contactAvgPosition;
        hkVector4f m_contactAvgNormal;
        hkVector4f m_M2;
    };
};

namespace hknpContactJacobianTypes
{

// src: PDB 1.10.155 (class, members and size)
struct HeaderData
{
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    unsigned char m_cellIndexA;
    unsigned char m_cellIndexB;
    unsigned char m_manifoldType;
    unsigned char m_isLinkFlipped;
    unsigned char m_numContactPoints;
    unsigned char m_frictionEnabled;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_padding;
    int m_enabledModifiers;
    float m_contactPointMinusComA_DotNormal;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
};

// src: PDB 1.10.155 (class, members and size)
struct ContactPointData
{
    hkHalf m_angular[1][8];
    float m_effectiveMass[1];
    float m_rhs[1];
    unsigned __int64 unk18;
};

} // namespace hknpContactJacobianTypes

// src: PDB 1.10.155 (class, members and size)
struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius[1];
    float m_frictionRhs[3];
    float m_maxFrictionImpulse[1];
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    unsigned __int64 unk28;
    hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

// src: PDB 1.10.155 (class, members and size)
struct hknpMxContactJacobian
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[1];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[1];
    unsigned __int64 unk38;
    float m_massChangerData[1];
    unsigned int unk44;
    unsigned __int64 unk48;
    hkVector4f m_linear0[1];
    hknpContactJacobianTypes::ContactPointData m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[1];
};

namespace hknpMxContactSolver {
template <int N>
void hknpContactSolverSetup_buildFrictionJacobian(const hknpSolverInfo& solverInfo, const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly, const hknpManifold* manifold, char* manifoldCacheBuffer, const hknpMxContactSolverSetup::BuildConfig& buildConfig, hknpMxContactJacobian* __restrict mxJacobian, hknpMxContactJacobian* mxJacobianOnPpu, int indexOfManifoldInJacobian, const hknpMotion& motionA, const hknpMotion& motionB, const hkVector4f& avgPosition, const hkVector4f& avgNormalInWorld, const hkSimdFloat32& contactRadius, const hkSimdFloat32& previousNormalImpulse);


// src: PC_PDB_2019 0x1417b03e0
template <>
void hknpContactSolverSetup_buildFrictionJacobian<0>(const hknpSolverInfo& solverInfo, const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly, const hknpManifold* manifold, char* manifoldCacheBuffer, const hknpMxContactSolverSetup::BuildConfig& buildConfig, hknpMxContactJacobian* __restrict mxJacobian, hknpMxContactJacobian* mxJacobianOnPpu, int indexOfManifoldInJacobian, const hknpMotion& motionA, const hknpMotion& motionB, const hkVector4f& avgPosition, const hkVector4f& avgNormalInWorld, const hkSimdFloat32& contactRadius, const hkSimdFloat32& previousNormalImpulse)
{

    hkVector4f friction0Lin0;
    hkVector4f friction1Lin0;
    hkVector4fUtil::calculatePerpendicularNormalizedVectors<false>(avgNormalInWorld, friction0Lin0, friction1Lin0);
    hknpContactFrictionJacobian* __restrict frictionJac = &mxJacobian->m_friction[0];

    hkVector4f invInertia;
    motionA.getInverseInertiaLocal(invInertia);
    hkVector4f invInertiaB;
    motionB.getInverseInertiaLocal(invInertiaB);

    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    {
        hkSimdFloat32 friction;
        if (manifoldCache)
        {
            hkSimdFloat32 frictionRhsMultiplier;
            frictionRhsMultiplier.setFromHalf(manifoldCache->m_frictionRhsMultiplier);
            friction.load<1>(&manifoldCache->m_friction);
            const hkSimdFloat32 prevImpulsePerStep = hkSimdFloat32::fromFloat(solverInfo.m_invNumSteps) * hkSimdFloat32::fromFloat(solverInfo.m_invNumMicroSteps) * previousNormalImpulse;
            hkSimdFloat32 extraStatic;
            extraStatic.load<1>(&manifoldCache->m_staticFrictionExtra);
            friction = (friction + extraStatic * frictionRhsMultiplier) * prevImpulsePerStep;
        }
        else
        {
            hkVector4f sumInvInertia;
            sumInvInertia.setAdd(invInertia, invInertiaB);
            hkSimdFloat32 effMass;
            effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(sumInvInertia.getW());
            hkSimdFloat32 accPerSubStep; accPerSubStep.setMul(hkSimdFloat32::fromFloat(solverInfo.m_nominalGravityLength), solverInfo.m_subStepDeltaTime);
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                friction.load<1>(&cdCacheForFrictionAndRestitutionOnly->m_friction);
            }
            else
            {
                friction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
            }
            friction.mul(accPerSubStep * effMass);
            manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
        }
        friction.store<1>(frictionJac->m_maxFrictionImpulse);
    }

    const hkSimdFloat32 minDistance = manifold->getMinimumDistance();
    hkVector4f comA;
    comA.setAdd(manifold->m_comAOffset, motionA.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(minDistance, manifold->m_normal);
    hkVector4f comB;
    comB.setAdd(manifold->m_comBOffset, motionB.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);
    contactRadius.store<1>(frictionJac->m_frictionRadius);

    hkMxVectorf<3> angA;
    hkMxVectorf<3> angB;
    {
        const hkVector4f& f1 = friction1Lin0;
        const hkVector4f& f0 = friction0Lin0;
        hkVector4f f1p; f1p.setPermutation<hkVectorPermutation::YZXW>(f1);
        hkVector4f r0p; r0p.setPermutation<hkVectorPermutation::YZXW>(massCenterRelative0);
        hkVector4f r1p; r1p.setPermutation<hkVectorPermutation::YZXW>(massCenterRelative1);
        hkVector4f t;
        t.setCross(massCenterRelative0, f0); angA.setVector<0>(t);
        {
            hkVector4f c0; c0.setMul(f1p, massCenterRelative0);
            hkVector4f c1; c1.setMul(r0p, f1);
            hkVector4f d; d.setSub(c0, c1);
            t.setPermutation<hkVectorPermutation::YZXW>(d);
            angA.setVector<1>(t);
        }
        angA.setVector<2>(avgNormalInWorld);
        t.setCross(f0, massCenterRelative1); angB.setVector<0>(t);
        {
            hkVector4f c0; c0.setMul(r1p, f1);
            hkVector4f c1; c1.setMul(f1p, massCenterRelative1);
            hkVector4f d; d.setSub(c0, c1);
            t.setPermutation<hkVectorPermutation::YZXW>(d);
            angB.setVector<1>(t);
        }
        t.setNeg<4>(avgNormalInWorld); angB.setVector<2>(t);
    }
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA), angA, angA);
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB), angB, angB);
    angA.zeroComponent<3>();
    angB.zeroComponent<3>();

    {
        hkMxHalf8<3> frictionAng;
        frictionAng.pack(angA, angB);
        frictionAng.scatter<16>(frictionJac->m_friction0Ang01);
    }

    mxJacobian->m_manifoldData[0].m_frictionEnabled = 1;
    hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;

    {
        hkMxVectorf<1> lin0;
        lin0.setVector<0>(friction0Lin0);
        hkMxVectorf<1> lin1;
        lin1.setVector<0>(friction1Lin0);
        reinterpret_cast<hkMxHalf8<1>*>(frictionJac->m_friction01Lin0)->pack(lin0, lin1);
    }

    angA.mul(angA);
    angA.mul(hkMxSinglef<3>(invInertia));
    hkVector4f sumInvInertia;
    sumInvInertia.setAdd(invInertia, invInertiaB);
    angB.mul(angB);
    angB.mul(hkMxSinglef<3>(invInertiaB));
    angA.add(angB);
    hkMxVectorf<3> jac;
    {
        hkVector4f d;
        d.setXYZ_W(angA.getVector<0>(), sumInvInertia); jac.setVector<0>(d);
        d.setXYZ_W(angA.getVector<1>(), sumInvInertia); jac.setVector<1>(d);
        d = angA.getVector<2>(); d.zeroComponent<3>(); d.mul(contactRadius); jac.setVector<2>(d);
    }
    hkVector4f jacDiag;
    jac.horizontalAdd<4>(jacDiag);
    jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f frictionEffMass;
    frictionEffMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jacDiag);
    frictionEffMass.mul(solverInfo.m_damping);

    hkSimdFloat32 frictionAngularRhs = frictionRhs.getW();
    hkVector4f angVelA;
    {
        const hkVector4f& c0 = buildConfig.m_wRmotionA.getColumn<0>();
        const hkVector4f& c1 = buildConfig.m_wRmotionA.getColumn<1>();
        const hkVector4f& c2 = buildConfig.m_wRmotionA.getColumn<2>();
        const hkVector4f& b = motionA.m_previousStepAngularVelocity;
        hkVector4f b0; b0.setBroadcast<0>(b);
        hkVector4f b1; b1.setBroadcast<1>(b);
        hkVector4f b2; b2.setBroadcast<2>(b);
        hkVector4f r0; r0.setMul(c0, b0);
        hkVector4f r1; r1.setMul(c1, b1);
        hkVector4f r2; r2.setMul(c2, b2);
        r0.add(r1);
        angVelA.setAdd(r0, r2);
    }
    hkVector4f angVelB; hkVector4fUtil::rotatePoints(buildConfig.m_wRmotionB, &motionB.m_previousStepAngularVelocity, 1, &angVelB);
    hkVector4f deltaRhs; deltaRhs.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
    hkVector4f tmp0; tmp0.setCross(angVelA, massCenterRelative0);
    deltaRhs.add(tmp0);
    hkVector4f tmp1; tmp1.setCross(angVelB, massCenterRelative1);
    deltaRhs.sub(tmp1);
    hkVector4f diffAngularVelocity; diffAngularVelocity.setSub(angVelA, angVelB);
    hkSimdFloat32 frictionRhsMultiplier; frictionRhsMultiplier.setFromHalf(manifoldCache->m_frictionRhsMultiplier);
    frictionRhs.addMul(deltaRhs, solverInfo.m_deltaTime);
    frictionRhs.mul(frictionRhsMultiplier);
    frictionRhs.subMul(avgNormalInWorld, frictionRhs.dot<3>(avgNormalInWorld));
    const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
    const hkVector4f& tangentDir1 = friction1Lin0;
    const hkSimdFloat32& frictionRhsFactor = solverInfo.m_frictionRhsFactor;
    const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(tangentDir1) * frictionRhsFactor;
    frictionAngularRhs.addMul(diffAngularVelocity.dot<3>(avgNormalInWorld), solverInfo.m_deltaTime);
    frictionAngularRhs.mul(frictionRhsMultiplier);
    frictionRhs.setXYZ_W(frictionRhs, frictionAngularRhs);
    const hkSimdFloat32 frictionRhsForSolver2 = frictionAngularRhs * solverInfo.m_frictionRhsFactor;
    frictionEffMass.store<3>(frictionJac->m_frictionEffMass);
    frictionRhsForSolver0.store<1>(&frictionJac->m_frictionRhs[0]);
    frictionRhsForSolver1.store<1>(&frictionJac->m_frictionRhs[1]);
    frictionRhsForSolver2.store<1>(&frictionJac->m_frictionRhs[2]);
    manifoldCache->m_integratedFrictionRhs = frictionRhs;
}
}
}   // namespace f4m_1417b03e0

// @f4 0x1417b0d90
// hknpContactSolverFunctions::calcFrictionImpulse3<0,VelocitiesForContactPoints<1,1> >   hknpmxcontactsolver.inl:508
namespace f4m_1417b0da0 {
struct hknpSolverStep
{
    hkSimdFloat32 m_rhsFactor;          // 0x00
    hkSimdFloat32 m_frictionRhsFactor;  // 0x10
    uint32_t m_flags;                   // 0x20
};

struct hknpContactSolverTemp;
template <int NumContactPoints> struct hknpMxContactJacobianBase;

struct hknpContactFrictionJacobian
{
    hkFloat32 m_frictionEffMass[3];                     // 0x00
    hkFloat32 m_frictionRadius[1];                      // 0x0c
    hkFloat32 m_frictionRhs[3];                         // 0x10
    hkFloat32 m_maxFrictionImpulse[1];                  // 0x1c
    hkHalf m_deltaFrictionRhs[3];                       // 0x20
    hkHalf m_padding;                                   // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];   // 0x30
    hkHalf m_friction0Ang01[8];                         // 0x40
    hkHalf m_friction1Ang01[8];                         // 0x50
    hkHalf m_frictionAngularAng01[8];                   // 0x60
};

template <int NumBodiesA, int NumBodiesB>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<1>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVectorf<1> m_linear0;                   // 0x20
    hkMxVectorf<1> m_linearVelocityA;           // 0x30
    hkMxVectorf<1> m_angularVelocityA;          // 0x40
    hkMxVectorf<1> m_invInertiaA;               // 0x50
    hkMxVectorf<1> m_linearVelocityB;           // 0x60
    hkMxVectorf<1> m_angularVelocityB;          // 0x70
    hkMxVectorf<1> m_invInertiaB;               // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xa0
};

namespace hknpContactSolverFunctions
{
    template <int Flags, typename Velocities>
    void calcFrictionImpulse3(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const Velocities& cp,
        hkVector4f& dvOut);

    // src: PC_PDB_2019 0x1417b0da0
    template <>
    void calcFrictionImpulse3<0, VelocitiesForContactPoints<1, 1> >(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const VelocitiesForContactPoints<1, 1>& cp,
        hkVector4f& dvOut)
    {
        hkVector4f friction0Ang0, friction0Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

        hkVector4f friction1Ang0, friction1Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

        hkVector4f vel2v, friction2Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &vel2v, &friction2Ang1);

        hkVector4f angularVelocityA = cp.m_angularVelocityA.getVector<0>();

        hkVector4f vel0v;
        vel0v.setMul(angularVelocityA, friction0Ang0);

        hkVector4f vel1v;
        vel1v.setMul(angularVelocityA, friction1Ang0);

        vel2v.setMul(vel2v, angularVelocityA);

        // Q14: unpack linear friction rows before body-B multiplies so MSVC keeps the 5-XMM frame and prologue schedule
        hkVector4f friction0Lin, friction1Lin;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &friction0Lin, &friction1Lin);

        // Q14: explicit setMul + add temporaries prevent MSVC from hoisting lin0 ahead of body-B friction0 and swapping vel1v's final addps
        hkVector4f angularVelocityB = cp.m_angularVelocityB.getVector<0>();
        hkVector4f b0;
        b0.setMul(angularVelocityB, friction0Ang1);
        vel0v.add(b0);

        hkVector4f b1;
        b1.setMul(angularVelocityB, friction1Ang1);
        vel1v.add(b1);

        hkVector4f b2;
        b2.setMul(angularVelocityB, friction2Ang1);
        vel2v.add(b2);

        hkVector4f c;
        c.setSub(cp.m_linearVelocityA.getVector<0>(), cp.m_linearVelocityB.getVector<0>());

        hkVector4f l0;
        l0.setMul(friction0Lin, c);
        vel0v.add(l0);

        hkVector4f l1;
        l1.setMul(friction1Lin, c);
        vel1v.add(l1);

        // HK_TRANSPOSE3f(vel0v, vel1v, vel2v)
        {
            const hkQuadFloat32 _tmp = _mm_unpacklo_ps(vel0v.m_quad, vel1v.m_quad);
            const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(vel0v.m_quad, vel1v.m_quad), vel2v.m_quad, 0xe4);
            vel0v.m_quad = _mm_movelh_ps(_tmp, vel2v.m_quad);
            vel1v.m_quad = _mm_shuffle_ps(_mm_movehl_ps(vel0v.m_quad, _tmp), vel2v.m_quad, 0xd4);
            vel2v.m_quad = _ctmp;
        }

        vel0v.add(vel1v);
        hkVector4f vel;
        vel.setAdd(vel2v, vel0v);

        hkVector4f frictionRhs;
        frictionRhs.load<4>(jac->m_frictionRhs);

        hkVector4f deltaFrictionRhs;
        deltaFrictionRhs.load<4>(jac->m_deltaFrictionRhs);

        frictionRhs.addMul(deltaFrictionRhs, solverStep.m_frictionRhsFactor);
        dvOut.setSub(frictionRhs, vel);
    }
}
}   // namespace f4m_1417b0da0

// @f4 0x1417b0ec0
// hknpContactSolverFunctions::applyFrictionImpulse3<0,VelocitiesForContactPoints<1,1> >   hknpmxcontactsolver.inl:566
namespace f4m_1417b0ed0 {
// src: PDB 1.10.155 (member, the size, 0x10)
struct hknpContactSolverTemp
{
	float m_impulseApplied[4][1];
};

// src: PDB 1.10.155 (members, the size, 0x30)
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;
};

// src: PDB 1.10.155 (members, the size, 0x70)
struct hknpContactFrictionJacobian
{
	float m_frictionEffMass[3];
	float m_frictionRadius[1];
	float m_frictionRhs[3];
	float m_maxFrictionImpulse[1];
	hkHalf m_deltaFictionRhs[3];
	hkHalf m_padding;
	__declspec(align(16)) hkHalf m_friction01Lin0[8];
	hkHalf m_friction0Ang01[8];
	hkHalf m_friction1Ang01[8];
	hkHalf m_frictionAngularAng01[8];
};

template <int PointCount>
struct hknpMxContactJacobianBase;

// src: PDB 1.10.155 (members, the size of the 1, 1 instance, 0xb0)
template <int FirstPointCount, int SecondPointCount>
struct VelocitiesForContactPoints
{
	const hknpMxContactJacobianBase<1>* m_jac;
	int m_jacobianId;
	hknpContactSolverTemp* m_temps;
	hkMxVectorf<1> m_linear0;
	hkMxVectorf<1> m_linearVelocityA;
	hkMxVectorf<1> m_angularVelocityA;
	hkMxVectorf<1> m_invInertiaA;
	hkMxVectorf<1> m_linearVelocityB;
	hkMxVectorf<1> m_angularVelocityB;
	hkMxVectorf<1> m_invInertiaB;
	hkSimdFloat32 m_sumImpulses;
	hkSimdFloat32 m_sumImpulsesUnclipped;
};

// src: PDB 1.10.155 (the friction-impulse function template)
struct hknpContactSolverFunctions
{
	template <int FrictionIndex, class Velocities>
	static void applyFrictionImpulse3(const hknpContactFrictionJacobian* jac, const hknpSolverStep& solverStep, Velocities& cp, const hkVector4f& impulse, hknpContactSolverTemp* temps);
};

// src: PDB 1.10.155 0x1417b0ed0
template <>
void hknpContactSolverFunctions::applyFrictionImpulse3<0, VelocitiesForContactPoints<1, 1> >(const hknpContactFrictionJacobian* jac, const hknpSolverStep& solverStep, VelocitiesForContactPoints<1, 1>& cp, const hkVector4f& impulse, hknpContactSolverTemp* temps)
{
	hkVector4f lin0Lin0;
	hkVector4f lin1Lin0;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0Lin0, &lin1Lin0);

	hkVector4f friction0Ang0;
	hkVector4f friction0Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

	hkVector4f invInertiaA;
	invInertiaA = cp.m_invInertiaA.getVector<0>();
	hkVector4f invInertiaB;
	invInertiaB = cp.m_invInertiaB.getVector<0>();
	hkVector4f linearVelocityB;
	linearVelocityB = cp.m_linearVelocityB.getVector<0>();
	hkVector4f angularVelocityA;
	angularVelocityA = cp.m_angularVelocityA.getVector<0>();
	hkVector4f linearVelocityA;
	linearVelocityA = cp.m_linearVelocityA.getVector<0>();
	hkVector4f angularVelocityB;
	angularVelocityB = cp.m_angularVelocityB.getVector<0>();

	hkSimdFloat32 imp0;
	imp0 = impulse.getComponent<0>();

	friction0Ang0.mul(invInertiaA);

	hkVector4f lin0;
	lin0.setBroadcast<3>(invInertiaA);
	lin0.mul(lin0Lin0);
	lin0.mul(imp0);
	linearVelocityA.add(lin0);

	friction0Ang0.mul(imp0);
	angularVelocityA.add(friction0Ang0);

	friction0Ang1.mul(invInertiaB);

	hkVector4f lin1;
	lin1.setBroadcast<3>(invInertiaB);
	lin1.mul(lin0Lin0);
	lin1.mul(imp0);
	linearVelocityB.sub(lin1);

	friction0Ang1.mul(imp0);
	angularVelocityB.add(friction0Ang1);

	hkVector4f friction1Ang0;
	hkVector4f friction1Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

	hkSimdFloat32 imp1;
	imp1 = impulse.getComponent<1>();

	friction1Ang0.mul(invInertiaA);

	lin0.setBroadcast<3>(invInertiaA);
	lin0.mul(lin1Lin0);
	lin0.mul(imp1);
	linearVelocityA.add(lin0);

	friction1Ang0.mul(imp1);
	angularVelocityA.add(friction1Ang0);

	friction1Ang1.mul(invInertiaB);

	lin1.setBroadcast<3>(invInertiaB);
	lin1.mul(lin1Lin0);
	lin1.mul(imp1);
	linearVelocityB.sub(lin1);

	friction1Ang1.mul(imp1);
	angularVelocityB.add(friction1Ang1);

	hkVector4f friction2Ang0;
	hkVector4f friction2Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &friction2Ang0, &friction2Ang1);

	hkSimdFloat32 frictionRadius;
	frictionRadius.load<1>(jac->m_frictionRadius);

	hkSimdFloat32 imp2;
	imp2 = impulse.getComponent<2>();
	imp2.mul(frictionRadius);

	friction2Ang0.mul(invInertiaA);
	friction2Ang0.mul(imp2);
	angularVelocityA.add(friction2Ang0);

	friction2Ang1.mul(invInertiaB);
	friction2Ang1.mul(imp2);
	angularVelocityB.add(friction2Ang1);

	cp.m_linearVelocityA.setVector<0>(linearVelocityA);
	cp.m_angularVelocityA.setVector<0>(angularVelocityA);
	cp.m_linearVelocityB.setVector<0>(linearVelocityB);
	cp.m_angularVelocityB.setVector<0>(angularVelocityB);
}
}   // namespace f4m_1417b0ed0

// @f4 0x1417b10b0
// hknpContactSolverFunctions::calcFrictionImpulse3<0,VelocitiesForContactPoints<1,0> >   hknpmxcontactsolver.inl:508
namespace f4m_1417b10c0 {
struct hknpSolverStep
{
    hkSimdFloat32 m_rhsFactor;          // 0x00
    hkSimdFloat32 m_frictionRhsFactor;  // 0x10
    uint32_t m_flags;                   // 0x20
};

struct hknpContactSolverTemp;
template <int NumContactPoints> struct hknpMxContactJacobianBase;

struct hknpContactFrictionJacobian
{
    hkFloat32 m_frictionEffMass[3];                     // 0x00
    hkFloat32 m_frictionRadius[1];                      // 0x0c
    hkFloat32 m_frictionRhs[3];                         // 0x10
    hkFloat32 m_maxFrictionImpulse[1];                  // 0x1c
    hkHalf m_deltaFrictionRhs[3];                       // 0x20
    hkHalf m_padding;                                   // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];   // 0x30
    hkHalf m_friction0Ang01[8];                         // 0x40
    hkHalf m_friction1Ang01[8];                         // 0x50
    hkHalf m_frictionAngularAng01[8];                   // 0x60
};

template <int NumBodiesA, int NumBodiesB>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<1>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVectorf<1> m_linear0;                   // 0x20
    hkMxVectorf<1> m_linearVelocityA;           // 0x30
    hkMxVectorf<1> m_angularVelocityA;          // 0x40
    hkMxVectorf<1> m_invInertiaA;               // 0x50
    hkMxVectorf<1> m_linearVelocityB;           // 0x60
    hkMxVectorf<1> m_angularVelocityB;          // 0x70
    hkMxVectorf<1> m_invInertiaB;               // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xa0
};

namespace hknpContactSolverFunctions
{
    template <int Flags, typename Velocities>
    void calcFrictionImpulse3(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const Velocities& cp,
        hkVector4f& dvOut);

    // src: PC_PDB_2019 0x1417b10c0
    template <>
    void calcFrictionImpulse3<0, VelocitiesForContactPoints<1, 0> >(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const VelocitiesForContactPoints<1, 0>& cp,
        hkVector4f& dvOut)
    {
        hkVector4f friction0Ang0, friction0Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

        hkVector4f friction1Ang0, friction1Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

        hkVector4f friction2Ang0, friction2Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &friction2Ang0, &friction2Ang1);

        hkVector4f angularVelocityA = cp.m_angularVelocityA.getVector<0>();

        hkVector4f vel0v;
        vel0v.setMul(angularVelocityA, friction0Ang0);

        hkVector4f vel1v;
        vel1v.setMul(angularVelocityA, friction1Ang0);

        hkVector4f vel2v;
        vel2v.setMul(friction2Ang0, angularVelocityA);

        hkVector4f friction0Lin, friction1Lin;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &friction0Lin, &friction1Lin);

        vel0v.addMul(friction0Lin, cp.m_linearVelocityA.getVector<0>());
        vel1v.addMul(friction1Lin, cp.m_linearVelocityA.getVector<0>());

        // HK_TRANSPOSE3f(vel0v, vel1v, vel2v)
        {
            const hkQuadFloat32 _tmp = _mm_unpacklo_ps(vel0v.m_quad, vel1v.m_quad);
            const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(vel0v.m_quad, vel1v.m_quad), vel2v.m_quad, 0xe4);
            vel0v.m_quad = _mm_movelh_ps(_tmp, vel2v.m_quad);
            vel1v.m_quad = _mm_shuffle_ps(_mm_movehl_ps(vel0v.m_quad, _tmp), vel2v.m_quad, 0xd4);
            vel2v.m_quad = _ctmp;
        }

        vel0v.add(vel1v);
        hkVector4f vel;
        vel.setAdd(vel2v, vel0v);

        hkVector4f frictionRhs;
        frictionRhs.load<4>(jac->m_frictionRhs);

        hkVector4f deltaFrictionRhs;
        deltaFrictionRhs.load<4>(jac->m_deltaFrictionRhs);

        frictionRhs.addMul(deltaFrictionRhs, solverStep.m_frictionRhsFactor);
        dvOut.setSub(frictionRhs, vel);
    }
}
}   // namespace f4m_1417b10c0

// @f4 0x1417b1160
// hknpContactSolverFunctions::applyFrictionImpulse3<0,VelocitiesForContactPoints<1,0> >   hknpmxcontactsolver.inl:566
namespace f4m_1417b1170 {
struct hknpSolverStep;
struct hknpContactSolverTemp;
template <int NumContactPoints> struct hknpMxContactJacobianBase;

struct hknpContactFrictionJacobian
{
    hkFloat32 m_frictionEffMass[3];                     // 0x00
    hkFloat32 m_frictionRadius[1];                      // 0x0c
    hkFloat32 m_frictionRhs[3];                         // 0x10
    hkFloat32 m_maxFrictionImpulse[1];                  // 0x1c
    hkHalf m_deltaFrictionRhs[3];                       // 0x20
    hkHalf m_padding;                                   // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];   // 0x30
    hkHalf m_friction0Ang01[8];                         // 0x40
    hkHalf m_friction1Ang01[8];                         // 0x50
    hkHalf m_frictionAngularAng01[8];                   // 0x60
};

template <int NumBodiesA, int NumBodiesB>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<1>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVectorf<1> m_linear0;                   // 0x20
    hkMxVectorf<1> m_linearVelocityA;           // 0x30
    hkMxVectorf<1> m_angularVelocityA;          // 0x40
    hkMxVectorf<1> m_invInertiaA;               // 0x50
    hkMxVectorf<1> m_linearVelocityB;           // 0x60
    hkMxVectorf<1> m_angularVelocityB;          // 0x70
    hkMxVectorf<1> m_invInertiaB;               // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xa0
};

namespace hknpContactSolverFunctions
{
    template <int Flags, typename Velocities>
    void applyFrictionImpulse3(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        Velocities& cp,
        const hkVector4f& impulse,
        hknpContactSolverTemp* temps);

    // src: PC_PDB_2019 0x1417b1170
    template <>
    void applyFrictionImpulse3<0, VelocitiesForContactPoints<1, 0> >(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        VelocitiesForContactPoints<1, 0>& cp,
        const hkVector4f& impulse,
        hknpContactSolverTemp* temps)
    {
        hkVector4f lin0Lin0, lin1Lin0;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0Lin0, &lin1Lin0);

        hkVector4f friction0Ang0, friction0Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

        const hkVector4f invInertiaA = cp.m_invInertiaA.getVector<0>();
        const hkSimdFloat32 imp0 = impulse.getComponent<0>();

        hkVector4f lin0;
        lin0.setMul(invInertiaA.getComponent<3>(), lin0Lin0);
        hkVector4f linearVelocityA = cp.m_linearVelocityA.getVector<0>();
        linearVelocityA.addMul(lin0, imp0);

        friction0Ang0.mul(invInertiaA);
        hkVector4f angularVelocityA = cp.m_angularVelocityA.getVector<0>();
        angularVelocityA.addMul(friction0Ang0, imp0);

        hkVector4f friction1Ang0, friction1Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);
        friction1Ang0.mul(invInertiaA);

        const hkSimdFloat32 imp1 = impulse.getComponent<1>();
        lin0.setMul(invInertiaA.getComponent<3>(), lin1Lin0);
        linearVelocityA.addMul(lin0, imp1);
        angularVelocityA.addMul(friction1Ang0, imp1);

        hkVector4f friction2Ang0, friction2Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &friction2Ang0, &friction2Ang1);
        friction2Ang0.mul(invInertiaA);

        const hkSimdFloat32 imp2 = impulse.getComponent<2>();
        hkSimdFloat32 frictionRadius;
        frictionRadius.load<1>(jac->m_frictionRadius);
        angularVelocityA.addMul(imp2 * frictionRadius, friction2Ang0);

        cp.m_linearVelocityA.setVector<0>(linearVelocityA);
        cp.m_angularVelocityA.setVector<0>(angularVelocityA);
    }
}
}   // namespace f4m_1417b1170

// @f4 0x1417b1230
// hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold<0>   hknpmxcontactsolversetup.inl:430
namespace f4m_1417b1240 {
// src: PC_PDB_2019 0x1417b1240 (hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold<0>)
// Sets up the contact Jacobian of one contact manifold: masses, right hand sides and angular parts of its points, then its friction part.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_MASKTOCMP_F
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#endif

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;	// hkMonitorStream::m_instance

// src: Havok 2014.1.0 SDK hkMonitorStream.h, hkMonitorStream.inl
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = static_cast<hkUint32>(ticks);
        }
    };

    __forceinline static hkMonitorStream& getInstance()
    {
        return *hkMonitorStream__m_instance.getData();
    }

    __forceinline hkBool memoryAvailable() const
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline void setEnd(char* p) { m_end = p; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

class hkBlockStreamBase
{
public:
    struct Block;
};

struct hknpBodyIdBaseDiscriminant {};
struct hknpMotionIdBaseDiscriminant {};
struct hknpMotionPropertiesIdBaseDiscriminant {};
struct hknpMaterialIdBaseDiscriminant {};
struct hknpSolverIdDiscriminant {};

class hknpShape;
class hknpWorld;
class hknpMotionProperties;
class hknpModifierManager;
class hknpWeldingModifier;
class hknpConstraintSolver;
class hknpCollisionDetector;
class hknpCollisionFilter;

// src: PC_PDB_2019
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(InvalidValue) {}
    explicit __forceinline hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
};

struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
    __forceinline hknpMotionId() {}
    explicit __forceinline hknpMotionId(int value) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(value) {}
};

struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
    __forceinline hknpMotionPropertiesId() {}
    explicit __forceinline hknpMotionPropertiesId(int value) : hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>(value) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    __forceinline hknpMaterialId() {}
    explicit __forceinline hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
};

struct hknpCollisionFlags : public hkFlags<void, int>
{
    __forceinline hknpCollisionFlags() {}
    __forceinline explicit hknpCollisionFlags(const int& flags) : hkFlags<void, int>(flags) {}
};
struct hkPackedUnitVector8 { unsigned int m_packed; };

namespace hkcdGsk
{
    struct Cache
    {
        unsigned char m_vertexIds[4];
        unsigned char m_dimAb;
    };
}

class hknpBodyQuality
{
public:
    enum FlagsEnum {};
    int m_priority;
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> m_supportedFlags;
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};

struct hknpCollisionCacheType
{
    enum Enum
    {
        TRIGGER = 0,
        GSK = 1,
        SET_SHAPE_KEY_A = 2,
        COMPOSITE_BASE = 3,
        CONVEX_COMPOSITE = 3,
        COMPOSITE_COMPOSITE = 4,
        DISTANCE_FIELD = 5,
        SHAPE_KEY_ARRAY = 6,
        USER = 7,
        NUM_TYPES = 8
    };
};

struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<hknpCollisionCacheType::Enum, unsigned char> m_type;
    unsigned char m_sizeDiv16;
    union
    {
        struct { unsigned char m_edgeWeldingInfo; unsigned char m_propertiesStartOffset; } m_gsk;
        struct { unsigned char m_state; } m_trigger;
        unsigned short m_data16;
    } m_scratch;
    unsigned short m_linearTim;
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;
};

struct hknpGskCollisionCache : public hknpCollisionCache
{
    hkcdGsk::Cache m_gskCache;
    unsigned char m_propertyKeysUsed;
    hknpMaterialId m_shapeBmaterialId;
    unsigned int m_propertyOffsets;
    hkPackedUnitVector8 m_separatingNormal;

    // src: PC_PDB_2019 0x141911e90
    template <typename T>
    __forceinline T* promoteTo(int sizeOfT);
};

struct hknpManifoldSolverInfo
{
    enum FlagsEnum {};
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char> m_flags;
};

struct hknpContactPointSolverProperties
{
    float m_impulsesAppliedBuffer[4];
    float m_distanceOffset[4];
    float m_prevFrameRhs[4];

    static __forceinline int getSizeOfBuffer(int numPoints)
    {
        return ((numPoints + 3) & ~3) * static_cast<int>(sizeof(float));
    }

    __forceinline float* getImpulsesApplied()
    {
        return m_impulsesAppliedBuffer;
    }

    __forceinline float* getDistanceOffsets(int numPoints)
    {
        return hkAddByteOffset(m_impulsesAppliedBuffer, getSizeOfBuffer(numPoints));
    }

    __forceinline float* getPrevFrameRhs(int numPoints)
    {
        return hkAddByteOffset(m_impulsesAppliedBuffer, getSizeOfBuffer(numPoints) * 2);
    }
};

struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldSolverInfo m_manifoldSolverInfo;
    hknpCollisionFlags m_collisionFlags;
    hkBlockStreamBase::Block* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    __declspec(align(4)) unsigned char m_scratch2[4];
    hkVector4f m_integratedFrictionRhs;

    __forceinline int getPropertiesBufferOffset() const
    {
        return m_scratch.m_gsk.m_propertiesStartOffset << 4;
    }

    __forceinline int getPropertyOffset(unsigned char key) const
    {
        int index = (m_propertyOffsets >> (key * 4)) & 0xf;
        return index * 4;
    }

    __forceinline int getModifierPropertiesSize() const
    {
        int isFull = m_propertyKeysUsed & 1;
        int sizeIfNotFull = (getPropertyOffset(0) + 15) & ~15;
        return isFull * 64 + (1 - isFull) * sizeIfNotFull;
    }

    __forceinline hknpContactPointSolverProperties* getSolverProperties() const
    {
        return hkAddByteOffset(
            reinterpret_cast<hknpContactPointSolverProperties*>(const_cast<hknpManifoldCollisionCache*>(this)),
            getPropertiesBufferOffset() + getModifierPropertiesSize());
    }

    __forceinline float* getImpulsesApplied() const
    {
        return getSolverProperties()->getImpulsesApplied();
    }

    __forceinline float* getDistanceOffsets() const
    {
        return getSolverProperties()->getDistanceOffsets(m_numContactPoints);
    }

    __forceinline float* getPreviousFrameRhs() const
    {
        return getSolverProperties()->getPrevFrameRhs(m_numContactPoints);
    }
};

// Turns the cache into one of type T with cleared manifold data; the properties of the contact points start right after it.
template <typename T>
__forceinline T* hknpGskCollisionCache::promoteTo(int sizeOfT)
{
    T* cache = static_cast<T*>(this);
    hkString::memClear16(&cache->m_manifoldSolverInfo, static_cast<int>((sizeOfT + 64 - sizeof(hknpGskCollisionCache)) >> 4));
    cache->m_maxImpulse.setMax();
    cache->m_fractionOfClippedImpulseToApply = 0xff;
    cache->m_sizeDiv16 = static_cast<hkUint8>(sizeOfT >> 4);
    cache->m_scratch.m_gsk.m_propertiesStartOffset = static_cast<hkUint8>(sizeOfT >> 4);
    cache->m_propertyOffsets = 0xaaa00;
    return cache;
}

class hknpMaterial
{
public:
    const char* m_name;
    unsigned int m_isExclusive;
    hknpCollisionFlags m_flags;
    unsigned char pad_0010[0x40];
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    unsigned char m_aabb[0x10];
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    unsigned char m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    unsigned short m_motionToBodyRotation[4];
    hkUint64 m_userData;
};

struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];

    __forceinline hkSimdFloat32 getDistance(int i) const
    {
        hkSimdFloat32 r;
        r.load<1>(&m_distances[i]);
        return r;
    }

    __forceinline hkSimdFloat32 getMinimumDistance() const
    {
        return hkSimdFloat32::fromFloat(m_minimumDistance);
    }
};

struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType
    {
        TYPE_NORMAL = 0,
        TYPE_TRIGGER = 1,
        TYPE_TOI = 2,
        TYPE_DISABLED = 3
    };
};

template <int P>
struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;
    hkEnum<hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

struct hknpManifold : public hknpPaddedManifold<0> {};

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
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }
    __forceinline void getInverseInertiaLocal(hkVector4f& out) const
    {
        out.load<4>(m_inverseInertia);
    }
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    unsigned int m_shapeKey;
};

class __declspec(align(16)) hknpSolverSumVelocity
{
public:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hknpMotionId m_originalMotionId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_angularSpeedLimit;

    // Q14: a second way to read the linear velocity, in place; getLinearVelocity copies the same vector.
    __forceinline const hkVector4f* linearVelocity() const
    {
        return reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
    __forceinline void getLinearVelocity(hkVector4f& out) const
    {
        out = *reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
    __forceinline void getAngularVelocity(hkVector4f& out) const
    {
        out.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
        out.zeroComponent<3>();
    }
};

struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius;
    float m_frictionRhs[3];
    float m_maxFrictionImpulse;
    hkHalf m_deltaFrictionRhs[4];
    unsigned char m_padding[8];
    hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

struct hknpContactJacobianTypes
{
    struct HeaderData
    {
        unsigned int m_solverVelIdA;
        unsigned int m_solverVelIdB;
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned char m_cellIndexA;
        unsigned char m_cellIndexB;
        unsigned char m_manifoldType;
        unsigned char m_isLinkFlipped;
        unsigned char m_numContactPoints;
        unsigned char m_enableFriction;
        unsigned char m_fractionOfClippedImpulseToApply;
        unsigned char m_padding[1];
        hknpCollisionFlags m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    };

    template <int N>
    struct ContactPointData
    {
        hkHalf m_angular[N][8];
        float m_effectiveMass[N];
        float m_rhs[N];
        float m_padding[2 * N];
    };
};

namespace hknpMxContactJacobianPacking
{
    // Q14: INFERRED: packs the angular parts of one contact point of manifold column into three rows (x, y, z) that four manifolds share, one lane each.
    // This never runs, because the game only instantiates MXLENGTH = 1 (one manifold in a Jacobian); this text is not read from the game.
    template <hkMathRoundingMode R>
    __forceinline void pack(const hkVector4f& v0, const hkVector4f& v1, hkVector4f* __restrict rows, int column)
    {
        hkVector4f packed; hkHalf8Util::packInterleaved<R>(v0, v1, packed);
        const hkSimdFloat32 y = packed.getComponent<1>();
        const hkSimdFloat32 z = packed.getComponent<2>();
        packed.store<1>(&rows[0](column));
        y.store<1>(&rows[1](column));
        z.store<1>(&rows[2](column));
    }

    // Q14: INFERRED: the reverse of pack.
    // This never runs, because the game only instantiates MXLENGTH = 1 (one manifold in a Jacobian); this text is not read from the game.
    __forceinline void unpack(const hkVector4f* __restrict rows, hkVector4f* __restrict v0, hkVector4f* __restrict v1, int column)
    {
        // Q14: three declarations with an assignment each; initializing them directly would say the same.
        hkSimdFloat32 x; x = hkSimdFloat32::fromFloat(rows[0](column));
        hkSimdFloat32 y; y = hkSimdFloat32::fromFloat(rows[1](column));
        hkSimdFloat32 z; z = hkSimdFloat32::fromFloat(rows[2](column));
        hkVector4f packed; packed.set(x, y, z, z);	// the fourth component repeats z; the caller only uses three
        hkHalf8Util::unpackInterleaved(packed, v0, v1);
    }
}

template <int N>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[N];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[N];
    __declspec(align(16)) float m_massChangerData[N];
    hkVector4f m_linear0[N];
    hknpContactJacobianTypes::ContactPointData<N> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[N];

    template <int M>
    __forceinline void packManifoldAngular(int manifoldIdx, int contactIdx, const hkMxVector<M>& angular0, const hkMxVector<M>& angular1)
    {
        if (N == 1)
        {
            hkMxHalf8<M> packedAngularJac;
            packedAngularJac.pack(angular0, angular1);
            packedAngularJac.template scatter<sizeof(hknpContactJacobianTypes::ContactPointData<N>)>(m_contactPointData[contactIdx].m_angular[manifoldIdx]);
        }
        else
        {
            // Q14: INFERRED: a Jacobian of several manifolds. This never runs, because the game only instantiates MXLENGTH = 1 (N here); this text is not read from the game.
            for (int i = 0; i < M; i++)
            {
                hknpMxContactJacobianPacking::pack<HK_ROUND_TRUNCATE>(angular0.m_vec.v[i], angular1.m_vec.v[i], reinterpret_cast<hkVector4f*>(m_contactPointData[contactIdx + i].m_angular), manifoldIdx);
            }
        }
    }

    __forceinline void unpackManifoldAngular(int manifoldIdx, hkMxVector<4>* angular0, hkMxVector<4>* angular1) const
    {
        if (N == 1)
        {
            // Q14: each call has local names for its three arguments; passing them directly would say the same.
            { const hkHalf* __restrict packed = m_contactPointData[0].m_angular[manifoldIdx]; hkVector4f* __restrict v0 = &angular0->m_vec.v[0]; hkVector4f* __restrict v1 = &angular1->m_vec.v[0]; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(packed, v0, v1); }
            { const hkHalf* __restrict packed = m_contactPointData[1].m_angular[manifoldIdx]; hkVector4f* __restrict v0 = &angular0->m_vec.v[1]; hkVector4f* __restrict v1 = &angular1->m_vec.v[1]; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(packed, v0, v1); }
            { const hkHalf* __restrict packed = m_contactPointData[2].m_angular[manifoldIdx]; hkVector4f* __restrict v0 = &angular0->m_vec.v[2]; hkVector4f* __restrict v1 = &angular1->m_vec.v[2]; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(packed, v0, v1); }
            { const hkHalf* __restrict packed = m_contactPointData[3].m_angular[manifoldIdx]; hkVector4f* __restrict v0 = &angular0->m_vec.v[3]; hkVector4f* __restrict v1 = &angular1->m_vec.v[3]; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(packed, v0, v1); }
        }
        else
        {
            // Q14: INFERRED: a Jacobian of several manifolds. This never runs, because the game only instantiates MXLENGTH = 1 (N here); this text is not read from the game.
            hknpMxContactJacobianPacking::unpack(reinterpret_cast<const hkVector4f*>(m_contactPointData[0].m_angular), &angular0->m_vec.v[0], &angular1->m_vec.v[0], manifoldIdx);
            hknpMxContactJacobianPacking::unpack(reinterpret_cast<const hkVector4f*>(m_contactPointData[1].m_angular), &angular0->m_vec.v[1], &angular1->m_vec.v[1], manifoldIdx);
            hknpMxContactJacobianPacking::unpack(reinterpret_cast<const hkVector4f*>(m_contactPointData[2].m_angular), &angular0->m_vec.v[2], &angular1->m_vec.v[2], manifoldIdx);
            hknpMxContactJacobianPacking::unpack(reinterpret_cast<const hkVector4f*>(m_contactPointData[3].m_angular), &angular0->m_vec.v[3], &angular1->m_vec.v[3], manifoldIdx);
        }
    }
};

struct hknpContactJacobian;

struct hknpMxContactJacobian : public hknpMxContactJacobianBase<1> {};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world;
    hkPadSpu<const hknpBodyQuality*> m_qualities;
    hkPadSpu<unsigned int> m_numQualities;
    hkPadSpu<const hknpMaterial*> m_materials;
    hkPadSpu<unsigned int> m_numMaterials;
    hkPadSpu<const hknpMotionProperties*> m_motionProperties;
    hkPadSpu<hknpModifierManager*> m_modifierManager;
};

class hknpModifier
{
public:
    enum FunctionType
    {
        FUNCTION_MANIFOLD_CREATED_OR_DESTROYED = 0,
        FUNCTION_MANIFOLD_PROCESS = 1,
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2,
        FUNCTION_MAX = 10
    };

    virtual ~hknpModifier();
    // Only the table slots of the next four matter here: their parameters are left out.
    virtual int getEnabledFunctions();
    virtual void manifoldCreatedCallback();
    virtual void manifoldProcessCallback();
    virtual void manifoldDestroyedCallback();
    virtual void postContactJacobianSetup(
        const hknpSimulationThreadContext& tl,
        const hknpSolverInfo& solverInfo,
        const hknpCdBodyBase& cdBodyA,
        const hknpCdBodyBase& cdBodyB,
        const hknpManifoldCollisionCache* cache,
        const hknpManifold* manifold,
        hknpContactJacobian* jacobian,
        int manifoldIndex);
};

// src: PC_PDB_2019 0x141923f80
// Q14: the flags pass through objects of their own on the way; how the original wrote it is not known
template <typename CDBODY>
static __forceinline hknpCollisionFlags getCombinedBodyFlags(const CDBODY& a, const CDBODY& b)
{
    const hkFlags<void, int> bodyFlags((a.m_body ? a.m_body->m_flags.get() : 0) | (b.m_body ? b.m_body->m_flags.get() : 0));
    const hkFlags<void, int> materialFlags((a.m_material ? a.m_material->m_flags.get() : 0) | (b.m_material ? b.m_material->m_flags.get() : 0));
    hknpCollisionFlags flags;
    flags.setAll(bodyFlags.get() | materialFlags.get());
    return flags;
}

class hknpModifierManager
{
public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };

    struct ModifierEntries
    {
        int m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    ModifierEntries m_modifiersPerFunction[10];
    hknpWeldingModifier* m_neighborWeldingModifier;
    hknpWeldingModifier* m_motionWeldingModifier;
    hknpWeldingModifier* m_triangleWeldingModifier;
    hknpConstraintSolver* m_constraintSolvers[8];
    hknpCollisionDetector* m_collisionDetectors[8];
    hknpCollisionFilter* m_collisionFilter;
    hknpCollisionFlags m_globalBodyFlags;
    unsigned char m_globalBodyFlagCounts[32];

    __forceinline unsigned int isFunctionRegistered(hknpModifier::FunctionType fn, hknpCollisionFlags flags) const
    {
        return m_modifiersPerFunction[fn].m_allEnablingFlags & flags.get();
    }

    // Q14: the flags pass through objects of their own on the way; how the original wrote it is not known
    __forceinline hknpCollisionFlags getCombinedBodyFlagsSafe(const hknpCdBodyBase& a, const hknpCdBodyBase& b) const
    {
        hknpCollisionFlags flags;
        flags.setAll(getCombinedBodyFlags(a, b).get() | m_globalBodyFlags.get());
        return flags;
    }
};

class hknpSpaceSplitter
{
public:
    // src: PC_PDB_2019 0x1416d5db0
    static __forceinline hkUint32 isLinkFlipped(int cellIndexA, int cellIndexB)
    {
        return static_cast<hkUint32>(cellIndexB - cellIndexA) >> 31;
    }
};

namespace
{
    struct AngFrictionTempStruct
    {
        hkVector4f m_friction0cross0;
        hkVector4f m_friction1cross0;
        hkVector4f m_normal0;
        hkVector4f m_friction0cross1;
        hkVector4f m_friction1cross1;
        hkVector4f m_normal1;
    };
}

class hknpMxContactSolverSetup
{
public:
    struct BuildConfig
    {
        hkRotationf m_wRmotionA;
        hkRotationf m_wRmotionB;
        unsigned int m_mergeFriction;
        int m_numPoints;
        float m_previousImpulses;
        hkVector4f m_contactAvgPosition;
        hkVector4f m_contactAvgNormal;
        hkVector4f m_M2;

        __forceinline void _resetAvgPoint()
        {
            m_numPoints = 1;
            m_previousImpulses = 0.0f;
            m_contactAvgPosition.setZero();
            m_M2.setZero();
            m_contactAvgNormal.setZero();
        }
    };

    template <int MODE>
    static __forceinline void _buildContactJacobianForSingleManifold(
        const hknpSimulationThreadContext* tl,
        const hknpSolverInfo& solverInfo,
        const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
        const hknpManifold* manifold,
        BuildConfig* __restrict buildConfig,
        const hknpCdBodyBase& cdBodyA,
        const hknpSolverSumVelocity* solverSumVelAStream,
        const hknpCdBodyBase& cdBodyB,
        const hknpSolverSumVelocity* solverSumVelBStream,
        hknpMxContactJacobianBase<1>* __restrict mxJacobian,
        hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpu,
        int indexOfManifoldInJacobian);
};

// Four vectors of ones, then four of zeros: from element 4 - n on, vector k is one for the first n contact points and zero after them.
extern const hkVector4f hknpMxContactJacobian_vectorMask[8];
// Element n: component k is 1 for the first n contact points and 0 after them.
extern const hkVector4f DAT_143833fb0[8];
extern const hkVector4f hknpContactJacobianSetupLinearErrorRecoveryVelocity;
extern const hkVector4f hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg;

// src: PC_PDB_2019 0x14191f7e0 (hknpMxContactSolverSetup.inl)
static __forceinline void __cdecl hknpCalculateCorrectedDistances(
    const hkVector4f& velocities,
    const hkVector4f& distance,
    hkVector4f& distanceOffset,
    hkVector4f& prevFrameRhs,
    const hknpSolverInfo* solverInfo,
    int addToPrevFrameRhs)
{
    const hkVector4f& zero = hkVector4f::getConstant<HK_QUADREAL_0>();
    hkVector4f maxPen;
    maxPen.setMul(solverInfo->m_unitScale, hknpContactJacobianSetupLinearErrorRecoveryVelocity);
    maxPen.mul(solverInfo->m_deltaTime);
    hkVector4f clamped;
    hkVector4f newRhs;
    if (addToPrevFrameRhs)
    {
        clamped.setMul(distanceOffset, hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
        clamped.setMin(clamped, maxPen);
        newRhs.setMul(velocities, solverInfo->m_deltaTime);
        newRhs.add(prevFrameRhs);
    }
    else
    {
        clamped.setMul(distance, hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
        clamped.setMin(clamped, maxPen);
        clamped.setMax(zero, clamped);
        newRhs.setZero();
    }
    newRhs.setMin(newRhs, zero);
    hkVector4f diff;
    // Q14: a copy of the offset; using distanceOffset directly would say the same.
    const hkVector4f prevOffset = distanceOffset;
    diff.setSub(distance, prevOffset);
    distanceOffset.add(clamped);
    hkVector4f delta;
    delta.setSub(newRhs, diff);
    diff.sub(clamped);
    hkVector4f thresh;
    thresh.setMul(clamped, hkVector4f::getConstant<HK_QUADREAL_2>());
    thresh.add(maxPen);
    hkVector4fComparison cmp = thresh.less(delta);
    hkVector4f sel;
    sel.setSelect(cmp, delta, zero);
    distanceOffset.sub(sel);
    diff.add(sel);
    hkVector4f minOffset;
    minOffset.setSub(distance, clamped);
    distanceOffset.setMax(distanceOffset, minOffset);
    hkVector4f negEps;
    negEps.setNeg<4>(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    distanceOffset.setMin(distanceOffset, negEps);
    prevFrameRhs = diff;
}

// src: PC_PDB_2019 0x14191f8f0 (hknpMxContactSolverSetup.inl)
template <int NUM_POINTS, int MODE>
static __forceinline void hknpContactSolverSetup_setRhsSubLastVelocity(
    const hkVector4f& linear0,
    const hkMxVectorf<NUM_POINTS>& angular0,
    const hkMxVectorf<NUM_POINTS>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkVector4f c;
    c.setSub(mALastLinearVelocity, mBLastLinearVelocity);
    hkMxSingle<NUM_POINTS> aLast; aLast.setVector(mALastAngularVelocity);
    hkMxSingle<NUM_POINTS> bLast; bLast.setVector(mBLastAngularVelocity);
    hkMxVector<NUM_POINTS> b;
    b.setMul(angular1, bLast);
    hkMxVector<NUM_POINTS> a;
    a.setAddMul(b, angular0, aLast);
    hkMxSingle<NUM_POINTS> sc; sc.setVector(c);
    hkMxSingle<NUM_POINTS> l0; l0.setVector(linear0);
    a.addMul(l0, sc);
    hkVector4f vel;
    a.template horizontalAdd<3>(vel);
    updatedRhs.setAdd(rhs, vel);
}

// src: PC_PDB_2019 0x14191f9e0, 0x141920040, 0x141920850, 0x141920eb0 (hknpMxContactSolverSetup.inl)
// Builds the friction part of the Jacobian at the average contact point. mxJacobianOnPpu and indexOfManifoldInJacobian are parameters of the original function; it does not use them.
template <int MODE>
static __forceinline void hknpContactSolverSetup_buildFrictionJacobian(
    const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
    const hknpManifold* manifold,
    char* manifoldCacheBuffer,
    const hknpMxContactSolverSetup::BuildConfig& buildConfig,
    hknpMxContactJacobian* __restrict mxJacobian,
    hknpMxContactJacobian* mxJacobianOnPpu,
    int indexOfManifoldInJacobian,
    const hknpMotion& motionA,
    const hknpMotion& motionB,
    const hkVector4f& avgPosition,
    const hkVector4f& avgNormalInWorld,
    const hkSimdFloat32& contactRadius,
    const hkSimdFloat32& previousNormalImpulse)
{
    hkVector4f friction0Lin0;
    hkVector4f friction1Lin0;
    hkVector4fUtil::calculatePerpendicularNormalizedVectors<false>(avgNormalInWorld, friction0Lin0, friction1Lin0);
    hknpContactFrictionJacobian* __restrict frictionJac = &mxJacobian->m_friction[0];

    hkVector4f invInertia;
    motionA.getInverseInertiaLocal(invInertia);
    hkVector4f invInertiaB;
    motionB.getInverseInertiaLocal(invInertiaB);

    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    {
        hkSimdFloat32 friction;
        if (manifoldCache)
        {
            if (MODE == 0)
            {
                hkSimdFloat32 frictionRhsMultiplier;
                frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
                friction.load<1>(&manifoldCache->m_friction);
                const hkSimdFloat32 prevImpulsePerStep = hkSimdFloat32::fromFloat(solverInfo.m_invNumSteps) * hkSimdFloat32::fromFloat(solverInfo.m_invNumMicroSteps) * previousNormalImpulse;
                hkSimdFloat32 extraStatic;
                extraStatic.load<1>(&manifoldCache->m_staticFrictionExtra);
                friction = (friction + extraStatic * frictionRhsMultiplier) * prevImpulsePerStep;
            }
            else
            {
                friction.setZero();
            }
        }
        else
        {
            hkVector4f sumInvInertia;
            sumInvInertia.setAdd(invInertia, invInertiaB);
            hkSimdFloat32 effMass;
            effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(sumInvInertia.getW());
            hkSimdFloat32 accPerSubStep; accPerSubStep.load<1>(&solverInfo.m_nominalGravityLength);
            accPerSubStep.mul(solverInfo.m_subStepDeltaTime);
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                friction.load<1>(&cdCacheForFrictionAndRestitutionOnly->m_friction);
            }
            else
            {
                friction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
            }
            friction.mul(accPerSubStep * effMass);
            manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
        }
        friction.store<1>(&frictionJac->m_maxFrictionImpulse);
    }

    const hkSimdFloat32 minDistance = manifold->getMinimumDistance();
    hkVector4f comA;
    comA.setAdd(manifold->m_comAOffset, motionA.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(minDistance, manifold->m_normal);
    hkVector4f comB;
    comB.setAdd(manifold->m_comBOffset, motionB.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);
    contactRadius.store<1>(&frictionJac->m_frictionRadius);

    AngFrictionTempStruct frictionTorqueDirections;
    frictionTorqueDirections.m_friction0cross0.setCross(massCenterRelative0, friction0Lin0);
    frictionTorqueDirections.m_friction1cross0.setCross(massCenterRelative0, friction1Lin0);
    frictionTorqueDirections.m_normal0 = avgNormalInWorld;
    frictionTorqueDirections.m_friction0cross1.setCross(friction0Lin0, massCenterRelative1);
    frictionTorqueDirections.m_friction1cross1.setCross(friction1Lin0, massCenterRelative1);
    frictionTorqueDirections.m_normal1.setNeg<4>(avgNormalInWorld);
    hkMxVector<3> dirsA; dirsA.moveLoad(&frictionTorqueDirections.m_friction0cross0);
    hkMxVector<3> dirsB; dirsB.moveLoad(&frictionTorqueDirections.m_friction0cross1);
    hkMxVector<3> angA;
    hkMxVector<3> angB;
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA), dirsA, angA);
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB), dirsB, angB);
    angA.zeroComponent<3>();
    angB.zeroComponent<3>();

    hkMxHalf8<3> frictionAng;
    frictionAng.pack(angA, angB);
    frictionAng.scatter<16>(frictionJac->m_friction0Ang01);

    hknpContactJacobianTypes::HeaderData& manifoldData = mxJacobian->m_manifoldData[0];
    manifoldData.m_enableFriction = 1;

    hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(friction0Lin0, friction1Lin0, frictionJac->m_friction01Lin0);
    hkMxVector<3> jac;
    jac.setMul(angA, angA);
    jac.mul(hkMxSinglef<3>(invInertia));
    hkMxVector<3> jacB;
    jacB.setMul(angB, angB);
    jacB.mul(hkMxSinglef<3>(invInertiaB));
    hkVector4f sumInvInertia;
    sumInvInertia.setAdd(invInertia, invInertiaB);
    jac.add(jacB);
    {
        hkVector4f d;
        d.setXYZ_W(jac.getVector<0>(), sumInvInertia); jac.setVector<0>(d);
        d.setXYZ_W(jac.getVector<1>(), sumInvInertia); jac.setVector<1>(d);
        d = jac.getVector<2>(); d.zeroComponent<3>(); d.mul(contactRadius); jac.setVector<2>(d);
    }
    hkVector4f jacDiag;
    jac.horizontalAdd<4>(jacDiag);
    jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f frictionEffMass;
    frictionEffMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jacDiag);
    frictionEffMass.mul(solverInfo.m_damping);

    hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;
    hkSimdFloat32 frictionAngularRhs = frictionRhs.getW();
    hkVector4f diffAngularVelocity;
    hkSimdFloat32 frictionRhsMultiplier;
    if (MODE == 0)
    {
        hkVector4f angVelA; angVelA._setRotatedDir(buildConfig.m_wRmotionA, motionA.m_previousStepAngularVelocity);
        hkVector4f angVelB; angVelB._setRotatedDir(buildConfig.m_wRmotionB, motionB.m_previousStepAngularVelocity);
        hkVector4f deltaRhs; deltaRhs.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
        hkVector4f tmp0; tmp0.setCross(angVelA, massCenterRelative0);
        deltaRhs.add(tmp0);
        hkVector4f tmp1; tmp1.setCross(angVelB, massCenterRelative1);
        deltaRhs.sub(tmp1);
        frictionRhs.addMul(deltaRhs, solverInfo.m_deltaTime);
        frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
        frictionRhs.mul(frictionRhsMultiplier);
        diffAngularVelocity.setSub(angVelA, angVelB);
    }
    hkVector4f t;
    t.setMul(frictionRhs.dot<3>(avgNormalInWorld), avgNormalInWorld);
    frictionRhs.sub(t);
    const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
    const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;
    if (MODE == 0)
    {
        frictionAngularRhs.addMul(diffAngularVelocity.dot<3>(avgNormalInWorld), solverInfo.m_deltaTime);
        frictionAngularRhs.mul(frictionRhsMultiplier);
        frictionRhs.setXYZ_W(frictionRhs, frictionAngularRhs);
    }
    const hkSimdFloat32 frictionRhsForSolver2 = frictionAngularRhs * solverInfo.m_frictionRhsFactor;
    frictionEffMass.store<3>(frictionJac->m_frictionEffMass);
    frictionRhsForSolver0.store<1>(&frictionJac->m_frictionRhs[0]);
    frictionRhsForSolver1.store<1>(&frictionJac->m_frictionRhs[1]);
    frictionRhsForSolver2.store<1>(&frictionJac->m_frictionRhs[2]);
    if (MODE == 0)
    {
        manifoldCache->m_integratedFrictionRhs = frictionRhs;
    }
}

// src: PC_PDB_2019 0x1417b1240
// Only mode 0 uses the velocities of the last step and writes to the collision cache.
// mxJacobianOnPpu and indexOfManifoldInJacobian are parameters of the original function; it does not use them (one manifold in a Jacobian).
template <int MODE>
__forceinline void hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold(
    const hknpSimulationThreadContext* tl,
    const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
    const hknpManifold* manifold,
    BuildConfig* __restrict buildConfig,
    const hknpCdBodyBase& cdBodyA,
    const hknpSolverSumVelocity* solverSumVelAStream,
    const hknpCdBodyBase& cdBodyB,
    const hknpSolverSumVelocity* solverSumVelBStream,
    hknpMxContactJacobianBase<1>* __restrict mxJacobian,
    hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpu,
    int indexOfManifoldInJacobian)
{
    if (manifold->m_numPoints == 0)
    {
        return;
    }

    hknpContactJacobianTypes::HeaderData* __restrict header = &mxJacobian->m_manifoldData[0];

    hknpManifoldCollisionCache* __restrict manifoldCache = manifold->m_collisionCache;
    hknpManifoldCollisionCache* __restrict manifoldCacheOnPpu = manifold->m_collisionCacheInMainMemory;
    __declspec(align(16)) char manifoldCacheBuffer[192];
    if (manifoldCache)
    {
        if (MODE == 0)
        {
            header->m_collisionCacheInMainMemory = manifoldCacheOnPpu;
            manifoldCache->m_manifoldSolverInfo.m_manifoldIndex = 0;
            hkVector4f averageFactor;
            averageFactor.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            hkSimdFloat32 massChangerData = averageFactor.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkSimdFloat32 maxImpulse;
            maxImpulse.setFromHalf(manifoldCache->m_maxImpulse);
            massChangerData.store<1>(&mxJacobian->m_massChangerData[0]);
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            mxJacobian->m_manifoldData[0].m_fractionOfClippedImpulseToApply = manifoldCache->m_fractionOfClippedImpulseToApply;
        }
        else if (MODE == 1)
        {
            header->m_collisionCacheInMainMemory = 0;
        }
    }
    else
    {
        hkString::memSet16<192>(manifoldCacheBuffer, &hkVector4f::getZero());
        manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
        manifoldCache->promoteTo<hknpManifoldCollisionCache>(sizeof(hknpManifoldCollisionCache));
        if (MODE == 0 || MODE == 1)
        {
            hkSimdFloat32 maxImpulse;
            unsigned char fractionOfClippedImpulseToApply;
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                maxImpulse.setFromHalf(cdCacheForFrictionAndRestitutionOnly->m_maxImpulse);
                fractionOfClippedImpulseToApply = cdCacheForFrictionAndRestitutionOnly->m_fractionOfClippedImpulseToApply;
            }
            else
            {
                maxImpulse = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
                fractionOfClippedImpulseToApply = 0xff;
            }
            hkVector4f averageFactor;
            averageFactor.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            hkSimdFloat32 massChangerData = averageFactor.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            mxJacobian->m_manifoldData[0].m_fractionOfClippedImpulseToApply = fractionOfClippedImpulseToApply;
            massChangerData.store<1>(&mxJacobian->m_massChangerData[0]);
            header->m_collisionCacheInMainMemory = 0;
        }
    }

    hkVector4f invInertiaA;
    hkVector4f invInertiaB;
    hkVector4f normalInWorld = manifold->m_normal;
    mxJacobian->m_useIncreasedIterations |= manifold->m_useIncreasedIterations;

    const hknpMotion& motionA = *cdBodyA.m_motion;
    const hknpMotion& motionB = *cdBodyB.m_motion;
    const int numPoints = manifold->m_numPoints;

    motionA.getInverseInertiaLocal(invInertiaA);
    motionB.getInverseInertiaLocal(invInertiaB);

    hkSimdFloat32 contactRadius;
    if (MODE != 3)
    {
        contactRadius.setZero();
    }

    invInertiaA.mul(manifold->m_invInertiaAndMassFactorA);
    invInertiaB.mul(manifold->m_invInertiaAndMassFactorB);

    const hkUint8 maxNum = hkMath::max2(mxJacobian->m_maxNumContactPoints, static_cast<hkUint8>(numPoints));
    header->m_numContactPoints = static_cast<hkUint8>(numPoints);
    mxJacobian->m_maxNumContactPoints = maxNum;

    if (MODE == 0 || MODE == 1)
    {
        const hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> solverIdA = motionA.m_solverId;
        const hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> solverIdB = motionB.m_solverId;
        const hknpBodyId bodyIndexA = cdBodyA.m_body ? cdBodyA.m_body->m_id : hknpBodyId();
        const hknpBodyId bodyIndexB = cdBodyB.m_body ? cdBodyB.m_body->m_id : hknpBodyId();
        const unsigned char cellIndexA = motionA.m_cellIndex;
        const unsigned char cellIndexB = motionB.m_cellIndex;
        header->m_solverVelIdA = solverIdA.value();
        header->m_solverVelIdB = solverIdB.value();
        header->m_bodyIdA = bodyIndexA;
        header->m_bodyIdB = bodyIndexB;
        header->m_cellIndexA = cellIndexA;
        header->m_cellIndexB = cellIndexB;
        header->m_shapeKeyA = manifold->m_shapeKeyA;
        header->m_shapeKeyB = manifold->m_shapeKeyB;
        header->m_isLinkFlipped = static_cast<unsigned char>(hknpSpaceSplitter::isLinkFlipped(cellIndexA, cellIndexB));
    }

    {
        hkVector4f comA;
        comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
        hkVector4f pos0minusCom;
        pos0minusCom.setSub(manifold->m_positions[0], comA);
        pos0minusCom.dot<3>(manifold->m_normal).store<1>(&header->m_contactPointMinusComA_DotNormal);
        mxJacobian->m_linear0[0] = normalInWorld;
    }

    hkVector4f jacInvMass;
    hkVector4f deltaRhs;
    deltaRhs.setZero();

    hkVector4f deltaRhsLinOnly;
    if (MODE == 0)
    {
        hkVector4f deltaLin;
        deltaLin.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
        deltaRhsLinOnly.setAll(deltaLin.dot<3>(normalInWorld));
    }

    unsigned int delayFriction = 0;
    if (MODE != 3)
    {
        delayFriction = buildConfig->m_mergeFriction;
    }

    enum { MXLENGTH = 1 };	// contact points handled in one step of the loop
    for (int i = 0; i < numPoints; i += MXLENGTH)
    {
        hkMxSingle<MXLENGTH> nrm;
        nrm.setVector(normalInWorld);
        hkMxVector<MXLENGTH> tmpMul;
        tmpMul.moveLoad(&hknpMxContactJacobian_vectorMask[4 - numPoints + i]);
        hkMxVector<MXLENGTH> normalInWorldMx;
        normalInWorldMx.setMul(tmpMul, nrm);
        {
            hkMxVector<MXLENGTH> position;
            position.moveLoad(&manifold->m_positions[i]);

            if (MXLENGTH == 4)
            {
                // Q14: INFERRED: adds the up to four contact points of the manifold to the average in one step; the other branch adds one point per step.
                // This never runs, because the game only instantiates MXLENGTH = 1; this text is not read from the game.
                // Component k of weights is 1 if the manifold has a point k, else 0.
                const hkVector4f& weights = DAT_143833fb0[numPoints];
                const hkSimdFloat32 weight0 = weights.getComponent<0>();
                const hkSimdFloat32 weight1 = weights.getComponent<1>();
                const hkSimdFloat32 weight2 = weights.getComponent<2>();
                const hkSimdFloat32 weight3 = weights.getComponent<3>();
                const hkVector4f& point0 = manifold->m_positions[0];
                const hkVector4f& point1 = manifold->m_positions[1];
                const hkVector4f& point2 = manifold->m_positions[2];
                const hkVector4f& point3 = manifold->m_positions[3];

                if (MODE != 3)
                {
                    hkSimdFloat32 minDistance = weight0 * manifold->getDistance(0);
                    minDistance.setMin(minDistance, weight1 * manifold->getDistance(1));
                    minDistance.setMin(minDistance, weight2 * manifold->getDistance(2));
                    minDistance.setMin(minDistance, weight3 * manifold->getDistance(3));
                    delayFriction &= minDistance.isGreater(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
                }

                hkVector4f center;
                center.setMul(weight0, point0);
                center.addMul(weight1, point1);
                center.addMul(weight2, point2);
                center.addMul(weight3, point3);
                const hkSimdFloat32 numAdded = hkSimdFloat32::fromInt32(numPoints);
                hkSimdFloat32 invNumAdded;
                invNumAdded.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(numAdded);
                center.mul(invNumAdded);

                hkVector4f offset0;
                offset0.setSub(point0, center);
                hkVector4f offset1;
                offset1.setSub(point1, center);
                hkVector4f offset2;
                offset2.setSub(point2, center);
                hkVector4f offset3;
                offset3.setSub(point3, center);
                const hkSimdFloat32 distanceSqr0 = weight0 * offset0.lengthSquared<3>();
                const hkSimdFloat32 distanceSqr1 = weight1 * offset1.lengthSquared<3>();
                const hkSimdFloat32 distanceSqr2 = weight2 * offset2.lengthSquared<3>();
                const hkSimdFloat32 distanceSqr3 = weight3 * offset3.lengthSquared<3>();
                const hkSimdFloat32 sumSqr = distanceSqr0 + distanceSqr1 + distanceSqr2 + distanceSqr3;

                // merge with the points that are averaged already
                const hkSimdFloat32 numPrevious = hkSimdFloat32::fromInt32(buildConfig->m_numPoints - 1);
                const hkSimdFloat32 numPointsSr = numPrevious + numAdded;
                hkSimdFloat32 invNum;
                invNum.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(numPointsSr);
                hkVector4f delta;
                delta.setSub(center, buildConfig->m_contactAvgPosition);
                hkVector4f mu = buildConfig->m_contactAvgPosition;
                mu.addMul(numAdded * invNum, delta);
                // Component 0 of m_M2 takes the sum of the squares of all three axes, where the other branch keeps one sum per axis; only the total is used.
                const hkSimdFloat32 meanShift = numPrevious * numAdded * invNum * delta.lengthSquared<3>();
                hkVector4f m2 = buildConfig->m_M2;
                m2.setComponent<0>(m2.getComponent<0>() + sumSqr + meanShift);

                hkSimdFloat32 previousImpulses = hkSimdFloat32::fromFloat(buildConfig->m_previousImpulses);
                const float* impulsesApplied = manifoldCache->getImpulsesApplied();
                previousImpulses.add(weight0 * hkSimdFloat32::fromFloat(impulsesApplied[0]));
                previousImpulses.add(weight1 * hkSimdFloat32::fromFloat(impulsesApplied[1]));
                previousImpulses.add(weight2 * hkSimdFloat32::fromFloat(impulsesApplied[2]));
                previousImpulses.add(weight3 * hkSimdFloat32::fromFloat(impulsesApplied[3]));
                hkVector4f previousNormal = buildConfig->m_contactAvgNormal;
                previousNormal.addMul(numAdded, normalInWorld);

                buildConfig->m_numPoints += numPoints;
                buildConfig->m_contactAvgPosition = mu;
                buildConfig->m_M2 = m2;
                previousImpulses.store<1>(&buildConfig->m_previousImpulses);
                buildConfig->m_contactAvgNormal = previousNormal;
            }
            else
            {
                if (MODE != 3)
                {
                    delayFriction &= manifold->getDistance(i).isGreater(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
                }

                hkVector4f posVec;
                position.getVector<0>(posVec);
                hkVector4f normal;
                normalInWorldMx.getVector<0>(normal);

                if (buildConfig->m_numPoints == 1)
                {
                    hkSimdFloat32 prevImp;
                    prevImp.load<1>(&manifoldCache->getImpulsesApplied()[i]);
                    buildConfig->m_contactAvgPosition = posVec;
                    buildConfig->m_numPoints = 2;
                    prevImp.store<1>(&buildConfig->m_previousImpulses);
                    buildConfig->m_contactAvgNormal = normal;
                }
                else
                {
                    int num = buildConfig->m_numPoints;
                    hkSimdFloat32 previousImpulses;
                    previousImpulses.load<1>(&buildConfig->m_previousImpulses);
                    hkSimdFloat32 previousImpulses2;
                    previousImpulses2.load<1>(&manifoldCache->getImpulsesApplied()[i]);
                    hkVector4f previousNormal = buildConfig->m_contactAvgNormal;
                    const hkVector4f previousPos = buildConfig->m_contactAvgPosition;
                    hkSimdFloat32 numPointsSr;
                    numPointsSr.setFromInt32(num);
                    hkSimdFloat32 invNum;
                    invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);
                    num++;
                    hkVector4f delta_1;
                    delta_1.setSub(posVec, previousPos);
                    hkVector4f mu;
                    mu.setAddMul(previousPos, delta_1, invNum);
                    hkVector4f delta;
                    delta.setSub(posVec, mu);
                    hkVector4f m2;
                    m2.setAddMul(buildConfig->m_M2, delta_1, delta);
                    previousImpulses.add(previousImpulses2);
                    previousNormal.add(normal);

                    buildConfig->m_numPoints = num;
                    buildConfig->m_contactAvgPosition = mu;
                    buildConfig->m_M2 = m2;
                    previousImpulses.store<1>(&buildConfig->m_previousImpulses);
                    buildConfig->m_contactAvgNormal = previousNormal;
                }
            }

            hkMxVector<MXLENGTH> massCenterRelative0;
            hkMxVector<MXLENGTH> massCenterRelative1;
            {
                hkVector4f comA;
                hkVector4f comB;
                hkMxSingle<MXLENGTH> mxComA;
                hkMxSingle<MXLENGTH> mxComB;
                comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
                comB.setAdd(motionB.getCenterOfMassInWorld(), manifold->m_comBOffset);
                mxComA.setVector(comA);
                mxComB.setVector(comB);
                massCenterRelative0.setSub(position, mxComA);
                massCenterRelative1.setSub(position, mxComB);
            }

            hkMxVector<MXLENGTH> cross0;
            hkMxVector<MXLENGTH> cross1;
            cross0.setCross(massCenterRelative0, normalInWorldMx);
            cross1.setCross(normalInWorldMx, massCenterRelative1);

            hkMxVector<MXLENGTH> angular0;
            hkMxVector<MXLENGTH> angular1;
            hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig->m_wRmotionA), cross0, angular0);
            hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig->m_wRmotionB), cross1, angular1);

            angular0.zeroComponent<3>();
            angular1.zeroComponent<3>();

            if (MODE == 0)
            {
                hkMxSingle<MXLENGTH> lastAng0;
                lastAng0.setVector(motionA.m_previousStepAngularVelocity);
                hkMxSingle<MXLENGTH> lastAng1;
                lastAng1.setVector(motionB.m_previousStepAngularVelocity);
                hkMxVector<MXLENGTH> mulA;
                mulA.setMul(angular0, lastAng0);
                hkMxVector<MXLENGTH> mulB;
                mulB.setMul(angular1, lastAng1);
                mulA.add(mulB);
                hkVector4f drhs;
                mulA.horizontalAdd<3>(drhs);
                drhs.add(deltaRhsLinOnly);
                drhs.store<MXLENGTH>(reinterpret_cast<hkFloat32*>(&deltaRhs) + i);
            }

            mxJacobian->packManifoldAngular(0, i, angular0, angular1);
            hkMxHalf8<MXLENGTH>::reducePrecision(angular0);
            hkMxHalf8<MXLENGTH>::reducePrecision(angular1);

            angular0.mul(angular0);
            angular1.mul(angular1);
            hkMxSingle<MXLENGTH> iia; iia.setVector(invInertiaA);
            hkMxSingle<MXLENGTH> iib; iib.setVector(invInertiaB);
            angular0.mul(iia);
            angular1.mul(iib);
            angular0.add(angular1);
            hkVector4f sumInvInertia;
            hkMxSingle<MXLENGTH> sumi;
            sumInvInertia.setAdd(invInertiaA, invInertiaB);
            sumi.setVector(sumInvInertia);
            angular0.setW(sumi);

            {
                hkVector4f vInvMass;
                angular0.horizontalAdd<4>(vInvMass);
                vInvMass.store<MXLENGTH>(reinterpret_cast<hkFloat32*>(&jacInvMass) + i);
            }
        }
    }

    {
        hkVector4f effMass;
        {
            hkVector4fComparison numPointsFilter;
            numPointsFilter.set(static_cast<hkVector4ComparisonMask::Mask>(0xf >> (4 - numPoints)));
            hkVector4fComparison ignorePoint;
            ignorePoint.setNot(numPointsFilter);
            ignorePoint.setOr(ignorePoint, jacInvMass.equalZero());
            effMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(reinterpret_cast<const hkVector4f&>(solverInfo.m_damping), jacInvMass);
            effMass.zeroIfTrue(ignorePoint);
        }
        effMass.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_effectiveMass[0]);
        effMass.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_effectiveMass[0]);
        effMass.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_effectiveMass[0]);
        effMass.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_effectiveMass[0]);

        hkVector4f distances;
        distances.load<4>(manifold->m_distances);
        float* distanceOffsets = manifoldCache->getDistanceOffsets();
        if (MODE == 2 || MODE == 3)
        {
            hkVector4f distanceOffset;
            distanceOffset.load<4>(distanceOffsets);
            distances.sub(distanceOffset);
        }
        else if (MODE == 0)
        {
            float* __restrict prevFrameRhss = manifoldCache->getPreviousFrameRhs();
            hkVector4f distanceOffset;
            distanceOffset.load<4>(distanceOffsets);
            hkVector4f prevFrameRhs;
            prevFrameRhs.load<4>(prevFrameRhss);
            // Q14: a copy of the distances; passing them directly would say the same.
            const hkVector4f distIn = distances;
            hknpCalculateCorrectedDistances(deltaRhs, distIn, distanceOffset, prevFrameRhs, &solverInfo, 1 - manifold->m_isNewSurface);
            distanceOffset.store<4>(distanceOffsets);
            prevFrameRhs.store<4>(prevFrameRhss);
            distances = prevFrameRhs;
        }

        hkVector4f rhs;
        const hkSimdFloat32 rhsFactor = -solverInfo.m_rhsFactor;
        rhs.setMul(rhsFactor, distances);

        if (MODE == 2 || MODE == 3)
        {
            const hknpSolverSumVelocity* solverSumVelA;
            const hknpSolverSumVelocity* solverSumVelB;
            if (!header->m_isLinkFlipped)
            {
                solverSumVelA = &solverSumVelAStream[motionA.m_solverId.value()];
                solverSumVelB = &solverSumVelBStream[motionB.m_solverId.value()];
            }
            else
            {
                solverSumVelA = &solverSumVelBStream[motionA.m_solverId.value()];
                solverSumVelB = &solverSumVelAStream[motionB.m_solverId.value()];
            }

            hkVector4f solverSumVelALin;
            solverSumVelA->getLinearVelocity(solverSumVelALin);
            hkVector4f solverSumVelAAng;
            solverSumVelA->getAngularVelocity(solverSumVelAAng);
            hkVector4f solverSumVelBAng;
            solverSumVelB->getAngularVelocity(solverSumVelBAng);

            hkVector4f updatedRhs;
            hkMxVector<4> angular0Mx;
            hkMxVector<4> angular1Mx;
            mxJacobian->unpackManifoldAngular(0, &angular0Mx, &angular1Mx);

            hknpContactSolverSetup_setRhsSubLastVelocity<4, 1>(
                normalInWorld, angular0Mx, angular1Mx,
                solverSumVelALin, *solverSumVelB->linearVelocity(),
                solverSumVelAAng, solverSumVelBAng,
                rhs, updatedRhs);
            rhs = updatedRhs;
        }

        rhs.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_rhs[0]);
        rhs.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_rhs[0]);
        rhs.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_rhs[0]);
        rhs.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_rhs[0]);
    }

    if (MODE != 3)
    {
        // 0 is hknpManifoldBase::TYPE_NORMAL
        if (manifold->m_manifoldType == 0)
        {
            if (!delayFriction)
            {
                hkVector4f contactAvgPosition = buildConfig->m_contactAvgPosition;
                hkSimdFloat32 previousImpulses;
                if (MODE == 0)
                {
                    previousImpulses.load<1>(&buildConfig->m_previousImpulses);
                }
                else
                {
                    previousImpulses.setZero();
                }
                hkVector4f contactAvgNormal = buildConfig->m_contactAvgNormal;	// Q14: this first value is not used; it is computed below.
                {	// Q14: a block of its own; how the original groups these statements is not known
                    hkVector4f normal = manifold->m_normal;
                    {
                        hkSimdFloat32 numPointsSr;
                        numPointsSr.setFromInt32(buildConfig->m_numPoints);
                        numPointsSr = numPointsSr - hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                        hkSimdFloat32 invNum;
                        invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);
                        hkVector4f variance;
                        variance.setMul(buildConfig->m_M2, invNum);
                        hkSimdFloat32 contactRadiusSquared = variance.horizontalAdd<3>();
                        contactRadius = contactRadiusSquared.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
                    }
                    hkSimdFloat32 sqrLength = buildConfig->m_contactAvgNormal.lengthSquared<3>();
                    hkVector4fComparison isConflictingNormal = sqrLength.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
                    contactAvgNormal.setMul(buildConfig->m_contactAvgNormal, sqrLength.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>());
                    contactAvgNormal.setSelect(isConflictingNormal, normal, contactAvgNormal);
                }

                buildConfig->_resetAvgPoint();

                hknpContactSolverSetup_buildFrictionJacobian<MODE>(
                    solverInfo, cdCacheForFrictionAndRestitutionOnly, manifold, manifoldCacheBuffer,
                    *buildConfig, static_cast<hknpMxContactJacobian*>(mxJacobian), static_cast<hknpMxContactJacobian*>(mxJacobianOnPpu), 0,
                    motionA, motionB, contactAvgPosition, contactAvgNormal, contactRadius, previousImpulses);
            }
        }
        else
        {
            hknpContactJacobianTypes::HeaderData& manifoldData = mxJacobian->m_manifoldData[0];
            manifoldData.m_manifoldType = manifold->m_manifoldType;
            mxJacobian->m_maxImpulsePerStep[0] = 0.0f;
            manifoldData.m_fractionOfClippedImpulseToApply = 0xff;
            mxJacobian->m_executeLastIterationOnly |= 1;
        }
    }

    if (MODE == 0 || MODE == 1)
    {
        const hknpCollisionFlags combinedBodyFlags = tl->m_modifierManager->getCombinedBodyFlagsSafe(cdBodyA, cdBodyB);
        header->m_enabledModifiers = combinedBodyFlags;
        if (manifold->m_collisionCache && tl->m_modifierManager->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, combinedBodyFlags))
        {
            hkMonitorStream& mStream = hkMonitorStream::getInstance();
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StFirePostJacSetup";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
            {
                const hknpModifierManager::ModifierEntries& modifiersPerFunction = tl->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
                int uniqueIterator = 0;
                do
                {
                    if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & combinedBodyFlags.get())
                    {
                        hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                        modifier->postContactJacobianSetup(*tl, solverInfo, cdBodyA, cdBodyB, manifoldCache, manifold, reinterpret_cast<hknpContactJacobian*>(mxJacobian), 0);
                    }
                } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
            }
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StBuildJac";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
        }
    }

    if (MODE == 0)
    {
        manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier.setOne();
    }
}

template void hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold<0>(
    const hknpSimulationThreadContext*, const hknpSolverInfo&, const hknpManifoldCollisionCache*, const hknpManifold*,
    BuildConfig* __restrict, const hknpCdBodyBase&, const hknpSolverSumVelocity*, const hknpCdBodyBase&, const hknpSolverSumVelocity*,
    hknpMxContactJacobianBase<1>* __restrict, hknpMxContactJacobianBase<1>* __restrict, int);
}   // namespace f4m_1417b1240

// @f4 0x1417b27f0
// hknpMxContactSolver::_stepJacobianBatch<1>   hknpmxcontactsolver.inl:1334
namespace f4m_1417b2800 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hknpSimulationThreadContext;
struct hknpManifoldCollisionCache;

struct hknpBodyId
{
	hkUint32 m_value;
};

struct hkCommand
{
	hkUint16 m_sizePaddedTo16;
	hkUint8 m_filterBits;
	hkUint8 m_primaryType;
	hkUint16 m_secondaryType;
};

class hkBlockStreamCommandWriter
{
public:
	virtual ~hkBlockStreamCommandWriter();
	virtual void beginWrite();
	virtual void endWrite();
	virtual void flush();
	virtual void exec(const hkCommand& command);
};

// Contact cache the solver reports the applied impulses into.
struct hknpManifoldCollisionCache
{
	hkUint8 m_pad0[0xb];
	hkUint8 m_propertiesOffsetDiv16;
	hkUint8 m_pad1[0x15 - 0xc];
	hkUint8 m_propertyKeysUsed;
	hkUint8 m_pad2[0x18 - 0x16];
	hkUint32 m_propertyOffsets;
	hkUint32 m_pad3;
	hkHalf m_frictionRhsMultiplier;

	__forceinline hkFloat32* getImpulses()
	{
		const int hasExtra = m_propertyKeysUsed & 1;
		const int propertySize = HK_NEXT_MULTIPLE_OF(16, (m_propertyOffsets & 0xf) * 4) * (1 - hasExtra);
		return reinterpret_cast<hkFloat32*>(reinterpret_cast<char*>(this) + (propertySize + (m_propertiesOffsetDiv16 + hasExtra * 4) * 16));
	}
};

namespace hknpContactJacobianTypes
{
	struct HeaderData
	{
		hkUint32 m_solverVelIdA;
		hkUint32 m_solverVelIdB;
		hknpBodyId m_bodyIdA;
		hknpBodyId m_bodyIdB;
		hkUint32 m_shapeKeyA;
		hkUint32 m_shapeKeyB;
		hkUint8 m_cellIndexA;
		hkUint8 m_cellIndexB;
		hkUint8 m_manifoldType;
		hkUint8 m_isLinkFlipped;
		hkUint8 m_numContactPoints;
		hkUint8 m_enableFriction;
		hkUint8 m_fractionOfClippedImpulseToApply;
		hkUint8 m_pad3;
		hkUint32 m_enabledModifiers;
		hkUint32 m_pad4;
		hknpManifoldCollisionCache* m_manifoldCache;
	};

	template <int MXLENGTH>
	struct ContactPointData
	{
		hkMxHalf8<MXLENGTH> m_angular;
		hkFloat32 m_effectiveMass[MXLENGTH];
		hkFloat32 m_rhs[MXLENGTH];
		hkFloat32 m_pad[2 * MXLENGTH];
	};
}

struct hknpContactFrictionJacobian
{
	hkFloat32 m_frictionEffMass[3];
	hkFloat32 m_frictionRadius;
	hkFloat32 m_frictionRhs[3];
	hkFloat32 m_maxFrictionImpulse;
	hkHalf m_deltaFrictionRhs[4];
	hkUint64 m_pad;
	hkHalf m_friction01Lin0[8];
	hkHalf m_friction0Ang01[8];
	hkHalf m_friction1Ang01[8];
	hkHalf m_frictionAngularAng01[8];
};

namespace hknpMxContactJacobianPacking
{
	// Unpacks the angular rows of four manifolds: every row holds one component of all of them.
	__forceinline void unpack(const hkMxVectorf<3>& rows, hkVector4f* __restrict v0, hkVector4f* __restrict v1)
	{
		hkMatrix4f packed; rows.storeTransposed4(packed);
		hkHalf8Util::unpackInterleaved(packed.getColumn<0>(), &v0[0], &v1[0]);
		hkHalf8Util::unpackInterleaved(packed.getColumn<1>(), &v0[1], &v1[1]);
		hkHalf8Util::unpackInterleaved(packed.getColumn<2>(), &v0[2], &v1[2]);
		hkHalf8Util::unpackInterleaved(packed.getColumn<3>(), &v0[3], &v1[3]);
	}
}

template <int MXLENGTH>
struct hknpMxContactJacobianBase
{
	hknpContactJacobianTypes::HeaderData m_manifoldData[MXLENGTH];
	hkUint8 m_disableNegImpulseClip;
	hkUint8 m_useIncreasedIterations;
	hkUint8 m_maxNumContactPoints;
	hkUint8 m_executeLastIterationOnly;
	hkFloat32 m_maxImpulsePerStep[MXLENGTH];
	__declspec(align(16)) hkFloat32 m_massChangerData[MXLENGTH];
	hkVector4f m_linear0[MXLENGTH];
	hknpContactJacobianTypes::ContactPointData<MXLENGTH> m_contactPointData[4];
	hknpContactFrictionJacobian m_friction[MXLENGTH];

	__forceinline static int getSizeOfJacobian() { return sizeof(hknpMxContactJacobianBase<MXLENGTH>); }

	__forceinline void unpackContactPointAngular(int pointIndex, hkMxVectorf<MXLENGTH>& angA, hkMxVectorf<MXLENGTH>& angB) const
	{
		if (MXLENGTH == 1)
		{
			m_contactPointData[pointIndex].m_angular.unpack(angA, angB);
		}
		else
		{
			hknpMxContactJacobianPacking::unpack(reinterpret_cast<const hkMxVectorf<3>&>(m_contactPointData[pointIndex].m_angular), angA.m_vec.v, angB.m_vec.v);
		}
	}
};

struct hknpContactSolverTemp
{
	hkFloat32 m_impulseApplied[4];
};

// Velocity of one body as the solver keeps it: linear and angular in 6 floats, then the packed inverse inertia and mass.
class hknpSolverVelocity
{
public:
	hkFloat32 m_linearVelocity[3];
	hkFloat32 m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;

	__forceinline void getLinearVelocity(hkVector4f& v) const { v.load<4>(m_linearVelocity); }
	__forceinline void getAngularVelocity(hkVector4f& v) const { v.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity); v.zeroComponent(3); }
	__forceinline void getInvInertia(hkVector4f& v) const
	{
		hkHalf8Util::unpackSecond(*reinterpret_cast<const hkVector4f*>(&m_angularVelocity[1]), v);
	}
	__forceinline void setVelocity(hkVector4fParameter linVel, hkVector4fParameter angVel)
	{
		hkVector4f angYZX; angYZX.setPermutation<hkVectorPermutation::YZXX>(angVel);
		reinterpret_cast<hkVector4f*>(m_linearVelocity)->setXYZ_W(linVel, angYZX);
		angYZX.store<2>(&m_angularVelocity[1]);
	}
};

struct hknpSolverStep
{
	enum { FIRST_ITERATION = 1, LAST_ITERATION = 2 };

	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline hkBool32 isFirstIteration() const { return m_flags & FIRST_ITERATION; }
	__forceinline hkBool32 isLastIteration() const { return m_flags & LAST_ITERATION; }
};

template <int MXLENGTH>
struct SolverVelocityPointers
{
	const hknpMxContactJacobianBase<MXLENGTH>* m_jac;
	hkPadSpu<hknpSolverVelocity*> m_solverVel[2];
	hknpSolverVelocity* m_solverVelA[MXLENGTH];
	hknpSolverVelocity* m_solverVelB[MXLENGTH];
	hkUint32 m_isAnyDynamicB;

	__forceinline SolverVelocityPointers() : m_isAnyDynamicB(0) {}

	template <int I>
	__forceinline void exec()
	{
		const int isLinkFlipped = m_jac->m_manifoldData[I].m_isLinkFlipped;
		m_solverVelA[I] = m_solverVel[isLinkFlipped] + m_jac->m_manifoldData[I].m_solverVelIdA;
		m_solverVelB[I] = m_solverVel[1 - isLinkFlipped] + m_jac->m_manifoldData[I].m_solverVelIdB;
		m_isAnyDynamicB |= m_jac->m_manifoldData[I].m_solverVelIdB;
	}
};

struct hknpEventType
{
	enum Enum { MANIFOLD_STATUS = 1, CONTACT_IMPULSE = 3, CONTACT_IMPULSE_CLIPPED = 4 };
};

// Event of the contact solver about one manifold.
struct hknpContactSolverEvent : public hkCommand
{
	hknpBodyId m_bodyIds[2];
	const void* m_contactJacobian;
	hkUint8 m_manifoldIndex;
	hkUint8 m_contactSolverType;

	hknpContactSolverEvent(hknpEventType::Enum type, int size, hknpBodyId bodyIdA, hknpBodyId bodyIdB)
	{
		m_filterBits = 0;
		m_primaryType = 3;
		m_secondaryType = hkUint16(type);
		m_sizePaddedTo16 = hkUint16(HK_NEXT_MULTIPLE_OF(16, size));
		m_bodyIds[0] = bodyIdA;
		m_bodyIds[1] = bodyIdB;
		m_contactJacobian = 0;
		m_manifoldIndex = 0;
		m_contactSolverType = 2;
	}
};

struct hknpInternalCommand
{
	enum Type { MOTION_WELD_TOI = 3 };
};

// Internal command sent when the solver clipped the impulse of a time-of-impact manifold.
struct hknpMotionWeldTOICommand : public hknpContactSolverEvent
{
	__forceinline hknpMotionWeldTOICommand(hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpContactSolverEvent(hknpEventType::Enum(hknpInternalCommand::MOTION_WELD_TOI), sizeof(hknpMotionWeldTOICommand), bodyIdA, bodyIdB)
	{
		m_primaryType = 2;
	}
};

class hknpModifier
{
public:
	struct ContactSolverCallbackInput
	{
		const void* m_jacobian;
		const void* m_jacobianPpu;
		hknpManifoldCollisionCache* m_manifoldCache;
		int m_manifoldIndex;
		hkBool32 m_wasClipped;
	};

	virtual ~hknpModifier();
	// only the table slots of the next six matter here: their parameters are left out, the last two have no known names
	virtual void getEnabledFunctions();
	virtual void manifoldCreatedCallback();
	virtual void manifoldProcessCallback();
	virtual void manifoldDestroyedCallback();
	virtual void unknown28();
	virtual void unknown30();
	virtual void postContactSolve(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, hkFloat32 frictionFactor);
	virtual void postContactImpulseClipped(const hknpSimulationThreadContext& tl, const hknpModifier::ContactSolverCallbackInput& input, const hkFloat32& sumImpulsesUnclipped, const hkFloat32& sumImpulses);
};

struct hknpModifierManager
{
	enum FunctionType { FUNCTION_POST_CONTACT_SOLVE = 4, FUNCTION_POST_CONTACT_IMPULSE_CLIPPED = 5 };

	struct ModifierEntry
	{
		hkUint32 m_enabledFlags;
		hknpModifier* m_modifier;
	};
	struct ModifierEntries
	{
		hkUint32 m_enabledFlags;
		int m_numModifiers;
		ModifierEntry m_entries[8];
	};

	__forceinline hkBool32 isEnabled(FunctionType type, hkFlags<FunctionType, hkUint32> flags) const { return flags.anyIsSet(m_modifiersPerFunction[type].m_enabledFlags); }

	ModifierEntries m_modifiersPerFunction[6];
};

class hknpSimulationThreadContext
{
public:
	hkPadSpu<void*> m_world;
	hkPadSpu<const void*> m_qualities;
	hkPadSpu<hkUint32> m_numQualities;
	hkPadSpu<const void*> m_materials;
	hkPadSpu<hkUint32> m_numMaterials;
	hkPadSpu<const void*> m_motionProperties;
	hkPadSpu<hknpModifierManager*> m_modifierManager;
	hkUint8 m_pad[0x3a0 - 0x38];
	hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;

	__forceinline void execCommand(const hkCommand& command) const { m_commandWriter->exec(command); }
};

// Velocities, masses and accumulated impulses of the bodies of one Mx contact jacobian.
template <int MXLENGTH, int DYNAMIC_B>
struct VelocitiesForContactPoints
{
	const hknpMxContactJacobianBase<MXLENGTH>* m_jac;
	int m_jacobianId;
	hknpContactSolverTemp* m_temps;
	hkMxVectorf<MXLENGTH> m_linear0;
	hkMxVectorf<MXLENGTH> m_linVelA;
	hkMxVectorf<MXLENGTH> m_angVelA;
	hkMxVectorf<MXLENGTH> m_invInertiaA;
	hkMxVectorf<MXLENGTH> m_linVelB;
	hkMxVectorf<MXLENGTH> m_angVelB;
	hkMxVectorf<MXLENGTH> m_invInertiaB;
	hkSimdFloat32 m_sumImpulses;
	hkSimdFloat32 m_sumImpulsesUnclipped;

	enum { IS_DYNAMIC_B = DYNAMIC_B };

	__forceinline VelocitiesForContactPoints(const hknpMxContactJacobianBase<MXLENGTH>* jac, hknpContactSolverTemp* temps) : m_jac(jac), m_temps(temps) {}

	__forceinline void zeroSumImpulses()
	{
		m_sumImpulses.setZero();
		m_sumImpulsesUnclipped.setZero();
	}

	__forceinline void zeroIfNotActive(const hkVector4fComparison& mask, hkSimdFloat32& activity) { activity.zeroIfFalse(mask); }
	__forceinline void calcActivity(hkSimdFloat32Parameter dv, hkSimdFloat32Parameter impulseApplied, hkSimdFloat32& activity) { activity.setMax(dv, impulseApplied); }

	template <int CALC_MAX_DV, int USE_MASK>
	void calculateAndApplyNormalForces(int pointIndex, const hkVector4fComparison* __restrict mask, hkVector4f* __restrict maxDv);
};

namespace hknpContactSolverFunctions
{
	// Velocity change a contact point still needs along the normal.
	template <int MXLENGTH, int DYNAMIC_B>
	__forceinline void calcDv(const hkMxVectorf<MXLENGTH>& linear0, const hkMxVectorf<MXLENGTH>& angA, const hkMxVectorf<MXLENGTH>& angB,
		const hkMxVectorf<MXLENGTH>& linVelA, const hkMxVectorf<MXLENGTH>& linVelB, const hkMxVectorf<MXLENGTH>& angVelA, const hkMxVectorf<MXLENGTH>& angVelB,
		hkSimdFloat32Parameter rhs, hkSimdFloat32& dv)
	{
		hkMxVectorf<MXLENGTH> linVel;
		hkMxVectorf<MXLENGTH> relVel;
		if (DYNAMIC_B)
		{
			linVel.setSub(linVelA, linVelB);
			hkMxVectorf<MXLENGTH> relVelB; relVelB.setMul(angVelB, angB);
			relVel.setAddMul(relVelB, angVelA, angA);
		}
		else
		{
			linVel = linVelA;
			relVel.setMul(angVelA, angA);
		}
		relVel.addMul(linear0, linVel);
		hkSimdFloat32 dots; relVel.horizontalAdd<3>(dots);
		dv = rhs - dots;
	}

	// Clips the impulse of a contact point against zero and against the largest impulse of the manifold.
	template <int MXLENGTH>
	__forceinline void clipImpulse(const hknpMxContactJacobianBase<MXLENGTH>* __restrict jac, hkSimdFloat32Parameter impulseApplied, hkSimdFloat32& impulse, hkSimdFloat32& sumImpulsesUnclipped)
	{
		hkVector4fComparison noClip; noClip.set((hkVector4ComparisonMask::Mask)((-(int)jac->m_disableNegImpulseClip) & 0xf));
		hkSimdFloat32 minImpulse; minImpulse = -impulseApplied;
		minImpulse.setSelect(noClip, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), minImpulse);
		impulse.setMax(minImpulse, impulse);
		sumImpulsesUnclipped.add(impulse);

		hkVector4f maxImpulseF4; maxImpulseF4.load<MXLENGTH>(jac->m_maxImpulsePerStep);
		hkSimdFloat32 maxImpulse; maxImpulse = maxImpulseF4.getComponent<0>();
		const hkVector4fComparison isClipped = maxImpulse.less(impulse);
		if (isClipped.anyIsSet())
		{
			hkSimdFloat32 fraction; fraction.setFromUint8(jac->m_manifoldData[0].m_fractionOfClippedImpulseToApply);
			impulse.setSelect(isClipped, fraction * hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>() * maxImpulse, impulse);
		}
	}

	template <int MXLENGTH>
	__forceinline void applyImpulseAB(hkSimdFloat32Parameter impulse, const hkMxVectorf<MXLENGTH>& linear0, const hkMxVectorf<MXLENGTH>& angA, const hkMxVectorf<MXLENGTH>& angB,
		const hkMxVectorf<MXLENGTH>& invInertiaA, const hkMxVectorf<MXLENGTH>& invInertiaB,
		hkMxVectorf<MXLENGTH>& linVelA, hkMxVectorf<MXLENGTH>& linVelB, hkMxVectorf<MXLENGTH>& angVelA, hkMxVectorf<MXLENGTH>& angVelB)
	{
		hkMxVectorf<MXLENGTH> impulses; impulses.setAll(impulse);
		hkMxVectorf<MXLENGTH> dAngA; dAngA.setMul(impulses, invInertiaA);
		hkMxVectorf<MXLENGTH> dAngB; dAngB.setMul(impulses, invInertiaB);
		hkMxVectorf<MXLENGTH> dLinA; dLinA.setScalarBroadcast<3>(dAngA);
		hkMxVectorf<MXLENGTH> dLinB; dLinB.setScalarBroadcast<3>(dAngB);
		dLinA.mul(linear0);
		dLinB.mul(linear0);
		dAngA.mul(angA);
		dAngB.mul(angB);
		linVelA.setAdd(linVelA, dLinA);
		linVelB.setSub(linVelB, dLinB);
		angVelA.setAdd(angVelA, dAngA);
		angVelB.setAdd(angVelB, dAngB);
	}

	template <int MXLENGTH>
	__forceinline void applyImpulseA(hkSimdFloat32Parameter impulse, const hkMxVectorf<MXLENGTH>& linear0, const hkMxVectorf<MXLENGTH>& angA, const hkMxVectorf<MXLENGTH>& angB,
		const hkMxVectorf<MXLENGTH>& invInertiaA, hkMxVectorf<MXLENGTH>& linVelA, hkMxVectorf<MXLENGTH>& angVelA)
	{
		hkMxVectorf<MXLENGTH> impulses; impulses.setAll(impulse);
		hkMxVectorf<MXLENGTH> dAngA; dAngA.setMul(impulses, invInertiaA);
		hkMxVectorf<MXLENGTH> dLinA; dLinA.setScalarBroadcast<3>(dAngA);
		dLinA.mul(linear0);
		dAngA.mul(angA);
		linVelA.setAdd(linVelA, dLinA);
		angVelA.setAdd(angVelA, dAngA);
	}
}

template <int MXLENGTH, int DYNAMIC_B>
template <int CALC_MAX_DV, int USE_MASK>
__forceinline void VelocitiesForContactPoints<MXLENGTH, DYNAMIC_B>::calculateAndApplyNormalForces(int pointIndex, const hkVector4fComparison* __restrict mask, hkVector4f* __restrict maxDv)
{
	hkMxVectorf<MXLENGTH> angA, angB;
	m_jac->unpackContactPointAngular(pointIndex, angA, angB);
	hkSimdFloat32 rhs; rhs.load<1>(m_jac->m_contactPointData[pointIndex].m_rhs);
	hkSimdFloat32 dv;
	hknpContactSolverFunctions::calcDv<MXLENGTH, DYNAMIC_B>(m_linear0, angA, angB, m_linVelA, m_linVelB, m_angVelA, m_angVelB, rhs, dv);
	hkSimdFloat32 impulseApplied; impulseApplied.load<1>(&m_temps->m_impulseApplied[pointIndex]);
	hkSimdFloat32 activity; activity.setMax(dv, impulseApplied);
	// Q14: INFERRED: with more than one manifold the lanes that are not active are masked out; the game only instantiates MXLENGTH = 1, where this never runs.
	if (USE_MASK && MXLENGTH > 1)
	{
		zeroIfNotActive(*mask, activity);
	}
	if (activity.isGreaterZero())
	{
		if (CALC_MAX_DV)
		{
			hkVector4f dvF4; dvF4.setAll(dv);
			maxDv->setMax(*maxDv, dvF4);
		}
		hkSimdFloat32 effMass; effMass.load<1>(m_jac->m_contactPointData[pointIndex].m_effectiveMass);
		hkSimdFloat32 impulse; impulse.setMul(effMass, dv);
		hknpContactSolverFunctions::clipImpulse<MXLENGTH>(m_jac, impulseApplied, impulse, m_sumImpulsesUnclipped);
		m_sumImpulses.add(impulse);
		if (DYNAMIC_B)
		{
			hknpContactSolverFunctions::applyImpulseAB<MXLENGTH>(impulse, m_linear0, angA, angB, m_invInertiaA, m_invInertiaB, m_linVelA, m_linVelB, m_angVelA, m_angVelB);
		}
		else
		{
			hknpContactSolverFunctions::applyImpulseA<MXLENGTH>(impulse, m_linear0, angA, angB, m_invInertiaA, m_linVelA, m_angVelA);
		}
		const hkSimdFloat32 newImpulse = impulse + impulseApplied;
		newImpulse.store<1>(&m_temps->m_impulseApplied[pointIndex]);
	}
}

// Calls exec<0> to exec<N - 1> of an operation, one per lane of an Mx element.
template <int N>
struct hkMxLoop
{
	template <typename Operation>
	static __forceinline void exec(Operation& operation)
	{
		hkMxLoop<N - 1>::exec(operation);
		operation.template exec<N - 1>();
	}
};

template <>
struct hkMxLoop<0>
{
	template <typename Operation>
	static __forceinline void exec(Operation& operation) {}
};

template <int MXLENGTH>
struct LoadVelocities
{
	hknpSolverVelocity* const* m_solverVel;
	hkMxVectorf<MXLENGTH>* m_linVel;
	hkMxVectorf<MXLENGTH>* m_angVel;
	hkMxVectorf<MXLENGTH>* m_invInertia;

	__forceinline LoadVelocities(hknpSolverVelocity* const* solverVel, hkMxVectorf<MXLENGTH>* linVel, hkMxVectorf<MXLENGTH>* angVel, hkMxVectorf<MXLENGTH>* invInertia)
		: m_solverVel(solverVel), m_linVel(linVel), m_angVel(angVel), m_invInertia(invInertia) {}

	template <int I>
	__forceinline void exec()
	{
		m_solverVel[I]->getLinearVelocity(m_linVel->m_vec.v[I]);
		m_solverVel[I]->getAngularVelocity(m_angVel->m_vec.v[I]);
		m_solverVel[I]->getInvInertia(m_invInertia->m_vec.v[I]);
	}
};

template <int MXLENGTH>
struct SaveVelocities
{
	hknpSolverVelocity* const* m_solverVel;
	const hkMxVectorf<MXLENGTH>* m_linVel;
	const hkMxVectorf<MXLENGTH>* m_angVel;

	__forceinline SaveVelocities(hknpSolverVelocity* const* solverVel, const hkMxVectorf<MXLENGTH>* linVel, const hkMxVectorf<MXLENGTH>* angVel)
		: m_solverVel(solverVel), m_linVel(linVel), m_angVel(angVel) {}

	template <int I>
	__forceinline void exec()
	{
		m_solverVel[I]->setVelocity(m_linVel->m_vec.v[I], m_angVel->m_vec.v[I]);
	}
};

template <int MXLENGTH>
__forceinline void getVelocities(hknpSolverVelocity* const* solverVel, hkMxVectorf<MXLENGTH>& linVel, hkMxVectorf<MXLENGTH>& angVel, hkMxVectorf<MXLENGTH>& invInertia)
{
	LoadVelocities<MXLENGTH> load(solverVel, &linVel, &angVel, &invInertia);
	hkMxLoop<MXLENGTH>::exec(load);
}

template <int MXLENGTH>
__forceinline void setVelocities(const hkMxVectorf<MXLENGTH>& linVel, const hkMxVectorf<MXLENGTH>& angVel, hknpSolverVelocity* const* solverVel)
{
	SaveVelocities<MXLENGTH> save(solverVel, &linVel, &angVel);
	hkMxLoop<MXLENGTH>::exec(save);
}

// Exports the solved impulses back into the contact caches.
template <int MXLENGTH>
struct ExportRhs
{
	const hknpMxContactJacobianBase<MXLENGTH>* m_jac;
	hknpContactSolverTemp* m_temps;
	hkVector4f m_frictionFactor;
	hkFloat32* m_impulsesOut[MXLENGTH];
	hkHalf* m_frictionOut[MXLENGTH];

	template <int I>
	__forceinline void exec()
	{
		if (m_jac->m_manifoldData[I].m_manifoldCache)
		{
			hkFloat32* __restrict impulsesOut = m_impulsesOut[I];
			hkVector4f factor; factor.setBroadcast<I>(m_frictionFactor);
			hkVector4f impulses; impulses.load<4>(m_temps->m_impulseApplied);
			impulses.store<4>(impulsesOut);
			factor.store<1, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(m_frictionOut[I]);
		}
	}
};

namespace hknpContactSolverFunctions
{
	// Error of the three friction rows (two linear, one angular): the right hand side minus the current velocity along each row.
	template <int I, typename VELOCITIES>
	__forceinline void calcFrictionImpulse3(const hknpContactFrictionJacobian* __restrict jac, const hknpSolverStep& solverStep, const VELOCITIES& vel, hkVector4f& dv)
	{
		hkVector4f ang0A, ang0B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &ang0A, &ang0B);
		hkVector4f ang1A, ang1B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &ang1A, &ang1B);
		hkVector4f ang2A, ang2B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &ang2A, &ang2B);

		hkVector4f d0; d0.setMul(ang0A, vel.m_angVelA.template getVector<I>());
		hkVector4f d1; d1.setMul(ang1A, vel.m_angVelA.template getVector<I>());
		hkVector4f d2; d2.setMul(ang2A, vel.m_angVelA.template getVector<I>());

		hkVector4f lin0, lin1; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0, &lin1);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			d0.addMul(ang0B, vel.m_angVelB.template getVector<I>());
			d1.addMul(ang1B, vel.m_angVelB.template getVector<I>());
			d2.addMul(ang2B, vel.m_angVelB.template getVector<I>());

			hkVector4f linVel; linVel.setSub(vel.m_linVelA.template getVector<I>(), vel.m_linVelB.template getVector<I>());
			d0.addMul(lin0, linVel);
			d1.addMul(lin1, linVel);
		}
		else
		{
			d0.addMul(lin0, vel.m_linVelA.template getVector<I>());
			d1.addMul(lin1, vel.m_linVelA.template getVector<I>());
		}

		// d0, d1, d2 hold the products of one row each: transpose them, then add the columns.
		{
			const hkQuadFloat32 tmp = _mm_unpacklo_ps(d0.m_quad, d1.m_quad);
			const hkQuadFloat32 columnTmp = _mm_shuffle_ps(_mm_unpackhi_ps(d0.m_quad, d1.m_quad), d2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
			d0.m_quad = _mm_movelh_ps(tmp, d2.m_quad);
			d1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(d0.m_quad, tmp), d2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
			d2.m_quad = columnTmp;
		}
		hkVector4f dots; dots.setAdd(d0, d1);
		dots.add(d2);

		hkVector4f rhs; rhs.load<4>(jac->m_frictionRhs);
		hkVector4f deltaRhs; deltaRhs.load<4>(jac->m_deltaFrictionRhs);
		rhs.addMul(solverStep.m_intregratePositionFactor, deltaRhs);
		dv.setSub(rhs, dots);
	}

	// Applies the three friction impulses (two linear, one angular) to the velocities of the bodies.
	template <int I, typename VELOCITIES>
	__forceinline void applyFrictionImpulse3(const hknpContactFrictionJacobian* jac, VELOCITIES& vel, const hkVector4f& impulse)
	{
		hkVector4f invInertiaB, dLin0B, dAng0B, linVelB, angVelB, dLin1B, dAng1B, dAng2B;
		hkVector4f lin0, lin1; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0, &lin1);
		hkVector4f ang0A, ang0B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &ang0A, &ang0B);
		hkVector4f invInertiaA; vel.m_invInertiaA.template getVector<I>(invInertiaA);
		hkVector4f dAng0A; dAng0A.setMul(invInertiaA, ang0A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			vel.m_invInertiaB.template getVector<I>(invInertiaB);
			dLin0B.setMul(invInertiaB.getComponent<3>(), lin0);
		}
		hkVector4f dLin0A; dLin0A.setMul(invInertiaA.getComponent<3>(), lin0);
		hkVector4f linVelA; vel.m_linVelA.template getVector<I>(linVelA);
		const hkSimdFloat32 impulse0 = impulse.getComponent<0>();
		linVelA.addMul(impulse0, dLin0A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dAng0B.setMul(invInertiaB, ang0B);
		}
		hkVector4f angVelA; vel.m_angVelA.template getVector<I>(angVelA);
		angVelA.addMul(impulse0, dAng0A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			vel.m_linVelB.template getVector<I>(linVelB);
			linVelB.subMul(impulse0, dLin0B);
			vel.m_angVelB.template getVector<I>(angVelB);
			angVelB.addMul(impulse0, dAng0B);
		}
		hkVector4f ang1A, ang1B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &ang1A, &ang1B);
		hkVector4f dAng1A; dAng1A.setMul(invInertiaA, ang1A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dLin1B.setMul(invInertiaB.getComponent<3>(), lin1);
		}
		hkVector4f dLin1A; dLin1A.setMul(invInertiaA.getComponent<3>(), lin1);
		const hkSimdFloat32 impulse1 = impulse.getComponent<1>();
		linVelA.addMul(impulse1, dLin1A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dAng1B.setMul(invInertiaB, ang1B);
		}
		angVelA.addMul(impulse1, dAng1A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			linVelB.subMul(impulse1, dLin1B);
			angVelB.addMul(impulse1, dAng1B);
		}
		hkVector4f ang2A, ang2B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &ang2A, &ang2B);
		hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jac->m_frictionRadius);
		const hkSimdFloat32 impulse2 = impulse.getComponent<2>();
		const hkSimdFloat32 angImpulse = impulse2 * frictionRadius;
		hkVector4f dAng2A; dAng2A.setMul(invInertiaA, ang2A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dAng2B.setMul(invInertiaB, ang2B);
		}
		angVelA.addMul(angImpulse, dAng2A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			angVelB.addMul(angImpulse, dAng2B);
		}
		vel.m_linVelA.template setVector<I>(linVelA);
		vel.m_angVelA.template setVector<I>(angVelA);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			vel.m_linVelB.template setVector<I>(linVelB);
			vel.m_angVelB.template setVector<I>(angVelB);
		}
	}

	template <int I, typename VELOCITIES, typename EXPORT_RHS>
	__forceinline void calculateAndApplyFriction(VELOCITIES& vel, const hknpContactFrictionJacobian* __restrict jac, const hknpSolverStep& solverStep,
		hknpContactSolverTemp* __restrict temps, int manifoldIndex, EXPORT_RHS& exportRhs)
	{
		if (!vel.m_jac->m_manifoldData[I].m_enableFriction)
		{
			exportRhs.m_frictionFactor(I) = 0.0f;
			return;
		}
		hkSimdFloat32 maxFriction; maxFriction.load<1>(&jac->m_maxFrictionImpulse);
		if (maxFriction <= hkSimdFloat32::getConstant<HK_QUADREAL_0>())
		{
			exportRhs.m_frictionFactor(I) = 0.0f;
			return;
		}

		hkVector4f dv; calcFrictionImpulse3<I, VELOCITIES>(jac, solverStep, vel, dv);
		hkVector4f effMass; effMass.load<4>(jac->m_frictionEffMass);
		hkVector4f impulse; impulse.setMul(effMass, dv);

		const hkSimdFloat32 maxFrictionSqr = maxFriction * maxFriction;
		if (impulse.lengthSquared<3>() > maxFrictionSqr)
		{
			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jac->m_frictionRadius);
			hkSimdFloat32 angError; angError.setMul(dv.getComponent<2>(), frictionRadius);
			const hkSimdFloat32 angErrorSqr = angError * angError;
			const hkSimdFloat32 linErrorLengthSqr = dv.lengthSquared<2>();
			const hkSimdFloat32 linErrorSqr = linErrorLengthSqr * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
			hkSimdFloat32 errorRatio;
			errorRatio.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linErrorSqr, angErrorSqr);
			hkSimdFloat32 errorRatioMin;
			errorRatioMin.setMin(errorRatio, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			hkSimdFloat32 linShare;
			linShare.setMax(errorRatioMin, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
			const hkSimdFloat32 linImpulseSqr = impulse.lengthSquared<2>();
			hkSimdFloat32 angImpulse = impulse.getComponent<2>();
			const hkSimdFloat32 invLinImpulse = linImpulseSqr.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			const hkSimdFloat32 angPart = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - linShare;
			hkSimdFloat32 angShare;
			angShare.setMax(angPart, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
			hkSimdFloat32 maxLinImpulse = linShare;
			maxLinImpulse.mul(maxFriction);
			hkSimdFloat32 maxAngImpulse = angShare;
			maxAngImpulse.mul(maxFriction);
			const hkSimdFloat32 linScale = maxLinImpulse * invLinImpulse;
			hkSimdFloat32 linFactor;
			linFactor.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linScale);
			angImpulse.setAbs(angImpulse);
			hkSimdFloat32 angScale;
			angScale.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngImpulse, angImpulse);
			hkSimdFloat32 angFactor;
			angFactor.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angScale);
			hkVector4f factors; factors.set(linFactor, linFactor, angFactor, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			impulse.mul(factors);

			if (solverStep.isLastIteration())
			{
				hkSimdFloat32 minFactor; minFactor.setMin(linFactor, angFactor);
				hkSimdFloat32 maxFactor; maxFactor.setMax(linFactor, angFactor);
				const hkSimdFloat32 scaledFactor = minFactor * hkSimdFloat32::getConstant<HK_QUADREAL_15>();
				hkSimdFloat32 frictionFactor; frictionFactor.setMin(scaledFactor, maxFactor);
				frictionFactor.store<1>(&exportRhs.m_frictionFactor(I));
			}
			else
			{
				exportRhs.m_frictionFactor(I) = 0.0f;
			}
		}
		else
		{
			exportRhs.m_frictionFactor(I) = 1.0f;
		}

		applyFrictionImpulse3<I, VELOCITIES>(jac, vel, impulse);
	}
}

// Calls the enabled modifiers after the contact solve of one manifold.
__forceinline void firePostContactSolve(const hknpSimulationThreadContext& tl, hkUint32 enabledModifiers, const hknpModifier::ContactSolverCallbackInput& input, hknpContactSolverTemp* temps, const hkFloat32& frictionFactor)
{
	const hknpModifierManager::ModifierEntries& entries = tl.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE];
	int m = 0;
	do
	{
		if (entries.m_entries[m].m_enabledFlags & enabledModifiers)
		{
			entries.m_entries[m].m_modifier->postContactSolve(tl, input, *reinterpret_cast<const hkVector4f*>(temps->m_impulseApplied), frictionFactor);
		}
	} while (++m < entries.m_numModifiers);
}

// Q14: this body is exact where it is inlined into _stepJacobianBatch<1>; compiled on its own it is not byte equal to the game's separate copies.
template <int MXLENGTH, int DYNAMIC_B>
__forceinline void solveMxContactJacobian(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
	SolverVelocityPointers<MXLENGTH>& solverVelPtr, const hknpMxContactJacobianBase<MXLENGTH>* jac,
	hknpContactSolverTemp* __restrict temps)
{
	VelocitiesForContactPoints<MXLENGTH, DYNAMIC_B> cp(jac, temps);
	getVelocities<MXLENGTH>(solverVelPtr.m_solverVelA, cp.m_linVelA, cp.m_angVelA, cp.m_invInertiaA);
	if (DYNAMIC_B)
	{
		getVelocities<MXLENGTH>(solverVelPtr.m_solverVelB, cp.m_linVelB, cp.m_angVelB, cp.m_invInertiaB);
	}

	hkVector4f mc; mc.setZero();
	mc.load<MXLENGTH>(jac->m_massChangerData);
	hkVector4f one; one = hkVector4f::getConstant<HK_QUADREAL_1>();
	{
		hkVector4f factor; factor.setAdd(one, mc);
		hkMxRealf<MXLENGTH> massFactor; massFactor.setBroadcast(factor);
		cp.m_invInertiaA.mul(massFactor);
	}
	if (DYNAMIC_B)
	{
		hkVector4f factor; factor.setSub(one, mc);
		hkMxRealf<MXLENGTH> massFactor; massFactor.setBroadcast(factor);
		cp.m_invInertiaB.mul(massFactor);
	}

	cp.m_linear0.moveLoad(jac->m_linear0);
	cp.zeroSumImpulses();
	hkMath::prefetch128(hkAddByteOffsetConst(temps, 128));

	const int numContactPoints = jac->m_maxNumContactPoints;
	for (int i = 0; i < numContactPoints; i++)
	{
		cp.calculateAndApplyNormalForces<0, 0>(i, 0, 0);
	}

	ExportRhs<MXLENGTH> exporter;
	hknpContactSolverFunctions::calculateAndApplyFriction<0>(cp, &cp.m_jac->m_friction[0], solverStep, temps, 0, exporter);
	// Q14: INFERRED: the friction of manifolds 1 to 3. This function solves MXLENGTH manifolds; the game only instantiates MXLENGTH = 1, where these calls never run.
	if (MXLENGTH > 1)
	{
		hknpContactSolverFunctions::calculateAndApplyFriction<(MXLENGTH > 1) ? 1 : 0>(cp, &cp.m_jac->m_friction[1], solverStep, temps, 1, exporter);
		hknpContactSolverFunctions::calculateAndApplyFriction<(MXLENGTH > 2) ? 2 : 0>(cp, &cp.m_jac->m_friction[2], solverStep, temps, 2, exporter);
		hknpContactSolverFunctions::calculateAndApplyFriction<(MXLENGTH > 3) ? 3 : 0>(cp, &cp.m_jac->m_friction[3], solverStep, temps, 3, exporter);
	}

	if (cp.m_jac->m_useIncreasedIterations)
	{
		hkVector4fComparison mask; mask.set<hkVector4ComparisonMask::MASK_XYZW>();
		for (int iteration = 0; iteration < 16; iteration++)
		{
			hkVector4f maxDv; maxDv.setZero();
			for (int i = 0; i < numContactPoints; i++)
			{
				cp.calculateAndApplyNormalForces<1, 1>(i, &mask, &maxDv);
			}
			hkSimdFloat32 threshold; threshold.load<1>(&solverInfo->m_maxApproachSpeedForHighQualitySolver);
			if (maxDv.horizontalMax<MXLENGTH>() < threshold)
			{
				break;
			}
		}
	}

	setVelocities<MXLENGTH>(cp.m_linVelA, cp.m_angVelA, solverVelPtr.m_solverVelA);
	if (DYNAMIC_B)
	{
		setVelocities<MXLENGTH>(cp.m_linVelB, cp.m_angVelB, solverVelPtr.m_solverVelB);
	}

	if (solverStep.isLastIteration())
	{
		exporter.m_jac = cp.m_jac;
		exporter.m_temps = cp.m_temps;
		hkUint32 enabledModifiers = 0;
		for (int i = 0; i < MXLENGTH; i++)
		{
			hknpManifoldCollisionCache* cache = jac->m_manifoldData[i].m_manifoldCache;
			enabledModifiers |= cp.m_jac->m_manifoldData[i].m_enabledModifiers;
			if (cache)
			{
				exporter.m_impulsesOut[i] = cache->getImpulses();
				exporter.m_frictionOut[i] = &cache->m_frictionRhsMultiplier;
			}
			else
			{
				exporter.m_impulsesOut[i] = 0;
				exporter.m_frictionOut[i] = 0;
			}
		}

		const int clippedMask = cp.m_sumImpulses.less(cp.m_sumImpulsesUnclipped).getMask();
		if (clippedMask)
		{
			hknpModifier::ContactSolverCallbackInput callbackInput;
			callbackInput.m_jacobian = cp.m_jac;
			callbackInput.m_jacobianPpu = cp.m_jac;
			callbackInput.m_wasClipped = 1;
			for (int i = 0; i < MXLENGTH; i++)
			{
				if (clippedMask & (1 << i))
				{
					callbackInput.m_manifoldIndex = i;
					const hknpContactJacobianTypes::HeaderData& manifold = cp.m_jac->m_manifoldData[i];
					if (manifold.m_manifoldType == 2)
					{
						hknpMotionWeldTOICommand command(manifold.m_bodyIdA, manifold.m_bodyIdB);
						command.m_contactJacobian = callbackInput.m_jacobian;
						command.m_manifoldIndex = hkUint8(callbackInput.m_manifoldIndex);
						command.m_contactSolverType = 1;
						tl.execCommand(command);
					}
					callbackInput.m_manifoldCache = cp.m_jac->m_manifoldData[i].m_manifoldCache;
					const hkFlags<hknpModifierManager::FunctionType, hkUint32> modifierFlags = manifold.m_enabledModifiers;
					if (tl.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED].m_enabledFlags & modifierFlags.get())
					{
						__declspec(align(16)) hkFloat32 sumImpulsesUnclippedF4[MXLENGTH];
						__declspec(align(16)) hkFloat32 sumImpulsesF4[MXLENGTH];
						cp.m_sumImpulses.store<MXLENGTH>(sumImpulsesF4);
						cp.m_sumImpulsesUnclipped.store<MXLENGTH>(sumImpulsesUnclippedF4);
						const hknpModifierManager::ModifierEntries& entries = tl.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED];
						int m = 0;
						do
						{
							if (entries.m_entries[m].m_enabledFlags & modifierFlags.get())
							{
								entries.m_entries[m].m_modifier->postContactImpulseClipped(tl, callbackInput, sumImpulsesUnclippedF4[i], sumImpulsesF4[i]);
							}
						} while (++m < entries.m_numModifiers);
					}
				}
			}
		}

		for (int i = 0; i < MXLENGTH; i++)
		{
			if (tl.m_modifierManager->isEnabled(hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE, enabledModifiers))
			{
				hknpModifier::ContactSolverCallbackInput callbackInput;
				callbackInput.m_jacobian = cp.m_jac;
				callbackInput.m_jacobianPpu = cp.m_jac;
				callbackInput.m_wasClipped = clippedMask != 0;
				callbackInput.m_manifoldIndex = i;
				callbackInput.m_manifoldCache = cp.m_jac->m_manifoldData[i].m_manifoldCache;
				firePostContactSolve(tl, enabledModifiers, callbackInput, cp.m_temps, exporter.m_frictionFactor(i));
			}
		}

		hkMxLoop<MXLENGTH>::exec(exporter);
	}
}

class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase
{
	class Block;

	class Range
	{
	public:
		Block* m_startBlock;
		hkUint16 m_startByteLocation;
		hkUint16 m_startBlockNumElements;
		int m_numElements;
	};

	class LinkedRange : public Range
	{
	public:
		LinkedRange* m_next;
		hkUint64 m_pad;
	};

	class Reader
	{
	public:
		void setToRange(const Range* range);

		__forceinline const void* access() const { return m_currentByteLocation; }
		template <typename T>
		__forceinline const T* access() const { return reinterpret_cast<const T*>(m_currentByteLocation); }

		template <typename T>
		__forceinline const T* advanceAndAccessNext(int size)
		{
			m_numElementsToReadInThisBlock--;
			if (m_numElementsToReadInThisBlock > 0)
			{
				const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, size);
				m_currentByteLocation = nextLocation;
				return reinterpret_cast<const T*>(nextLocation);
			}
			return static_cast<const T*>(advanceToNewBlock());
		}

		template <typename T>
		__forceinline const T* advanceAndAccessNext() { return advanceAndAccessNext<T>(T::getSizeOfJacobian()); }

	protected:
		const void* advanceToNewBlock();

		const Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};

	class Modifier : public Reader
	{
	public:
		__forceinline void* access() { return const_cast<char*>(m_currentByteLocation); }

		__forceinline void* advanceAndAccessNext(int size)
		{
			m_currentByteLocation = hkAddByteOffsetConst(m_currentByteLocation, size);
			m_numElementsToReadInThisBlock--;
			if (m_numElementsToReadInThisBlock > 0)
			{
				return const_cast<char*>(m_currentByteLocation);
			}
			return advanceToNewBlock();
		}

	protected:
		void* advanceToNewBlock();

		hkThreadLocalBlockStreamAllocator* m_allocator;
	};
}

class hknpCsJacAndTempsRange : public hkBlockStreamBase::LinkedRange
{
public:
	hkUint8 m_solverId;
	hkUint8 m_pad1[15];
	hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hkUint64 m_solveStateInfo[2];
};

class hknpMxContactSolver
{
public:
	template <int MXLENGTH>
	static void _stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
		hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* __restrict jacobians, const hkBlockStreamBase::Range* __restrict tempsRange);
};

// src: PC_PDB_2019 0x1417b2800
template <int MXLENGTH>
void hknpMxContactSolver::_stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
	hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* __restrict jacobians, const hkBlockStreamBase::Range* __restrict tempsRange)
{
	hkBlockStreamBase::Reader jacIterator;
	jacIterator.setToRange(jacobians);
	hkBlockStreamBase::Modifier tempsModifier;
	tempsModifier.setToRange(tempsRange);

	const hknpMxContactJacobianBase<MXLENGTH>* jac = jacIterator.access<hknpMxContactJacobianBase<MXLENGTH> >();
	SolverVelocityPointers<MXLENGTH> solverVelPtr;
	solverVelPtr.m_solverVel[0] = solverVelAStream;
	solverVelPtr.m_solverVel[1] = solverVelBStream;

	hknpContactSolverTemp* temps = static_cast<hknpContactSolverTemp*>(tempsModifier.access());
	while (jac)
	{
		if (solverStep.isFirstIteration())
		{
			hkVector4f::getConstant<HK_QUADREAL_0>().store<4>(temps->m_impulseApplied);
		}
		const hknpMxContactJacobianBase<MXLENGTH>* nextJac = jacIterator.advanceAndAccessNext<hknpMxContactJacobianBase<MXLENGTH> >();
		if (solverStep.isLastIteration() || !(jac->m_executeLastIterationOnly & 1))
		{
			solverVelPtr.m_jac = jac;
			hkMxLoop<MXLENGTH>::exec(solverVelPtr);
			if (solverVelPtr.m_isAnyDynamicB)
			{
				solveMxContactJacobian<MXLENGTH, 1>(tl, solverInfo, solverStep, solverVelPtr, solverVelPtr.m_jac, temps);
			}
			else
			{
				solveMxContactJacobian<MXLENGTH, 0>(tl, solverInfo, solverStep, solverVelPtr, solverVelPtr.m_jac, temps);
			}
		}
		jac = nextJac;
		temps = static_cast<hknpContactSolverTemp*>(tempsModifier.advanceAndAccessNext(sizeof(hknpContactSolverTemp)));
	}
}

template void hknpMxContactSolver::_stepJacobianBatch<1>(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
	hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* __restrict jacobians, const hkBlockStreamBase::Range* __restrict tempsRange);
}   // namespace f4m_1417b2800

// @f4 0x1417b4300
// hknpContactSolverFunctions::calculateAndApplyFriction<0,VelocitiesForContactPoints<1,1>,ExportRhs<1> >   hknpmxcontactsolver.inl:664
namespace f4m_1417b4310 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

struct hknpManifoldSolverInfo;

namespace hknpContactJacobianTypes
{
    struct HeaderData
    {
        unsigned int m_solverVelIdA;
        unsigned int m_solverVelIdB;
        unsigned int m_bodyIdA;
        unsigned int m_bodyIdB;
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned char m_cellIndexA;
        unsigned char m_cellIndexB;
        unsigned char m_manifoldType;
        unsigned char m_isLinkFlipped;
        unsigned char m_numContactPoints;
        unsigned char m_frictionEnabled;
        unsigned char m_fractionOfClippedImpulseToApply;
    };
}

template <int M>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[M];
};

struct hknpContactSolverTemp
{
    float m_impulseApplied[4];
};

struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius;
    float m_frictionRhs[3];
    float m_maxFrictionImpulse;
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    __declspec(align(16)) hkHalf m_friction01Lin0[8];
    __declspec(align(16)) hkHalf m_friction0Ang01[8];
    __declspec(align(16)) hkHalf m_friction1Ang01[8];
    __declspec(align(16)) hkHalf m_frictionAngularAng01[8];
};

struct hknpSolverStep
{
    hkPadSpu<int> m_currentStep;
    hkSimdFloat32 m_intregratePositionFactor;
    hkPadSpu<int> m_flags;

    enum { LAST_ITERATION = 2 };
    hkBool32 isLastIteration() const { return m_flags.val() & LAST_ITERATION; }
};

template <int M, int N>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<M>* m_jac;
    int m_jacobianId;
    hknpContactSolverTemp* m_temps;
    hkMxVector<M> m_linear0;
    hkMxVector<M> m_linearVelocityA;
    hkMxVector<M> m_angularVelocityA;
    hkMxVector<M> m_invInertiaA;
    hkMxVector<M> m_linearVelocityB;
    hkMxVector<M> m_angularVelocityB;
    hkMxVector<M> m_invInertiaB;
    hkSimdFloat32 m_sumImpulses;
    hkSimdFloat32 m_sumImpulsesUnclipped;
};

template <int M>
struct ExportRhs
{
    const hknpMxContactJacobianBase<M>* m_jac;
    hknpContactSolverTemp* m_temps;
    hkVector4f m_frictionMultiplier;
    float* m_impulseApplied[M];
    hknpManifoldSolverInfo* m_manifoldSolverInfo[M];
};

namespace hknpContactSolverFunctions {
template<int Mode, class Velocities, class Export>
void calculateAndApplyFriction(Velocities& velocities, const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep& step, hknpContactSolverTemp* __restrict temp, int point, Export& output);

// src: PC_PDB_2019 0x1417b0da0
template<int Mode, class Velocities>
__forceinline void calcFrictionImpulse3(const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep& step, const Velocities& velocities, hkVector4f& deltaOut)
{
    hkVector4f tangent0, tangent1, angularA0, angularA1, angularA2, angularB0, angularB1, angularB2;
    hkVector4f u, v, spin;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &angularA0, &angularB0);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &angularA1, &angularB1);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &angularA2, &angularB2);
    // Q14: Form the second tangent product before reducing the three axes together.
    v.setMul(velocities.m_angularVelocityA.getVector<0>(), angularA1);
    u.setMul(velocities.m_angularVelocityA.getVector<0>(), angularA0);
    spin.setMul(velocities.m_angularVelocityA.getVector<0>(), angularA2);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &tangent0, &tangent1);
    hkVector4f relativeVelocity;
    relativeVelocity.setSub(velocities.m_linearVelocityA.getVector<0>(), velocities.m_linearVelocityB.getVector<0>());
    v.addMul(angularB1, velocities.m_angularVelocityB.getVector<0>());
    u.addMul(angularB0, velocities.m_angularVelocityB.getVector<0>());
    spin.addMul(angularB2, velocities.m_angularVelocityB.getVector<0>());
    u.addMul(tangent0, relativeVelocity);
    v.addMul(tangent1, relativeVelocity);
    // Sum the two tangent dot products and the twist dot product in parallel.
    hkVector4UtilImpl<hkFloat32>::transpose(u, v, spin);
    hkVector4f velocity;
    velocity.setAdd(u, v);
    velocity.add(spin);

    hkVector4f correction;
    correction.load<4, HK_IO_SIMD_ALIGNED>(jac->m_deltaFictionRhs);
    hkVector4f delta;
    delta.load<4, HK_IO_SIMD_ALIGNED>(jac->m_frictionRhs);
    hkVector4f rhsFactor;
    rhsFactor.setAll(step.m_intregratePositionFactor);
    delta.addMul(rhsFactor, correction);
    deltaOut.setSub(delta, velocity);
}

// src: PC_PDB_2019 0x1417b0ed0
template<int Mode, class Velocities>
__forceinline void applyFrictionImpulse3(const hknpContactFrictionJacobian* jac,
    const hknpSolverStep&, Velocities& velocities, const hkVector4f& impulse, hknpContactSolverTemp*)
{
    hkVector4f tangent0, tangent1, angularA0, angularA1, angularA2, angularB0, angularB1, angularB2;
    hkVector4f angularA;
    hkVector4f angularB;
    hkVector4f linearA;
    hkVector4f linearB;
    // Q14: Unpack the tangent pair before reading inverse inertia vectors.
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &tangent0, &tangent1);
    hkVector4f inertiaA; velocities.m_invInertiaA.getVector<0>(inertiaA);
    hkVector4f inertiaB; velocities.m_invInertiaB.getVector<0>(inertiaB);
    const hkSimdFloat32 massA = inertiaA.getComponent<3>();
    const hkSimdFloat32 x = impulse.getComponent<0>();
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &angularA0, &angularB0);
    angularA0.mul(inertiaA);
    angularA0.mul(x);
    angularA.setAdd(velocities.m_angularVelocityA.getVector<0>(), angularA0);
    hkVector4f tangentA0; tangentA0.setMul(tangent0, massA);
    linearA.setAddMul(velocities.m_linearVelocityA.getVector<0>(), tangentA0, x);
    const hkSimdFloat32 massB = inertiaB.getComponent<3>();
    hkVector4f tangentB0; tangentB0.setMul(tangent0, massB);
    linearB.setSubMul(velocities.m_linearVelocityB.getVector<0>(), tangentB0, x);
    angularB0.mul(inertiaB);
    angularB0.mul(x);
    angularB.setAdd(velocities.m_angularVelocityB.getVector<0>(), angularB0);
    const hkSimdFloat32 y = impulse.getComponent<1>();
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &angularA1, &angularB1);
    angularA1.mul(inertiaA);
    angularB1.mul(inertiaB);
    hkVector4f tangentA1; tangentA1.setMul(tangent1, massA);
    linearA.addMul(tangentA1, y);
    angularA1.mul(y);
    angularA.add(angularA1);
    // Q14: Update body B linear velocity before its angular velocity on the second axis.
    hkVector4f tangentB1; tangentB1.setMul(tangent1, massB);
    linearB.subMul(tangentB1, y);
    angularB1.mul(y);
    angularB.add(angularB1);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &angularA2, &angularB2);
    hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jac->m_frictionRadius);
    const hkSimdFloat32 twist = impulse.getComponent<2>() * frictionRadius;
    angularA2.mul(inertiaA);
    angularA2.mul(twist);
    angularA.add(angularA2);
    angularB2.mul(inertiaB);
    angularB2.mul(twist);
    angularB.add(angularB2);
    // Q14: Store angular velocity A before linear velocity A.
    velocities.m_angularVelocityA.setVector<0>(angularA);
    velocities.m_linearVelocityA.setVector<0>(linearA);
    velocities.m_linearVelocityB.setVector<0>(linearB);
    velocities.m_angularVelocityB.setVector<0>(angularB);
}

// src: PC_PDB_2019 0x1417b4310
template<>
void calculateAndApplyFriction<0, VelocitiesForContactPoints<1, 1>, ExportRhs<1> >(
    VelocitiesForContactPoints<1, 1>& cp, const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep& solverStep, hknpContactSolverTemp* __restrict temps, int jacobianId, ExportRhs<1>& exporter)
{
    if (!cp.m_jac->m_manifoldData[0].m_frictionEnabled) {
        exporter.m_frictionMultiplier(0) = 0.0f;
        return;
    }

    const hkSimdFloat32 maxFrictionImpulse = hkSimdFloat32::fromFloat(jac->m_maxFrictionImpulse);
    if (maxFrictionImpulse <= hkSimdFloat32::getConstant<HK_QUADREAL_0>()) {
        exporter.m_frictionMultiplier(0) = 0.0f;
        return;
    }

    hkVector4f dv;
    calcFrictionImpulse3<0>(jac, solverStep, cp, dv);
    hkVector4f impulse;
    impulse.load<4, HK_IO_SIMD_ALIGNED>(jac->m_frictionEffMass);
    impulse.setMul(impulse, dv);
    if (impulse.lengthSquared<3>() > maxFrictionImpulse * maxFrictionImpulse) {
        // Split the friction limit between tangential motion and twist.
        hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jac->m_frictionRadius);
        const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        const hkSimdFloat32 angVel = dv.getComponent<2>() * frictionRadius;
        const hkSimdFloat32 angVelSqr = angVel * angVel;
        const hkSimdFloat32 speed = dv.lengthSquared<2>();
        const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        hkSimdFloat32 relLinFrictionImportance;
        relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(speed * half, angVelSqr);
        const hkSimdFloat32 minimum = hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>();
        const hkSimdFloat32 sumSqrLinFrictionImpulses = impulse.lengthSquared<2>();
        // Q14: Broadcast the twist impulse component before taking its absolute value after the linear clamp.
        hkSimdFloat32 angFrictionImpulse = impulse.getComponent<2>();
        const hkSimdFloat32 invLength = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
        relLinFrictionImportance.setMin(relLinFrictionImportance, one);
        relLinFrictionImportance.setMax(relLinFrictionImportance, minimum);
        const hkSimdFloat32 linearLimit = relLinFrictionImportance * maxFrictionImpulse;
        hkSimdFloat32 relAngFrictionImportance;
        relAngFrictionImportance.setMax(one - relLinFrictionImportance, minimum);
        const hkSimdFloat32 maxAngFriction = relAngFrictionImportance * maxFrictionImpulse;
        hkSimdFloat32 linFrictionMultiplier;
        linFrictionMultiplier.setMul(linearLimit, invLength);
        linFrictionMultiplier.setMin(one, linFrictionMultiplier);
        // Q14: Compute the absolute twist impulse into a temporary before dividing.
        hkSimdFloat32 absAngImpulse;
        absAngImpulse.setAbs(angFrictionImpulse);
        angFrictionImpulse = absAngImpulse;
        hkSimdFloat32 angFrictionMultiplier;
        angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
        angFrictionMultiplier.setMin(one, angFrictionMultiplier);

        hkVector4f multiplier;
        multiplier.set(linFrictionMultiplier, linFrictionMultiplier, angFrictionMultiplier, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        impulse.mul(multiplier);
        if (solverStep.isLastIteration()) {
            hkSimdFloat32 minMultiplier, maxMultiplier;
            minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
            maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
            minMultiplier.setMin(minMultiplier * hkSimdFloat32::getConstant<HK_QUADREAL_15>(), maxMultiplier);
            minMultiplier.store<1>(&exporter.m_frictionMultiplier(0));
        } else {
            exporter.m_frictionMultiplier(0) = 0.0f;
        }
    } else {
        exporter.m_frictionMultiplier(0) = 1.0f;
    }

    applyFrictionImpulse3<0>(jac, solverStep, cp, impulse, temps);
}
}
}   // namespace f4m_1417b4310

// @f4 0x1417b4760
// hknpContactSolverFunctions::calculateAndApplyFriction<0,VelocitiesForContactPoints<1,0>,ExportRhs<1> >   hknpmxcontactsolver.inl:664
namespace f4m_1417b4770 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpManifoldSolverInfo;

namespace hknpContactJacobianTypes
{
    struct HeaderData
    {
        unsigned int m_solverVelIdA;                // 0x00
        unsigned int m_solverVelIdB;                // 0x04
        unsigned int m_bodyIdA;                     // 0x08
        unsigned int m_bodyIdB;                     // 0x0C
        unsigned int m_shapeKeyA;                   // 0x10
        unsigned int m_shapeKeyB;                   // 0x14
        unsigned char m_cellIndexA;                 // 0x18
        unsigned char m_cellIndexB;                 // 0x19
        unsigned char m_manifoldType;               // 0x1A
        unsigned char m_isLinkFlipped;              // 0x1B
        unsigned char m_numContactPoints;           // 0x1C
        unsigned char m_frictionEnabled;            // 0x1D
        unsigned char m_fractionOfClippedImpulseToApply; // 0x1E
    };
}

template <int M> struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[M];
};

struct hknpContactSolverTemp
{
    float m_impulseApplied[4];
};

struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];                     // 0x00
    float m_frictionRadius;                         // 0x0C
    float m_frictionRhs[3];                         // 0x10
    float m_maxFrictionImpulse;                     // 0x1C
    hkHalf m_deltaFictionRhs[3];                    // 0x20
    hkHalf m_padding;                               // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];       // 0x30
    __declspec(align(16)) hkHalf m_friction0Ang01[8];       // 0x40
    __declspec(align(16)) hkHalf m_friction1Ang01[8];       // 0x50
    __declspec(align(16)) hkHalf m_frictionAngularAng01[8]; // 0x60
};

struct hknpSolverStep
{
    hkPadSpu<int> m_currentStep;                    // 0x00
    hkSimdFloat32 m_intregratePositionFactor;       // 0x10
    hkPadSpu<int> m_flags;                          // 0x20

    enum { LAST_ITERATION = 2 };
    hkBool32 isLastIteration() const { return m_flags.val() & LAST_ITERATION; }
};

template <int M, int N>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<M>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVector<M> m_linear0;                    // 0x20
    hkMxVector<M> m_linearVelocityA;            // 0x30
    hkMxVector<M> m_angularVelocityA;           // 0x40
    hkMxVector<M> m_invInertiaA;                // 0x50
    hkMxVector<M> m_linearVelocityB;            // 0x60
    hkMxVector<M> m_angularVelocityB;           // 0x70
    hkMxVector<M> m_invInertiaB;                // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xA0
};

template <int M>
struct ExportRhs
{
    const hknpMxContactJacobianBase<M>* m_jac;  // 0x00
    hknpContactSolverTemp* m_temps;             // 0x08
    hkVector4f m_frictionMultiplier;            // 0x10
    float* m_impulseApplied[M];                 // 0x20
    hknpManifoldSolverInfo* m_manifoldSolverInfo[M]; // 0x28
};

namespace hknpContactSolverFunctions {
template<int Mode, class Velocities, class Export>
void calculateAndApplyFriction(Velocities& cp, const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep& solverStep, hknpContactSolverTemp* __restrict temps, int point, Export& exporter);

// src: PC_PDB_2019 0x1417b10c0
template<int Mode, class Velocities>
__forceinline void calcFrictionImpulse3(const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep& solverStep, const Velocities& cp, hkVector4f& deltaOut)
{
    hkVector4f other;
    hkVector4f tangent0, tangent1, angular0, angular1, angular2;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &angular0, &other);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &angular1, &other);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &angular2, &other);
    hkVector4f u, v, spin;
    u.setMul(cp.m_angularVelocityA.getVector<0>(), angular0);
    v.setMul(cp.m_angularVelocityA.getVector<0>(), angular1);
    spin.setMul(cp.m_angularVelocityA.getVector<0>(), angular2);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &tangent0, &tangent1);
    hkVector4f dv;
    dv.load<4, HK_IO_SIMD_ALIGNED>(jac->m_frictionRhs);
    u.addMul(tangent0, cp.m_linearVelocityA.getVector<0>());
    v.addMul(tangent1, cp.m_linearVelocityA.getVector<0>());
    hkVector4UtilImpl<hkFloat32>::transpose(u, v, spin);
    hkVector4f velocity;
    velocity.setAdd(u, v);
    velocity.add(spin);
    hkVector4f correction;
    correction.load<4, HK_IO_SIMD_ALIGNED>(jac->m_deltaFictionRhs);
    dv.addMul(solverStep.m_intregratePositionFactor, correction);
    deltaOut.setSub(dv, velocity);
}

// src: PC_PDB_2019 0x1417b1170
template<int Mode, class Velocities>
__forceinline void applyFrictionImpulse3(const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep&, Velocities& cp, const hkVector4f& impulse, hknpContactSolverTemp*)
{
    hkVector4f other;
    hkVector4f tangent0, tangent1, angular0, angular1, angular2;
    const hkVector4f inertia = cp.m_invInertiaA.getVector<0>();
    // Q14: cache angular velocity alongside invInertiaA and preserve unpack/add/store order.
    const hkVector4f angVel = cp.m_angularVelocityA.getVector<0>();
    hkVector4f lin, ang;
    const hkSimdFloat32 invMass = inertia.getComponent<3>();
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &tangent0, &tangent1);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &angular0, &other);
    angular0.mul(inertia);
    const hkSimdFloat32 x = impulse.getComponent<0>();
    angular0.mul(x);
    ang.setAdd(angular0, angVel);
    tangent0.mul(invMass);
    tangent1.mul(invMass);
    tangent0.mul(x);
    lin.setAdd(tangent0, cp.m_linearVelocityA.getVector<0>());
    const hkSimdFloat32 y = impulse.getComponent<1>();
    tangent1.mul(y);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &angular1, &other);
    angular1.mul(inertia);
    angular1.mul(y);
    ang.add(angular1);
    lin.add(tangent1);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &angular2, &other);
    angular2.mul(inertia);
    hkSimdFloat32 fr; fr.load<1>(&jac->m_frictionRadius);
    const hkSimdFloat32 twist = impulse.getComponent<2>() * fr;
    ang.addMul(angular2, twist);
    cp.m_angularVelocityA.m_vec.v[0] = ang;
    cp.m_linearVelocityA.m_vec.v[0] = lin;
}

// src: PC_PDB_2019 0x1417b4770
template<>
void calculateAndApplyFriction<0, VelocitiesForContactPoints<1, 0>, ExportRhs<1> >(
    VelocitiesForContactPoints<1, 0>& cp, const hknpContactFrictionJacobian* __restrict jac,
    const hknpSolverStep& solverStep, hknpContactSolverTemp* __restrict temps, int jacobianId, ExportRhs<1>& exporter)
{
    if (!cp.m_jac->m_manifoldData[0].m_frictionEnabled) {
        exporter.m_frictionMultiplier(0) = 0.0f;
        return;
    }

    hkSimdFloat32 maxFrictionImpulse;
    maxFrictionImpulse.load<1>(&jac->m_maxFrictionImpulse);
    if (maxFrictionImpulse <= hkSimdFloat32::getConstant<HK_QUADREAL_0>()) {
        exporter.m_frictionMultiplier(0) = 0.0f;
        return;
    }

    hkVector4f dv;
    calcFrictionImpulse3<0>(jac, solverStep, cp, dv);
    hkVector4f impulse;
    impulse.load<4, HK_IO_SIMD_ALIGNED>(jac->m_frictionEffMass);
    impulse.mul(dv);
    if (impulse.lengthSquared<3>() > maxFrictionImpulse * maxFrictionImpulse) {
        hkSimdFloat32 relLinFrictionImportance;
        hkSimdFloat32 linFrictionMultiplier;
        hkSimdFloat32 angFrictionMultiplier;
        hkSimdFloat32 angVelSqr;
        hkSimdFloat32 frictionRadius;
        hkSimdFloat32 angVel;
        hkSimdFloat32 angFrictionImpulse;
        hkSimdFloat32 sumSqrLinFrictionImpulses;
        hkSimdFloat32 maxAngFriction;
        hkSimdFloat32 relAngFrictionImportance;
        hkSimdFloat32 minMultiplier, maxMultiplier;
        hkVector4f multiplier;
        frictionRadius.load<1>(&jac->m_frictionRadius);
        angVel = dv.getComponent<2>() * frictionRadius;
        angVelSqr = angVel * angVel;
        relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(
            dv.lengthSquared<2>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), angVelSqr);
        relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
        sumSqrLinFrictionImpulses = impulse.lengthSquared<2>();
        const hkSimdFloat32 invLength = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
        angFrictionImpulse.setAbs(impulse.getComponent<2>());
        relAngFrictionImportance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
        maxAngFriction.setMul(relAngFrictionImportance, maxFrictionImpulse);
        linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), relLinFrictionImportance * maxFrictionImpulse * invLength);
        // Q14: cache m_flags value and pointer, output pointer, and zero constant between clamps;
        // both reads of non-volatile m_flags test LAST_ITERATION and are semantically identical to isLastIteration().
        const int f = solverStep.m_flags.val();
        const hkPadSpu<int>* pFlags = &solverStep.m_flags;
        float* outMult = &exporter.m_frictionMultiplier(0);
        const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
        angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);
        multiplier.set(linFrictionMultiplier, linFrictionMultiplier, angFrictionMultiplier, zero);
        impulse.mul(multiplier);
        if ((pFlags->val() & hknpSolverStep::LAST_ITERATION) && (f & hknpSolverStep::LAST_ITERATION)) {
            minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
            maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
            minMultiplier.setMin(minMultiplier * hkSimdFloat32::getConstant<HK_QUADREAL_15>(), maxMultiplier);
            minMultiplier.store<1>(outMult);
        } else {
            *outMult = 0.0f;
        }
    } else {
        exporter.m_frictionMultiplier(0) = 1.0f;
    }

    applyFrictionImpulse3<0>(jac, solverStep, cp, impulse, temps);
}
}
}   // namespace f4m_1417b4770

// @f4 0x1417b4c70
// VelocitiesForContactPoints<1,0>::calculateAndApplyNormalForces<1,1>   hknpmxcontactsolver.inl:779
namespace f4m_1417b4c80 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

struct hknpContactSolverTemp
{
    hkFloat32 m_impulse;
};

template <int N>
struct hknpMxContactJacobianBase
{
    struct Header
    {
        uint32_t m_unk00;
        uint32_t m_unk04;
        uint32_t m_unk08;
        uint32_t m_unk0C;
        uint32_t m_unk10;
        uint32_t m_unk14;
        hkUint8 m_unk18;
        hkUint8 m_unk19;
        hkUint8 m_unk1A;
        hkUint8 m_unk1B;
        hkUint8 m_numContactPoints;
        hkUint8 m_unk1D;
        hkUint8 m_maxImpulseFactor;
        hkUint8 m_unk1F;
        uint32_t m_unk20;
        uint32_t m_unk24;
        uint64_t m_unk28;
    };

    struct ContactPoint
    {
        hkMxHalf8<N> m_angular;
        hkFloat32 m_effMass[N];
        hkFloat32 m_rhs[N];
    };

    Header m_headers[N];                        // 0x00
    hkUint8 m_noNegativeImpulse;                // 0x30
    hkUint8 m_flags1;                           // 0x31
    hkUint8 m_maxNumContactPoints;              // 0x32
    hkFloat32 m_maxImpulse[N];                  // 0x34
    __declspec(align(16)) hkFloat32 m_unk40[N]; // 0x40
    hkMxVectorf<N> m_linear0;                   // 0x50
    ContactPoint m_contactPoints[4];            // 0x60
};

template <int NumBodiesA, int NumBodiesB>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<1>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVectorf<1> m_linear0;                   // 0x20
    hkMxVectorf<1> m_linearVelocityA;           // 0x30
    hkMxVectorf<1> m_angularVelocityA;          // 0x40
    hkMxVectorf<1> m_invInertiaA;               // 0x50
    hkMxVectorf<1> m_linearVelocityB;           // 0x60
    hkMxVectorf<1> m_angularVelocityB;          // 0x70
    hkMxVectorf<1> m_invInertiaB;               // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xa0

    template <int C, int D>
    void calculateAndApplyNormalForces(
        int contactPointIdx,
        const hkVector4fComparison* __restrict filter,
        hkVector4f* __restrict maxDv);
};

// The per-contact-point angular rows, unpacked from their hkHalf storage
static __forceinline void unpackContactPointAngular(
    const hknpMxContactJacobianBase<1>& jac, int contactPointIdx,
    hkMxVectorf<1>& angularA, hkMxVectorf<1>& angularB)
{
    jac.m_contactPoints[contactPointIdx].m_angular.unpack(angularA, angularB);
}

// The relative normal velocity of one contact point: (linear0 . linearVelocityA) + (angular . angularVelocityA)
static __forceinline hkSimdFloat32 getLinearDv0ForBatch(
    const hkMxVectorf<1>& linear0,
    const hkMxVectorf<1>& linVelA,
    const hkMxVectorf<1>& angA,
    const hkMxVectorf<1>& angVelA)
{
    hkMxVectorf<1> lin;
    lin.setMul(linVelA, linear0);
    hkMxVectorf<1> ang;
    ang.setMul(angA, angVelA);
    ang.add(lin);
    hkSimdFloat32 out;
    ang.horizontalAdd<3>(out);
    return out;
}

// src: PC_PDB_2019 0x1417b4c80
template <>
template <>
void VelocitiesForContactPoints<1, 0>::calculateAndApplyNormalForces<1, 1>(
    int contactPointIdx,
    const hkVector4fComparison* __restrict filter,
    hkVector4f* __restrict maxDv)
{
    hkMxVectorf<1> angularA, angularB;
    unpackContactPointAngular(*m_jac, contactPointIdx, angularA, angularB);
    hkSimdFloat32 rhs;
    rhs.setFromFloat(m_jac->m_contactPoints[contactPointIdx].m_rhs[0]);
    hkSimdFloat32 impulseApplied;
    impulseApplied.setFromFloat(m_temps[contactPointIdx].m_impulse);
    rhs.sub(getLinearDv0ForBatch(m_linear0, m_linearVelocityA, angularA, m_angularVelocityA));

    hkSimdFloat32 maxcheck;
    maxcheck.setMax(rhs, impulseApplied);
    if (maxcheck.isGreaterZero())
    {
        const hknpMxContactJacobianBase<1>* jac = m_jac;
        hkVector4f rhsVec;
        rhsVec.setAll(rhs);
        maxDv->setMax(*maxDv, rhsVec);

        hkVector4fComparison mask;
        mask.set((hkVector4ComparisonMask::Mask)((-(int)jac->m_noNegativeImpulse) & 0xf));

        hkSimdFloat32 minImpulse;
        minImpulse.setSelect(mask, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), -impulseApplied);

        hkSimdFloat32 effMass;
        effMass.load<1>(jac->m_contactPoints[contactPointIdx].m_effMass);

        hkSimdFloat32 impulse;
        impulse.setMul(effMass, rhs);
        impulse.setMax(minImpulse, impulse);

        m_sumImpulsesUnclipped.add(impulse);

        hkSimdFloat32 maxImpulse;
        maxImpulse.load<1>(jac->m_maxImpulse);
        hkVector4fComparison exceeds = maxImpulse.less(impulse);
        if (exceeds.anyIsSet())
        {
            hkSimdFloat32 factor;
            factor.setFromUint8(jac->m_headers[0].m_maxImpulseFactor);
            factor.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
            factor.mul(maxImpulse);
            impulse.setSelect(exceeds, factor, impulse);
        }

        // Q14: Route through hkMxRealf<1> so MSVC loads m_sumImpulses into xmm0 before addps xmm0, xmm3.
        hkMxRealf<1> sumClipped(m_sumImpulses);
        sumClipped.add(hkMxRealf<1>(impulse));
        m_sumImpulses = sumClipped.getReal<0>();

        hkMxVectorf<1> invInertiaImpulseA;
        invInertiaImpulseA.setMul(hkMxRealf<1>(impulse), m_invInertiaA);
        hkMxVectorf<1> linImpulseA;
        linImpulseA.setScalarBroadcast<3>(invInertiaImpulseA);
        linImpulseA.mul(m_linear0);
        m_linearVelocityA.add(linImpulseA);
        m_angularVelocityA.addMul(invInertiaImpulseA, angularA);

        impulse.add(impulseApplied);
        impulse.store<1>(&m_temps[contactPointIdx].m_impulse);
    }
}
}   // namespace f4m_1417b4c80

// @f4 0x1417b4de0
// VelocitiesForContactPoints<1,1>::calculateAndApplyNormalForces<0,0>   hknpmxcontactsolver.inl:779
namespace f4m_1417b4df0 {
#define g_vectorfConstants g_vectorfConstants_f
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpManifoldCollisionCache;
struct hknpContactJacobianTypes {
    struct HeaderData {
        hkUint32 m_solverVelIdA, m_solverVelIdB, m_bodyIdA, m_bodyIdB;
        hkUint32 m_shapeKeyA, m_shapeKeyB;
        hkUint8 m_cellIndexA, m_cellIndexB, m_manifoldType, m_isLinkFlipped;
        hkUint8 m_numContactPoints, m_frictionEnabled, m_fractionOfClippedImpulseToApply, m_padding;
        hkUint32 m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache *m_collisionCacheInMainMemory;
    };
    template <int N>
    struct __declspec(align(16)) ContactPointData {
        hkHalf m_angular[N][8];
        float m_effectiveMass[N], m_rhs[N];
    };
};
template <int N>
struct hknpMxContactJacobianBase {
    hknpContactJacobianTypes::HeaderData m_manifoldData[N];
    hkUint8 m_disableNegImpulseClip, m_useIncreasedIterations, m_maxNumContactPoints,
        m_executeLastIterationOnly;
    float m_maxImpulsePerStep[N];
    __declspec(align(16)) float m_massChangerData[N];
    hkVector4f m_linear0[N];
    hknpContactJacobianTypes::ContactPointData<N> m_contactPointData[4];

    void unpackContactPointAngular(int contactPointIdx, hkVector4f &angularA, hkVector4f &angularB) const {
        const hkHalf *packed = m_contactPointData[contactPointIdx].m_angular[0];
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(packed, &angularA, &angularB);
    }
};
struct hknpContactSolverTemp {
    float m_impulseApplied[4][1];
};
template <int N, int DynamicB>
struct VelocitiesForContactPoints {
    const hknpMxContactJacobianBase<N> *m_jac;
    int m_jacobianId;
    hknpContactSolverTemp *m_temps;
    hkMxVector<N> m_linear0, m_linearVelocityA, m_angularVelocityA, m_invInertiaA;
    hkMxVector<N> m_linearVelocityB, m_angularVelocityB, m_invInertiaB;
    hkSimdFloat32 m_sumImpulses, m_sumImpulsesUnclipped;

    __forceinline hkSimdFloat32 getLinearDv0ForBatch(int contactPointIdx, hkVector4f &angularA, hkVector4f &angularB) const {
        hkMxVector<N> angularJacA, angularJacB, relativeLinear, spinA, spinB, linear;
        m_jac->unpackContactPointAngular(contactPointIdx, angularA, angularB);
        angularJacA.setVector<0>(angularA);
        angularJacB.setVector<0>(angularB);
        relativeLinear.setSub(m_linearVelocityA, m_linearVelocityB);
        spinB.setMul(angularJacB, m_angularVelocityB);
        spinA.setMul(angularJacA, m_angularVelocityA);
        spinA.add(spinB);
        linear = m_linear0;
        linear.mul(relativeLinear);
        spinA.add(linear);
        hkVector4f relative = spinA.getVector<0>();
        return relative.horizontalAdd<3>();
    }
    __forceinline void clipImpulse(hkSimdFloat32 &impulse) {
        const hknpMxContactJacobianBase<N> *jac = m_jac;
        m_sumImpulsesUnclipped.add(impulse);
        hkSimdFloat32 threshold;
        threshold.load<1>(jac->m_maxImpulsePerStep);
        hkVector4fComparison clipped = impulse.greater(threshold);
        if (clipped.anyIsSet()) {
            hkSimdFloat32 fraction =
                hkSimdFloat32::fromInt32(jac->m_manifoldData[0].m_fractionOfClippedImpulseToApply) *
                hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
            impulse.setSelect(clipped, fraction * threshold, impulse);
        }
        m_sumImpulses.add(impulse);
    }
    __forceinline void applyImpulseBatch(const hkVector4f &angularA, const hkVector4f &angularB, hkSimdFloat32 impulse) {
        hkMxRealf<N> applied;
        applied.setBroadcast(impulse);
        hkMxVector<N> a, b, massA, massB, jacA, jacB, linearA, linearB, spinA, spinB;
        jacA.setVector<0>(angularA);
        jacB.setVector<0>(angularB);
        a.setMul(applied, m_invInertiaA);
        b.setMul(applied, m_invInertiaB);
        massA.setScalarBroadcast<3>(a);
        massB.setScalarBroadcast<3>(b);
        linearA.setMul(massA, m_linear0);
        linearB.setMul(massB, m_linear0);
        spinA.setMul(a, jacA);
        spinB.setMul(b, jacB);
        m_linearVelocityA.add(linearA);
        m_linearVelocityB.sub(linearB);
        m_angularVelocityA.add(spinA);
        m_angularVelocityB.add(spinB);
    }
    template <int Filter, int Track>
    void calculateAndApplyNormalForces(int contactPointIdx, const hkVector4fComparison *__restrict filter,
                                       hkVector4f *__restrict maxDv);
};

// src: PC_PDB_2019 0x1417b4df0
template <>
template <>
void VelocitiesForContactPoints<1, 1>::calculateAndApplyNormalForces<0, 0>(
    int contactPointIdx, const hkVector4fComparison *__restrict filter, hkVector4f *__restrict maxDv) {
    hkVector4f angularA, angularB;
    hkSimdFloat32 rhs, impulseApplied, maxcheck;
    hkSimdFloat32 dv = getLinearDv0ForBatch(contactPointIdx, angularA, angularB);
    rhs.load<1>(m_jac->m_contactPointData[contactPointIdx].m_rhs);
    rhs.sub(dv);
    impulseApplied.load<1>(m_temps->m_impulseApplied[contactPointIdx]);
    maxcheck.setMax(rhs, impulseApplied);
    if (maxcheck.isGreaterZero()) {
        hkVector4fComparison disableClip;
        disableClip.set(static_cast<hkVector4ComparisonMask::Mask>(-m_jac->m_disableNegImpulseClip & 15));
        hkSimdFloat32 lower, effMass, impulse;
        lower.setSelect(disableClip, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), -impulseApplied);
        effMass.load<1>(m_jac->m_contactPointData[contactPointIdx].m_effectiveMass);
        impulse.setMax(lower, effMass * rhs);
        clipImpulse(impulse);
        applyImpulseBatch(angularA, angularB, impulse);
        (impulseApplied + impulse).store<1>(m_temps->m_impulseApplied[contactPointIdx]);
    }
}
}   // namespace f4m_1417b4df0

// @f4 0x1417b4fa0
// VelocitiesForContactPoints<1,0>::calculateAndApplyNormalForces<0,0>   hknpmxcontactsolver.inl:779
namespace f4m_1417b4fb0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

struct hknpContactSolverTemp
{
    hkFloat32 m_impulse;
};

template <int N>
struct hknpMxContactJacobianBase
{
    struct Header
    {
        uint32_t m_unk00;
        uint32_t m_unk04;
        uint32_t m_unk08;
        uint32_t m_unk0C;
        uint32_t m_unk10;
        uint32_t m_unk14;
        hkUint8 m_unk18;
        hkUint8 m_unk19;
        hkUint8 m_unk1A;
        hkUint8 m_unk1B;
        hkUint8 m_numContactPoints;
        hkUint8 m_unk1D;
        hkUint8 m_maxImpulseFactor;
        hkUint8 m_unk1F;
        uint32_t m_unk20;
        uint32_t m_unk24;
        uint64_t m_unk28;
    };

    struct ContactPoint
    {
        hkMxHalf8<N> m_angular;
        hkFloat32 m_effMass[N];
        hkFloat32 m_rhs[N];
    };

    Header m_headers[N];                        // 0x00
    hkUint8 m_noNegativeImpulse;                // 0x30
    hkUint8 m_flags1;                           // 0x31
    hkUint8 m_maxNumContactPoints;              // 0x32
    hkFloat32 m_maxImpulse[N];                  // 0x34
    __declspec(align(16)) hkFloat32 m_unk40[N]; // 0x40
    hkMxVectorf<N> m_linear0;                   // 0x50
    ContactPoint m_contactPoints[4];            // 0x60
};

template <int NumBodiesA, int NumBodiesB>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<1>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVectorf<1> m_linear0;                   // 0x20
    hkMxVectorf<1> m_linearVelocityA;           // 0x30
    hkMxVectorf<1> m_angularVelocityA;          // 0x40
    hkMxVectorf<1> m_invInertiaA;               // 0x50
    hkMxVectorf<1> m_linearVelocityB;           // 0x60
    hkMxVectorf<1> m_angularVelocityB;          // 0x70
    hkMxVectorf<1> m_invInertiaB;               // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xa0

    template <int C, int D>
    void calculateAndApplyNormalForces(
        int contactPointIdx,
        const hkVector4fComparison* __restrict filter,
        hkVector4f* __restrict maxDv);
};

// The per-contact-point angular rows, unpacked from their hkHalf storage
static __forceinline void unpackContactPointAngular(
    const hknpMxContactJacobianBase<1>& jac, int contactPointIdx,
    hkMxVectorf<1>& angularA, hkMxVectorf<1>& angularB)
{
    jac.m_contactPoints[contactPointIdx].m_angular.unpack(angularA, angularB);
}

// The relative normal velocity of one contact point: (linear0 . linearVelocityA) + (angular . angularVelocityA)
static __forceinline hkSimdFloat32 getLinearDv0ForBatch(
    const hkMxVectorf<1>& linear0,
    const hkMxVectorf<1>& linVelA,
    const hkMxVectorf<1>& angA,
    const hkMxVectorf<1>& angVelA)
{
    hkMxVectorf<1> lin;
    lin.setMul(linVelA, linear0);
    hkMxVectorf<1> ang;
    ang.setMul(angA, angVelA);
    ang.add(lin);
    hkSimdFloat32 out;
    ang.horizontalAdd<3>(out);
    return out;
}

// src: PC_PDB_2019 0x1417b4fb0
template <>
template <>
void VelocitiesForContactPoints<1, 0>::calculateAndApplyNormalForces<0, 0>(
    int contactPointIdx,
    const hkVector4fComparison* __restrict filter,
    hkVector4f* __restrict maxDv)
{
    hkMxVectorf<1> angularA, angularB;
    unpackContactPointAngular(*m_jac, contactPointIdx, angularA, angularB);
    hkSimdFloat32 rhs;
    rhs.setFromFloat(m_jac->m_contactPoints[contactPointIdx].m_rhs[0]);
    hkSimdFloat32 impulseApplied;
    impulseApplied.setFromFloat(m_temps[contactPointIdx].m_impulse);
    rhs.sub(getLinearDv0ForBatch(m_linear0, m_linearVelocityA, angularA, m_angularVelocityA));

    hkSimdFloat32 maxcheck;
    maxcheck.setMax(rhs, impulseApplied);
    if (maxcheck.isGreaterZero())
    {
        const hknpMxContactJacobianBase<1>* jac = m_jac;
        hkVector4fComparison mask;
        mask.set((hkVector4ComparisonMask::Mask)((-(int)jac->m_noNegativeImpulse) & 0xf));

        hkSimdFloat32 minImpulse;
        minImpulse.setSelect(mask, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), -impulseApplied);

        hkSimdFloat32 effMass;
        effMass.load<1>(jac->m_contactPoints[contactPointIdx].m_effMass);

        hkSimdFloat32 impulse;
        impulse.setMul(effMass, rhs);
        impulse.setMax(minImpulse, impulse);

        hkMxRealf<1> sumUnclipped(m_sumImpulsesUnclipped);
        sumUnclipped.add(hkMxRealf<1>(impulse));
        m_sumImpulsesUnclipped = sumUnclipped.getReal<0>();

        hkSimdFloat32 maxImpulse;
        maxImpulse.load<1>(jac->m_maxImpulse);
        hkVector4fComparison exceeds = maxImpulse.less(impulse);
        if (exceeds.anyIsSet())
        {
            hkSimdFloat32 factor;
            factor.setFromUint8(jac->m_headers[0].m_maxImpulseFactor);
            factor.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
            factor.mul(maxImpulse);
            impulse.setSelect(exceeds, factor, impulse);
        }

        m_sumImpulses.add(impulse);

        hkMxVectorf<1> invInertiaImpulseA;
        invInertiaImpulseA.setMul(hkMxRealf<1>(impulse), m_invInertiaA);
        hkMxVectorf<1> linImpulseA;
        linImpulseA.setScalarBroadcast<3>(invInertiaImpulseA);
        linImpulseA.mul(m_linear0);
        m_linearVelocityA.add(linImpulseA);
        m_angularVelocityA.addMul(invInertiaImpulseA, angularA);

        impulse.add(impulseApplied);
        impulse.store<1>(&m_temps[contactPointIdx].m_impulse);
    }
}
}   // namespace f4m_1417b4fb0

// @f4 0x1417b5310
// hknpConstraintSolver::iterateSolveJacobians<hknpCsContactJacRange,void (__cdecl*)(hknpSimulationThreadContext const &,hknpSolverStepInfo const &,hknpSolverStep const &,hknpCsContactJacRange const *,hk   hknpconstraintsolver.inl:65
namespace f4m_1417b5320 {
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
struct hknpSolverStep;
class hknpSolverVelocity;
struct hknpIdxRange;

class hknpCsJacRange
{
public:
    char pad00[0x10];
    hknpCsJacRange* m_next;         // 0x10
    char pad18[8];
    unsigned char m_solverId;       // 0x20
    char pad21[0x0f];
};

class hknpCsContactJacRange : public hknpCsJacRange {};

class hknpConstraintSolver
{
public:
    template <typename JacRange, typename Impl>
    static const hknpCsJacRange* iterateSolveJacobians(
        Impl impl,
        const hknpSimulationThreadContext& tl,
        const hknpSolverStepInfo& stepInfo,
        const hknpSolverStep& solverStep,
        const hknpCsJacRange* jacRange_,
        hknpSolverVelocity* solverVelA,
        hknpSolverVelocity* solverVelB,
        const hknpIdxRange& motionEntryA,
        const hknpIdxRange& motionEntryB);
};

// src: PC_PDB_2019 0x1417b5320
template <typename JacRange, typename Impl>
const hknpCsJacRange* hknpConstraintSolver::iterateSolveJacobians(
    Impl impl,
    const hknpSimulationThreadContext& tl,
    const hknpSolverStepInfo& stepInfo,
    const hknpSolverStep& solverStep,
    const hknpCsJacRange* jacRange_,
    hknpSolverVelocity* solverVelA,
    hknpSolverVelocity* solverVelB,
    const hknpIdxRange& motionEntryA,
    const hknpIdxRange& motionEntryB)
{
    const JacRange* jacRange = static_cast<const JacRange*>(jacRange_);
    unsigned char solverId = jacRange->m_solverId;
    do
    {
        if (impl)
            impl(tl, stepInfo, solverStep, jacRange, solverVelA, solverVelB, motionEntryA, motionEntryB);
        jacRange = static_cast<const JacRange*>(jacRange->m_next);
    } while (jacRange && jacRange->m_solverId == solverId);
    return jacRange;
}

typedef void (*SolveFn_1417b5320)(const hknpSimulationThreadContext&, const hknpSolverStepInfo&, const hknpSolverStep&,
    const hknpCsContactJacRange*, hknpSolverVelocity*, hknpSolverVelocity*, const hknpIdxRange&, const hknpIdxRange&);

template const hknpCsJacRange* hknpConstraintSolver::iterateSolveJacobians<hknpCsContactJacRange, SolveFn_1417b5320>(
    SolveFn_1417b5320, const hknpSimulationThreadContext&, const hknpSolverStepInfo&, const hknpSolverStep&,
    const hknpCsJacRange*, hknpSolverVelocity*, hknpSolverVelocity*, const hknpIdxRange&, const hknpIdxRange&);
}   // namespace f4m_1417b5320

// @f4 0x1417b5740
// hkMxVectorUtil::rotateInverseDirection<3>   hkmxvectorfutil.inl:1497
namespace f4m_1417b5750 {
namespace hkMxVectorUtil
{
template <int M>
void rotateInverseDirection(const hkMxVectorf<4>& rotation, const hkMxVectorf<M>& direction, hkMxVectorf<M>& result);

// src: PC_PDB_2019 0x1417b5750
template <>
void rotateInverseDirection<3>(const hkMxVectorf<4>& rotation, const hkMxVectorf<3>& direction, hkMxVectorf<3>& result)
{
    hkMatrix3f matrix;
    matrix.setCols(rotation.m_vec.v[0], rotation.m_vec.v[1], rotation.m_vec.v[2]);
    hkMatrix3f inverse;
    inverse._setTranspose(matrix);
    hkVector4f in0, in1, in2;
    direction.getVector<0>(in0);
    direction.getVector<1>(in1);
    direction.getVector<2>(in2);
    result.m_vec.v[0]._setRotatedDir(inverse, in0);
    result.m_vec.v[1]._setRotatedDir(inverse, in1);
    result.m_vec.v[2]._setRotatedDir(inverse, in2);
}
}
}   // namespace f4m_1417b5750

// @f4 0x1417b75f0
// hkBlockStream<unsigned char>::Writer::write16<hknpMxContactJacobianBase<1> >   hkblockstream.inl:59
namespace f4m_1417b7600 {
typedef __m128 hkQuadReal;

template <int N>
struct hknpMxContactJacobianBase
{
	unsigned char m_data[336];
};

struct hkBlockStreamBlock
{
	unsigned char m_header[0x20];
	unsigned char m_data[0xfe0];

	void* begin() { return m_data; }
};

class hkBlockStreamBase
{
public:
	enum
	{
		BLOCK_DATA_SIZE = 0xfe0
	};

	class Writer
	{
	protected:
		void* allocateAndAccessNewBlock();

	public:
		void* m_blockStream;
		hkBlockStreamBlock* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		unsigned char pad18[0x28 - 0x18];

		__forceinline void* reserve(int numBytes)
		{
			const int byteLocation = m_currentByteLocation;
			if (byteLocation + numBytes <= BLOCK_DATA_SIZE)
			{
				return static_cast<unsigned char*>(m_currentBlock->begin()) + byteLocation;
			}
			return allocateAndAccessNewBlock();
		}

		__forceinline void advance(int numBytes)
		{
			m_currentByteLocation += numBytes;
			m_currentBlockNumElems++;
		}
	};
};

namespace hkString
{
	__forceinline void memCpy16NonEmpty(void* dst, const void* src, int numQuads)
	{
		const hkQuadReal* s = static_cast<const hkQuadReal*>(src);
		hkQuadReal* d = static_cast<hkQuadReal*>(dst);
		do
		{
			*d++ = *s++;
		} while (--numQuads > 0);
	}
}

template <class T>
class hkBlockStream : public hkBlockStreamBase
{
public:
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
		template <class S>
		S* write16(const S* __restrict data, int numBytes);
	};
};

// src: PC_PDB_2019 0x1417b7600
template <class T>
template <class S>
S* hkBlockStream<T>::Writer::write16(const S* __restrict data, int numBytes)
{
	S* dst = static_cast<S*>(reserve(numBytes));
	hkString::memCpy16NonEmpty(dst, data, numBytes >> 4);
	advance(numBytes);
	return dst;
}

template hknpMxContactJacobianBase<1>* hkBlockStream<unsigned char>::Writer::write16<hknpMxContactJacobianBase<1> >(const hknpMxContactJacobianBase<1>* __restrict data, int numBytes);
}   // namespace f4m_1417b7600

// @f4 0x1417b7780
// hknpMxJacobianSorter::_getJacobianLocation   hknpmxjacobiansorter.inl:184
namespace f4m_1417b7790 {
struct ArenaBlock_1417b7790 {
    uint64_t unk00;      
    char* data;          
    int32_t offset;      
    int32_t count;       
};

struct ArenaOwner_1417b7790 {
    uint8_t unk000[0x810];
    ArenaBlock_1417b7790* block;  
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(ArenaBlock_1417b7790* block);

int hknpMxJacobianSorter_getJacobianLocation(ArenaOwner_1417b7790* owner, int unused, void** out1, void** out2)
{
    ArenaBlock_1417b7790* block = owner->block;
    int32_t offset = block->offset;
    void* result;
    if (offset + 0x150 <= 0xfe0)
        result = block->data + 0x20 + offset;
    else
        result = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(block);

    *out1 = result;
    *out2 = result;

    ArenaBlock_1417b7790* block2 = owner->block;
    block2->offset += 0x150;
    ++block2->count;
    return 0;
}
}   // namespace f4m_1417b7790

// @f4 0x1417b7db0
// hknpMxJacobianSorter::flushElementRange   hknpmxjacobiansorter.inl:157
namespace f4m_1417b7dc0 {
__declspec(align(16)) struct MxJacobianElement_1417b7dc0
{
    int unk00;                                  
    int unk04;                                  
    int unk08;                                  
    int unk0c;                                  
};

struct JacobianSorter_1417b7dc0
{
    MxJacobianElement_1417b7dc0 elements[128];  
    int searchOffset;                           
    int numOpenElements;                        
};

// src: PC_PDB_2019 0x1417b7dc0
void hknpMxJacobianSorter_flushElementRange(JacobianSorter_1417b7dc0* sorter, int startIndex, int numElementsToFlush)
{
    int numElems = sorter->numOpenElements;
    if (numElementsToFlush == 0)
        return;

    int end = startIndex + numElementsToFlush;
    MxJacobianElement_1417b7dc0* first = &sorter->elements[startIndex];
    MxJacobianElement_1417b7dc0* cursor = first;
    int k = startIndex;
    for (; k < end; k++)
    {
        cursor->unk00 = 0;
        cursor++;
    }

    MxJacobianElement_1417b7dc0* dst = first;
    for (; k < numElems; k++)
    {
        *dst++ = *cursor++;
    }

    sorter->numOpenElements = numElems - numElementsToFlush;
}
}   // namespace f4m_1417b7dc0

// @f4 0x1417b7e40
// hknpModifierManager::getCombinedBodyFlagsSafe   hknpmodifiermanager.inl:50
namespace f4m_1417b7e50 {
// src: PC_PDB_2019 0x1417b7e50

typedef struct { int m_value; } hknpCollisionFlags;

typedef struct { char pad[0x40]; int m_collisionFlags; } hknpBody;
typedef struct { char pad[0xc]; int m_flags; } hknpMaterial;

typedef struct {
    hknpBody const* m_body;
    void const* m_quality;
    void const* m_motion;
    void const* m_rootShape;
    hknpMaterial const* m_material;
    unsigned int m_shapeKey;
} hknpCdBodyBase;

class hknpModifierManager {
    char m_pad[0x5f0];
public:
    int m_globalBodyFlags;
    hknpCollisionFlags getCombinedBodyFlagsSafe(hknpCdBodyBase const& a, hknpCdBodyBase const& b) const;
};

static inline hknpCollisionFlags _getCombinedBodyFlags(hknpCdBodyBase const& a, hknpCdBodyBase const& b) {
    unsigned int f = (a.m_body ? a.m_body->m_collisionFlags : 0u)
                   | (b.m_body ? b.m_body->m_collisionFlags : 0u);
    hknpCollisionFlags r; r.m_value = (int)f; return r;
}
hknpCollisionFlags hknpModifierManager::getCombinedBodyFlagsSafe(hknpCdBodyBase const& a, hknpCdBodyBase const& b) const
{
    hknpCollisionFlags bf = _getCombinedBodyFlags(a, b);
    unsigned int matA = a.m_material ? a.m_material->m_flags : 0u;
    unsigned int matB = b.m_material ? b.m_material->m_flags : 0u;
    unsigned int combined = (unsigned int)m_globalBodyFlags | matA | matB | (unsigned int)bf.m_value;
    hknpCollisionFlags r; r.m_value = (int)combined; return r;
}
}   // namespace f4m_1417b7e50

// @f4 0x1417b7f10
// hknpMxJacobianSorter::MxJacobianElement::initAndReserveEntry   hknpmxjacobiansorter.inl:27
namespace f4m_1417b7f20 {
template <int N>
struct hknpMxContactJacobianBase;

struct hknpCsContactJacWriter
{
    uintptr_t m_stream;
    uint8_t* m_currentBlock;
    int32_t m_blockOffset;
    int32_t m_blockCount;
};

extern "C" void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(hknpCsContactJacWriter* writer);

struct hknpMxJacobianSorter
{
    struct MxJacobianElement
    {
        int32_t m_numJacUsed;
        uint32_t m_usedBodiesHashCode;
        hknpMxContactJacobianBase<1>* m_jacs;

        int hknpMxJacobianSorter_MxJacobianElement_initAndReserveEntry(uint32_t bodyIdsHashCode, int time, hknpCsContactJacWriter* __restrict jacWriter, hknpMxContactJacobianBase<1>** jacOut, hknpMxContactJacobianBase<1>** __restrict jacOnPpuOut);
    };
};

int hknpMxJacobianSorter::MxJacobianElement::hknpMxJacobianSorter_MxJacobianElement_initAndReserveEntry(uint32_t bodyIdsHashCode, int time, hknpCsContactJacWriter* __restrict jacWriter, hknpMxContactJacobianBase<1>** jacOut, hknpMxContactJacobianBase<1>** __restrict jacOnPpuOut)
{
    m_usedBodiesHashCode = bodyIdsHashCode;
    m_numJacUsed = 1;

    int32_t offset = jacWriter->m_blockOffset;
    hknpMxContactJacobianBase<1>* jacobians;

    if (offset + 0x150 <= 0xfe0)
    {
        jacobians = (hknpMxContactJacobianBase<1>*)((uint8_t*)jacWriter->m_currentBlock + 0x20 + offset);
    }
    else
    {
        jacobians = (hknpMxContactJacobianBase<1>*)hkBlockStreamBase_Writer_allocateAndAccessNewBlock(jacWriter);
    }

    jacWriter->m_blockOffset += 0x150;
    jacWriter->m_blockCount++;

    *jacOut = jacobians;
    *jacOnPpuOut = jacobians;
    m_jacs = jacobians;

    return 0;
}
}   // namespace f4m_1417b7f20
