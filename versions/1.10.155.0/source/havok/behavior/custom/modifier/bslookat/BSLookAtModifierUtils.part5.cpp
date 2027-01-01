#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x142008fd0
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_142008fe0 {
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
}   // namespace f4m_142008fe0

// @f4 0x1420090d0
// hkMath::quadAcos   hkssemathfuncs.inl:2043
namespace f4m_1420090e0 {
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

// src: PC_PDB_2019 0x1420090e0
__m128 quadAcos_1420090e0(__m128 xx) {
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
}   // namespace f4m_1420090e0

// @f4 0x1420091f0
// hkMath::acos   hkssemathfuncs.inl:2156
namespace f4m_142009200 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_f;   // linearLimit: below it hkMath_acos(x) == pi/2 - x
extern const __m128 coeff4_f;   // coeff4
extern const __m128 coeff3_f;   // coeff3
extern const __m128 coeff2_f;   // coeff2
extern const __m128 coeff1_f;   // coeff1
extern const __m128 coeff0_f;   // coeff0
}

namespace hkMath {
__m128 hkMath_acos(float r)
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

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // hkMath_acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_142009200

// @f4 0x14200a0b0
// BSLookAtModifierUtils::ComputeRefPoseBoneModelSpaceTransform   bslookatmodifierutils.cpp:1047
namespace f4m_14200a0c0 {
template <class T> struct MyArray_14200a0c0
{
    T* data;
    uint32_t size;
    uint32_t capacity;
};

struct MySkeleton_14200a0c0
{
    uint8_t pad00[0x18];
    MyArray_14200a0c0<int16_t> m_parentIndices;   // +0x18
    MyArray_14200a0c0<uint8_t> m_bones;           // +0x28
    MyArray_14200a0c0<hkQsTransformf> m_referencePose;  // +0x38
};

struct MyBoneData_14200a0c0
{
    int16_t m_index;   // +0
};

// src: PC_PDB_2019 0x14200a0c0
void BSLookAtModifierUtils_ComputeRefPoseBoneModelSpaceTransform(const MySkeleton_14200a0c0* arSkeletonC,
                   const MyBoneData_14200a0c0* arBoneC,
                   hkQsTransformf& arBoneMS)
{
    const hkQsTransformf* refPose = arSkeletonC->m_referencePose.data;
    int32_t idx = arBoneC->m_index;
    arBoneMS = refPose[idx];

    int32_t parent = arSkeletonC->m_parentIndices.data[arBoneC->m_index];
    if (parent > -1)
    {
        do
        {
            arBoneMS.setMul(refPose[parent], arBoneMS);
            parent = arSkeletonC->m_parentIndices.data[parent];
        } while (parent > -1);
    }
}
}   // namespace f4m_14200a0c0

// @f4 0x14200b010
// BSLookAtModifierUtils::DrawDebugTargetLocation   bslookatmodifierutils.cpp:1122
namespace f4m_14200b020 {
extern void* hkSingleton_s_instance;
extern int hkDebugDisplayProcess_m_tag;
extern const float DAT_142c52e94;

void hkDebugDisplay_displayStar(void* manager, void* arg, float radius, int color, int flags, int extra);

void BSLookAtModifierUtils_DrawDebugTargetLocation(void* arg)
{
    hkDebugDisplay_displayStar(hkSingleton_s_instance, arg, DAT_142c52e94, 0xff4982b8, 0, hkDebugDisplayProcess_m_tag);
}
}   // namespace f4m_14200b020

// @f4 0x14200b050
// BSLookAtModifierUtils::DrawDebugBoneAxis   bslookatmodifierutils.cpp:1132
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14200b060 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
    void displayArrow(const hkVector4f& from, const hkVector4f& dir, unsigned int color, int id, int tag);
};
extern hkDebugDisplay* hkSingleton_s_instance;   // hkSingleton<hkDebugDisplay>::s_instance
extern int hkDebugDisplayProcess_m_tag;               // debug display tag

