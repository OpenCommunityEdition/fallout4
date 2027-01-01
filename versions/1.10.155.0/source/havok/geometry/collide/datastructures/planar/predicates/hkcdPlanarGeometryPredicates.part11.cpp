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
