#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x14169c430
// hkMatrix3f::isApproximatelyEqual   hkmatrix3f.cpp:134
namespace f4m_14169c440 {
struct Matrix3
{
    __m128 columns[3];

    bool hkMatrix3f_isApproximatelyEqual(const Matrix3& other, float tolerance) const;
};

static inline bool ColumnMatches(__m128 left, __m128 right, __m128 tolerance)
{
    const __m128 difference = _mm_sub_ps(left, right);
    const __m128i bits = _mm_castps_si128(difference);
    const __m128 magnitude = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1));
    return (_mm_movemask_ps(_mm_cmple_ps(magnitude, tolerance)) & 7) == 7;
}

bool Matrix3::hkMatrix3f_isApproximatelyEqual(const Matrix3& other, float tolerance) const
{
    const __m128 scalar = _mm_load_ss(&tolerance);
    const __m128 threshold = _mm_shuffle_ps(scalar, scalar, _MM_SHUFFLE(0, 0, 0, 0));
    if (ColumnMatches(columns[0], other.columns[0], threshold)
        && ColumnMatches(columns[1], other.columns[1], threshold)
        && ColumnMatches(columns[2], other.columns[2], threshold))
        return true;
    return false;
}
}   // namespace f4m_14169c440

// @f4 0x14169c4b0
// hkMatrix3f::isApproximatelyEqualSimd   hkmatrix3f.cpp:145
namespace f4m_14169c4c0 {
extern "C" uint8_t hkMatrix3f_isApproximatelyEqualSimd(const void* a, const void* b, const void* c)
{
    const __m128* pa = static_cast<const __m128*>(a);
    const __m128* pb = static_cast<const __m128*>(b);
    const __m128* pc = static_cast<const __m128*>(c);
    __m128i d0 = _mm_castps_si128(_mm_sub_ps(pb[1], pa[1]));
    __m128i d1 = _mm_castps_si128(_mm_sub_ps(pb[0], pa[0]));
    d0 = _mm_srli_epi32(_mm_slli_epi32(d0, 1), 1);
    d1 = _mm_srli_epi32(_mm_slli_epi32(d1, 1), 1);
    __m128 m = _mm_max_ps(_mm_castsi128_ps(d1), _mm_castsi128_ps(d0));
    __m128i d2 = _mm_castps_si128(_mm_sub_ps(pb[2], pa[2]));
    d2 = _mm_srli_epi32(_mm_slli_epi32(d2, 1), 1);
    m = _mm_max_ps(m, _mm_castsi128_ps(d2));
    __m128 cmp = _mm_cmple_ps(m, pc[0]);
    int mask = _mm_movemask_ps(cmp) & 7;
    return mask == 7;
}
}   // namespace f4m_14169c4c0