class BSLookAtModifierUtils {
protected:
    static void DrawDebugBoneAxis(const hkQsTransformf &arCharacterWorldFromModelC, const hkQsTransformf &arBoneTransMSC, const hkVector4f &arBoneAxisLSC, int aiColor);
};

// src: PC_PDB_2019 0x14200b060
void BSLookAtModifierUtils::DrawDebugBoneAxis(const hkQsTransformf &arCharacterWorldFromModelC, const hkQsTransformf &arBoneTransMSC, const hkVector4f &arBoneAxisLSC, int aiColor) {
    hkVector4f bonePos;
    bonePos._setRotatedDir(arCharacterWorldFromModelC.m_rotation, arBoneTransMSC.m_translation);
    bonePos.add(arCharacterWorldFromModelC.m_translation);
    hkVector4f axis;
    axis.setRotatedDir(arBoneTransMSC.m_rotation, arBoneAxisLSC);
    axis.setRotatedDir(arCharacterWorldFromModelC.m_rotation, axis);
    hkVector4f end;
    end.setAddMul(bonePos, axis, hkSimdFloat32(100.0f));
    hkSingleton_s_instance->displayLine(bonePos, end, aiColor, 0, hkDebugDisplayProcess_m_tag);
    axis.mul(hkSimdFloat32(10.0f));
    hkSingleton_s_instance->displayArrow(end, axis, aiColor, 0, hkDebugDisplayProcess_m_tag);
}
}   // namespace f4m_14200b060
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14200b190
// BSLookAtModifierUtils::DrawDebugBoneLimitCone   bslookatmodifierutils.cpp:1162
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14200b1a0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkDebugDisplay {
public:
    void displayLine(const hkVector4f&, const hkVector4f&, unsigned, int, int);
};
extern hkDebugDisplay* hkSingleton_s_instance;
extern int hkDebugDisplayProcess_m_tag;
class BSLookAtModifierUtils {
protected:
    static void DrawDebugBoneLimitCone(const hkQsTransformf&, const hkQsTransformf&,
                                       const hkVector4f&, const hkVector4f&, float);
};

