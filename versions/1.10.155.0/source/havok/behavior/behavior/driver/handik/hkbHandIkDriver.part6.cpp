#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>

// @f4 0x14187a080
// hkMath::quadCos   hkssemathfuncs.inl:1415
namespace f4m_14187a090 {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x14187a090
__m128 quadCos_14187a090(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace f4m_14187a090

// @f4 0x14187a1b0
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_14187a1c0 {
// src: hkMath_quadAsin (248 B, weak-key family 6068755f4a10a7ec, 5 open members; members differ only in the
// six polynomial constants, which sit in one 96-byte table per function).
//
// A four-lane evaluation: clamp the input against a shared limit, pick between the delta and the squared
// term with two comparison masks, evaluate a degree-six polynomial in Horner form, blend against sqrt, and
// put the sign lanes back.

extern "C"
{
    extern const __m128 hkMath_hkSse_signMask;   // sign mask
    extern const __m128 hkMath_hkSse_piOver2;   // offset added after the polynomial
    extern const __m128 hkMath_hkSse_floatOne;   // clamp limit
    extern const __m128 hkMath_hkSse_floatHalf;   // delta scale

    extern const __m128 linearLimit_f;   // c0, the first threshold
    extern const __m128 coeff4_f;   // c1
    extern const __m128 coeff3_f;   // c2
    extern const __m128 coeff2_f;   // c3
    extern const __m128 coeff1_f;   // c4
    extern const __m128 coeff0_f;   // c5
}

extern "C" __m128 hkMath_quadAsin(const __m128* apIn)
{
    const __m128 vSign = _mm_and_ps(*apIn, hkMath_hkSse_signMask);
    const __m128 vClamped = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, *apIn));
    const __m128 vBelow = _mm_cmplt_ps(vClamped, linearLimit_f);
    const __m128 vDelta = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, vClamped), hkMath_hkSse_floatHalf);
    const __m128 vOver = _mm_cmplt_ps(hkMath_hkSse_floatHalf, vClamped);
    const __m128 vRoot = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(vDelta), vOver),
                                   _mm_andnot_ps(vOver, vClamped));
    const __m128 vTerm = _mm_or_ps(_mm_and_ps(vOver, vDelta),
                                   _mm_andnot_ps(vOver, _mm_mul_ps(vClamped, vClamped)));

    __m128 vPoly = _mm_mul_ps(coeff4_f, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff3_f);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff2_f);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff1_f);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff0_f);
    vPoly = _mm_mul_ps(vPoly, vTerm);

    vPoly = _mm_mul_ps(vPoly, vRoot);
    vPoly = _mm_add_ps(vPoly, vRoot);

    const __m128 vBlended = _mm_or_ps(_mm_and_ps(vOver, _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(vPoly, vPoly))),
                                      _mm_andnot_ps(vOver, vPoly));
    const __m128 vResult = _mm_or_ps(_mm_and_ps(vBelow, vClamped),
                                     _mm_andnot_ps(vBelow, vBlended));

    return _mm_xor_ps(vResult, vSign);
}
}   // namespace f4m_14187a1c0

// @f4 0x14187a2b0
// hkMath::quadAcos   hkssemathfuncs.inl:2043
namespace f4m_14187a2c0 {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_f;
extern "C" const __m128 coeff4_f;
extern "C" const __m128 coeff3_f;
extern "C" const __m128 coeff2_f;
extern "C" const __m128 coeff1_f;
extern "C" const __m128 coeff0_f;

namespace hkMath {

// src: PC_PDB_2019 0x14187a2c0
__m128 quadAcos_14187a2c0(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_f);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_f);
    p = _mm_add_ps(p, coeff3_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace f4m_14187a2c0

// @f4 0x14187a3d0
// hkMath::cos   hkssemathfuncs.inl:2124
namespace f4m_14187a3e0 {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadCosInl_14187a3e0(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x14187a3e0
namespace hkMath {
float cos_14187a3e0(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl_14187a3e0(rr));
}

}  // namespace hkMath
}   // namespace f4m_14187a3e0

// @f4 0x14187a510
// hkMath::acos   hkssemathfuncs.inl:2156
namespace f4m_14187a520 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_f;   // linearLimit: below it acos(x) == pi/2 - x
extern const __m128 coeff4_f;   // coeff4
extern const __m128 coeff3_f;   // coeff3
extern const __m128 coeff2_f;   // coeff2
extern const __m128 coeff1_f;   // coeff1
extern const __m128 coeff0_f;   // coeff0
}

namespace hkMath {
__m128 acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_f);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &coeff4_f);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_14187a520