// @f4 0x14169c510
// hkMatrix3f::isSymmetric   hkmatrix3f.cpp:159
namespace f4m_14169c520 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkMatrix3f
{
public:
    bool isApproximatelyEqual(const hkMatrix3f& other, float epsilon) const;
    bool isSymmetric(float epsilon) const;
    void transpose()
    {
        __m128 low = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        __m128 high = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        __m128 col0 = _mm_movelh_ps(low, m_col2.m_quad);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(col0, low), m_col2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        m_col2.m_quad = _mm_shuffle_ps(high, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        m_col0.m_quad = col0;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

// src: PC_PDB_2019 0x14169c520
bool hkMatrix3f::isSymmetric(float epsilon) const
{
    // Build the transpose and compare it with this matrix.
    hkMatrix3f transposed = *this;
    transposed.transpose();
    return isApproximatelyEqual(transposed, epsilon);
}
}   // namespace f4m_14169c520

// @f4 0x14169c9e0
// hkMatrix3f::transpose   hkmatrix3f.cpp:37
namespace f4m_14169c9f0 {
struct Matrix { __m128 a,b,c; void hkMatrix3f_transpose(); };
void Matrix::hkMatrix3f_transpose() { __m128 tmp=_mm_unpacklo_ps(a,b); __m128 last=_mm_shuffle_ps(_mm_unpackhi_ps(a,b),c,0xe4); a=_mm_movelh_ps(tmp,c); tmp=_mm_movehl_ps(a,tmp); b=_mm_shuffle_ps(tmp,c,0xd4); c=last; }
}   // namespace f4m_14169c9f0

// @f4 0x14169ca20
// hkMatrix3f::setTranspose   hkmatrix3f.cpp:56
namespace f4m_14169ca30 {
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3f.h and hkMatrix3f.inl,
// Common/Base/Math/Vector/hkVector4f.h and hkVector4f.inl, Common/Base/Math/Vector/Sse/hkSseVector4.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

class hkVector4f;
typedef const hkVector4f& hkVector4fParameter;

class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(hkVector4fParameter v) { m_quad = v.m_quad; }

    hkQuadFloat32 m_quad;
};

class hkMatrix3f
{
public:
    template <int I>
    const hkVector4f& getColumn() const;

    // src: PC_PDB_2019 0x14169ca30
    void setTranspose(const hkMatrix3f& s);
    void _setTranspose(const hkMatrix3f& s);

protected:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

template <int N>
inline const hkVector4f& hkMatrix3f::getColumn() const
{
    return (&m_col0)[N];
}

inline void hkMatrix3f::_setTranspose(const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c2.m_quad = ctmp;
    m_col0 = c0;
    m_col1 = c1;
    m_col2 = c2;
}

// src: PC_PDB_2019 0x14169ca30 (function name)
void hkMatrix3f::setTranspose(const hkMatrix3f& s)
{
    _setTranspose(s);
}
}   // namespace f4m_14169ca30

// @f4 0x14169ca60
// hkMatrix3f::setMul   hkmatrix3f.cpp:62
namespace f4m_14169ca70 {
struct Vector {
 __m128 packed;
 Vector() {}
 Vector(const Vector& other):packed(other.packed) {}
 template<int lane> void splat(const Vector& v) { packed=_mm_shuffle_ps(v.packed,v.packed,lane); }
 void multiply(const Vector& a,const Vector& b) { packed=_mm_mul_ps(a.packed,b.packed); }
 void addProduct(const Vector& a,const Vector& b) { packed=_mm_add_ps(packed,_mm_mul_ps(a.packed,b.packed)); }
 void operator=(const Vector& other) { packed=other.packed; }
};
struct Matrix {
 Vector columns[3];
 void hkMatrix3f_setMul(const Matrix& left, const Matrix& right);
};
// Computes three column combinations, preserving the left input for aliasing.
void Matrix::hkMatrix3f_setMul(const Matrix& left, const Matrix& right) {
 Matrix saved=left;
 for(int i=2;i>=0;--i) {
  const Vector& v=right.columns[i];
  Vector x,y,z,result;
  x.splat<0>(v); y.splat<85>(v); z.splat<170>(v);
  result.multiply(x,saved.columns[0]);
  result.addProduct(y,saved.columns[1]);
  result.addProduct(z,saved.columns[2]);
  columns[i]=result;
 }
}
}   // namespace f4m_14169ca70

// @f4 0x14169cb70
// hkMatrix3f::setMulInverseMul   hkmatrix3f.cpp:80
namespace f4m_14169cb80 {
struct SimdMatrix3
{
    __m128 columns[3];
    void hkMatrix3f_setMulInverseMul(const SimdMatrix3& left, const SimdMatrix3& right);
};

void SimdMatrix3::hkMatrix3f_setMulInverseMul(const SimdMatrix3& left, const SimdMatrix3& right)
{
    const __m128 third = left.columns[2];
    const __m128 low = _mm_unpacklo_ps(left.columns[0], left.columns[1]);
    const __m128 high = _mm_unpackhi_ps(left.columns[0], left.columns[1]);
    const __m128 row2 = _mm_shuffle_ps(high, third, 0xe4);
    const __m128 row0 = _mm_movelh_ps(low, third);
    const __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, low), third, 0xd4);
    for (int i = 0; i < 3; ++i)
    {
        const __m128 column = right.columns[i];
        const __m128 x = _mm_mul_ps(row0, _mm_shuffle_ps(column, column, 0x00));
        const __m128 y = _mm_mul_ps(row1, _mm_shuffle_ps(column, column, 0x55));
        const __m128 z = _mm_mul_ps(row2, _mm_shuffle_ps(column, column, 0xaa));
        columns[i] = _mm_add_ps(_mm_add_ps(x, y), z);
    }
}
}   // namespace f4m_14169cb80

