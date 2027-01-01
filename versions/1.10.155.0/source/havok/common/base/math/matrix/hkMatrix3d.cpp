#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ab0a50
// hkMatrix3d::isApproximatelyEqual   hkmatrix3d.cpp:140
namespace f4m_141ab0a60 {
// src: PC_PDB_2019 0x141ab0a60

__declspec(align(32)) struct hkVector4d {
    bool allEqual3(const hkVector4d& arOther, __m128d eps) const
    {
        hkVector4d diff;
        diff.zw = _mm_sub_pd(zw, arOther.zw);
        diff.xy = _mm_sub_pd(xy, arOther.xy);
        diff.zw = _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(diff.zw), 1), 1));
        diff.xy = _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(diff.xy), 1), 1));
        int m1 = _mm_movemask_pd(_mm_cmple_pd(diff.zw, eps));
        int m0 = _mm_movemask_pd(_mm_cmple_pd(diff.xy, eps));
        return (((m1 << 2) | m0) & 7) == 7;
    }

    __m128d xy;
    __m128d zw;
};

// src: PC_PDB_2019 0x141ab0a60
class hkMatrix3d {
public:
    bool isApproximatelyEqual(const hkMatrix3d& arOther, double adEpsilon) const;

    hkVector4d col0;
    hkVector4d col1;
    hkVector4d col2;
};

// src: PC_PDB_2019 0x141ab0a60
bool hkMatrix3d::isApproximatelyEqual(const hkMatrix3d& arOther, double adEpsilon) const
{
    __m128d eps = _mm_load1_pd(&adEpsilon);
    if (col0.allEqual3(arOther.col0, eps) &&
        col1.allEqual3(arOther.col1, eps) &&
        col2.allEqual3(arOther.col2, eps)) {
        return true;
    }
    return false;
}
}   // namespace f4m_141ab0a60

// @f4 0x141ab0b60
// hkMatrix3d::isApproximatelyEqualSimd   hkmatrix3d.cpp:151
namespace f4m_141ab0b70 {
// src: PC_PDB_2019 0x141ab0b70
// Havok/Common/Base/Math/Matrix/hkMatrix3d.cpp

struct __declspec(align(32)) hkQuadDouble64
{
	__m128d xy;
	__m128d zw;
};

class hkSimdDouble64
{
public:
	__m128d m_real;
};

class hkVector4d
{
public:
	hkQuadDouble64 m_quad;
};

class hkMatrix3d
{
public:
	bool isApproximatelyEqualSimd(const hkMatrix3d& t, const hkSimdDouble64& sZ) const;

	hkVector4d m_col0;
	hkVector4d m_col1;
	hkVector4d m_col2;
};

static __forceinline __m128d hkAbsDouble(__m128d v)
{
	return _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(v), 1), 1));
}

bool hkMatrix3d::isApproximatelyEqualSimd(const hkMatrix3d& t, const hkSimdDouble64& sZ) const
{
	hkVector4d d0;
	hkVector4d d1;
	hkVector4d d2;
	d0.m_quad.xy = hkAbsDouble(_mm_sub_pd(t.m_col0.m_quad.xy, m_col0.m_quad.xy));
	d0.m_quad.zw = hkAbsDouble(_mm_sub_pd(t.m_col0.m_quad.zw, m_col0.m_quad.zw));
	d1.m_quad.xy = hkAbsDouble(_mm_sub_pd(t.m_col1.m_quad.xy, m_col1.m_quad.xy));
	d1.m_quad.zw = hkAbsDouble(_mm_sub_pd(t.m_col1.m_quad.zw, m_col1.m_quad.zw));
	d2.m_quad.xy = hkAbsDouble(_mm_sub_pd(t.m_col2.m_quad.xy, m_col2.m_quad.xy));
	d2.m_quad.zw = hkAbsDouble(_mm_sub_pd(t.m_col2.m_quad.zw, m_col2.m_quad.zw));

	hkVector4d maxDiff;
	maxDiff.m_quad.xy = _mm_max_pd(_mm_max_pd(d0.m_quad.xy, d1.m_quad.xy), d2.m_quad.xy);
	maxDiff.m_quad.zw = _mm_max_pd(_mm_max_pd(d0.m_quad.zw, d1.m_quad.zw), d2.m_quad.zw);

	const int maskXY = _mm_movemask_pd(_mm_cmple_pd(maxDiff.m_quad.xy, sZ.m_real));
	const int maskZW = _mm_movemask_pd(_mm_cmple_pd(maxDiff.m_quad.zw, sZ.m_real));
	return ((maskXY | (maskZW << 2)) & 7) == 7;
}
}   // namespace f4m_141ab0b70