// @f4 0x14187a630
// hkbHandIkDriver::hkbHandIkDriver   hkbhandikdriver.cpp:64
namespace f4m_14187a640 {
// src: PC_PDB_2019 0x14187a640
struct Rec_14187a640 {
    void* volatile vptr;
    volatile uint32_t capacityAndFlags;
    volatile uint32_t unk0c;
    volatile uint64_t data;
    volatile uint32_t size;
    volatile uint32_t flags1c;
    volatile unsigned char isSetUp;
};

extern unsigned char DAT_142dcc570[];

Rec_14187a640* hkbHandIkDriver_ctor(Rec_14187a640* self)
{
    self->capacityAndFlags = 0xffff0001;
    self->vptr = DAT_142dcc570;
    self->flags1c = 0x80000000;
    self->data = 0;
    self->size = 0;
    self->isSetUp = 0;
    return self;
}
}   // namespace f4m_14187a640

// @f4 0x14187b5f0
// hkbHandIkDriver::reset   hkbhandikdriver.cpp:365
namespace f4m_14187b600 {
// src: PC_PDB_2019 0x14187b600
class hkbHandIkDriver {
public:
    void reset();
};

void hkbHandIkDriver::reset()
{
    *reinterpret_cast<unsigned char*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20) = 0;
}
}   // namespace f4m_14187b600

// @f4 0x14187b600
// hkbHandIkDriver::resetInternal   hkbhandikdriver.cpp:370
#pragma push_macro("s_alloc")
namespace f4m_14187b610 {
#define s_alloc hkContainerHeapAllocator_s_alloc

class hkLocalFrame;
class hkbCharacter;
class hkbContext;
class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  __forceinline hkbHandle() : m_rigidBody(0) {}
  __forceinline void clear() {
    m_frame = 0;
    m_rigidBody = 0;
    m_character = 0;
    m_animationBoneIndex = -1;
  }
};

extern bool hkbHandleUtils_getHandleOnSkeleton(const hkbContext &context, const char *localFrameName, hkbHandle &handleOut);

struct HandInfo {
  char m_pad[0x58];
  hkStringPtr m_localFrameName;
};
class hkbHandIkDriverInfo : public hkReferencedObject {
public:
  hkArray<HandInfo> m_hands;
};

class hkbHandIkDriver : public hkReferencedObject {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    char m_rest[0xf0 - 0x60];
    __forceinline InternalHandData() {}
    ~InternalHandData();
  };
  hkArray<InternalHandData> m_internalHandData;
  hkBool m_isSetUp;
  void resetInternal(const hkbContext &context, const hkbHandIkDriverInfo &info);
};

// src: PC_PDB_2019 0x14187b610
void hkbHandIkDriver::resetInternal(const hkbContext &context, const hkbHandIkDriverInfo &info) {
  const int numHands = info.m_hands.getSize();
  m_internalHandData.setSize(numHands);
  hkString::memSet4(m_internalHandData.begin(), 0, (int)(((unsigned long long)(long long)numHands * sizeof(InternalHandData)) >> 2));
  for (int i = 0; i < numHands; i++) {
    InternalHandData &handData = m_internalHandData[i];
    handData.m_localFrameHandle.clear();
    hkbHandleUtils_getHandleOnSkeleton(context, info.m_hands[i].m_localFrameName.cString(), m_internalHandData[i].m_localFrameHandle);
  }
  m_isSetUp = true;
}
}   // namespace f4m_14187b610
#pragma pop_macro("s_alloc")