// @f4 0x14169cbe0
// hkMatrix3f::setMul   hkmatrix3f.cpp:119
namespace f4m_14169cbf0 {
// src: reasoned; three SSE columns
struct Matrix_14169cbf0 {
    __m128 c0;  // 00
    __m128 c1;  // 10
    __m128 c2;  // 20
};

// src: reasoned; scales each column of the matrix by the vector into the result. Name unknown.
void hkMatrix3f_setMul_2(Matrix_14169cbf0* result, const __m128* scale, const Matrix_14169cbf0* m)
{
    result->c0 = _mm_mul_ps(*scale, m->c0);
    result->c1 = _mm_mul_ps(m->c1, *scale);
    result->c2 = _mm_mul_ps(m->c2, *scale);
}
}   // namespace f4m_14169cbf0

// @f4 0x14169cd50
// hkMatrix3f::addMul   hkmatrix3f.cpp:129
namespace f4m_14169cd60 {
struct PackedVector314169cd60 {
    __m128 x;
    __m128 y;
    __m128 z;
};

// src: reasoned name from accumulating three packed components after scaling them lane by lane.
void AccumulateScaledPackedVector3_14169cd60(PackedVector314169cd60* sum, const __m128* scale, const PackedVector314169cd60* increment)
{
    sum->x = _mm_add_ps(_mm_mul_ps(*scale, increment->x), sum->x);
    sum->y = _mm_add_ps(_mm_mul_ps(*scale, increment->y), sum->y);
    sum->z = _mm_add_ps(_mm_mul_ps(*scale, increment->z), sum->z);
}
}   // namespace f4m_14169cd60

// @f4 0x14169cd90
// hkMatrix3f::changeBasis   hkmatrix3f.cpp:68
namespace f4m_14169cda0 {
extern "C" void hkMatrix3f_setMulInverse(void* self, void* a, void* b);
extern "C" void hkMatrix3f_setMul(void* self, void* a, void* b);

extern "C" void hkMatrix3f_changeBasis(void* self, void* a)
{
    uint8_t buf[0x30];
    hkMatrix3f_setMulInverse(buf, self, a);
    hkMatrix3f_setMul(self, a, buf);
}
}   // namespace f4m_14169cda0

// @f4 0x14169cde0
// hkMatrix3f::add   hkmatrix3f.cpp:217
namespace f4m_14169cdf0 {
struct Matrix { __m128 a,b,c; void hkMatrix3f_add(const Matrix& other); };
void Matrix::hkMatrix3f_add(const Matrix& other) { a=_mm_add_ps(a,other.a);b=_mm_add_ps(b,other.b);c=_mm_add_ps(c,other.c); }
}   // namespace f4m_14169cdf0

// @f4 0x14169ce10
// hkMatrix3f::sub   hkmatrix3f.cpp:224
namespace f4m_14169ce20 {
struct Vector
{
    __m128 value;
    void subtract(const Vector& other) { value = _mm_sub_ps(value, other.value); }
};
struct Matrix
{
    Vector a,b,c;
    Vector& column(int i) { return (&a)[i]; }
    const Vector& column(int i) const { return (&a)[i]; }
    void hkMatrix3f_sub(const Matrix& other);
};
void Matrix::hkMatrix3f_sub(const Matrix& other)
{
    column(0).subtract(other.column(0));
    column(1).subtract(other.column(1));
    column(2).subtract(other.column(2));
}
}   // namespace f4m_14169ce20

// @f4 0x14169ce40
// hkMatrix3f::mul   hkmatrix3f.cpp:231
namespace f4m_14169ce50 {
extern "C" void hkMatrix3f_setMul(void* out, void* a, void* b);

struct Result_14169ce50 {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

extern "C" void hkMatrix3f_mul(Result_14169ce50* self, void* a, void* b)
{
    Result_14169ce50 tmp;
    hkMatrix3f_setMul(&tmp, self, a);
    self->unk00 = tmp.unk00;
    self->unk10 = tmp.unk10;
    self->unk20 = tmp.unk20;
}
}   // namespace f4m_14169ce50

// @f4 0x14169ce80
// hkMatrix3f::mul   hkmatrix3f.cpp:94
namespace f4m_14169ce90 {
struct Basis_14169ce90
{
    __m128 col[3];

