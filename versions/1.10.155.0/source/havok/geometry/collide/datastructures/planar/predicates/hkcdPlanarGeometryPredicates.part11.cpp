#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141ff36f0
// hkcdPlanarGeometryPredicates::orientation   hkcdplanargeometrypredicates.cpp:37
namespace f4m_141ff3700 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkVector4dComparison_maskToComparison_2 hkVector4dComparison_maskToComparison_f

hkcdPlanarGeometryPredicates::Orientation hkcdPlanarGeometryPredicates_orientation(
    hkcdPlanarGeometryPrimitives::Plane const & ptPlaneA,
    hkcdPlanarGeometryPrimitives::Plane const & ptPlaneB,
    hkcdPlanarGeometryPrimitives::Plane const & ptPlaneC,
    hkcdPlanarGeometryPrimitives::Plane const & planeD)
{
    hkVector4dComparison det3LessZero, det3EqualZero;
    if (!hkcdPlanarGeometryPredicates::computeApproxDet3(ptPlaneA, ptPlaneB, ptPlaneC, det3LessZero, det3EqualZero))
    {
        hkcdPlanarGeometryPredicates::computeExactDet3(ptPlaneA, ptPlaneB, ptPlaneC, det3LessZero, det3EqualZero);
    }

    hkVector4dComparison det4LessZero, det4EqualZero;
    if (!hkcdPlanarGeometryPredicates::computeApproxDet4(ptPlaneA, ptPlaneB, ptPlaneC, planeD, det4LessZero, det4EqualZero))
    {
        hkcdPlanarGeometryPredicates::computeExactDet4(ptPlaneA, ptPlaneB, ptPlaneC, planeD, det4LessZero, det4EqualZero);
    }

    const int sign = hkcdPlanarGeometryPredicates::mulSigns(det3LessZero, det3EqualZero, det4LessZero, det4EqualZero);
    hkcdPlanarGeometryPredicates::Orientation retVal;
    if (sign < 0)
    {
        retVal = hkcdPlanarGeometryPredicates::BEHIND;
    }
    else if (sign > 0)
    {
        retVal = hkcdPlanarGeometryPredicates::IN_FRONT_OF;
    }
    else
    {
        retVal = hkcdPlanarGeometryPredicates::ON_PLANE;
    }
    return (hkcdPlanarGeometryPredicates::Orientation)(retVal | hkcdPlanarGeometryPredicates::CACHEABLE);
}
}   // namespace f4m_141ff3700

// @f4 0x141ff7110
// hkcdPlanarGeometryPredicatesImpl::approxCompareFractions   hkcdplanargeometrypredicates.cpp:489
namespace f4m_141ff7120 {
#define hkVector4dComparison_maskToComparison_2 hkVector4dComparison_maskToComparison_f
extern "C" __declspec(align(16)) const __int64 hkVector4dComparison_maskToComparison_f[4 * 2]; // Four comparison masks, each with two double lanes.

namespace hkcdPlanarGeometryPredicatesImpl
{
    // src: PC_PDB_2019 0x141ff7120
    hkBool32 __cdecl approxCompareFractions(
        hkSimdDouble64Parameter origA, hkSimdDouble64Parameter origB,
        hkSimdDouble64Parameter origC, hkSimdDouble64Parameter origD,
        hkSimdDouble64Parameter errAC, hkSimdDouble64Parameter errBD, int& cmpOut)
    {
        const hkSimdDouble64 eps = hkSimdDouble64::fromFloat(1.0 / (1 << 24));

        hkVector4dComparison maskYZ;
        maskYZ.set<hkVector4ComparisonMask::MASK_YZ>();
        hkVector4dComparison maskXW;
        maskXW.set<hkVector4ComparisonMask::MASK_XW>();
        hkVector4d vErrAC;
        vErrAC.setAll(errAC);
        vErrAC.setFlipSign(vErrAC, maskYZ);
        hkVector4d vErrBD;
        vErrBD.setAll(errBD);
        vErrBD.setFlipSign(vErrBD, maskXW);
        const hkVector4d& vMax = hkVector4d::getConstant<HK_QUADREAL_MAX>();

        hkSimdDouble64 loAB, hiAB;
        {
            hkVector4d num;
            num.setAll(origA);
            num.add(vErrAC);
            hkVector4d den;
            den.setAll(origB);
            den.add(vErrBD);
            hkVector4d q;
            q.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(num, den);
            hkVector4d huge = vMax;
            huge.setFlipSign(huge, num.lessZero());
            q.setSelect(den.equalZero(), huge, q);
            loAB = q.horizontalMin<4>();
            loAB.setSubMul(loAB, loAB, eps);
            hiAB = q.horizontalMax<4>();
            hiAB.setAddMul(hiAB, hiAB, eps);
        }

        hkSimdDouble64 loCD, hiCD;
        {
            hkVector4d num;
            num.setAll(origC);
            num.add(vErrAC);
            hkVector4d den;
            den.setAll(origD);
            den.add(vErrBD);
            hkVector4d q;
            q.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(num, den);
            hkVector4d huge = vMax;
            huge.setFlipSign(huge, num.lessZero());
            q.setSelect(den.equalZero(), huge, q);
            loCD = q.horizontalMin<4>();
            hiCD = q.horizontalMax<4>();
            hiCD.setAddMul(hiCD, hiCD, eps);
        }

        if (hiCD.less(loAB).anyIsSet())
        {
            cmpOut = 1;
            return 1;
        }
        if (hiAB.less(loCD - loCD * eps).anyIsSet())
        {
            cmpOut = -1;
            return 1;
        }
        return 0;
    }
}
}   // namespace f4m_141ff7120

