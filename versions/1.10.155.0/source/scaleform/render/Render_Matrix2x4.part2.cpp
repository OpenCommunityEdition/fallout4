#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1421ad5f0
// Scaleform::SIMD::SSE::InstructionSet::Constant<0,0,0,4294967295>   sf_simd_sse.h:109
namespace f4m_1421ad600 {
extern __declspec(align(16)) __m128 DAT_14386c760;

__m128 SSE_InstructionSet_Constant()
{
	return DAT_14386c760;
}
}   // namespace f4m_1421ad600

// @f4 0x1421ad600
// Scaleform::SIMD::SSE::InstructionSet::Constant<4294967295,4294967295,0,4294967295>   sf_simd_sse.h:109
namespace f4m_1421ad610 {
extern __declspec(align(16)) __m128 DAT_14386c770;

__m128 SSE_InstructionSet_Constant_2()
{
	return DAT_14386c770;
}
}   // namespace f4m_1421ad610

// @f4 0x1421ad610
// Scaleform::SIMD::SSE::InstructionSet::Shuffle<1,1,1,1>   sf_simd_sse.h:141
namespace f4m_1421ad620 {
// Takes lane 1 of a twice and lane 1 of b twice: { a.y, a.y, b.y, b.y }.
__m128 SSE_InstructionSet_Shuffle(__m128 a, __m128 b)
{
    return _mm_shuffle_ps(a, b, _MM_SHUFFLE(1, 1, 1, 1));
}
}   // namespace f4m_1421ad620

// @f4 0x1421ad620
// Scaleform::SIMD::SSE::InstructionSet::Shuffle<1,0,3,2>   sf_simd_sse.h:141
namespace f4m_1421ad630 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 SSE_InstructionSet_Shuffle_2(__m128 r0, __m128 r1);
};

// src: PC_PDB_2019 0x1421ad630 (template instance InstructionSet::Shuffle<1,0,3,2>)
// Swaps neighbouring lanes: { r0[1], r0[0], r1[3], r1[2] }.
__m128 InstructionSet::SSE_InstructionSet_Shuffle_2(__m128 r0, __m128 r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(2, 3, 0, 1));
}

} } }
}   // namespace f4m_1421ad630

// @f4 0x1421ad630
// Scaleform::SIMD::SSE::InstructionSet::Shuffle<3,3,3,3>   sf_simd_sse.h:141
namespace f4m_1421ad640 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 SSE_InstructionSet_Shuffle_3(__m128 r0, __m128 r1);
};

// Likely the template instance InstructionSet::Shuffle<3,3,3,3> (its neighbours are Shuffle instances).
// Takes the last lane of each: { r0[3], r0[3], r1[3], r1[3] }.
__m128 InstructionSet::SSE_InstructionSet_Shuffle_3(__m128 r0, __m128 r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(3, 3, 3, 3));
}

} } }
}   // namespace f4m_1421ad640

// @f4 0x1421ad640
// Scaleform::SIMD::SSE::InstructionSet::Shuffle<0,2,0,2>   sf_simd_sse.h:141
namespace f4m_1421ad650 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 SSE_InstructionSet_Shuffle_4(__m128 r0, __m128 r1);
};

// Likely the template instance InstructionSet::Shuffle<0,2,0,2> (its neighbours are Shuffle instances).
// Takes the even lanes of each: { r0[0], r0[2], r1[0], r1[2] }.
__m128 InstructionSet::SSE_InstructionSet_Shuffle_4(__m128 r0, __m128 r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(2, 0, 2, 0));
}

} } }
}   // namespace f4m_1421ad650

// @f4 0x1421ad650
// Scaleform::SIMD::SSE::InstructionSet::Shuffle<0,0,0,0>   sf_simd_sse.h:141
namespace f4m_1421ad660 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 SSE_InstructionSet_Shuffle_5(__m128 r0, __m128 r1);
};