// @f4 0x14187b7f0
// hkbHandIkDriver::doArmIKModelSpace   hkbhandikdriver.cpp:400
namespace f4m_14187b800 {
class hkLocalFrame {
public:
  void getTransformToRoot(hkTransformf &transform) const;
};

class hkaSkeleton;
class hkaPose {
public:
  enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  const hkQsTransformf &getBoneModelSpace(int bone) const {
    return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
  }

private:
  const hkQsTransformf &calculateBoneModelSpace(int bone) const;
};

class hkaTwoJointsIkSolver {
public:
  struct Setup {
    hkInt16 m_firstJointIdx;
    hkInt16 m_secondJointIdx;
    hkInt16 m_endBoneIdx;
    hkInt16 m_firstJointTwistIdx;
    hkInt16 m_secondJointTwistIdx;
    hkVector4f m_hingeAxisLS;
    hkReal m_cosineMaxHingeAngle;
    hkReal m_cosineMinHingeAngle;
    hkReal m_twistGain;
    hkReal m_firstJointIkGain;
    hkReal m_secondJointIkGain;
    hkReal m_endJointIkGain;
    hkVector4f m_endTargetMS;
    hkQuaternionf m_endTargetRotationMS;
    hkVector4f m_endBoneOffsetLS;
    hkQuaternionf m_endBoneRotationOffsetLS;
    hkBool m_enforceEndPosition;
    hkBool m_enforceEndRotation;
    __forceinline Setup()
        : m_firstJointIdx(-1), m_secondJointIdx(-1), m_endBoneIdx(-1), m_firstJointTwistIdx(-1),
          m_secondJointTwistIdx(-1), m_cosineMaxHingeAngle(-1.0f), m_cosineMinHingeAngle(1.0f), m_twistGain(0.0f),
          m_firstJointIkGain(1.0f), m_secondJointIkGain(1.0f), m_endJointIkGain(1.0f), m_enforceEndPosition(true),
          m_enforceEndRotation(false) {
      m_hingeAxisLS = hkVector4f::getZero();
      m_endTargetMS = hkVector4f::getZero();
      m_endTargetRotationMS.setIdentity();
      m_endBoneOffsetLS = hkVector4f::getZero();
      m_endBoneRotationOffsetLS.setIdentity();
    }
  };
  static hkBool solve(const Setup &setup, hkaPose &poseInOut);
};

class hkbCharacter;

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter *m_character;
  hkInt16 m_animationBoneIndex;
  __forceinline bool isValid() const { return m_rigidBody != 0 || m_character != 0; }
};

class hkbHandIkDriverInfo : public hkReferencedObject {
public:
  struct Hand {
    hkVector4f m_elbowAxisLS;
    hkVector4f m_backHandNormalLS;
    hkVector4f m_handOffsetLS;
    hkQuaternionf m_handOrienationOffsetLS;
    hkReal m_maxElbowAngleDegrees;
    hkReal m_minElbowAngleDegrees;
    hkInt16 m_shoulderIndex;
    hkInt16 m_shoulderSiblingIndex;
    hkInt16 m_elbowIndex;
    hkInt16 m_elbowSiblingIndex;
    hkInt16 m_wristIndex;
    hkBool m_enforceEndPosition;
    hkBool m_enforceEndRotation;
    hkStringPtr m_localFrameName;
  };
  hkArray<Hand> m_hands;
};

class hkbHandIkDriver : public hkReferencedObject {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    unsigned char m_transformAndBlendState[0x90];
  };
  hkArray<InternalHandData> m_internalHandData;
  hkBool m_isSetUp;

private:
  void doArmIKModelSpace(int handIndex, hkReal firstJointGain, hkReal secondJointGain, hkReal endJointGain,
                         const hkVector4f &targetInModelSpace, const hkQuaternionf &targetRotationInModelSpace,
                         const hkbHandIkDriverInfo &info, hkaPose &poseInOut);
};