    void hkMatrix3f_mul_2(const __m128& scale);
};

static void ScaleColumn(__m128& column, const __m128& scale)
{
    column = _mm_mul_ps(column, scale);
}

void Basis_14169ce90::hkMatrix3f_mul_2(const __m128& scale)
{
    col[0] = _mm_mul_ps(scale, col[0]);
    ScaleColumn(col[1], scale);
    ScaleColumn(col[2], scale);
}
}   // namespace f4m_14169ce90

// @f4 0x14169ceb0
// hkMatrix3f::isOk   hkmatrix3f.cpp:14
namespace f4m_14169cec0 {
// Three rows of a 3x4 matrix.
struct Matrix_14169cec0
{
    __m128 rows[3];
};

// True when no x, y or z lane of any row is NaN.
inline bool IsValid3_14169cec0(__m128 v)
{
    return (_mm_movemask_ps(_mm_cmpord_ps(v, v)) & 7) == 7;
}

bool hkMatrix3f_isOk(const Matrix_14169cec0* m)
{
    return IsValid3_14169cec0(m->rows[0]) && IsValid3_14169cec0(m->rows[1]) && IsValid3_14169cec0(m->rows[2]);
}
}   // namespace f4m_14169cec0

// @f4 0x14169cf00
// hkMatrix3f::getDeterminant   hkmatrix3f.cpp:239
namespace f4m_14169cf10 {
__m128* hkMatrix3f_getDeterminant(const __m128* input, __m128* output)
{
    __m128* result = output;
    __m128 xmm2 = input[2];
    __m128 xmm4 = input[0];
    __m128 xmm1 = xmm4;
    xmm4 = _mm_unpackhi_ps(xmm4, input[1]);
    xmm1 = _mm_unpacklo_ps(xmm1, input[1]);
    xmm4 = _mm_shuffle_ps(xmm4, xmm2, 0xe4);
    __m128 xmm3 = xmm1;
    xmm3 = _mm_movelh_ps(xmm3, xmm2);
    __m128 xmm0 = xmm3;
    xmm0 = _mm_movehl_ps(xmm0, xmm1);
    xmm0 = _mm_shuffle_ps(xmm0, xmm2, 0xd4);
    xmm2 = xmm4;
    xmm2 = _mm_shuffle_ps(xmm2, xmm4, 0xc9);
    xmm2 = _mm_mul_ps(xmm2, xmm0);
    xmm0 = _mm_shuffle_ps(xmm0, xmm0, 0xc9);
    xmm0 = _mm_mul_ps(xmm0, xmm4);
    xmm2 = _mm_sub_ps(xmm2, xmm0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xc9);
    xmm2 = _mm_mul_ps(xmm2, xmm3);
    xmm1 = xmm2;
    xmm0 = xmm2;
    xmm1 = _mm_shuffle_ps(xmm1, xmm2, 0x55);
    xmm0 = _mm_shuffle_ps(xmm0, xmm2, 0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xaa);
    xmm1 = _mm_add_ps(xmm1, xmm0);
    xmm1 = _mm_add_ps(xmm1, xmm2);
    *result = xmm1;
    return result;
}
}   // namespace f4m_14169cf10

// @f4 0x14169dc30
// hkMatrix3f_setMulMat3Mat3   hkmatrix3f.cpp:42
namespace f4m_14169dc40 {
struct Vector {
 __m128 packed;
 Vector() {}
 Vector(const Vector& other):packed(other.packed) {}
 template<int lane> void splat(const Vector& v) { packed=_mm_shuffle_ps(v.packed,v.packed,lane); }
 void multiply(const Vector& a,const Vector& b) { packed=_mm_mul_ps(a.packed,b.packed); }
 void addProduct(const Vector& a,const Vector& b) { packed=_mm_add_ps(packed,_mm_mul_ps(a.packed,b.packed)); }
 void operator=(const Vector& other) { packed=other.packed; }
};
struct Matrix {
 Vector columns[3];
 void hkMatrix3f_setMulMat3Mat3_f(const Matrix& left, const Matrix& right);
};
// Computes three column combinations, preserving the left input for aliasing.
void Matrix::hkMatrix3f_setMulMat3Mat3_f(const Matrix& left, const Matrix& right) {
 Matrix saved=left;
 for(int i=2;i>=0;--i) {
  const Vector& v=right.columns[i];
  Vector x,y,z,result;
  x.splat<0>(v); y.splat<85>(v); z.splat<170>(v);
  result.multiply(x,saved.columns[0]);
  result.addProduct(y,saved.columns[1]);
  result.addProduct(z,saved.columns[2]);
  columns[i]=result;
 }
}
}   // namespace f4m_14169dc40

// @f4 0x14169dc90
// hkMatrix3f_invertSymmetric   hkmatrix3f.cpp:49
namespace f4m_14169dca0 {
void hkMatrix3f_invertSymmetric_f();

void hkMatrix3f_invertSymmetric_2(void)
{
    hkMatrix3f_invertSymmetric_f();
    return;
}
}   // namespace f4m_14169dca0

// @f4 0x14169dd60
// _constructSchurMatrixUnchecked   hkmatrix3f.cpp:281
namespace f4m_14169dd70 {
extern float DAT_142c48d60;
extern __m128 hkMath_hkSse_floatOne;

struct SchurMatrix
{
    double c;
    uint32_t p;
    uint32_t q;
    double s;
    
};

void constructSchurMatrixUnchecked(const hkMatrix3f& M, int p, int q, SchurMatrix& S)
{
    float one = DAT_142c48d60;
    const float* matrix = (const float*)&M;
    S.q = q;
    S.p = p;
    S.q = q;

    
    float ratio =
        (matrix[(int64_t)q + (int64_t)q * 4] -
         matrix[(int64_t)p + (uint64_t)p * 4]) /
        (*(matrix + (int64_t)p + (int)q * 4) * 2.0f);

    float temp = ratio * ratio + one;
    __m128 rootVector = _mm_sqrt_ss(_mm_load_ss(&temp));
    float root = _mm_cvtss_f32(rootVector);

    float tangent;
    tangent = (ratio >= 0.0f) ? one / (root + ratio) : one / (ratio - root);
    float normTemp = tangent * tangent + one;
    __m128 normRootVector = _mm_sqrt_ss(_mm_load_ss(&normTemp));
    __m128 scaleVector = _mm_div_ss(hkMath_hkSse_floatOne, normRootVector);
    float scale = _mm_cvtss_f32(scaleVector);

    *(float*)((uint8_t*)&S + 0x00) = scale;
    *(float*)((uint8_t*)&S + 0x04) = scale * tangent;
}
}   // namespace f4m_14169dd70

// @f4 0x14169de10
// _frobeniusNormSqr   hkmatrix3f.cpp:294
namespace f4m_14169de20 {
uint64_t frobeniusNormSqr_f(uint64_t arg1, uint64_t arg2)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
    const __m128 value2 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(arg1), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(value1, value1), _mm_mul_ps(value1, value1), 85), _mm_shuffle_ps(_mm_mul_ps(value1, value1), _mm_mul_ps(value1, value1), 0)), _mm_shuffle_ps(_mm_mul_ps(value1, value1), _mm_mul_ps(value1, value1), 170)), _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(value2, value2), _mm_mul_ps(value2, value2), 85), _mm_shuffle_ps(_mm_mul_ps(value2, value2), _mm_mul_ps(value2, value2), 0)), _mm_shuffle_ps(_mm_mul_ps(value2, value2), _mm_mul_ps(value2, value2), 170))), _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(value3, value3), _mm_mul_ps(value3, value3), 85), _mm_shuffle_ps(_mm_mul_ps(value3, value3), _mm_mul_ps(value3, value3), 0)), _mm_shuffle_ps(_mm_mul_ps(value3, value3), _mm_mul_ps(value3, value3), 170))));
    return arg1;
}
}   // namespace f4m_14169de20