// Likely the template instance InstructionSet::Shuffle<0,0,0,0> (its neighbours are Shuffle instances).
// Takes the first lane of each: { r0[0], r0[0], r1[0], r1[0] }.
__m128 InstructionSet::SSE_InstructionSet_Shuffle_5(__m128 r0, __m128 r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(0, 0, 0, 0));
}

} } }
}   // namespace f4m_1421ad660

// @f4 0x1421ad660
// Scaleform::SIMD::SSE::InstructionSet::Add   sf_simd_sse.h:179
namespace f4m_1421ad670 {
// src: PC_PDB_2019 0x1421ad670
__m128 SSE_InstructionSet_Add(const __m128 *r0, const __m128 *r1)
{
    return _mm_add_ps(*r0, *r1);
}
}   // namespace f4m_1421ad670

// @f4 0x1421ad670
// Scaleform::SIMD::SSE::InstructionSet::And   sf_simd_sse.h:209
namespace f4m_1421ad680 {
// SSE instruction-set helpers: the renderer picks this set at start-up.
namespace Scaleform
{
namespace SIMD
{
namespace SSE
{
class InstructionSet
{
public:
    static __m128 And(const __m128& r0, const __m128& r1);
};
}
}
}

// src: PC_PDB_2019 0x1421ad680
__m128 Scaleform::SIMD::SSE::InstructionSet::And(const __m128& r0, const __m128& r1)
{
    return _mm_and_ps(r0, r1);
}
}   // namespace f4m_1421ad680

// @f4 0x1421ad680
// Scaleform::Render::Matrix2x4<float>::Append   render_matrix2x4.cpp:500
namespace f4m_1421ad690 {
// Lane masks: keeps only the translation lane / clears the unused third lane.
extern const __m128 DAT_14386c760;
extern const __m128 DAT_14386c770;

namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4& Append(const Matrix2x4& m);

    __declspec(align(16)) T M[2][4];
};

// Applies m after this matrix (this = m * this), on SSE rows.
// src: PC_PDB_2019 0x1421ad690
template<>
Matrix2x4<float>& Matrix2x4<float>::Append(const Matrix2x4<float>& m)
{
    const __m128 transMask = DAT_14386c760;
    const __m128 rowMask = DAT_14386c770;
    __m128 m0 = _mm_load_ps(m.M[0]);
    __m128 m1 = _mm_load_ps(m.M[1]);
    __m128 r0 = _mm_load_ps(M[0]);
    __m128 r1 = _mm_load_ps(M[1]);

    __m128 x0 = _mm_shuffle_ps(m0, m0, 0x00);
    __m128 y0 = _mm_shuffle_ps(m0, m0, 0x55);
    __m128 t0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(x0, r0), _mm_mul_ps(y0, r1)), _mm_and_ps(m0, transMask));
    _mm_store_ps(M[0], _mm_and_ps(t0, rowMask));

    __m128 x1 = _mm_shuffle_ps(m1, m1, 0x00);
    __m128 y1 = _mm_shuffle_ps(m1, m1, 0x55);
    __m128 t1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(x1, r0), _mm_mul_ps(y1, r1)), _mm_and_ps(m1, transMask));
    _mm_store_ps(M[1], _mm_and_ps(t1, rowMask));
    return *this;
}

}
}
}   // namespace f4m_1421ad690

// @f4 0x1421ad700
// Scaleform::Render::Matrix2x4<float>::EncloseTransform   render_matrix2x4.cpp:397
namespace f4m_1421ad710 {
namespace Scaleform { namespace Render
{
    template<typename T>
    class RectData
    {
    public:
        T x1, y1, x2, y2;
    };

    template<typename T>
    class Rect : public RectData<T>
    {
    };

    template<typename T>
    class Matrix2x4Data
    {
    public:
        T M[2][4];
    };

    template<typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    };

