#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141f8c370
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_141f8c380 {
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
}   // namespace f4m_141f8c380

// @f4 0x141f8c3a0
// hclStretchLinkConstraintSet::hclStretchLinkConstraintSet   hclstretchlinkconstraintset.cpp:25
namespace f4m_141f8c3b0 {
// The class vtable.  src: RTTI (??_7hclStretchLinkConstraintSet@@6B@)
extern "C" void* DAT_142e8df58[];

// The base constraint-set constructor.  src: traced callee
extern "C" void hclConstraintSet_ctor(void* self, uint32_t uSize);

// The stretch link constraint set.  src: RTTI (hclStretchLinkConstraintSet)
struct hclStretchLinkConstraintSet {
    void* m_pVTable;              // +0x00
    uint8_t m_pad08[0x18];
    void* m_pField20;             // +0x20
    uint32_t m_uField28;          // +0x28
    volatile uint32_t m_uField2c; // +0x2c
};

// Initialises the constraint set.  src: RTTI (hclStretchLinkConstraintSet)
hclStretchLinkConstraintSet* hclStretchLinkConstraintSet_ctor(hclStretchLinkConstraintSet* self)
{
    hclConstraintSet_ctor(self, 2);
    self->m_pVTable = DAT_142e8df58;
    self->m_uField2c = 0x80000000;
    self->m_pField20 = 0;
    self->m_uField28 = 0;
    return self;
}
}   // namespace f4m_141f8c3b0

// @f4 0x141f8c3e0
// hclStretchLinkConstraintSet::spuSupported   hclstretchlinkconstraintset.cpp:29
namespace f4m_141f8c3f0 {
unsigned char* hclStretchLinkConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f8c3f0

// @f4 0x141f8c3f0
// hclStretchLinkConstraintSet::spuElfsSupported   hclstretchlinkconstraintset.cpp:35
namespace f4m_141f8c400 {
class hclStretchLinkConstraintSet;

unsigned int hclStretchLinkConstraintSet_spuElfsSupported(const hclStretchLinkConstraintSet*)
{
    return 0x1u;
}
}   // namespace f4m_141f8c400

// @f4 0x141f8c4f0
// solveStretchLinkBatch   hclstretchlinkconstraintset.cpp:43
namespace f4m_141f8c500 {
namespace hclSimClothData {
struct ParticleData {
	float m_mass;
	float m_invMass;
	float m_radius;
	float m_friction;
};
}

struct StretchLink {
	unsigned short particleA;
	unsigned short particleB;
	float restLength;
	float stiffness;
};

// src: PC_PDB_2019 0x141f8c500
void solveStretchLinkBatch(int batchSize, hkVector4f* positions, hclSimClothData::ParticleData const* datas, void const* linkData, hkSimdFloat32 const& constraintStiffness)
{
	const StretchLink* links = (const StretchLink*)linkData;
	for (int i = 0; i < batchSize; i++) {
		const StretchLink* link = &links[i];
		hkSimdFloat32 restLength;
		restLength.setFromFloat(link->restLength);
		hkSimdFloat32 stiffness;
		stiffness.setFromFloat(link->stiffness);
		hkVector4f& posA = positions[link->particleA];
		hkVector4f& posB = positions[link->particleB];
		hkVector4f delta;
		delta.setSub(posB, posA);
		hkSimdFloat32 lenSq = delta.lengthSquared<3>();
		hkSimdFloat32 invLen;
		invLen.m_real = _mm_andnot_ps(_mm_cmple_ps(lenSq.m_real, _mm_setzero_ps()), _mm_rsqrt_ps(lenSq.m_real));
		hkVector4f dir;
		dir.setMul(delta, invLen);
		hkSimdFloat32 diff = restLength - lenSq * invLen;
		hkSimdFloat32 zero;
		zero.m_real = _mm_set1_ps(0.0f);
		diff.setMin(diff, zero);
		hkSimdFloat32 scale = diff * stiffness * constraintStiffness;
		posB.addMul(scale, dir);
	}
}
}   // namespace f4m_141f8c500