// @f4 0x14169de80
// _offDiagNormSqr   hkmatrix3f.cpp:305
namespace f4m_14169de90 {
struct hkSimdFloat32
{
    __m128 m_real;
};

struct hkVector4f
{
    __m128 m_quad;
};

struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

extern __m128 DAT_143828490;

hkSimdFloat32 *offDiagNormSqr(hkSimdFloat32 *result, const hkMatrix3f *M) // src: PDB 1.10.155
{
    __m128 v4 = _mm_shuffle_ps(M->m_col1.m_quad, M->m_col1.m_quad, 0);
    __m128 v2 = M->m_col2.m_quad;
    __m128 v5 = _mm_shuffle_ps(v2, v2, 0);
    __m128 v6 = _mm_shuffle_ps(v2, v2, 0x55);
    v4 = _mm_mul_ps(v4, v4);
    v5 = _mm_mul_ps(v5, v5);
    v6 = _mm_mul_ps(v6, v6);
    v5 = _mm_add_ps(v5, v4);
    v5 = _mm_add_ps(v5, v6);
    v5 = _mm_mul_ps(v5, DAT_143828490);
    result->m_real = v5;
    return result;
}
}   // namespace f4m_14169de90

// @f4 0x14169dec0
// _findLargestOffDiagEntry   hkmatrix3f.cpp:314
namespace f4m_14169ded0 {
// src: PC_PDB_2019 0x14169ded0
// _findLargestOffDiagEntry (Havok/Common/Base/Math/Matrix/hkMatrix3f.cpp): the largest off-diagonal entry of a
// symmetric 3x3 matrix (by magnitude) and its row/column, for the Jacobi eigen solver.

// src: PC_PDB_2019 (hkMatrix3f: three column vectors, element (row, col) at col * 16 + row * 4)
class hkMatrix3f
{
public:
    const float& operator()(int row, int col) const { return m_col[col].m_quad[row]; }