    // Transforms the four corners of r and stores their bounding box in pr.
    // src: PC_PDB_2019 0x1421ad710
    template<>
    void Matrix2x4<float>::EncloseTransform(Rect<float>* pr, const Rect<float>& r) const
    {
        __m128 rect = _mm_load_ps(&r.x1);
        __m128 m0 = _mm_load_ps(M[0]);
        __m128 m1 = _mm_load_ps(M[1]);
        __m128 trans = _mm_shuffle_ps(m0, m1, _MM_SHUFFLE(3, 3, 3, 3));
        __m128 scale = _mm_unpacklo_ps(m0, m1);
        __m128 p1 = _mm_mul_ps(_mm_unpacklo_ps(rect, rect), scale);
        __m128 p2 = _mm_mul_ps(_mm_unpackhi_ps(rect, rect), scale);
        trans = _mm_shuffle_ps(trans, trans, _MM_SHUFFLE(2, 0, 2, 0));
        __m128 lo = _mm_unpacklo_ps(p1, p2);
        __m128 hi = _mm_unpackhi_ps(p1, p2);
        __m128 corners02 = _mm_add_ps(hi, lo);
        __m128 corners13 = _mm_add_ps(_mm_shuffle_ps(lo, lo, _MM_SHUFFLE(2, 3, 0, 1)), hi);

        __m128 mn = _mm_min_ps(corners02, corners13);
        __m128 mx = _mm_max_ps(corners02, corners13);
        mn = _mm_min_ps(mn, _mm_shuffle_ps(mn, mn, _MM_SHUFFLE(2, 3, 0, 1)));
        mx = _mm_max_ps(mx, _mm_shuffle_ps(mx, mx, _MM_SHUFFLE(2, 3, 0, 1)));

        _mm_store_ps(&pr->x1, _mm_add_ps(_mm_shuffle_ps(mn, mx, _MM_SHUFFLE(2, 0, 2, 0)), trans));
    }
} }
}   // namespace f4m_1421ad710

// @f4 0x1421ad770
// Scaleform::SIMD::SSE::InstructionSet::LoadAligned   sf_simd_sse.h:84
namespace f4m_1421ad780 {
namespace Scaleform {
namespace SIMD {
namespace SSE {

class InstructionSet {
public:
    // src: PC_PDB_2019 0x1421ad780
    static __m128 LoadAligned(float const* p);
};

__m128 InstructionSet::LoadAligned(float const* p)
{
    return _mm_load_ps(p);
}

} // namespace SSE
} // namespace SIMD
} // namespace Scaleform
}   // namespace f4m_1421ad780

// @f4 0x1421ad780
// Scaleform::SIMD::SSE::InstructionSet::Max   sf_simd_sse.h:203
namespace f4m_1421ad790 {
// src: PC_PDB_2019 0x1421ad790
__m128 SSE_InstructionSet_Max(const __m128* a, const __m128* b)
{
    return _mm_max_ps(_mm_load_ps(reinterpret_cast<const float*>(a)),
                      _mm_load_ps(reinterpret_cast<const float*>(b)));
}
}   // namespace f4m_1421ad790

// @f4 0x1421ad790
// Scaleform::SIMD::SSE::InstructionSet::Min   sf_simd_sse.h:197
namespace f4m_1421ad7a0 {
namespace Scaleform { namespace SIMD { namespace SSE {

struct InstructionSet
{
    static __m128 Min(__m128 r0, __m128 r1);
};

} } }

// src: PC_PDB_2019 0x1421ad7a0
__m128 Scaleform::SIMD::SSE::InstructionSet::Min(__m128 r0, __m128 r1)
{
    return _mm_min_ps(r0, r1);
}
}   // namespace f4m_1421ad7a0

// @f4 0x1421ad7a0
// Scaleform::SIMD::SSE::InstructionSet::Multiply   sf_simd_sse.h:159
namespace f4m_1421ad7b0 {
// Multiplies two four-component vectors held in memory.
__m128 SSE_InstructionSet_Multiply(const __m128* a, const __m128* b)
{
    return _mm_mul_ps(*a, *b);
}
}   // namespace f4m_1421ad7b0

// @f4 0x1421ad7b0
// Scaleform::SIMD::SSE::InstructionSet::MultiplyAdd   sf_simd_sse.h:191
namespace f4m_1421ad7c0 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 MultiplyAdd(__m128 r0, __m128 r1, __m128 r2);
};

} } }