// src: PC_PDB_2019 0x14200b1a0
void BSLookAtModifierUtils::DrawDebugBoneLimitCone(const hkQsTransformf& arCharacterWorldFromModelC,
    const hkQsTransformf& arBoneTransMSC, const hkVector4f& arBoneAxisMSC,
    const hkVector4f& arLimitVectorC, float aLimitAngle)
{
    hkVector4f bonePosWS, boneAxisWS;
    bonePosWS._setRotatedDir(arCharacterWorldFromModelC.m_rotation, arBoneTransMSC.m_translation);
    bonePosWS.add(arCharacterWorldFromModelC.m_translation);
    boneAxisWS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, arBoneAxisMSC);
    hkQuaternionf q;
    hkVector4f limitAxis1MS, limitAxisEndPos1WS;
    q.setAxisAngle(arLimitVectorC, aLimitAngle);
    limitAxis1MS.setRotatedDir(q, boneAxisWS);
    limitAxis1MS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxis1MS);
    hkSimdFloat32 length; length.m_real = _mm_set1_ps(50.0f);
    limitAxisEndPos1WS.setAddMul(bonePosWS, limitAxis1MS, length);
    hkVector4f limitAxis2MS, limitAxisEndPos2WS;
    q.setAxisAngle(arLimitVectorC, -aLimitAngle);
    limitAxis2MS.setRotatedDir(q, boneAxisWS);
    limitAxis2MS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxis2MS);
    limitAxisEndPos2WS.setAddMul(bonePosWS, limitAxis2MS, length);
    hkVector4f cross;
    cross = arLimitVectorC;
    cross.setCross(boneAxisWS, cross);
    cross.normalize<3>();
    hkVector4f limitAxis3MS, limitAxisEndPos3WS;
    q.setAxisAngle(cross, aLimitAngle);
    limitAxis3MS.setRotatedDir(q, boneAxisWS);
    limitAxis3MS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxis3MS);
    limitAxisEndPos3WS.setAddMul(bonePosWS, limitAxis3MS, length);
    hkVector4f limitAxis4MS, limitAxisEndPos4WS;
    q.setAxisAngle(cross, -aLimitAngle);
    limitAxis4MS.setRotatedDir(q, boneAxisWS);
    limitAxis4MS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxis4MS);
    limitAxisEndPos4WS.setAddMul(bonePosWS, limitAxis4MS, length);
    hkSingleton_s_instance->displayLine(bonePosWS, limitAxisEndPos1WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(bonePosWS, limitAxisEndPos2WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(bonePosWS, limitAxisEndPos3WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(bonePosWS, limitAxisEndPos4WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(limitAxisEndPos1WS, limitAxisEndPos3WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(limitAxisEndPos3WS, limitAxisEndPos2WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(limitAxisEndPos2WS, limitAxisEndPos4WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(limitAxisEndPos4WS, limitAxisEndPos1WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
}
}   // namespace f4m_14200b1a0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14200b740
// `anonymous namespace'::GetVerticalPlaneAngleToTarget   bslookatmodifierutils.cpp:84
namespace f4m_14200b750 {
extern const __m128 hkMath_hkSse_signMask; // sign mask, 0x80000000 in every lane
extern const __m128 hkMath_hkSse_piOver2; // half pi in every lane
extern const __m128 hkMath_hkSse_floatOne; // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf; // 0.5f in every lane
extern const __m128 linearLimit_f; // linear-range limit, 1e-4f
extern const __m128 coeff4_f; // arc-sine polynomial coefficient 4
extern const __m128 coeff3_f; // arc-sine polynomial coefficient 3
extern const __m128 coeff2_f; // arc-sine polynomial coefficient 2
extern const __m128 coeff1_f; // arc-sine polynomial coefficient 1
extern const __m128 coeff0_f; // arc-sine polynomial coefficient 0
extern const float DAT_142c5b750;  // half pi, scalar

namespace {

// Arc sine of a packed vector, Havok's half-angle form: below 1e-4 the
// argument passes through, below 0.5 a polynomial in x^2 refines x, and
// above 0.5 asin(x) is pi/2 - 2*asin(sqrt((1-x)/2)). The sign of the
// argument is kept aside and restored at the end.
__forceinline __m128 QuadAsin(const __m128& xx)
{
	__m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
	a = _mm_min_ps(hkMath_hkSse_floatOne, a);
	__m128 sign = _mm_and_ps(hkMath_hkSse_signMask, xx);

	__m128 lessLimit = _mm_cmplt_ps(a, linearLimit_f);

	__m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
	__m128 xGT = _mm_sqrt_ps(zGT);

	__m128 xLE = a;
	__m128 zLE = _mm_mul_ps(xLE, xLE);

	__m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);

	__m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
	__m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

	__m128 zz = _mm_mul_ps(coeff4_f, z);
	zz = _mm_add_ps(coeff3_f, zz);
	zz = _mm_mul_ps(zz, z);
	zz = _mm_add_ps(coeff2_f, zz);
	zz = _mm_mul_ps(zz, z);
	zz = _mm_add_ps(coeff1_f, zz);
	zz = _mm_mul_ps(zz, z);
	zz = _mm_add_ps(coeff0_f, zz);
	zz = _mm_mul_ps(zz, z);
	zz = _mm_mul_ps(zz, x);
	zz = _mm_add_ps(zz, x);

	__m128 zzGT = _mm_add_ps(zz, zz);
	zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);

	zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

	zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

	zz = _mm_xor_ps(zz, sign);

	return zz;
}

// Arc cosine of a scalar: pi/2 - asin(r).
__forceinline float AcosScalar(float r)
{
	__m128 rr = _mm_load_ss(&r);
	__m128 s = QuadAsin(rr);
	__m128 acosx = _mm_sub_ps(hkMath_hkSse_piOver2, s);
	return _mm_cvtss_f32(acosx);
}

// Signed vertical angle (radians) between the bone up vector and the vector
// to the target: half pi minus the arc cosine of their dot product.
// src: PC_PDB_2019 0x14200b750
float GetVerticalPlaneAngleToTarget(const hkVector4f& arBoneUpMSC, const hkVector4f& arVecToTargetMSC)
{
	hkSimdFloat32 fDot = arBoneUpMSC.dot3(arVecToTargetMSC);
	return DAT_142c5b750 - AcosScalar(fDot);
}

} // namespace
}   // namespace f4m_14200b750

// @f4 0x14200b880
// `anonymous namespace'::GetBoneParent   bslookatmodifierutils.cpp:94
namespace f4m_14200b890 {
int64_t GetBoneParent_f(int64_t argument1,short *argument2)
{
  int value1;
  int value2;
  int64_t value3;

  value1 = -1;
  value2 = 0;
  if (0 < *(int *)(argument1 + 0x278)) {
    value3 = 0;
    do {
      if (value1 != -1) break;
      if (*(short *)(value3 + *(int64_t *)(argument1 + 0x270)) == *argument2) {
        value1 = value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x210;
    } while (value2 < *(int *)(argument1 + 0x278));
    if (value1 == 0) {
      return argument1 + 0x60;
    }
  }
  return (int64_t)(value1 + -1) * 0x210 + *(int64_t *)(argument1 + 0x270);
}
}   // namespace f4m_14200b890

// @f4 0x14200be00
// `anonymous namespace'::GetBoneLimits   bslookatmodifierutils.cpp:195
namespace f4m_14200be10 {
// src: PC_PDB_2019 0x14200be10

class hkaPose;

struct __declspec(align(16)) hkVector4f
{
	float m_quad[4];
};

struct BSLookAtModifierBoneData
{
	short m_index;                       // 00
	hkVector4f m_fwdAxisLS;               // 10
	hkVector4f m_upAxisLS;                // 20
	bool m_specifyAxesByColor;           // 30
	signed char m_forwardAxisColor;      // 31
	signed char m_upAxisColor;           // 32
	float m_limitAngleDegrees;           // 34
	float m_limitAngleDegreesLeft;       // 38
	float m_limitAngleDegreesRight;      // 3C
	float m_limitAngleDegreesUp;         // 40
	float m_limitAngleDegreesDown;       // 44
};

class BSLookAtModifier
{
public:
	unsigned char pad000[0x290];
	bool m_useIndividualLimitAngles;     // 290
};

struct LimitAngles
{
	float Total;
	float FwdNeg;
	float FwdPos;
	float VertNeg;
	float VertPos;
};

void GetBoneLimitsFwd(const BSLookAtModifier& arModifier, const hkaPose& arPose, int aiBoneCount, const BSLookAtModifierBoneData& arBone, float& arPositive, float& arNegative);
void GetBoneLimitsVert(const BSLookAtModifier& arModifier, const hkaPose& arPose, int aiBoneCount, const BSLookAtModifierBoneData& arBone, float& arPositive, float& arNegative);

void GetBoneLimits_f(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, int aiBoneCountC, const BSLookAtModifierBoneData& arBoneC, LimitAngles& arBoneLimits)
{
	if (arModifierC.m_useIndividualLimitAngles)
	{
		GetBoneLimitsFwd(arModifierC, arPoseC, aiBoneCountC, arBoneC, arBoneLimits.FwdPos, arBoneLimits.FwdNeg);
		GetBoneLimitsVert(arModifierC, arPoseC, aiBoneCountC, arBoneC, arBoneLimits.VertPos, arBoneLimits.VertNeg);
	}
	else
	{
		arBoneLimits.Total = arBoneC.m_limitAngleDegrees * 0.017453292f;
	}
}
}   // namespace f4m_14200be10

// @f4 0x14200beb0
// `anonymous namespace'::GetTotalBoneLimits   bslookatmodifierutils.cpp:214
namespace f4m_14200bec0 {
// src: PC_PDB_2019 0x14200bec0

struct hkaPose;
class hkbVariableBindingSet;
class hkbNodeInfo;

namespace BSLookAtModifierUtils {
struct LimitAngles {
	float Total;
	float FwdNeg;
	float FwdPos;
	float VertNeg;
	float VertPos;
};
}

// hkbBindable, hkbNode and hkbModifier are not published by the kit; these carry their real members
// (hkStringPtr is a single tagged pointer, held here as one).
struct hkbBindableStandIn : public hkReferencedObject {
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindableStandIn*, hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};

struct hkbNodeStandIn : public hkbBindableStandIn {
	unsigned __int64 m_userData;
	const char* m_name;
	unsigned short m_id;
	hkEnum<int, signed char> m_cloneState;
	hkEnum<int, unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};

struct hkbModifierStandIn : public hkbNodeStandIn {
	hkBool m_enable;
};

struct BSLookAtModifierBoneData {
	short m_index;
	hkVector4f m_fwdAxisLS;
	hkVector4f m_upAxisLS;
	hkBool m_specifyAxesByColor;
	hkEnum<int, signed char> m_forwardAxisColor;
	hkEnum<int, signed char> m_upAxisColor;
	float m_limitAngleDegrees;
	float m_limitAngleDegreesLeft;
	float m_limitAngleDegreesRight;
	float m_limitAngleDegreesUp;
	float m_limitAngleDegreesDown;
	float m_onGain;
	float m_offGain;
	float m_onLeadIn;
	float m_offLeadIn;
	hkBool m_rotateAboutAxes;
	hkBool m_enabled;
	hkBool m_drawDebugInfo;
	hkVector4f m_axisFwdLS;
	hkVector4f m_axisUpLS;
	hkVector4f m_axisSideLS;
	hkVector4f m_currentFwdAxisLS;
	hkQuaternionf m_currentRotMS;
	float m_currentGain;
	hkQsTransformf m_defaultRefTransformMS;
	hkQsTransformf m_defaultRefTransformLS;
	float m_defaultOffsetFwd;
	float m_defaultOffsetVert;
	hkQsTransformf m_customRefTransformMS;
	hkQsTransformf m_customRefTransformLS;
	float m_customOffsetFwd;
	float m_customOffsetVert;
	hkQsTransformf m_currentRefTransformMS;
	hkQsTransformf m_currentRefTransformLS;
	float m_currentOffsetFwd;
	float m_currentOffsetVert;
};

struct BSLookAtModifier : public hkbModifierStandIn {
	hkBool m_additive;
	hkBool m_clampAdditive;
	hkEnum<int, signed char> m_target;
	hkBool m_HeadTrackingOn1;
	hkBool m_HeadTrackingOn2;
	hkEnum<int, signed char> m_characterType;
	BSLookAtModifierBoneData m_rootBone;
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_bones;
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_eyeBones;
	hkBool m_useIndividualLimitAngles;
};

void GetBoneLimits_f(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, int aiBoneCountC,
                   const BSLookAtModifierBoneData& arBoneData, BSLookAtModifierUtils::LimitAngles& arBoneLimits);

void GetTotalBoneLimits_f(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, int aiBoneCountC,
                   BSLookAtModifierUtils::LimitAngles& arBoneLimits, int aiBoneStartIndex)
{
	arBoneLimits.Total = 0.0f;
	arBoneLimits.FwdNeg = 0.0f;
	arBoneLimits.FwdPos = 0.0f;
	arBoneLimits.VertNeg = 0.0f;
	arBoneLimits.VertPos = 0.0f;
	for (int i = aiBoneStartIndex; i < arModifierC.m_bones.getSize(); ++i) {
		const BSLookAtModifierBoneData& bone = arModifierC.m_bones[i];
		if (bone.m_enabled) {
			BSLookAtModifierUtils::LimitAngles boneLimits = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
			GetBoneLimits_f(arModifierC, arPoseC, aiBoneCountC, bone, boneLimits);
			if (arModifierC.m_useIndividualLimitAngles) {
				arBoneLimits.FwdPos += boneLimits.FwdPos;
				arBoneLimits.FwdNeg += boneLimits.FwdNeg;
				arBoneLimits.VertPos += boneLimits.VertPos;
				arBoneLimits.VertNeg += boneLimits.VertNeg;
			} else {
				arBoneLimits.Total += boneLimits.Total;
			}
		}
	}
}
}   // namespace f4m_14200bec0

// @f4 0x14200bfe0
// `anonymous namespace'::GetTargetAngles   bslookatmodifierutils.cpp:245
namespace f4m_14200bff0 {
struct Object
{
    uint8_t pad0[0x290];
    unsigned char m290; // +0x290
};

struct Object2
{
    __m128 m0; // +0x0
};

struct TargetAngles
{
    float m0; // +0x0
    float m4; // +0x4
};

extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_piOver2;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 linearLimit_f;
extern __m128 coeff4_f;
extern __m128 coeff3_f;
extern __m128 coeff2_f;
extern __m128 coeff1_f;
extern __m128 coeff0_f;

void BSLookAtModifierBoneData_GetFwdAxisMS(void*, void*, void*);
void BSLookAtModifierBoneData_GetUpAxisMS(void*, void*, void*);
void BSLookAtModifierBoneData_GetSideAxisMS(void*, void*, void*);
float GetFwdPlaneAngleToTarget(void*, void*, void*, void*);
float GetVerticalPlaneAngleToTarget_f(void*, void*);

static __forceinline float acosApprox(float r)
{
    __m128 rr = _mm_load_ss(&r);
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, rr);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, rr);
    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_f);
    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);
    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);
    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);
    __m128 xv = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 zv = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));
    __m128 zz = _mm_mul_ps(coeff4_f, zv);
    zz = _mm_add_ps(coeff3_f, zz);
    zz = _mm_mul_ps(zz, zv);
    zz = _mm_add_ps(coeff2_f, zz);
    zz = _mm_mul_ps(zz, zv);
    zz = _mm_add_ps(coeff1_f, zz);
    zz = _mm_mul_ps(zz, zv);
    zz = _mm_add_ps(coeff0_f, zz);
    zz = _mm_mul_ps(zz, zv);
    zz = _mm_mul_ps(zz, xv);
    zz = _mm_add_ps(zz, xv);
    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
    zz = _mm_xor_ps(zz, sign);
    return _mm_cvtss_f32(_mm_sub_ps(hkMath_hkSse_piOver2, zz));
}