    struct Column
    {
        float m_quad[4];
    };

    Column m_col[3];
};

namespace hkMath
{
    // src: Havok hkMath (absolute value by clearing the sign bit)
    inline float fabs(const float r)
    {
        __m128i bits = _mm_castps_si128(_mm_load_ss(&r));
        bits = _mm_srli_epi32(_mm_slli_epi32(bits, 1), 1);
        return _mm_cvtss_f32(_mm_castsi128_ps(bits));
    }
}

float _findLargestOffDiagEntry(const hkMatrix3f& M, int& p, int& q)
{
    p = 0;
    q = 1;
    float maxOff = hkMath::fabs(M(0, 1));
    float m02 = hkMath::fabs(M(0, 2));
    float m12 = hkMath::fabs(M(1, 2));
    if (m02 > maxOff) {
        p = 0;
        q = 2;
        maxOff = m02;
    }
    if (m12 > maxOff) {
        p = 1;
        q = 2;
        maxOff = m12;
    }
    return maxOff;
}
}   // namespace f4m_14169ded0

// @f4 0x14169df50
// _constructJacobiRotation<0>   hkmatrix3f.cpp:333
namespace f4m_14169df60 {
struct RotationParams
{
    float cosine;
    float sine;
    int32_t indexA;
    int32_t indexB;
};

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern __m128 DAT_142c49190;

void constructJacobiRotation(__m128* result, const RotationParams* params)
{
    result[0] = DAT_143828620;
    result[1] = DAT_143828630;
    result[2] = DAT_143828640;

    result[params->indexA].m128_f32[params->indexA] = params->cosine;
    result[params->indexB].m128_f32[params->indexA] = params->sine;
    result[params->indexA].m128_f32[params->indexB] =
        _mm_cvtss_f32(_mm_xor_ps(_mm_load_ss(&params->sine), DAT_142c49190));
    result[params->indexB].m128_f32[params->indexB] = params->cosine;
}
}   // namespace f4m_14169df60

// @f4 0x14169dfd0
// _constructJacobiRotation<1>   hkmatrix3f.cpp:333
namespace f4m_14169dfe0 {
extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

struct hkMatrix3f_14169dfe0
{
    __m128 col0;
    __m128 col1;
    __m128 col2;
};

struct JacobiRotation_14169dfe0
{
    float c;        // 0x00
    float s;        // 0x04
    int p;          // 0x08
    int q;          // 0x0c
};

// src: PC_PDB_2019 0x14169dfe0
void constructJacobiRotation_2(hkMatrix3f_14169dfe0* J, const JacobiRotation_14169dfe0* S)
{
    J->col0 = DAT_143828620;
    J->col1 = DAT_143828630;
    J->col2 = DAT_143828640;
    float* m = (float*)J;
    m[S->p * 5] = S->c;
    m[S->p + S->q * 4] = -S->s;
    m[S->q + S->p * 4] = S->s;
    m[S->q * 5] = S->c;
}
}   // namespace f4m_14169dfe0