// src: PC_PDB_2019 0x14187b800
void hkbHandIkDriver::doArmIKModelSpace(int handIndex, hkReal firstJointGain, hkReal secondJointGain,
                                        hkReal endJointGain, const hkVector4f &targetInModelSpace,
                                        const hkQuaternionf &targetRotationInModelSpace,
                                        const hkbHandIkDriverInfo &info, hkaPose &poseInOut) {
  const hkbHandIkDriverInfo::Hand &hand = info.m_hands[handIndex];

  hkaTwoJointsIkSolver::Setup setup;
  setup.m_firstJointIdx = hand.m_shoulderIndex;
  setup.m_secondJointIdx = hand.m_elbowIndex;
  setup.m_endBoneIdx = hand.m_wristIndex;
  setup.m_hingeAxisLS = hand.m_elbowAxisLS;
  setup.m_firstJointIkGain = firstJointGain;
  setup.m_secondJointIkGain = secondJointGain;
  setup.m_endJointIkGain = endJointGain;
  setup.m_endTargetMS = targetInModelSpace;
  setup.m_endTargetRotationMS = targetRotationInModelSpace;
  setup.m_cosineMaxHingeAngle = hkMath::cos(hand.m_maxElbowAngleDegrees * 0.017453292f);
  setup.m_cosineMinHingeAngle = hkMath::cos(hand.m_minElbowAngleDegrees * 0.017453292f);
  setup.m_endBoneOffsetLS = hand.m_handOffsetLS;
  setup.m_endBoneRotationOffsetLS = hand.m_handOrienationOffsetLS;
  setup.m_enforceEndPosition = hand.m_enforceEndPosition;
  setup.m_enforceEndRotation = hand.m_enforceEndRotation;
  setup.m_endBoneRotationOffsetLS.normalize();
  setup.m_endTargetRotationMS.normalize();

  const hkbHandle &localFrameHandle = m_internalHandData[handIndex].m_localFrameHandle;
  if (localFrameHandle.isValid() && localFrameHandle.m_character != 0 && localFrameHandle.m_animationBoneIndex >= 0) {
    const hkQsTransformf wristMS = poseInOut.getBoneModelSpace(setup.m_endBoneIdx);
    hkTransformf frameTransform;
    localFrameHandle.m_frame->getTransformToRoot(frameTransform);
    hkQsTransformf boneFromFrame;
    boneFromFrame.setFromTransformNoScale(frameTransform);
    const hkQsTransformf boneMS = poseInOut.getBoneModelSpace(localFrameHandle.m_animationBoneIndex);
    hkQsTransformf modelFromFrame;
    modelFromFrame.setMul(boneMS, boneFromFrame);
    hkQsTransformf wristFromFrame;
    wristFromFrame.setMulInverseMul(wristMS, modelFromFrame);
    const hkQuaternionf &rotation = setup.m_endBoneRotationOffsetLS;
    const hkVector4f &translation = setup.m_endBoneOffsetLS;
    const hkQsTransformf offset(translation, rotation);
    hkQsTransformf result;
    result.setMul(wristFromFrame, offset);
    setup.m_endBoneOffsetLS = result.getTranslation();
    setup.m_endBoneRotationOffsetLS = result.getRotation();
  }
  hkaTwoJointsIkSolver::solve(setup, poseInOut);
}
}   // namespace f4m_14187b800

// @f4 0x14187bfc0
// hkbHandIkDriver::doArmIKWorldSpace   hkbhandikdriver.cpp:476
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14187bfd0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hkbHandIkDriverInfo;
class hkaPose;
class hkbHandIkDriver {
    void doArmIKModelSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &,
                           const hkbHandIkDriverInfo &, hkaPose &);
    void doArmIKWorldSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &,
                           const hkQsTransformf &, const hkbHandIkDriverInfo &, hkaPose &);
};

