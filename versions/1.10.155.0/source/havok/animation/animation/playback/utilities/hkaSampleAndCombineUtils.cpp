#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141889900
// hkaSampleAndCombineUtils::blendNormalFloat   hkasampleandcombineutils.cpp:94
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141889910 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


static __forceinline hkSimdFloat32 trackWeightFromUint8(const hkUint8& w)
{
    hkSimdFloat32 r;
    r.setFromUint8(w);
    r.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
    return r;
}

class hkaSampleAndCombineUtils {
public:
    struct FloatBlendParameters {
        const float* m_floatTracksIn;
        int m_maxFloatTrackIndex;
        int m_numFloatSlots;
        float m_masterWeight;
        const unsigned char* m_perFloatTrackWeights;
        const short* m_floatTrackToFloatSlotMapping;
    };
    static void blendNormalFloat(FloatBlendParameters& params, float* accumulationInOut, float* accumulatedWeightsInOut);
};

// src: PC_PDB_2019 0x141889910
void hkaSampleAndCombineUtils::blendNormalFloat(FloatBlendParameters& params, float* accumulationInOut, float* accumulatedWeightsInOut)
{
    const int maxIndex = params.m_maxFloatTrackIndex;
    if (params.m_floatTrackToFloatSlotMapping) {
        for (int i = 0; i <= maxIndex; i++) {
            const short slot = params.m_floatTrackToFloatSlotMapping[i];
            if (slot >= 0 && (hkUint16)slot < params.m_numFloatSlots) {
    hkSimdFloat32 weight = hkSimdFloat32::fromFloat(params.m_masterWeight);
    weight.mul(params.m_perFloatTrackWeights ? trackWeightFromUint8(params.m_perFloatTrackWeights[i]) : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                hkSimdFloat32 acc; acc.load<1>(&accumulationInOut[slot]);
                hkSimdFloat32 value; value.load<1>(&params.m_floatTracksIn[i]);
                acc.setAddMul(acc, value, weight);
                acc.store<1>(&accumulationInOut[slot]);
                hkSimdFloat32 accWeight; accWeight.load<1>(&accumulatedWeightsInOut[slot]);
                accWeight.add(weight);
                accWeight.store<1>(&accumulatedWeightsInOut[slot]);
            }
        }
    } else {
        for (int i = 0; i <= maxIndex; i++) {
    hkSimdFloat32 weight = hkSimdFloat32::fromFloat(params.m_masterWeight);
    weight.mul(params.m_perFloatTrackWeights ? trackWeightFromUint8(params.m_perFloatTrackWeights[i]) : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            hkSimdFloat32 acc; acc.load<1>(&accumulationInOut[i]);
            hkSimdFloat32 value; value.load<1>(&params.m_floatTracksIn[i]);
            acc.setAddMul(acc, value, weight);
            acc.store<1>(&accumulationInOut[i]);
            if (accumulatedWeightsInOut) {
                hkSimdFloat32 accWeight; accWeight.load<1>(&accumulatedWeightsInOut[i]);
                accWeight.add(weight);
                accWeight.store<1>(&accumulatedWeightsInOut[i]);
            }
        }
    }
}
}   // namespace f4m_141889910
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141889ab0
// hkaSampleAndCombineUtils::getMaxTrackIndex   hkasampleandcombineutils.cpp:238
namespace f4m_141889ac0 {
struct hkBool { char m_bool; };

class hkaSampleAndCombineUtils
{
public:
    static int getMaxTrackIndex(const short* trackToBoneMapping, const unsigned char* perTrackWeights, unsigned int numBones, unsigned int numTracks, hkBool hasPartitions);
};

// src: PC_PDB_2019 0x141889ac0
int hkaSampleAndCombineUtils::getMaxTrackIndex(const short* trackToBoneMapping, const unsigned char* perTrackWeights, unsigned int numBones, unsigned int numTracks, hkBool hasPartitions)
{
    if (trackToBoneMapping && !hasPartitions.m_bool)
    {
        for (int i = (int)numTracks - 1; i >= 0; --i)
        {
            short bone = trackToBoneMapping[i];
            if (bone >= 0 && (unsigned int)bone < numBones && (!perTrackWeights || perTrackWeights[i] > 0))
                return i;
        }
        return -1;
    }
    return (numTracks < numBones ? numTracks : numBones) - 1;
}
}   // namespace f4m_141889ac0

// @f4 0x141889b10
// hkaSampleAndCombineUtils::scaleTranslations   hkasampleandcombineutils.cpp:269
namespace f4m_141889b20 {
class __declspec(align(16)) hkSimdFloat32
{
public:
    __m128 m_real;
    void setFromFloat(const float& x) { const __m128 xx = _mm_load_ss(&x); m_real = _mm_shuffle_ps(xx, xx, 0); }
    static hkSimdFloat32 fromFloat(const float& x) { hkSimdFloat32 r; r.setFromFloat(x); return r; }
};
typedef const hkSimdFloat32& hkSimdFloat32Parameter;

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void mul(hkSimdFloat32Parameter s) { m_quad = _mm_mul_ps(m_quad, s.m_real); }
};

class __declspec(align(16)) hkQuaternionf
{
public:
    __m128 m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSampleAndCombineUtils
{
public:
    static void scaleTranslations(float scaleR, hkQsTransformf* poseInOut, int numTransforms);
};

// src: PC_PDB_2019 0x141889b20
void hkaSampleAndCombineUtils::scaleTranslations(float scaleR, hkQsTransformf* poseInOut, int numTransforms)
{
    const hkSimdFloat32 s = hkSimdFloat32::fromFloat(scaleR);
    for (int i = 0; i < numTransforms; i++)
        poseInOut[i].m_translation.mul(s);
}
}   // namespace f4m_141889b20

// @f4 0x141889b50
// hkaSampleAndCombineUtils::copyReferencePose   hkasampleandcombineutils.cpp:278
namespace f4m_141889b60 {
struct Source_141889b60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    void* unk38;
    uint64_t unk40;
    void* unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
};

void hkaSampleAndCombineUtils_copyReferencePose(void* a, void* b, void* c, uint32_t d, void* e, uint32_t f);

void hkaSampleAndCombineUtils_copyReferencePose_2(void* a, void* b, Source_141889b60* source)
{
    uint32_t f = source->unk60;
    uint32_t d = source->unk30;
    void* e = source->unk48;
    void* c = source->unk38;

    hkaSampleAndCombineUtils_copyReferencePose(a, b, c, d, e, f);
}
}   // namespace f4m_141889b60

