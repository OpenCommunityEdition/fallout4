#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141997c30
// hkHalf8Util::unpackInterleaved   hkssehalf8futil.inl:139
namespace f4m_141997c40 {
class hkVector4f_141997c40 { public: __m128 m_quad; };
class hkIntVector_141997c40 { public: __m128i m_quad; };

// addr: 0x141997c40
// src: reasoned from instruction sequence matching
void hkHalf8Util_unpackInterleaved(const hkIntVector_141997c40& v, hkVector4f_141997c40& hi, hkVector4f_141997c40& lo) {
    __m128i t1 = _mm_srli_epi32(v.m_quad, 16);
    __m128i t0 = _mm_slli_epi32(v.m_quad, 16);
    t1 = _mm_slli_epi32(t1, 16);
    lo.m_quad = _mm_castsi128_ps(t0);
    hi.m_quad = _mm_castsi128_ps(t1);
}
}   // namespace f4m_141997c40

// @f4 0x141997ca0
// hknpMxContactJacobianUtil::disableContacts   hknpmxcontactjacobianutil.cpp:19
namespace f4m_141997cb0 {
void hknpMxContactJacobianUtil_disableContacts(int64_t argument1,int argument2)
{
  int64_t value1;

  value1 = (int64_t)argument2;
  *(uint32_t *)(argument1 + 0x70 + value1 * 4) = 0;
  *(uint32_t *)(argument1 + 0x90 + value1 * 4) = 0;
  *(uint32_t *)(argument1 + 0xb0 + value1 * 4) = 0;
  *(uint32_t *)(argument1 + 0xd0 + value1 * 4) = 0;
  *(uint32_t *)(value1 * 0x70 + 0xfc + argument1) = 0;
  return;
}
}   // namespace f4m_141997cb0

// @f4 0x141997ce0
// hknpMxContactJacobianUtil::setMaxFrictionImpulse   hknpmxcontactjacobianutil.cpp:120
namespace f4m_141997cf0 {
struct Object_141997cf0
{
    uint8_t unk00[0xfc];   
    float value;           
};

void hknpMxContactJacobianUtil_setMaxFrictionImpulse(uint8_t* base, int index, float value)
{
    Object_141997cf0* entry = (Object_141997cf0*)(base + (int64_t)index * 0x70);
    entry->value = value;
}
}   // namespace f4m_141997cf0

// @f4 0x141997d00
// hknpMxContactJacobianUtil::scaleEffectiveMass   hknpmxcontactjacobianutil.cpp:29
namespace f4m_141997d10 {
struct FogData {
    char pad[0x70];
    float row0[8];
    float row1[8];
    float row2[8];
    float row3[8];
};

void hknpMxContactJacobianUtil_scaleEffectiveMass(FogData* __restrict obj, int index, const float* __restrict scale)
{
    obj->row0[index] *= scale[0];
    obj->row1[index] *= scale[1];
    obj->row2[index] *= scale[2];
    obj->row3[index] *= scale[3];
}
}   // namespace f4m_141997d10

// @f4 0x141997d70
// hknpMxContactJacobianUtil::scalePenetrations   hknpmxcontactjacobianutil.cpp:42
namespace f4m_141997d80 {
// src: PC_PDB_2019 0x141997d80

struct hkVector4fComparison { __m128 m_quad; };

struct hkSimdFloat32 {
    __m128 m_quad;
    __forceinline void store(float* p) const { _mm_store_ss(p, m_quad); }
};

class hkVector4f {
public:
    __m128 m_quad;
    __forceinline void set(float x, float y, float z, float w) {
        m_quad = _mm_set_ps(w, z, y, x);
    }
    __forceinline hkVector4fComparison lessZero() const {
        hkVector4fComparison c;
        c.m_quad = _mm_cmplt_ps(m_quad, _mm_setzero_ps());
        return c;
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setSelect(hkVector4fComparison c, const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_or_ps(_mm_and_ps(c.m_quad, a.m_quad), _mm_andnot_ps(c.m_quad, b.m_quad));
    }
    template <int I>
    __forceinline hkSimdFloat32 getComponent() const {
        hkSimdFloat32 r; r.m_quad = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I,I,I,I)); return r;
    }
};

