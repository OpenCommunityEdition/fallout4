#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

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