// @f4 0x141ff7490
// hkcdPlanarGeometryPredicatesImpl::compareFinalFractions_exactWinding   hkcdplanargeometrypredicates.cpp:536
namespace f4m_141ff74a0 {
typedef hkcdPlanarGeometryPrimitives::Plane Plane;
typedef hkSimdInt<256> Determinant;
typedef hkSimdInt<512> Product;

// Compare the absolute X to Y ratios of AB and BC without dividing by W.
int hkcdPlanarGeometryPredicatesImpl_compareFinalFractions_exactWinding(const Plane (&planesA)[3], const Plane (&planesB)[3],
                  const Plane (&planesC)[3], int axisX, int axisY) {
    Determinant ax, ay, bx, by, bw, cx, cy;
    Product abX, abY, bcX, bcY;
    {
        Determinant cw;
        Product awBy;
        {
            Determinant aw;
            Determinant *coords[3] = { 0 };
            coords[axisX] = &ax;
            coords[axisY] = &ay;
            hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
                planesA, coords[0], coords[1], coords[2], &aw);

            coords[axisX] = &bx;
            coords[axisY] = &by;
            hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
                planesB, coords[0], coords[1], coords[2], &bw);

            coords[axisX] = &cx;
            coords[axisY] = &cy;
            hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
                planesC, coords[0], coords[1], coords[2], &cw);

            abX.setMul(bw, ax);
            abX.subMul(aw, bx);
            abX.setAbs(abX);
            abY.setMul(bw, ay);
            awBy.setMul(aw, by);
        }
        abY.setSub(abY, awBy);
        abY.setAbs(abY);

        bcX.setMul(cw, bx);
        bcX.subMul(bw, cx);
        bcX.setAbs(bcX);
        bcY.setMul(cw, by);
    }
    bcY.subMul(bw, cy);
    bcY.setAbs(bcY);
    return Product::compareFractions(abX, abY, bcX, bcY);
}
}   // namespace f4m_141ff74a0

// @f4 0x141ff7da0
// hkInt128Vector4::getIndexOfMaxComponent<3>   hkint128vector4.inl:257
namespace f4m_141ff7db0 {
int (hkInt128Vector4::*force_emit)() const = &hkInt128Vector4::getIndexOfMaxComponent<3>;
}   // namespace f4m_141ff7db0