template <int N>
struct hknpMxContactJacobianBase {
    char m_pad0[0x74];
    float m_x[8];
    float m_y[8];
    float m_z[8];
    float m_w[8];
};

namespace hknpMxContactJacobianUtil {
void scalePenetrations(hknpMxContactJacobianBase<1>* mxJac, int mxJacIdx, const hkVector4f& scale)
{
    hkVector4f rhs;
    rhs.set(mxJac->m_x[mxJacIdx], mxJac->m_y[mxJacIdx], mxJac->m_z[mxJacIdx], mxJac->m_w[mxJacIdx]);
    hkVector4fComparison isNeg = rhs.lessZero();
    hkVector4f scaledRhs;
    scaledRhs.setMul(scale, rhs);
    rhs.setSelect(isNeg, rhs, scaledRhs);
    rhs.getComponent<0>().store(&mxJac->m_x[mxJacIdx]);
    rhs.getComponent<1>().store(&mxJac->m_y[mxJacIdx]);
    rhs.getComponent<2>().store(&mxJac->m_z[mxJacIdx]);
    rhs.getComponent<3>().store(&mxJac->m_w[mxJacIdx]);
}
}
}   // namespace f4m_141997d80

// @f4 0x141998ec0
// hkMxVectorUtil::rotateDirection<4>   hkmxvectorfutil.inl:1520
namespace f4m_141998ed0 {
// src: PC_PDB_2019 0x141998ed0
// Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactJacobianUtil.cpp

extern const __m128 DAT_143828570;

namespace hkMxVectorUtil
{

__forceinline void RotDir(hkVector4f& out, const hkVector4f& quat, const hkVector4f& direction)
{
	const __m128 q = quat.m_quad;
	const __m128 d = direction.m_quad;

	const __m128 qreal = _mm_shuffle_ps(q, q, 0xff);
	const __m128 q2minus1 = _mm_sub_ps(_mm_mul_ps(qreal, qreal), DAT_143828570);

	const __m128 prod = _mm_mul_ps(d, q);
	const __m128 imagDotDir = _mm_add_ps(
		_mm_add_ps(_mm_shuffle_ps(prod, prod, 0x55), _mm_shuffle_ps(prod, prod, 0x00)),
		_mm_shuffle_ps(prod, prod, 0xaa));

	__m128 ret = _mm_mul_ps(d, q2minus1);
	ret = _mm_add_ps(ret, _mm_mul_ps(q, imagDotDir));

	__m128 cross = _mm_sub_ps(
		_mm_mul_ps(_mm_shuffle_ps(d, d, 0xc9), q),
		_mm_mul_ps(_mm_shuffle_ps(q, q, 0xc9), d));
	cross = _mm_shuffle_ps(cross, cross, 0xc9);

	ret = _mm_add_ps(ret, _mm_mul_ps(cross, qreal));
	out.m_quad = _mm_add_ps(ret, ret);
}

template <int N>
void rotateDirection(const hkMxQuaternionf<N>& mat, const hkMxVectorf<N>& vIn, hkMxVectorf<N>& vOut);

template <>
void rotateDirection<4>(const hkMxQuaternionf<4>& mat, const hkMxVectorf<4>& vIn, hkMxVectorf<4>& vOut)
{
	const hkVector4f* quat = reinterpret_cast<const hkVector4f*>(&mat);
	const hkVector4f* dir = vIn.m_vec.v;
	hkVector4f* out = vOut.m_vec.v;

	RotDir(out[0], quat[0], dir[0]);
	RotDir(out[1], quat[1], dir[1]);
	RotDir(out[2], quat[2], dir[2]);
	RotDir(out[3], quat[3], dir[3]);
}

}
}   // namespace f4m_141998ed0