// @f4 0x141ab0c30
// hkMatrix3d::isSymmetric   hkmatrix3d.cpp:165
namespace f4m_141ab0c40 {
// src: PC_PDB_2019 0x141ab0c40
bool hkMatrix3d_isSymmetric(const hkMatrix3d& matrix, double tolerance)
{
    hkMatrix3d transposed;
    transposed._setTranspose(matrix);
    return matrix.isApproximatelyEqual(transposed, tolerance);
}
}   // namespace f4m_141ab0c40

// @f4 0x141ab1580
// hkMatrix3d::frobeniusNormSqr   hkmatrix3d.cpp:303
namespace f4m_141ab1590 {
// src: PC_PDB_2019 0x141ab1590
class hkSimdDouble64
{
public:
    hkSimdDouble64() {}
    hkSimdDouble64(__m128d v) : m_real(v) {}
    hkSimdDouble64 operator+(const hkSimdDouble64& r) const { return hkSimdDouble64(_mm_add_pd(m_real, r.m_real)); }
    __m128d m_real;
};

class hkSimdDouble64;
class hkVector4d
{
public:
    __m128d xy;
    __m128d zw;
    hkSimdDouble64 lengthSquared3() const
    {
        __m128d xy2 = _mm_mul_pd(xy, xy);
        __m128d zw2 = _mm_mul_pd(zw, zw);
        __m128d s = _mm_add_pd(_mm_unpacklo_pd(xy2, xy2), _mm_unpackhi_pd(xy2, xy2));
        return hkSimdDouble64(_mm_add_pd(s, _mm_unpacklo_pd(zw2, zw2)));
    }
};

class hkMatrix3d
{
public:
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkSimdDouble64 frobeniusNormSqr() const;
};

hkSimdDouble64 hkMatrix3d::frobeniusNormSqr() const
{
    return m_col1.lengthSquared3() + m_col0.lengthSquared3() + m_col2.lengthSquared3();
}
}   // namespace f4m_141ab1590

// @f4 0x141ab1630
// hkMatrix3d::transpose   hkmatrix3d.cpp:37
namespace f4m_141ab1640 {
// src: PC_PDB_2019 0x141ab1640
void transpose(hkMatrix3d* self)
{
    __m128d firstPair;
    __m128d secondPair;
    const __m128d zero = _mm_setzero_pd();
    firstPair = self->getColumn<1>().m_quad.xy;
    self->getColumn<1>().m_quad.xy = _mm_unpackhi_pd(self->getColumn<0>().m_quad.xy, self->getColumn<1>().m_quad.xy);
    self->getColumn<0>().m_quad.xy = _mm_unpacklo_pd(self->getColumn<0>().m_quad.xy, firstPair);
    self->getColumn<2>().m_quad.zw = _mm_unpacklo_pd(self->getColumn<2>().m_quad.zw, zero);
    firstPair = self->getColumn<0>().m_quad.zw;
    secondPair = self->getColumn<1>().m_quad.zw;
    self->getColumn<0>().m_quad.zw = _mm_unpacklo_pd(self->getColumn<2>().m_quad.xy, zero);
    self->getColumn<1>().m_quad.zw = _mm_unpackhi_pd(self->getColumn<2>().m_quad.xy, zero);
    self->getColumn<2>().m_quad.xy = _mm_unpacklo_pd(firstPair, secondPair);
}
}   // namespace f4m_141ab1640

// @f4 0x141ab1720
// hkMatrix3d::setMul   hkmatrix3d.cpp:68
namespace f4m_141ab1730 {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

struct hkVector4d
{
    __declspec(align(32)) hkQuadDouble64 m_quad;
};

struct hkMatrix3d
{
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;