void GetTargetAngles_f(Object* apArg1, void* apArg2, void* apArg3, Object2* apArg4, TargetAngles* apArg5)
{
    __m128 sourceBoneFwdMS;
    __m128 sourceBoneUpMS;
    __m128 sourceBoneSideMS;

    BSLookAtModifierBoneData_GetFwdAxisMS(apArg2, apArg3, &sourceBoneFwdMS);
    if (apArg1->m290 != 0)
    {
        BSLookAtModifierBoneData_GetUpAxisMS(apArg2, apArg3, &sourceBoneUpMS);
        BSLookAtModifierBoneData_GetSideAxisMS(apArg2, apArg3, &sourceBoneSideMS);
        float first = GetFwdPlaneAngleToTarget(&sourceBoneFwdMS, &sourceBoneUpMS, &sourceBoneSideMS, apArg4);
        apArg5->m0 = first;
        apArg5->m4 = GetVerticalPlaneAngleToTarget_f(&sourceBoneUpMS, apArg4);
    }
    else
    {
        __m128 vec = _mm_load_ps((const float*)apArg4);
        __m128 prod = _mm_mul_ps(vec, sourceBoneFwdMS);
        __m128 x = _mm_shuffle_ps(prod, prod, 0x00);
        __m128 y = _mm_shuffle_ps(prod, prod, 0x55);
        __m128 z = _mm_shuffle_ps(prod, prod, 0xaa);
        __m128 sum = _mm_add_ps(_mm_add_ps(y, x), z);
        apArg5->m0 = acosApprox(_mm_cvtss_f32(sum));
    }
}
}   // namespace f4m_14200bff0