// src: PC_PDB_2019 0x14187bfd0
void hkbHandIkDriver::doArmIKWorldSpace(int handIndex, float firstJointGain, float secondJointGain,
                                        float endJointGain, const hkVector4f &targetInWorldSpace,
                                        const hkQuaternionf &targetRotationInWorldSpace,
                                        const hkQsTransformf &worldFromModel, const hkbHandIkDriverInfo &info,
                                        hkaPose &poseInOut) {
    hkQsTransformf modelFromTarget;
    hkQsTransformf inverse;
    hkQsTransformf worldFromTarget;
    worldFromTarget.m_translation = targetInWorldSpace;
    worldFromTarget.m_rotation.m_vec = targetRotationInWorldSpace.m_vec;
    worldFromTarget.m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();
    modelFromTarget.m_translation.setRotatedInverseDir(worldFromModel.m_rotation, worldFromModel.m_translation);
    inverse.m_translation.setNeg<4>(modelFromTarget.m_translation);
    inverse.m_rotation.setInverse(worldFromModel.m_rotation);
    inverse.m_scale.setReciprocal(worldFromModel.m_scale);
    inverse.m_scale.zeroComponent<3>();
    modelFromTarget.setMul(inverse, worldFromTarget);
    doArmIKModelSpace(handIndex, firstJointGain, secondJointGain, endJointGain, modelFromTarget.m_translation,
                      modelFromTarget.m_rotation, info, poseInOut);
}
}   // namespace f4m_14187bfd0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14187c620
// hkbHandIkDriver::computeTargetFromHandle   hkbhandikdriver.cpp:550
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14187c630 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

class hkLocalFrame;
class hkbCharacter;
class hkbGeneratorOutput;
class hkbPhysicsInterface;
class hkbHandIkDriverInfo;

extern const hkReal DAT_142c4b194;

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;

  void getExtrapolatedWorldFromHandle(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle, hkReal timeStep) const throw();
  void getWorldFromHandleTransform(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle, const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> *characterOutputs) const throw();
  static bool areHandlesSame(const hkbHandle &a, const hkbHandle &b) throw();
  __forceinline bool isValid() const throw() { return (m_rigidBody != 0) || (m_character != 0); }
  __forceinline void operator=(const hkbHandle &handle) throw() {
    m_frame = handle.m_frame;
    if (handle.m_rigidBody) handle.m_rigidBody->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

struct hkbHandIkControlData {
  hkVector4f m_targetPosition;
  hkQuaternionf m_targetRotation;
  hkVector4f m_targetNormal;
  hkbHandle *m_targetHandle;
  hkReal m_transformOnFraction;
  hkReal m_normalOnFraction;
  hkReal m_fadeInDuration;
  hkReal m_fadeOutDuration;
  hkReal m_extrapolationTimeStep;
  hkReal m_handleChangeSpeed;
  signed char m_handleChangeMode;
  hkBool m_fixUp;
};

class hkbContext {
public:
  hkbPhysicsInterface *getPhysicsInterface() const throw();
};

class hkbHandIkDriver {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    hkTransformf m_handleTransformWS;
    hkVector4f m_targetPositionMS;
    hkQuaternionf m_targetRotationMS;
    hkVector4f m_targetHandNormalMS;
    hkReal m_transformOnFraction;
    hkReal m_normalOnFraction;
    hkReal m_fadeInDuration;
    hkReal m_fadeOutDuration;
    hkReal m_previousTrackOnFraction;
    hkBool m_smoothlyChangingHandles;
  };

private:
  void computeTargetFromHandle(const hkbContext &context, const hkbGeneratorOutput &inOut,
                               const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> &characterOutputs,
                               const hkbHandIkDriverInfo &info, const hkbHandIkControlData &controlData,
                               InternalHandData &handData, hkReal timestep);
};