    void setMul(const hkMatrix3d& aTb, const hkMatrix3d& bTc);  // src: PC_PDB_2019 0x141ab1730
};

void hkMatrix3d::setMul(const hkMatrix3d& aTb, const hkMatrix3d& bTc)
{
    const hkVector4d c0 = aTb.m_col0;
    const hkVector4d c1 = aTb.m_col1;
    const hkVector4d c2 = aTb.m_col2;

    for (int i = 2; i >= 0; --i)
    {
        const hkVector4d& b = (&bTc.m_col0)[i];
        hkVector4d& out = (&m_col0)[i];
        const __m128d b0 = _mm_unpacklo_pd(b.m_quad.xy, b.m_quad.xy);
        const __m128d b1 = _mm_unpackhi_pd(b.m_quad.xy, b.m_quad.xy);
        const __m128d b2 = _mm_unpacklo_pd(b.m_quad.zw, b.m_quad.zw);

        {
            const __m128d r0 = _mm_mul_pd(c0.m_quad.xy, b0);
            const __m128d r1 = _mm_mul_pd(c1.m_quad.xy, b1);
            const __m128d r2 = _mm_mul_pd(c2.m_quad.xy, b2);
            out.m_quad.xy = _mm_add_pd(_mm_add_pd(r0, r1), r2);
        }
        {
            const __m128d r0 = _mm_mul_pd(c0.m_quad.zw, b0);
            const __m128d r1 = _mm_mul_pd(c1.m_quad.zw, b1);
            const __m128d r2 = _mm_mul_pd(c2.m_quad.zw, b2);
            out.m_quad.zw = _mm_add_pd(_mm_add_pd(r0, r1), r2);
        }
    }
}
}   // namespace f4m_141ab1730

// @f4 0x141ab1df0
// hkMatrix3d::changeBasis   hkmatrix3d.cpp:74
namespace f4m_141ab1e00 {
struct __declspec(align(32)) AlignedState_141ab1e00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

void hkMatrix3d_setMulInverse(AlignedState_141ab1e00* state, void* first, void* second);
void hkMatrix3d_setMul(void* first, void* second, AlignedState_141ab1e00* state);

void hkMatrix3d_changeBasis(void* first, void* second)
{
    AlignedState_141ab1e00 state;
    hkMatrix3d_setMulInverse(&state, first, second);
    hkMatrix3d_setMul(first, second, &state);
}
}   // namespace f4m_141ab1e00

// @f4 0x141ab1f10
// hkMatrix3d::mul   hkmatrix3d.cpp:235
namespace f4m_141ab1f20 {
struct __declspec(align(32)) hkQuadDouble64
{
	__m128d xy;
	__m128d zw;
};

class hkVector4d
{
public:
	hkQuadDouble64 m_quad;
};

class hkMatrix3d
{
public:
	void setMul(const hkMatrix3d& a, const hkMatrix3d& b);
	void mul(const hkMatrix3d& a);

	hkVector4d m_col0;
	hkVector4d m_col1;
	hkVector4d m_col2;
};

// src: PC_PDB_2019 0x141ab1f20
void hkMatrix3d::mul(const hkMatrix3d& a)
{
	hkMatrix3d temp;
	temp.setMul(*this, a);
	*this = temp;
}
}   // namespace f4m_141ab1f20

// @f4 0x141ab1fe0
// hkMatrix3d::isOk   hkmatrix3d.cpp:14
namespace f4m_141ab1ff0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;

struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class hkVector4d
{
public:
    // True when x, y and z are not NaN.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkBool32 isOk3() const
    {
        return (_mm_movemask_pd(_mm_cmpord_pd(m_quad.xy, m_quad.xy)) == 3) && (_mm_movemask_pd(_mm_cmpord_pd(m_quad.zw, m_quad.zw)) & 1);
    }

    hkQuadDouble64 m_quad;
};

class hkMatrix3d
{
public:
    bool isOk() const;

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

// True when no element of the three columns is NaN.
// src: PC_PDB_2019 0x141ab1ff0
bool hkMatrix3d::isOk() const
{
    const bool col0Ok = m_col0.isOk3() != 0;
    const bool col1Ok = m_col1.isOk3() != 0;
    const bool col2Ok = m_col2.isOk3() != 0;
    return col0Ok && col1Ok && col2Ok;
}
}   // namespace f4m_141ab1ff0