// @f4 0x14200c5e0
// `anonymous namespace'::GetEyeTargetAngles   bslookatmodifierutils.cpp:360
namespace f4m_14200c5f0 {
namespace BSLookAtModifierUtils
{
struct TargetAngles
{
    float ForwardPlane;
    float VerticalPlane;
};
}

struct BoneData // src: PDB 1.10.155
{
    unsigned char padding00[0x34];
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    unsigned char padding48[0x11];
    bool m_enabled;
    unsigned char padding5a[0x1b6];
};

class BSLookAtModifier // src: PDB 1.10.155
{
public:
    unsigned char padding00[0x280];
    hkArray<BoneData> m_eyeBones;
    bool m_useIndividualLimitAngles;
    unsigned char padding291[0x19f];
};

namespace
{
// src: PC_PDB_2019 0x14200c5f0
void GetEyeTargetAngles(BSLookAtModifier const& arModifierC,
                        BSLookAtModifierUtils::TargetAngles arTargetAnglesTotalC,
                        BSLookAtModifierUtils::TargetAngles* arTargetAnglesA)
{
    int index = 0;
    if (arModifierC.m_eyeBones.getSize() > 0)
    {
        float const verticalTotal = arTargetAnglesTotalC.VerticalPlane;
        float const forwardTotal = arTargetAnglesTotalC.ForwardPlane;
        float const degreesToRadians = 0.017453292f;
        do
        {
            BoneData const& bone = arModifierC.m_eyeBones[index];
            if (bone.m_enabled)
            {
                if (arModifierC.m_useIndividualLimitAngles)
                {
                    float const forwardPlane = forwardTotal > 0.0f
                        ? bone.m_limitAngleDegreesRight : bone.m_limitAngleDegreesLeft;
                    arTargetAnglesA->ForwardPlane = forwardPlane * degreesToRadians;
                    float const verticalPlane = verticalTotal > 0.0f
                        ? bone.m_limitAngleDegreesDown : bone.m_limitAngleDegreesUp;
                    arTargetAnglesA->VerticalPlane = verticalPlane * degreesToRadians;
                }
                else
                {
                    float const limit = bone.m_limitAngleDegrees;
                    arTargetAnglesA->ForwardPlane = limit * degreesToRadians;
                }
            }
            ++index;
            ++arTargetAnglesA;
        }
        while (index < arModifierC.m_eyeBones.getSize());
    }
}
}
}   // namespace f4m_14200c5f0

// @f4 0x14200c6a0
// `anonymous namespace'::ValidateBoneTargetRotationAngle   bslookatmodifierutils.cpp:383
namespace f4m_14200c6b0 {
namespace hkMath
{
    inline float max2(float x, float y) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
    inline float min2(float x, float y) { return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
    inline float clamp(float x, float mi, float ma)
    {
        return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&mi)), _mm_load_ss(&ma)));
    }
}

// src: PC_PDB_2019 0x14200c6b0 (`anonymous namespace'::ValidateBoneTargetRotationAngle)
void ValidateBoneTargetRotationAngle_f(float aTargetAngle, float& arActualAngle)
{
    const float upper = hkMath::max2(aTargetAngle, 0.0f);
    const float lower = hkMath::min2(aTargetAngle, 0.0f);
    arActualAngle = hkMath::clamp(arActualAngle, lower, upper);
}
}   // namespace f4m_14200c6b0
