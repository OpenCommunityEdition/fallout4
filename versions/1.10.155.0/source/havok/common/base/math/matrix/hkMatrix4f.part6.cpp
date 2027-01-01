#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14197d8c0
// hkMatrix4f::set   hkmatrix4f.cpp:255
namespace f4m_14197d8d0 {
// src: PC_PDB_2019 0x14197d8d0
// hkMatrix4f::set(hkQsTransformf const&)

extern const __m128 DAT_143828480;

class hkVector4f { public: __m128 m_quad; };
class hkQuaternionf { public: __m128 m_quad; };
class hkRotationf {
public:
    hkVector4f m_col0; hkVector4f m_col1; hkVector4f m_col2;
    void set(const hkQuaternionf& q);
};
class hkQsTransformf {
public:
    hkVector4f m_translation; hkQuaternionf m_rotation; hkVector4f m_scale;
};
class hkMatrix4f {
public:
    hkVector4f m_col0; hkVector4f m_col1; hkVector4f m_col2; hkVector4f m_col3;
    void set(const hkQsTransformf& qst);
};

static inline __m128 clearW(__m128 v) {
    return _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(v), 4), 4));
}

void hkMatrix4f::set(const hkQsTransformf& qst)
{
    hkRotationf rotMatrix; rotMatrix.set(qst.m_rotation);

    __m128 sx = _mm_shuffle_ps(_mm_load_ps((const float*)&qst.m_scale), _mm_load_ps((const float*)&qst.m_scale), 0);
    __m128 sy = _mm_shuffle_ps(qst.m_scale.m_quad, qst.m_scale.m_quad, 0x55);
    __m128 sz = _mm_shuffle_ps(qst.m_scale.m_quad, qst.m_scale.m_quad, 0xaa);

    __m128 c0 = _mm_mul_ps(sx, rotMatrix.m_col0.m_quad);
    __m128 v0 = clearW(c0); m_col0.m_quad = v0;
    m_col1.m_quad = clearW(_mm_mul_ps(rotMatrix.m_col1.m_quad, sy));
    m_col2.m_quad = clearW(_mm_mul_ps(rotMatrix.m_col2.m_quad, sz));
    __m128 t = qst.m_translation.m_quad;
    __m128 hi = _mm_unpackhi_ps(t, DAT_143828480);
    m_col3.m_quad = _mm_shuffle_ps(t, hi, 0xc4);
}
}   // namespace f4m_14197d8d0

// @f4 0x14197da00
// hkMatrix4f::set4x4ColumnMajor   hkmatrix4f.cpp:216
namespace f4m_14197da10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkVector4f
{
    __m128 value;
};

struct hkMatrix4f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

void hkMatrix4f_set4x4ColumnMajor(hkMatrix4f *object, const float *source)
{
    object->m_col0.value = _mm_load_ps(source);
    object->m_col1.value = _mm_load_ps(source + 4);
    object->m_col2.value = _mm_load_ps(source + 8);
    object->m_col3.value = _mm_load_ps(source + 12);
}
}   // namespace f4m_14197da10

// @f4 0x14197da30
// hkMatrix4f::set4x4ColumnMajor   hkmatrix4f.cpp:232
namespace f4m_14197da40 {
class hkVector4f {
public:
    void load4(const double* p) { m_quad = _mm_movelh_ps(_mm_cvtpd_ps(_mm_load_pd(p)), _mm_cvtpd_ps(_mm_load_pd(p + 2))); }
    __m128 m_quad;
};
class hkMatrix4f {
public:
    void set4x4ColumnMajor(const double* p);
    hkVector4f m_col0, m_col1, m_col2, m_col3;
};

// src: PC_PDB_2019 0x14197da40
void hkMatrix4f::set4x4ColumnMajor(const double* p) {
    m_col0.load4(p);
    m_col1.load4(p + 4);
    m_col2.load4(p + 8);
    m_col3.load4(p + 12);
}
}   // namespace f4m_14197da40

