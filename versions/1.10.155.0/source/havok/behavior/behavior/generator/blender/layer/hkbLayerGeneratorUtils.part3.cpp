#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141fcf1f0
// doBlendAddMul4   hkablend.inl:11
namespace f4m_141fcf200 {
// src: PC_PDB_2019 0x141fcf200
void doBlendAddMul4(hkQsTransformf* base, const hkQsTransformf* sample, hkVector4fParameter sampleWeights)
{
    hkQsTransformf base0 = base[0];
    hkQsTransformf base1 = base[1];
    hkQsTransformf base2 = base[2];
    hkQsTransformf base3 = base[3];
    const hkQsTransformf sample0 = sample[0];
    const hkQsTransformf sample1 = sample[1];
    const hkQsTransformf sample2 = sample[2];
    const hkQsTransformf sample3 = sample[3];

    base0.blendAddMul(sample0, sampleWeights.getComponent<0>());
    base1.blendAddMul(sample1, sampleWeights.getComponent<1>());
    base2.blendAddMul(sample2, sampleWeights.getComponent<2>());
    base3.blendAddMul(sample3, sampleWeights.getComponent<3>());

    base[0] = base0;
    base[1] = base1;
    base[2] = base2;
    base[3] = base3;
}
}   // namespace f4m_141fcf200

// @f4 0x141fcf520
// doBlendSetMul4   hkablend.inl:42
namespace f4m_141fcf530 {
// src: PC_PDB_2019 0x141fcf530
void doBlendSetMul4(hkQsTransformf* base, const hkQsTransformf* sample, hkVector4fParameter sampleWeights)
{
    hkQsTransformf result[4];
    const hkQsTransformf sample0 = sample[0];
    const hkQsTransformf sample1 = sample[1];
    const hkQsTransformf sample2 = sample[2];
    const hkQsTransformf sample3 = sample[3];

    const hkSimdFloat32 weight0 = sampleWeights.getComponent<0>();
    result[0].m_translation.setMul(sample0.m_translation, weight0);
    result[0].m_scale.setMul(sample0.m_scale, weight0);
    result[0].m_rotation.m_vec.setMul(sample0.m_rotation.m_vec, weight0);

    const hkSimdFloat32 weight1 = sampleWeights.getComponent<1>();
    result[1].m_translation.setMul(sample1.m_translation, weight1);
    result[1].m_scale.setMul(sample1.m_scale, weight1);
    result[1].m_rotation.m_vec.setMul(sample1.m_rotation.m_vec, weight1);

    const hkSimdFloat32 weight2 = sampleWeights.getComponent<2>();
    result[2].m_translation.setMul(sample2.m_translation, weight2);
    result[2].m_scale.setMul(sample2.m_scale, weight2);
    result[2].m_rotation.m_vec.setMul(sample2.m_rotation.m_vec, weight2);

    const hkSimdFloat32 weight3 = sampleWeights.getComponent<3>();
    result[3].m_translation.setMul(sample3.m_translation, weight3);
    result[3].m_scale.setMul(sample3.m_scale, weight3);
    result[3].m_rotation.m_vec.setMul(sample3.m_rotation.m_vec, weight3);

    base[0] = result[0];
    base[1] = result[1];
    base[2] = result[2];
    base[3] = result[3];
}
}   // namespace f4m_141fcf530