// @f4 0x141ab2090
// hkMatrix3d::getDeterminant   hkmatrix3d.cpp:243
namespace f4m_141ab20a0 {
// src: PC_PDB_2019 0x141ab20a0
hkSimdDouble64& hkMatrix3dGetDeterminant(const hkMatrix3d& matrix, hkSimdDouble64& result)
{
    hkVector4d first, second, third;
    matrix.getRows(first, second, third);
    hkVector4d normal;
    normal.setCross(second, third);
    result = first.dot<3>(normal);
    return result;
}
}   // namespace f4m_141ab20a0

// @f4 0x141ab3460
// hkMatrix3d_setMulMat3Mat3   hkmatrix3d.cpp:42
namespace f4m_141ab3470 {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

struct hkVector4d
{
    __declspec(align(32)) hkQuadDouble64 m_quad;
};

struct hkMatrix3d
{
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;

    void hkMatrix3d_setMulMat3Mat3_f(const hkMatrix3d& aTb, const hkMatrix3d& bTc);  // src: PC_PDB_2019 0x141ab3470
};

void hkMatrix3d::hkMatrix3d_setMulMat3Mat3_f(const hkMatrix3d& aTb, const hkMatrix3d& bTc)
{
    const hkVector4d c0 = aTb.m_col0;
    const hkVector4d c1 = aTb.m_col1;
    const hkVector4d c2 = aTb.m_col2;

    for (int i = 2; i >= 0; --i)
    {
        const hkVector4d& b = (&bTc.m_col0)[i];
        hkVector4d& out = (&m_col0)[i];
        const __m128d b0 = _mm_unpacklo_pd(b.m_quad.xy, b.m_quad.xy);
        const __m128d b1 = _mm_unpackhi_pd(b.m_quad.xy, b.m_quad.xy);
        const __m128d b2 = _mm_unpacklo_pd(b.m_quad.zw, b.m_quad.zw);

        {
            const __m128d r0 = _mm_mul_pd(c0.m_quad.xy, b0);
            const __m128d r1 = _mm_mul_pd(c1.m_quad.xy, b1);
            const __m128d r2 = _mm_mul_pd(c2.m_quad.xy, b2);
            out.m_quad.xy = _mm_add_pd(_mm_add_pd(r0, r1), r2);
        }
        {
            const __m128d r0 = _mm_mul_pd(c0.m_quad.zw, b0);
            const __m128d r1 = _mm_mul_pd(c1.m_quad.zw, b1);
            const __m128d r2 = _mm_mul_pd(c2.m_quad.zw, b2);
            out.m_quad.zw = _mm_add_pd(_mm_add_pd(r0, r1), r2);
        }
    }
}
}   // namespace f4m_141ab3470

// @f4 0x141ab36d0
// _constructSchurMatrixUnchecked   hkmatrix3d.cpp:285
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ab36e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141ab36e0
extern const __m128d hkMath_hkSse_doubleOne;

struct Schur_141ab36e0
{
    hkDouble64 m_c;
    hkDouble64 m_s;
    int m_p;
    int m_q;
};

__forceinline hkDouble64 invSqrt_141ab36e0(hkDouble64 r)
{
    const __m128d s = _mm_sqrt_sd(_mm_setzero_pd(), _mm_load_sd(&r));
    return _mm_cvtsd_f64(_mm_div_sd(hkMath_hkSse_doubleOne, s));
}

