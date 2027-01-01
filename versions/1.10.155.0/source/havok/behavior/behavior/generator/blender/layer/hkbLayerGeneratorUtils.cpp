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

// @f4 0x141fcf650
// doBlendAdditive4   hkablend.inl:144
namespace f4m_141fcf660 {
// src: Havok 2014.1.0 SDK, Animation/Animation/Playback/SampleAndBlend/hkaBlend.inl (doBlendAdditive4),
//      hkaBlend.h (BlendHint) and Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.inl
//      (applyAdditiveTransform)

struct hkaAnimationBinding
{
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2
	};
};

template <hkaAnimationBinding::BlendHint B>
static __forceinline void applyAdditiveTransform( const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut )
{
	switch ( B )
	{
	case hkaAnimationBinding::ADDITIVE:
		resultOut.setMul( poseTransform, additiveTransform );
		break;
	case hkaAnimationBinding::ADDITIVE_DEPRECATED:
		resultOut.setMul( additiveTransform, poseTransform );
		break;
	}
}

void __cdecl doBlendAdditive4( hkQsTransformf* base, const hkQsTransformf* sample, const hkVector4f& sampleWeights, hkaAnimationBinding::BlendHint blendHint )
{
	hkQsTransformf b0, b1, b2, b3;
	b0 = base[0];
	b1 = base[1];
	b2 = base[2];
	b3 = base[3];

	hkQsTransformf s0, s1, s2, s3;
	s0 = sample[0];
	s1 = sample[1];
	s2 = sample[2];
	s3 = sample[3];

	hkQsTransformf a0, a1, a2, a3;
	if ( blendHint == hkaAnimationBinding::ADDITIVE_DEPRECATED )
	{
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b0, s0, a0 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b1, s1, a1 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b2, s2, a2 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b3, s3, a3 );
	}
	else
	{
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b0, s0, a0 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b1, s1, a1 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b2, s2, a2 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b3, s3, a3 );
	}

	b0.setInterpolate4( b0, a0, sampleWeights.getComponent<0>() );
	b1.setInterpolate4( b1, a1, sampleWeights.getComponent<1>() );
	b2.setInterpolate4( b2, a2, sampleWeights.getComponent<2>() );
	b3.setInterpolate4( b3, a3, sampleWeights.getComponent<3>() );

	base[0] = b0;
	base[1] = b1;
	base[2] = b2;
	base[3] = b3;
}
}   // namespace f4m_141fcf660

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

// @f4 0x141fd0910
// hkaBlend::blendAddMul<hkQsTransformf,3>   hkablend.inl:72
namespace f4m_141fd0920 {
// src: Havok 2014.1.0 SDK, Animation/Animation/Playback/SampleAndBlend/hkaBlend.inl (doBlendAddMul4 :10,
//      hkaBlend::blendAddMul :69) and hkaBlend.h (BLEND_* flags)

namespace hkaBlend
{
	enum BlendFlags
	{
		BLEND_USE_SAMPLE_WEIGHT = 1,
		BLEND_USE_BASE = 2,
		BLEND_USE_SAMPLE_ALPHA = 4
	};

	template <class Type, int flags>
	void __cdecl blendAddMul( Type* base, float* baseW, const Type* sample, const float* sampleW, const hkSimdFloat32& sampleAlpha, int n );
}

static __forceinline void doBlendAddMul4( hkQsTransformf* __restrict base, const hkQsTransformf* __restrict sample, const hkVector4f& sampleWeights )
{
	hkQsTransformf b[4];
	b[0] = base[0];
	b[1] = base[1];
	b[2] = base[2];
	b[3] = base[3];

	hkQsTransformf s[4];
	s[0] = sample[0];
	s[1] = sample[1];
	s[2] = sample[2];
	s[3] = sample[3];

	b[0].blendAddMul( s[0], sampleWeights.getComponent<0>() );
	b[1].blendAddMul( s[1], sampleWeights.getComponent<1>() );
	b[2].blendAddMul( s[2], sampleWeights.getComponent<2>() );
	b[3].blendAddMul( s[3], sampleWeights.getComponent<3>() );

	base[0] = b[0];
	base[1] = b[1];
	base[2] = b[2];
	base[3] = b[3];
}

template <class Type, int flags>
void __cdecl hkaBlend::blendAddMul( Type* base, float* baseW, const Type* sample, const float* sampleW, const hkSimdFloat32& sampleAlpha, int n )
{
	enum
	{
		useSampleW = flags & BLEND_USE_SAMPLE_WEIGHT,
		useSampleAlpha = flags & BLEND_USE_SAMPLE_ALPHA,
		useBase = flags & BLEND_USE_BASE
	};

	const int num = ( n + 3 ) / 4;

	hkVector4f* baseWV = reinterpret_cast<hkVector4f*>( baseW );
	const hkVector4f* sampleWV = reinterpret_cast<const hkVector4f*>( sampleW );

	for ( int i = 0; i < num; ++i, base += 4, sample += 4 )
	{
		hkVector4f sampleWeights;
		if ( useSampleAlpha && useSampleW )
		{
			sampleWeights.setMul( sampleAlpha, *sampleWV );
		}
		else if ( useSampleAlpha )
		{
			sampleWeights.setAll( sampleAlpha );
		}
		else if ( useSampleW )
		{
			sampleWeights = *sampleWV;
		}

		// The SDK's doBlendSetMul4 branch (no BLEND_USE_BASE) is left out: this instance always has BLEND_USE_BASE, and the
		// shared hkQsTransformf header has no scalar-weight setMul for that helper.
		doBlendAddMul4( base, sample, sampleWeights );

		if ( useBase )
		{
			baseWV->setAdd( *baseWV, sampleWeights );
		}
		else
		{
			*baseWV = sampleWeights;
		}
		++baseWV;
		if ( useSampleW )
		{
			++sampleWV;
		}
	}
}

template void __cdecl hkaBlend::blendAddMul<hkQsTransformf, 3>( hkQsTransformf*, float*, const hkQsTransformf*, const float*, const hkSimdFloat32&, int );
}   // namespace f4m_141fd0920