// @f4 0x141fd02a0
// blendInPartitions   hkblayergeneratorutils.cpp:27
namespace f4m_141fd02b0 {
namespace hkaBlend
{
	template <class T, int N>
	void blendAddMul(T* blendedTransforms, float* blendedWeights, const T* transforms, const float* weights, const hkSimdFloat32& alpha, int numTransforms);
}

// src: PC_PDB_2019 0x141fd02b0
void blendInPartitions(const hkQsTransformf* partitionPose, int numBones,
	const float* partitionSpaceBoneWeights, int trackOutputOffset,
	hkQsTransformf* outputPose, float* outputBoneWeights)
{
	int firstAligned = (trackOutputOffset + 3) & ~3;
	int alignedCount = (numBones - firstAligned + trackOutputOffset) & ~3;
	int sourceIndex = 0;
	for (int outputIndex = trackOutputOffset; outputIndex < firstAligned; ++outputIndex)
	{
		if (sourceIndex >= numBones)
			break;
		float weight = partitionSpaceBoneWeights[sourceIndex];
		outputPose[outputIndex].blendAddMul(partitionPose[sourceIndex], hkSimdFloat32(weight));
		outputBoneWeights[outputIndex] += weight;
		++sourceIndex;
	}
	if (alignedCount > 0)
	{
		hkSimdFloat32 sampleAlpha = hkSimdFloat32::convert(_mm_set1_ps(1.0f));
		hkaBlend::blendAddMul<hkQsTransformf, 3>(outputPose + firstAligned, outputBoneWeights + firstAligned,
			partitionPose + sourceIndex, partitionSpaceBoneWeights + sourceIndex,
			sampleAlpha, alignedCount);
		sourceIndex += alignedCount;
	}
	int endIndex = trackOutputOffset + numBones;
	for (int outputIndex = trackOutputOffset + sourceIndex; outputIndex < endIndex; ++outputIndex, ++sourceIndex)
	{
		float weight = partitionSpaceBoneWeights[sourceIndex];
		outputPose[outputIndex].blendAddMul(partitionPose[sourceIndex], hkSimdFloat32(weight));
		outputBoneWeights[outputIndex] += weight;
	}
}
}   // namespace f4m_141fd02b0

// @f4 0x141fd0570
// addInPartitions   hkblayergeneratorutils.cpp:77
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141fd0580 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f
extern void hkaAdditiveAnimationUtility_applyAdditiveTransform(const hkQsTransformf &, const hkQsTransformf &, int,
                          hkQsTransformf &);
extern void hkaBlend_blendAdditive(hkQsTransformf *, const hkQsTransformf *,
                          const float *, const hkSimdFloat32 &, int, int);

// src: PC_PDB_2019 0x141fd0580
void addInPartitions(const hkQsTransformf *partitionPose, short numBones,
                     const float *partitionSpaceBoneWeights,
                     unsigned char additiveFlag, int trackOutputOffset,
                     hkQsTransformf *outputPose) {
  const int hint = (additiveFlag & 1) ? 2 : 1;
  const int aligned = (trackOutputOffset + 3) & ~3;
  const int bulk = (numBones - aligned + trackOutputOffset) & ~3;
  int bone = 0;
  for (int i = trackOutputOffset; i < aligned && bone < numBones; ++i, ++bone) {
    float w = partitionSpaceBoneWeights[bone];
    hkQsTransformf additiveResult;
    hkaAdditiveAnimationUtility_applyAdditiveTransform(outputPose[trackOutputOffset + bone], partitionPose[bone],
                  hint, additiveResult);
    outputPose[i].setInterpolate4(outputPose[i], additiveResult,
                                  hkSimdFloat32::convert(_mm_set1_ps(w)));
  }
  if (bulk > 0) {
    hkaBlend_blendAdditive(outputPose + aligned, partitionPose + bone,
                  partitionSpaceBoneWeights + bone,
                  hkSimdFloat32::convert(_mm_set1_ps(1.0f)), bulk, hint);
    bone += bulk;
  }
  const int end = trackOutputOffset + numBones;
  for (int i = trackOutputOffset + bone; i < end; ++bone, ++i) {
    float w = partitionSpaceBoneWeights[bone];
    hkQsTransformf additiveResult;
    hkaAdditiveAnimationUtility_applyAdditiveTransform(outputPose[i], partitionPose[bone], hint, additiveResult);
    outputPose[i].setInterpolate4(outputPose[i], additiveResult,
                                  hkSimdFloat32::convert(_mm_set1_ps(w)));
  }
}
}   // namespace f4m_141fd0580
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141fd19b0
// hkaSkeleton::Partition::Partition   hkaskeleton.h:64
namespace f4m_141fd19c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned short m8; // +0x8
    unsigned short ma; // +0xa
};

void hkStringPtr_ctor(void*, int, unsigned short);

void* hkaSkeleton_Partition_ctor(Object* apArg1, unsigned short apArg2, unsigned short apArg3)
{
    hkStringPtr_ctor(apArg1, 0, apArg3);
    apArg1->m8 = apArg2;
    apArg1->ma = apArg3;
    return apArg1;
}
}   // namespace f4m_141fd19c0