void constructSchurMatrixUnchecked(const hkMatrix3d& M, int p, int q, Schur_141ab36e0* S)
{
    S->m_p = p;
    S->m_q = q;

    const hkDouble64 a = M(p, q);
    const hkDouble64 t = (M(q, q) - M(p, p)) / (a * 2.0);
    const hkDouble64 h = hkMath::sqrt(t * t + 1.0);
    const hkDouble64 tau = (t >= 0.0) ? (1.0 / (h + t)) : (1.0 / (t - h));
    const hkDouble64 c = invSqrt_141ab36e0(tau * tau + 1.0);
    S->m_c = c;
    S->m_s = c * tau;
}
}   // namespace f4m_141ab36e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ab37f0
// _frobeniusNormSqr   hkmatrix3d.cpp:298
namespace f4m_141ab3800 {
// src: PC_PDB_2019 0x141ab3800
class hkSimdDouble64
{
public:
    hkSimdDouble64() {}
    hkSimdDouble64(__m128d v) : m_real(v) {}
    hkSimdDouble64 operator+(const hkSimdDouble64& r) const { return hkSimdDouble64(_mm_add_pd(m_real, r.m_real)); }
    __m128d m_real;
};

class hkSimdDouble64;
class hkVector4d
{
public:
    __m128d xy;
    __m128d zw;
    hkSimdDouble64 lengthSquared3() const
    {
        __m128d xy2 = _mm_mul_pd(xy, xy);
        __m128d zw2 = _mm_mul_pd(zw, zw);
        __m128d s = _mm_add_pd(_mm_unpacklo_pd(xy2, xy2), _mm_unpackhi_pd(xy2, xy2));
        return hkSimdDouble64(_mm_add_pd(s, _mm_unpacklo_pd(zw2, zw2)));
    }
};

class hkMatrix3d
{
public:
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

hkSimdDouble64 frobeniusNormSqr_f(const hkMatrix3d& m)
{
    return m.m_col0.lengthSquared3() + m.m_col1.lengthSquared3() + m.m_col2.lengthSquared3();
}
}   // namespace f4m_141ab3800

// @f4 0x141ab3de0
// hkMatrix3UtilImpl<double>::_computeMulInverse   hkmatrix3util.inl:414
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ab3df0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141ab3df0
void hkMatrix3UtilImpl_computeMulInverse(const hkMatrix3d& mtxA, const hkRotationd& mtxB, hkMatrix3d& mtxOut)
{
    hkMatrix3d invB;
    invB._setTranspose(mtxB);

    hkMatrix3d ret;
    for (int i = 2; i >= 0; --i)
    {
        ret.getColumn(i)._setRotatedDir(mtxA, invB.getColumn(i));
    }

    mtxOut = ret;
}
}   // namespace f4m_141ab3df0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ab3f80
// hkMatrix3UtilImpl<double>::_computeTransposeMul   hkmatrix3util.inl:220
namespace f4m_141ab3f90 {
template<class T> class hkMatrix3UtilImpl {
public:
    typedef typename hkRealTypes<T>::Matrix3 Matrix;
    static void _computeTransposeMul(const Matrix&, const Matrix&, Matrix&);
};

// src: PC_PDB_2019 0x141ab3f90
template<> void hkMatrix3UtilImpl<double>::_computeTransposeMul(const hkMatrix3d& a, const hkMatrix3d& b, hkMatrix3d& aTb) {
    hkVector4d c0, c1, c2;
    hkVector4dUtil::dot3_3vs3(a.getColumn<0>(), b.getColumn<0>(), a.getColumn<1>(), b.getColumn<0>(), a.getColumn<2>(), b.getColumn<0>(), c0);
    hkVector4dUtil::dot3_3vs3(a.getColumn<0>(), b.getColumn<1>(), a.getColumn<1>(), b.getColumn<1>(), a.getColumn<2>(), b.getColumn<1>(), c1);
    hkVector4dUtil::dot3_3vs3(a.getColumn<0>(), b.getColumn<2>(), a.getColumn<1>(), b.getColumn<2>(), a.getColumn<2>(), b.getColumn<2>(), c2);
    aTb.setCols(c0,c1,c2);
}
}   // namespace f4m_141ab3f90

// @f4 0x141ab4190
// hkVector4d::_setRotatedDir   hkssevector4_d.inl:608
namespace f4m_141ab41a0 {
void (hkVector4d::*force_emit)(const hkMatrix3d&, hkVector4dParameter) = &hkVector4d::_setRotatedDir;
}   // namespace f4m_141ab41a0