// @f4 0x141889b80
// hkaSampleAndCombineUtils::copyReferencePose   hkasampleandcombineutils.cpp:287
namespace f4m_141889b90 {
class hkaSampleAndCombineUtils
{
public:
    static void copyReferencePose(hkQsTransformf* pose, float* floats, const hkQsTransformf* referencePose,
                                  unsigned int numBones, const float* referenceFloats, unsigned int numFloats);
};

// src: PC_PDB_2019 0x141889b90
void hkaSampleAndCombineUtils::copyReferencePose(hkQsTransformf* pose, float* floats,
                                               const hkQsTransformf* referencePose, unsigned int numBones,
                                               const float* referenceFloats, unsigned int numFloats)
{
    hkString::memCpy16(pose, referencePose, static_cast<int>(numBones * (sizeof(hkQsTransformf) / 16)));
    hkString::memCpy4(floats, referenceFloats, static_cast<int>(numFloats));
}
}   // namespace f4m_141889b90

// @f4 0x141889be0
// hkMath::min2<unsigned int,unsigned int>   hkssemathfuncs.inl:856
namespace f4m_141889bf0 {
int hkMath_min2(int apArg1, int apArg2)
{
    return ((unsigned int)apArg1 < (unsigned int)apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141889bf0

// @f4 0x141889bf0
// hkArrayBase<float>::begin   hkarray.inl:480
namespace f4m_141889c00 {
// src: PC_PDB_2019 0x141889c00  hkArrayBase<float>::begin
struct hkArrayBase
{
    float* data;              // 0x00
    const float* begin() const;
};

const float* hkArrayBase::begin() const
{
    return data;
}
}   // namespace f4m_141889c00

// @f4 0x141889c00
// hkSimdFloat32::fromUint8   hksimdfloat32.inl:31
namespace f4m_141889c10 {
__m128* hkSimdFloat32_fromUint8(__m128* result, const uint8_t* value)
{
    int v = *value;
    __m128 x = _mm_cvtsi32_ss(_mm_setzero_ps(), v);
    *result = _mm_shuffle_ps(x, x, 0);
    return result;
}
}   // namespace f4m_141889c10

// @f4 0x141889c20
// hkQsTransformf::setInterpolate4   hkqstransformf.inl:127
namespace f4m_141889c30 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkQsTransformf::*force_emit)(const hkQsTransformf&, const hkQsTransformf&, hkSimdFloat32Parameter) = &hkQsTransformf::setInterpolate4;
}   // namespace f4m_141889c30