// @f4 0x141ff7ef0
// hkInt128Vector4::less<3>   hkint128vector4.inl:273
namespace f4m_141ff7f00 {
struct hkSimdInt128 {
    __m128i m_value;
};

struct hkInt128Vector4 {
    hkSimdInt128 m_x;
    hkSimdInt128 m_y;
    hkSimdInt128 m_z;
    hkSimdInt128 m_w;
};

struct hkVector4fComparison {
    __m128 m_mask;
};

extern "C" void hkSimdInt_setSub(void* result, const void* a, const void* b);

struct hkInt128Vector4Target : hkInt128Vector4 {
    // src: PC_PDB_2019 0x141ff7f00
    hkVector4fComparison const less(hkInt128Vector4 const& v) const;
};

hkVector4fComparison const hkInt128Vector4Target::less(hkInt128Vector4 const& v) const
{
    __m128i amb[4];
    hkSimdInt_setSub(&amb[0], &m_x, &v.m_x);
    hkSimdInt_setSub(&amb[1], &m_y, &v.m_y);
    hkSimdInt_setSub(&amb[2], &m_z, &v.m_z);

    __m128i t0 = _mm_unpackhi_epi32(amb[1], amb[0]);
    __m128i t1 = _mm_unpackhi_epi32(amb[3], amb[2]);
    __m128 t2 = _mm_shuffle_ps(_mm_castsi128_ps(t0), _mm_castsi128_ps(t1), 0xbb);

    hkVector4fComparison result;
    result.m_mask = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(t2), 31));
    return result;
}
}   // namespace f4m_141ff7f00

// @f4 0x141ff7fb0
// hkInt128Vector4::setAbs<3>   hkint128vector4.inl:32
namespace f4m_141ff7fc0 {
void (hkInt128Vector4::*force_emit)(hkInt128Vector4Parameter) = &hkInt128Vector4::setAbs<3>;
}   // namespace f4m_141ff7fc0

// @f4 0x141ff81b0
// hkSimdInt<512>::setShiftLeft<256>   hksimdint.inl:224
namespace f4m_141ff81c0 {
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16*4]; }
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<512>&) = &hkSimdInt<512>::setShiftLeft<256>;
}   // namespace f4m_141ff81c0

// @f4 0x141ff82e0
// hkSimdInt<256>::setShiftLeft<128>   hksimdint.inl:224
namespace f4m_141ff82f0 {
void (hkSimdInt<256>::*force_emit)(const hkSimdInt<256>&) = &hkSimdInt<256>::setShiftLeft<128>;
}   // namespace f4m_141ff82f0

// @f4 0x141ff8340
// hkSimdInt<256>::setShiftRight<0>   hksimdint.inl:262
namespace f4m_141ff8350 {
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16*4]; }
void (hkSimdInt<256>::*force_emit)(const hkSimdInt<256>&) = &hkSimdInt<256>::setShiftRight<0>;
}   // namespace f4m_141ff8350

// @f4 0x141ff83f0
// hkSimdInt<512>::setShiftRight<256>   hksimdint.inl:262
namespace f4m_141ff8400 {
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16*4]; }
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<512>&) = &hkSimdInt<512>::setShiftRight<256>;
}   // namespace f4m_141ff8400

// @f4 0x141ff8600
// hkSimdInt<256>::setShiftRight<128>   hksimdint.inl:262
namespace f4m_141ff8610 {
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16*4]; }
void (hkSimdInt<256>::*force_emit)(const hkSimdInt<256>&) = &hkSimdInt<256>::setShiftRight<128>;
}   // namespace f4m_141ff8610

// @f4 0x141ff86a0
// hkInt128Vector4::setUnsignedDiv<3>   hkint128vector4.inl:249
namespace f4m_141ff86b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void hkSimdInt_setUnsignedDiv(void*, void*, void*);

void hkInt128Vector4_setUnsignedDiv(Object3* apArg1, Object2* apArg2, Object* apArg3)
{
    hkSimdInt_setUnsignedDiv(apArg1, apArg2, apArg3);
    hkSimdInt_setUnsignedDiv(&apArg1->m10, &apArg2->m10, &apArg3->m10);
    hkSimdInt_setUnsignedDiv(&apArg1->m20, &apArg2->m20, &apArg3->m20);
}
}   // namespace f4m_141ff86b0

// @f4 0x141ff87c0
// hkSimdInt<256>::compareFractions   hksimdint.inl:670
namespace f4m_141ff87d0 {
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16*4]; }
int (__cdecl *force_emit)(const hkSimdInt<256>&, const hkSimdInt<256>&, const hkSimdInt<256>&, const hkSimdInt<256>&) = &hkSimdInt<256>::compareFractions;
}   // namespace f4m_141ff87d0

// @f4 0x141ff8fd0
// hkSimdInt<512>::compareFractions   hksimdint.inl:670
namespace f4m_141ff8fe0 {
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16*4]; }
int (__cdecl *force_emit)(const hkSimdInt<512>&, const hkSimdInt<512>&, const hkSimdInt<512>&, const hkSimdInt<512>&) = &hkSimdInt<512>::compareFractions;
}   // namespace f4m_141ff8fe0