// @f4 0x14197da80
// hkMatrix4f::get4x4RowMajor   hkmatrix4f.cpp:80
namespace f4m_14197da90 {
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix4f.h and hkMatrix4f.inl,
// Common/Base/Math/Vector/hkVector4f.h and hkVector4f.inl, Common/Base/Math/Vector/Sse/hkSseVector4.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h

typedef float hkFloat32;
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

class hkMatrix4f
{
public:
    template <int I>
    const hkVector4f& getColumn() const;

    void setRows(hkVector4fParameter r0, hkVector4fParameter r1, hkVector4fParameter r2, hkVector4fParameter r3);
    void setTranspose(const hkMatrix4f& s);

    // src: PC_PDB_2019 0x14197da90
    void get4x4RowMajor(hkFloat32* d) const;

protected:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template <>
inline const hkVector4f& hkMatrix4f::getColumn<0>() const
{
    return m_col0;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<1>() const
{
    return m_col1;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<2>() const
{
    return m_col2;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<3>() const
{
    return m_col3;
}

inline void hkMatrix4f::setRows(hkVector4fParameter r0, hkVector4fParameter r1, hkVector4fParameter r2,
                                hkVector4fParameter r3)
{
    hkVector4f c0 = r0;
    hkVector4f c1 = r1;
    hkVector4f c2 = r2;
    hkVector4f c3 = r3;
    _MM_TRANSPOSE4_PS(c0.m_quad, c1.m_quad, c2.m_quad, c3.m_quad);
    m_col0 = c0;
    m_col1 = c1;
    m_col2 = c2;
    m_col3 = c3;
}

inline void hkMatrix4f::setTranspose(const hkMatrix4f& s)
{
    setRows(s.getColumn<0>(), s.getColumn<1>(), s.getColumn<2>(), s.getColumn<3>());
}

// src: PC_PDB_2019 0x14197da90 (function name)
// src: PDB 1.10.155 (parameter names)
void hkMatrix4f::get4x4RowMajor(hkFloat32* d) const
{
    hkMatrix4f t;
    t.setTranspose(*this);
    _mm_store_ps(d, t.m_col0.m_quad);
    _mm_store_ps(d + 4, t.m_col1.m_quad);
    _mm_store_ps(d + 8, t.m_col2.m_quad);
    _mm_store_ps(d + 12, t.m_col3.m_quad);
}
}   // namespace f4m_14197da90

// @f4 0x14197dc30
// hkMatrix4f::setInverse   hkmatrix4f.cpp:34
namespace f4m_14197dc40 {
void hkMatrix4UtilAlgo_setInverse(void*, void*, void*);

void* hkMatrix4f_setInverse(void* apArg1, void* apArg2, void* apArg3)
{
    hkMatrix4UtilAlgo_setInverse(apArg2, apArg3, apArg1);
    return apArg2;
}
}   // namespace f4m_14197dc40

// @f4 0x14197dc60
// hkMatrix4f::transpose   hkmatrix4f.cpp:39
namespace f4m_14197dc70 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkMatrix4f
{
public:
    void transpose();

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

// src: PC_PDB_2019 0x14197dc70
void hkMatrix4f::transpose()
{
    _MM_TRANSPOSE4_PS(m_col0.m_quad, m_col1.m_quad, m_col2.m_quad, m_col3.m_quad);
}
}   // namespace f4m_14197dc70

// @f4 0x14197dcb0
// hkMatrix4f::add   hkmatrix4f.cpp:45
namespace f4m_14197dcc0 {
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix4f.h and hkMatrix4f.inl,
// Common/Base/Math/Vector/hkVector4f.h and hkVector4f.inl, Common/Base/Math/Vector/Sse/hkSseVector4.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

class hkVector4f;
typedef const hkVector4f& hkVector4fParameter;

class hkVector4f
{
public:
    void setAdd(hkVector4fParameter v0, hkVector4fParameter v1) { m_quad = _mm_add_ps(v0.m_quad, v1.m_quad); }
    void add(hkVector4fParameter a) { setAdd(*this, a); }

    hkQuadFloat32 m_quad;
};

class hkMatrix4f
{
public:
    template <int I>
    const hkVector4f& getColumn() const;

    // src: PC_PDB_2019 0x14197dcc0
    void add(const hkMatrix4f& a);

protected:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template <>
inline const hkVector4f& hkMatrix4f::getColumn<0>() const
{
    return m_col0;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<1>() const
{
    return m_col1;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<2>() const
{
    return m_col2;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<3>() const
{
    return m_col3;
}

// src: PC_PDB_2019 0x14197dcc0 (function name)
void hkMatrix4f::add(const hkMatrix4f& a)
{
    m_col0.add(a.getColumn<0>());
    m_col1.add(a.getColumn<1>());
    m_col2.add(a.getColumn<2>());
    m_col3.add(a.getColumn<3>());
}
}   // namespace f4m_14197dcc0

// @f4 0x14197dcf0
// hkMatrix4f::sub   hkmatrix4f.cpp:53
namespace f4m_14197dd00 {
class hkVector4f
{
public:
    void sub(const hkVector4f& v) { m_quad = _mm_sub_ps(m_quad, v.m_quad); }

    __m128 m_quad;
};

class hkMatrix4f
{
public:
    void sub(const hkMatrix4f& a);

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

// src: PC_PDB_2019 0x14197dd00
void hkMatrix4f::sub(const hkMatrix4f& a)
{
    m_col0.sub(a.m_col0);
    m_col1.sub(a.m_col1);
    m_col2.sub(a.m_col2);
    m_col3.sub(a.m_col3);
}
}   // namespace f4m_14197dd00

// @f4 0x14197dd30
// hkMatrix4f::isOk   hkmatrix4f.cpp:13
namespace f4m_14197dd40 {
struct Float4_14197dd40 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix4_14197dd40 {
    Float4_14197dd40 rows[4];
};

static inline bool IsOrdered_14197dd40(const Float4_14197dd40& v)
{
    __m128 value = _mm_load_ps(&v.x);
    __m128 ordered = _mm_cmpord_ps(value, value);
    return _mm_movemask_ps(ordered) == 0xf;
}

bool hkMatrix4f_isOk(const Matrix4_14197dd40* m)
{
    return IsOrdered_14197dd40(m->rows[0])
        && IsOrdered_14197dd40(m->rows[1])
        && IsOrdered_14197dd40(m->rows[2])
        && IsOrdered_14197dd40(m->rows[3]);
}
}   // namespace f4m_14197dd40

// @f4 0x14197dd80
// hkMatrix4f::isAffineTransformation   hkmatrix4f.cpp:64
namespace f4m_14197dd90 {
// src: PC_PDB_2019 0x14197dd90

extern __m128 DAT_143828650;
struct Vec4 { __m128 v[4]; };

uint32_t hkMatrix4f_isAffineTransformation(const Vec4* self) {
    uint32_t result = 0;
    __m128 a = _mm_shuffle_ps(self->v[2], self->v[2], 0xff);
    __m128 b = _mm_shuffle_ps(self->v[3], self->v[3], 0xff);
    __m128 c = _mm_shuffle_ps(self->v[0], self->v[0], 0xff);
    __m128 d = _mm_shuffle_ps(self->v[1], self->v[1], 0xff);
    __m128 t = _mm_unpacklo_ps(a, b);
    __m128 u = _mm_unpacklo_ps(c, d);
    __m128 r = _mm_movelh_ps(u, t);
    __m128 eq = _mm_cmpeq_ps(r, DAT_143828650);
    result = ((_mm_movemask_ps(eq) & 7) == 7) ? 1 : 0;
    return result;
}
}   // namespace f4m_14197dd90