// @f4 0x14169e050
// hkMatrix3f::getElement<1,1>   hkmatrix3f.inl:70
namespace f4m_14169e060 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector_14169e060 {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix_14169e060 {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector_14169e060 hkMatrix3f_getElement() const;
};

// src: reasoned; broadcasts lane 1 of row 1. Name unknown.
Vector_14169e060 Matrix_14169e060::hkMatrix3f_getElement() const
{
    Vector_14169e060 r;
    r.v = _mm_shuffle_ps(row1, row1, 0x55);
    return r;
}
}   // namespace f4m_14169e060

// @f4 0x14169e060
// hkMatrix3f::getElement<1,2>   hkmatrix3f.inl:70
namespace f4m_14169e070 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector_14169e070 {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix_14169e070 {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector_14169e070 hkMatrix3f_getElement_2() const;
};

// src: reasoned; broadcasts lane 1 of row 2. Name unknown.
Vector_14169e070 Matrix_14169e070::hkMatrix3f_getElement_2() const
{
    Vector_14169e070 r;
    r.v = _mm_shuffle_ps(row2, row2, 0x55);
    return r;
}
}   // namespace f4m_14169e070

// @f4 0x14169e070
// hkMatrix3f::getElement<2,2>   hkmatrix3f.inl:70
namespace f4m_14169e080 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector_14169e080 {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix_14169e080 {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector_14169e080 hkMatrix3f_getElement_3() const;
};

// src: reasoned; broadcasts lane 2 of row 2. Name unknown.
Vector_14169e080 Matrix_14169e080::hkMatrix3f_getElement_3() const
{
    Vector_14169e080 r;
    r.v = _mm_shuffle_ps(row2, row2, 0xaa);
    return r;
}
}   // namespace f4m_14169e080

// @f4 0x14169e080
// hkMatrix3f::getElement<0,1>   hkmatrix3f.inl:70
namespace f4m_14169e090 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector_14169e090 {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix_14169e090 {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector_14169e090 hkMatrix3f_getElement_4() const;
};

// src: reasoned; broadcasts lane 0 of row 1. Name unknown.
Vector_14169e090 Matrix_14169e090::hkMatrix3f_getElement_4() const
{
    Vector_14169e090 r;
    r.v = _mm_shuffle_ps(row1, row1, 0);
    return r;
}
}   // namespace f4m_14169e090

// @f4 0x14169e090
// hkMatrix3f::getElement<0,2>   hkmatrix3f.inl:70
namespace f4m_14169e0a0 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector_14169e0a0 {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix_14169e0a0 {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector_14169e0a0 hkMatrix3f_getElement_5() const;
};

// src: reasoned; broadcasts lane 0 of row 2. Name unknown.
Vector_14169e0a0 Matrix_14169e0a0::hkMatrix3f_getElement_5() const
{
    Vector_14169e0a0 r;
    r.v = _mm_shuffle_ps(row2, row2, 0);
    return r;
}
}   // namespace f4m_14169e0a0

// @f4 0x14169e0a0
// hkMatrix3f::getElement<0,0>   hkmatrix3f.inl:70
namespace f4m_14169e0b0 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector_14169e0b0 {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix_14169e0b0 {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector_14169e0b0 hkMatrix3f_getElement_6() const;
};

// src: reasoned; broadcasts lane 0 of row 0. Name unknown.
Vector_14169e0b0 Matrix_14169e0b0::hkMatrix3f_getElement_6() const
{
    Vector_14169e0b0 r;
    r.v = _mm_shuffle_ps(row0, row0, 0);
    return r;
}
}   // namespace f4m_14169e0b0

// @f4 0x14169e0b0
// hkSimdFloat32::operator<=   hkssesimdreal.inl:144
namespace f4m_14169e0c0 {
// src: reasoned - compares the low vector component using the unordered less-or-equal scalar intrinsic.
bool IsLowComponentLessOrEqual(const __m128* left, const __m128* right)
{
    return _mm_ucomile_ss(*left, *right) != 0;
}
}   // namespace f4m_14169e0c0