// src: PC_PDB_2019 0x14187c630
void hkbHandIkDriver::computeTargetFromHandle(const hkbContext &context, const hkbGeneratorOutput &inOut,
                                              const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> &characterOutputs,
                                              const hkbHandIkDriverInfo &info, const hkbHandIkControlData &controlData,
                                              InternalHandData &handData, hkReal timestep) {
  const hkbHandle &handle = *controlData.m_targetHandle;
  hkTransformf worldFromHandle;
  if (handle.m_rigidBody && controlData.m_extrapolationTimeStep > 0.0f) {
    handle.getExtrapolatedWorldFromHandle(context.getPhysicsInterface(), worldFromHandle, controlData.m_extrapolationTimeStep);
  } else {
    handle.getWorldFromHandleTransform(context.getPhysicsInterface(), worldFromHandle, &characterOutputs);
  }

  hkQuaternionf rotation;
  rotation.setIdentity();
  hkVector4f position;
  if (controlData.m_handleChangeMode == 0) {
    handData.m_smoothlyChangingHandles = false;
    handData.m_targetHandle = *controlData.m_targetHandle;
    position = worldFromHandle.getTranslation();
    rotation.set(worldFromHandle.getRotation());
  } else {
    if (!handData.m_targetHandle.isValid())
      handData.m_targetHandle = *controlData.m_targetHandle;
    if (hkbHandle::areHandlesSame(handData.m_targetHandle, *controlData.m_targetHandle) && !handData.m_smoothlyChangingHandles) {
      position = worldFromHandle.getTranslation();
      rotation.set(worldFromHandle.getRotation());
    } else {
      hkVector4f delta;
      position = worldFromHandle.getTranslation();
      delta.setSub(position, handData.m_handleTransformWS.getTranslation());
      const hkReal distance = delta.length<3>().getReal();
      const hkReal step = hkMath::min2(timestep * controlData.m_handleChangeSpeed, distance);
      if (hkMath::equal(distance, step, DAT_142c4b194)) {
        rotation.set(worldFromHandle.getRotation());
        handData.m_smoothlyChangingHandles = false;
      } else {
        hkVector4f direction = delta;
        direction.normalize<3>();
        direction.mul(hkSimdFloat32(step));
        position.setAdd(handData.m_handleTransformWS.getTranslation(), direction);
        hkQuaternionf target;
        target.set(worldFromHandle.getRotation());
        hkQuaternionf current;
        current.set(handData.m_handleTransformWS.getRotation());
        rotation.setSlerp(current, target, hkSimdFloat32(step / distance));
        handData.m_smoothlyChangingHandles = true;
      }
      handData.m_targetHandle = *controlData.m_targetHandle;
    }
  }
  handData.m_handleTransformWS.getTranslation() = position;
  handData.m_handleTransformWS.getRotation().set(rotation);
}
}   // namespace f4m_14187c630
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14187cff0
// hkbHandle::operator=   hkbhandle.inl:26
namespace f4m_14187d000 {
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
    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    void operator=(const hkbHandle& handle);

    const hkLocalFrame*          m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter*                m_character;
    short                        m_animationBoneIndex;
};

// src: PC_PDB_2019 0x14187d000
void hkbHandle::operator=(const hkbHandle& handle)
{
    m_frame = handle.m_frame;
    m_rigidBody = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
}
}   // namespace f4m_14187d000

// @f4 0x14187d120
// hkbHandIkDriver::`scalar deleting destructor'
namespace f4m_14187d130 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbHandIkDriver_dtor(void* self);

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

hkObj* target_14187d130(hkObj* self, uint32_t flags) {
    hkbHandIkDriver_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14187d130

// @f4 0x14187d480
// hkbHandle::clear   hkbhandle.inl:10
namespace f4m_14187d490 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void addReference() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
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
    void operator=(T* e)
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

class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    void clear();

    const hkLocalFrame*           m_frame;
    hkRefPtr<hkReferencedObject>  m_rigidBody;
    hkbCharacter*                 m_character;
    short                         m_animationBoneIndex;
};

// Resets the handle so it refers to nothing.
// src: PC_PDB_2019 0x14187d490
void hkbHandle::clear()
{
    m_frame = 0;
    m_rigidBody = 0;
    m_character = 0;
    m_animationBoneIndex = -1;
}
}   // namespace f4m_14187d490

// @f4 0x14187d5c0
// hkVector4f::normalize3IfNotZero   hkvector4f.inl:902
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14187d5d0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x14187d5d0

hkResult& normalize3IfNotZeroResult(hkVector4f& vector, hkResult& result)
{
    result = vector.normalize3IfNotZero();
    return result;
}
}   // namespace f4m_14187d5d0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14187d650
// hkArray<hkbHandIkDriver::InternalHandData,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_14187d660 {
class hkLocalFrame;
class hkbCharacter;
class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  __forceinline hkbHandle() : m_rigidBody(0) {}
};

class hkbHandIkDriver {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    char m_rest[0xf0 - 0x60];
    __forceinline InternalHandData() {}
    ~InternalHandData();
  };
};

// src: PC_PDB_2019 0x14187d660
void hkArray_setSize(hkArray<hkbHandIkDriver::InternalHandData> *self, int n) {
  self->setSize(n);
}
}   // namespace f4m_14187d660