// @f4 0x141fd0cb0
// hkaBlend::blendAdditive<hkQsTransformf,3>   hkablend.inl:202
namespace f4m_141fd0cc0 {
// src: Havok 2014.1.0 SDK, Animation/Animation/Playback/SampleAndBlend/hkaBlend.inl (doBlendAdditive4,
//      hkaBlend::blendAdditive), hkaBlend.h (BLEND_* flags, BlendHint) and
//      Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.inl (applyAdditiveTransform)

struct hkaAnimationBinding
{
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2
	};
};

namespace hkaBlend
{
	enum BlendFlags
	{
		BLEND_USE_BASE = 1,
		BLEND_USE_SAMPLE_WEIGHT = 2,
		BLEND_USE_SAMPLE_ALPHA = 4
	};

	template <class Type, int flags>
	void __cdecl blendAdditive( Type* base, const Type* sample, const float* sampleW, const hkSimdFloat32& sampleAlpha, int n, hkaAnimationBinding::BlendHint blendHint );
}

template <hkaAnimationBinding::BlendHint B>
static __forceinline void applyAdditiveTransform( const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut )
{
	switch ( B )
	{
	case hkaAnimationBinding::ADDITIVE:
		resultOut.setMul( poseTransform, additiveTransform );
		break;
	case hkaAnimationBinding::ADDITIVE_DEPRECATED:
		resultOut.setMul( additiveTransform, poseTransform );
		break;
	}
}

static __forceinline void doBlendAdditive4( hkQsTransformf* base, const hkQsTransformf* sample, const hkVector4f& sampleWeights, hkaAnimationBinding::BlendHint blendHint )
{
	hkQsTransformf b0, b1, b2, b3;
	b0 = base[0];
	b1 = base[1];
	b2 = base[2];
	b3 = base[3];

	hkQsTransformf s0, s1, s2, s3;
	s0 = sample[0];
	s1 = sample[1];
	s2 = sample[2];
	s3 = sample[3];

	hkQsTransformf a0, a1, a2, a3;
	if ( blendHint == hkaAnimationBinding::ADDITIVE_DEPRECATED )
	{
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b0, s0, a0 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b1, s1, a1 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b2, s2, a2 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b3, s3, a3 );
	}
	else
	{
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b0, s0, a0 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b1, s1, a1 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b2, s2, a2 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b3, s3, a3 );
	}

	b0.setInterpolate4( b0, a0, sampleWeights.getComponent<0>() );
	b1.setInterpolate4( b1, a1, sampleWeights.getComponent<1>() );
	b2.setInterpolate4( b2, a2, sampleWeights.getComponent<2>() );
	b3.setInterpolate4( b3, a3, sampleWeights.getComponent<3>() );

	base[0] = b0;
	base[1] = b1;
	base[2] = b2;
	base[3] = b3;
}

template <class Type, int flags>
void __cdecl hkaBlend::blendAdditive( Type* base, const Type* sample, const float* sampleW, const hkSimdFloat32& sampleAlpha, int n, hkaAnimationBinding::BlendHint blendHint )
{
	enum
	{
		useSampleW = flags & BLEND_USE_SAMPLE_WEIGHT,
		useSampleAlpha = flags & BLEND_USE_SAMPLE_ALPHA,
		useBase = flags & BLEND_USE_BASE
	};

	const int num = ( n + 3 ) / 4;

	const hkVector4f* sampleWV = reinterpret_cast<const hkVector4f*>( sampleW );

	for ( int i = 0; i < num; ++i, base += 4, sample += 4 )
	{
		hkVector4f sampleWeights;
		if ( useSampleAlpha && useSampleW )
		{
			sampleWeights.setMul( sampleAlpha, *sampleWV );
		}
		else if ( useSampleAlpha )
		{
			sampleWeights.setAll( sampleAlpha );
		}
		else if ( useSampleW )
		{
			sampleWeights = *sampleWV;
		}

		doBlendAdditive4( base, sample, sampleWeights, blendHint );

		if ( useSampleW )
		{
			++sampleWV;
		}
	}
}

template void __cdecl hkaBlend::blendAdditive<hkQsTransformf, 3>( hkQsTransformf*, const hkQsTransformf*, const float*, const hkSimdFloat32&, int, hkaAnimationBinding::BlendHint );
}   // namespace f4m_141fd0cc0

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