// @f4 0x14169e0c0
// hkMatrix3f::_addMul   hkmatrix3f.inl:351
namespace f4m_14169e0d0 {
struct PackedVector3 {
    __m128 x;
    __m128 y;
    __m128 z;
};

// src: reasoned name from accumulating three packed components after scaling them lane by lane.
void AccumulateScaledPackedVector3(PackedVector3* sum, const __m128* scale, const PackedVector3* increment)
{
    sum->x = _mm_add_ps(_mm_mul_ps(*scale, increment->x), sum->x);
    sum->y = _mm_add_ps(_mm_mul_ps(*scale, increment->y), sum->y);
    sum->z = _mm_add_ps(_mm_mul_ps(*scale, increment->z), sum->z);
}
}   // namespace f4m_14169e0d0

// @f4 0x14169e0f0
// hkMatrix3UtilImpl<float>::_computeTransposeMul   hkmatrix3util.inl:220
namespace f4m_14169e100 {
// hkMatrix3UtilImpl<float>::_computeTransposeMul(const hkMatrix3f&, const hkMatrix3f&, hkMatrix3f&)
// src: PC_PDB_2019 0x14169e100 (function name)
// src: Havok 2013.2.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.h, hkMatrix3Util.inl (hkMatrix3UtilImpl, _computeTransposeMul)
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.h, hkMatrix3Util.inl (every line used here reads the same)

template <typename FT>
class hkMatrix3UtilImpl
{
public:
    /// Sets aTb = Transpose(a) * b.
    static void __cdecl _computeTransposeMul(const typename hkRealTypes<FT>::Matrix3& a, const typename hkRealTypes<FT>::Matrix3& b, typename hkRealTypes<FT>::Matrix3& aTb);
};

template <>
void hkMatrix3UtilImpl<hkFloat32>::_computeTransposeMul(const hkRealTypes<hkFloat32>::Matrix3& a, const hkRealTypes<hkFloat32>::Matrix3& b, hkRealTypes<hkFloat32>::Matrix3& aTb)
{
    hkRealTypes<hkFloat32>::Vector c0, c1, c2;
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a.getColumn<0>(), b.getColumn<0>(), a.getColumn<1>(), b.getColumn<0>(), a.getColumn<2>(), b.getColumn<0>(), c0);
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a.getColumn<0>(), b.getColumn<1>(), a.getColumn<1>(), b.getColumn<1>(), a.getColumn<2>(), b.getColumn<1>(), c1);
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a.getColumn<0>(), b.getColumn<2>(), a.getColumn<1>(), b.getColumn<2>(), a.getColumn<2>(), b.getColumn<2>(), c2);

    aTb.setCols(c0, c1, c2);
}
}   // namespace f4m_14169e100

// @f4 0x14169e270
// hkMatrix3f::setInverseSymmetric   hkmatrix3f.inl:262
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14169e280 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo
#undef g_vectorfConstants

// src: PC_PDB_2019 0x14169e280
void hkMatrix3f_setInverseSymmetric(hkMatrix3f* matrix, const hkMatrix3f& src)
{
    const hkMatrix3f input(src);
    const hkVector4f& col0 = input.getColumn<0>();
    const hkVector4f& col1 = input.getColumn<1>();
    const hkVector4f& col2 = input.getColumn<2>();

    hkVector4f cofactor0;
    hkVector4f cofactor1;
    hkVector4f cofactor2;
    cofactor0.setCross(col1, col2);
    cofactor1.setCross(col2, col0);
    cofactor2.setCross(col0, col1);

    const hkSimdFloat32 determinant = col0.dot<3>(cofactor0);
    hkSimdFloat32 absDeterminant;
    absDeterminant.setAbs(determinant);

    hkVector4f absCol0;
    hkVector4f absCol1;
    hkVector4f absCol2;
    absCol0.setAbs(col0);
    absCol1.setAbs(col1);
    absCol2.setAbs(col2);

    const hkSimdFloat32 tolerance = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() *
                                    absCol0.horizontalAdd<3>() * absCol1.horizontalAdd<3>() *
                                    absCol2.horizontalAdd<3>();
    const hkVector4fComparison isInvertible = absDeterminant.greater(tolerance);

    hkSimdFloat32 inverseDeterminant;
    inverseDeterminant.setReciprocal(determinant);
    inverseDeterminant.zeroIfFalse(isInvertible);

    matrix->getColumn<0>().setMul(cofactor0, inverseDeterminant);
    matrix->getColumn<1>().setMul(cofactor1, inverseDeterminant);
    matrix->getColumn<2>().setMul(cofactor2, inverseDeterminant);
}
}   // namespace f4m_14169e280
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