// @f4 0x141ab4220
// hkMatrix3d::_setTranspose   hkmatrix3d.inl:155
namespace f4m_141ab4230 {
// src: PC_PDB_2019 0x141ab4230

static auto s_fn = &hkMatrix3d::_setTranspose;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_141ab4230

// @f4 0x141ab4290
// hkVector4UtilImpl<double>::dot3_3vs3   hkvector4util.inl:1097
namespace f4m_141ab42a0 {
// src: PC_PDB_2019 0x141ab42a0

static auto s_fn = &hkVector4UtilImpl<double>::dot3_3vs3;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_141ab42a0

// @f4 0x141ab4360
// hkMatrix3d::getRows   hkmatrix3d.inl:103
namespace f4m_141ab4370 {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class __declspec(align(32)) hkVector4d
{
public:
    hkQuadDouble64 m_quad;
};

class hkMatrix3d
{
public:
    void getRows(hkVector4d& r0, hkVector4d& r1, hkVector4d& r2) const;

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

// The rows are the transposed columns; their w components are zero.
// src: PC_PDB_2019 0x141ab4370
void hkMatrix3d::getRows(hkVector4d& r0, hkVector4d& r1, hkVector4d& r2) const
{
    hkVector4d c0 = m_col0;
    hkVector4d c1 = m_col1;
    hkVector4d c2 = m_col2;
    const __m128d zero = _mm_setzero_pd();
    hkVector4d t0;
    hkVector4d t1;
    hkVector4d t2;
    t1.m_quad.xy = _mm_unpackhi_pd(c0.m_quad.xy, c1.m_quad.xy);
    t0.m_quad.xy = _mm_unpacklo_pd(c0.m_quad.xy, c1.m_quad.xy);
    t2.m_quad.xy = _mm_unpacklo_pd(c0.m_quad.zw, c1.m_quad.zw);
    t0.m_quad.zw = _mm_unpacklo_pd(c2.m_quad.xy, zero);
    t1.m_quad.zw = _mm_unpackhi_pd(c2.m_quad.xy, zero);
    t2.m_quad.zw = _mm_unpacklo_pd(c2.m_quad.zw, zero);
    r0 = t0;
    r1 = t1;
    r2 = t2;
}
}   // namespace f4m_141ab4370

// @f4 0x141ab43f0
// hkVector4UtilImpl<double>::rotateInversePoints   hkvector4util.inl:960
namespace f4m_141ab4400 {
// src: PC_PDB_2019 0x141ab4400

static auto s_fn = &hkVector4UtilImpl<double>::rotateInversePoints;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_141ab4400

// @f4 0x141ab4510
// hkVector4UtilImpl<double>::rotatePoints   hkvector4util.inl:869
namespace f4m_141ab4520 {
struct __declspec(align(32)) hkVector4d {
    __m128d xy;
    __m128d zw;
};

struct hkMatrix3d {
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

template <typename T>
struct hkVector4UtilImpl {
    static void rotatePoints(const hkMatrix3d& matrix, const hkVector4d* vectorsIn, int numVectors, hkVector4d* vectorsOut);
};

// src: PC_PDB_2019 0x141ab4520
template <>
void hkVector4UtilImpl<double>::rotatePoints(const hkMatrix3d& matrix, const hkVector4d* vectorsIn, int numVectors, hkVector4d* vectorsOut) {
    hkVector4d c0 = matrix.m_col0;
    hkVector4d c1 = matrix.m_col1;
    hkVector4d c2 = matrix.m_col2;
    int i = numVectors - 1;
    do {
        const hkVector4d& v = vectorsIn[i];
        __m128d vx = _mm_unpacklo_pd(v.xy, v.xy);
        __m128d vy = _mm_unpackhi_pd(v.xy, v.xy);
        __m128d vz = _mm_unpacklo_pd(v.zw, v.zw);
        vectorsOut[i].xy = _mm_add_pd(_mm_add_pd(_mm_mul_pd(c1.xy, vy), _mm_mul_pd(c0.xy, vx)), _mm_mul_pd(c2.xy, vz));
        vectorsOut[i].zw = _mm_add_pd(_mm_add_pd(_mm_mul_pd(c1.zw, vy), _mm_mul_pd(c0.zw, vx)), _mm_mul_pd(c2.zw, vz));
    } while (--i >= 0);
}
}   // namespace f4m_141ab4520

// @f4 0x141ab46c0
// hkMatrix3d::setInverseSymmetric   hkmatrix3d.inl:262
namespace f4m_141ab46d0 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkMatrix3d::*force_emit)(const hkMatrix3d&) = &hkMatrix3d::setInverseSymmetric;
}   // namespace f4m_141ab46d0