// src: PC_PDB_2019 0x1421ad7c0
__m128 Scaleform::SIMD::SSE::InstructionSet::MultiplyAdd(__m128 r0, __m128 r1, __m128 r2)
{
    return _mm_add_ps(_mm_mul_ps(r0, r1), r2);
}
}   // namespace f4m_1421ad7c0

// @f4 0x1421ad7c0
// Scaleform::Render::Matrix2x4<float>::SetToAppend   render_matrix2x4.cpp:459
namespace f4m_1421ad7d0 {
// Lane masks: keeps only the translation lane / clears the unused third lane.
extern const __m128 DAT_14386c760;
extern const __m128 DAT_14386c770;

namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    void SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1, const Matrix2x4& m2);

    __declspec(align(16)) T M[2][4];
};

// Sets this matrix to m0 followed by m1 and then m2 (this = m2 * m1 * m0), on SSE rows.
// src: PC_PDB_2019 0x1421ad7d0
template<>
void Matrix2x4<float>::SetToAppend(const Matrix2x4<float>& m0, const Matrix2x4<float>& m1, const Matrix2x4<float>& m2)
{
    const __m128 transMask = DAT_14386c760;
    const __m128 rowMask = DAT_14386c770;
    __m128 a0 = _mm_load_ps(m0.M[0]);
    __m128 a1 = _mm_load_ps(m0.M[1]);
    __m128 b0 = _mm_load_ps(m1.M[0]);
    __m128 b1 = _mm_load_ps(m1.M[1]);
    __m128 c0 = _mm_load_ps(m2.M[0]);
    __m128 c1 = _mm_load_ps(m2.M[1]);

    // m2 * m1
    __m128 t0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(c0, c0, 0x00), b0), _mm_mul_ps(_mm_shuffle_ps(c0, c0, 0x55), b1)), _mm_and_ps(c0, transMask));
    __m128 t1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(c1, c1, 0x00), b0), _mm_mul_ps(_mm_shuffle_ps(c1, c1, 0x55), b1)), _mm_and_ps(c1, transMask));

    // ... * m0
    __m128 r0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(t0, t0, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(t0, t0, 0x55), a1)), _mm_and_ps(t0, transMask));
    _mm_store_ps(M[0], _mm_and_ps(r0, rowMask));
    __m128 r1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(t1, t1, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(t1, t1, 0x55), a1)), _mm_and_ps(t1, transMask));
    _mm_store_ps(M[1], _mm_and_ps(r1, rowMask));
}

}
}
}   // namespace f4m_1421ad7d0

// @f4 0x1421ad8b0
// Scaleform::Render::Matrix2x4<float>::SetToAppend   render_matrix2x4.cpp:435
namespace f4m_1421ad8c0 {
// Lane masks: keeps only the translation lane / clears the unused third lane.
extern const __m128 DAT_14386c760;
extern const __m128 DAT_14386c770;

namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    void SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1);

    __declspec(align(16)) T M[2][4];
};

// Sets this matrix to m0 followed by m1 (this = m1 * m0), on SSE rows.
// src: PC_PDB_2019 0x1421ad8c0
template<>
void Matrix2x4<float>::SetToAppend(const Matrix2x4<float>& m0, const Matrix2x4<float>& m1)
{
    const __m128 transMask = DAT_14386c760;
    const __m128 rowMask = DAT_14386c770;
    __m128 b0 = _mm_load_ps(m1.M[0]);
    __m128 b1 = _mm_load_ps(m1.M[1]);
    __m128 a0 = _mm_load_ps(m0.M[0]);
    __m128 a1 = _mm_load_ps(m0.M[1]);

    __m128 r0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), a1)), _mm_and_ps(b0, transMask));
    _mm_store_ps(M[0], _mm_and_ps(r0, rowMask));
    __m128 r1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), a1)), _mm_and_ps(b1, transMask));
    _mm_store_ps(M[1], _mm_and_ps(r1, rowMask));
}

}
}
}   // namespace f4m_1421ad8c0