// @f4 0x141ffa090
// hkSimdInt<512>::computeUnsignedDivMod   hksimdint.inl:625
namespace f4m_141ffa0a0 {
void (__cdecl *force_emit)(const hkSimdInt<512>&, const hkSimdInt<512>&, hkSimdInt<512>&, hkSimdInt<512>&) = &hkSimdInt<512>::computeUnsignedDivMod;
}   // namespace f4m_141ffa0a0

// @f4 0x141ffa700
// hkSimdInt<512>::countLeadingZeros   hksimdint.inl:212
namespace f4m_141ffa710 {
template <int BitWidth>
class hkSimdInt;

template <>
class hkSimdInt<128>
{
public:
    int countLeadingZeros() const;

private:
    __m128i m_value;
};

template <>
class hkSimdInt<256>
{
    friend class hkSimdInt<512>;

    hkSimdInt<128> m_hi;
    hkSimdInt<128> m_lo;
};

template <>
class hkSimdInt<512>
{
public:
    int countLeadingZeros() const;

private:
    hkSimdInt<256> m_hi;
    hkSimdInt<256> m_lo;
};

// src: PC_PDB_2019 0x141ffa710
int hkSimdInt<512>::countLeadingZeros() const
{
    int highZeros = m_hi.m_hi.countLeadingZeros();
    if (highZeros >= 128)
        highZeros = 128 + m_hi.m_lo.countLeadingZeros();

    int lowZeros = m_lo.m_hi.countLeadingZeros();
    if (lowZeros >= 128)
        lowZeros = 128 + m_lo.m_lo.countLeadingZeros();

    if (highZeros < 256)
        return highZeros;
    return 256 + lowZeros;
}
}   // namespace f4m_141ffa710

// @f4 0x141ffa860
// hkSimdInt<512>::increment   hksimdint.inl:83
namespace f4m_141ffa870 {
void (hkSimdInt<512>::*force_emit)() = &hkSimdInt<512>::increment;
}   // namespace f4m_141ffa870

// @f4 0x141ffa9d0
// hkSimdInt<512>::setAbs   hksimdint.inl:109
namespace f4m_141ffa9e0 {
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<512>&) = &hkSimdInt<512>::setAbs;
}   // namespace f4m_141ffa9e0

// @f4 0x141ffaac0
// hkSimdInt<512>::setAdd   hksimdint.inl:162
namespace f4m_141ffaad0 {
template <int N> class hkSimdInt;

template <>
class hkSimdInt<256>
{
public:
    __m128i m_lo;       // 0x00
    __m128i m_hi;       // 0x10
};

template <>
class hkSimdInt<512>
{
public:
    void setAdd(const hkSimdInt<512>& origA, const hkSimdInt<512>& origB);
    void setUnsignedAdd(const hkSimdInt<256>& a, const hkSimdInt<256>& b);

    hkSimdInt<256> m_hi;    // 0x00
    hkSimdInt<256> m_lo;    // 0x20
};

// src: PC_PDB_2019 0x141ffaad0
void hkSimdInt<512>::setAdd(const hkSimdInt<512>& origA, const hkSimdInt<512>& origB)
{
    hkSimdInt<512> a = origA;
    hkSimdInt<512> b = origB;
    hkSimdInt<512> loA_loB;
    loA_loB.setUnsignedAdd(a.m_lo, b.m_lo);
    hkSimdInt<512> hiA_hiB;
    hiA_hiB.setUnsignedAdd(a.m_hi, b.m_hi);
    a.setUnsignedAdd(hiA_hiB.m_lo, loA_loB.m_hi);
    m_lo = loA_loB.m_lo;
    m_hi = a.m_lo;
}
}   // namespace f4m_141ffaad0

// @f4 0x141ffac40
// hkSimdInt<512>::setFlipSign   hksimdint.inl:152
namespace f4m_141ffac50 {
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<512>&, hkVector4fComparisonParameter) = &hkSimdInt<512>::setFlipSign;
}   // namespace f4m_141ffac50

// @f4 0x141ffad80
// hkSimdInt<512>::setMul   hksimdint.inl:541
namespace f4m_141ffad90 {
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<256>&, const hkSimdInt<256>&) = &hkSimdInt<512>::setMul;
}   // namespace f4m_141ffad90

// @f4 0x141ffb1a0
// hkSimdInt<512>::setShiftLeft   hksimdint.inl:241
namespace f4m_141ffb1b0 {
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<512>&, int) = &hkSimdInt<512>::setShiftLeft;
}   // namespace f4m_141ffb1b0

// @f4 0x141ffb3d0
// hkSimdInt<512>::setShiftRight   hksimdint.inl:279
namespace f4m_141ffb3e0 {
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<512>&, int) = &hkSimdInt<512>::setShiftRight;
}   // namespace f4m_141ffb3e0

// @f4 0x141ffb610
// hkSimdInt<512>::setSub   hksimdint.inl:182
namespace f4m_141ffb620 {
extern "C" const __m128i DAT_142ea1b10;
extern "C" void hkSimdInt_increment(void*);
extern "C" void hkSimdInt_setAdd(void*, const void*, const void*);

struct Simd { __m128i v[4]; void setSub(const Simd& a, const Simd& b); };

// src: PC_PDB_2019 0x141ffb620
void Simd::setSub(const Simd& a, const Simd& b)
{
    __m128i mask = _mm_load_si128(&DAT_142ea1b10);
    Simd negB;
    negB.v[0] = _mm_andnot_si128(b.v[0], mask);
    negB.v[1] = _mm_andnot_si128(b.v[1], mask);
    negB.v[2] = _mm_andnot_si128(b.v[2], mask);
    negB.v[3] = _mm_andnot_si128(b.v[3], mask);
    hkSimdInt_increment(&negB);
    hkSimdInt_setAdd(this, &a, &negB);
}
}   // namespace f4m_141ffb620

// @f4 0x141ffb6b0
// hkSimdInt<512>::setUnsignedAdd   hksimdint.inl:806
namespace f4m_141ffb6c0 {
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<256>&, const hkSimdInt<256>&) = &hkSimdInt<512>::setUnsignedAdd;
}   // namespace f4m_141ffb6c0

// @f4 0x141ffb8c0
// hkSimdInt<256>::setUnsignedMul   hksimdint.inl:595
namespace f4m_141ffb8d0 {
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16*4]; }
void (hkSimdInt<256>::*force_emit)(const hkSimdInt<256>&, const hkSimdInt<256>&) = &hkSimdInt<256>::setUnsignedMul;
}   // namespace f4m_141ffb8d0

// @f4 0x141ffbbc0
// hkSimdInt<512>::setUnsignedMul   hksimdint.inl:595
namespace f4m_141ffbbd0 {
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<512>&, const hkSimdInt<512>&) = &hkSimdInt<512>::setUnsignedMul;
}   // namespace f4m_141ffbbd0

// @f4 0x141ffbe40
// hkSimdInt<512>::setUnsignedMul   hksimdint.inl:497
namespace f4m_141ffbe50 {
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16*4]; }
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<256>&, const hkSimdInt<256>&) = &hkSimdInt<512>::setUnsignedMul;
}   // namespace f4m_141ffbe50

// @f4 0x141ffc390
// hkSimdInt<512>::subMul   hksimdint.inl:202
namespace f4m_141ffc3a0 {
struct Matrix_141ffc3a0
{
    __m128i row0;
    __m128i row1;
    __m128i row2;
    __m128i row3;
};

extern const __m128i DAT_142ea1b10;

void hkSimdInt_setMul(Matrix_141ffc3a0* out);
void hkSimdInt_increment(Matrix_141ffc3a0* matrix);
void hkSimdInt_setAdd(void* dst, void* src, Matrix_141ffc3a0* matrix);

void hkSimdInt_subMul(void* dst)
{
    Matrix_141ffc3a0 source;
    hkSimdInt_setMul(&source);

    const __m128i mask = DAT_142ea1b10;
    Matrix_141ffc3a0 inverted;
    inverted.row0 = _mm_andnot_si128(source.row0, mask);
    inverted.row1 = _mm_andnot_si128(source.row1, mask);
    inverted.row2 = _mm_andnot_si128(source.row2, mask);
    inverted.row3 = _mm_andnot_si128(source.row3, mask);

    hkSimdInt_increment(&inverted);
    hkSimdInt_setAdd(dst, dst, &inverted);
}
}   // namespace f4m_141ffc3a0
