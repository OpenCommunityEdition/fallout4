#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x1419ed400
// __hkMatrix4UtilAlgo::invert   hkmatrix4util.cpp:126
namespace f4m_1419ed410 {
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult {
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}
    hkResult() : m_enum(HK_SUCCESS) {}

    hkResultEnum m_enum;
};

class hkVector4f {
public:
    __m128 m_quad;
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

namespace __hkMatrix4UtilAlgo {

hkResult setInverse(const hkMatrix4f& in, hkMatrix4f& out, const hkSimdFloat32& epsilon);

// src: PC_PDB_2019 0x1419ed410
hkResult invert(hkMatrix4f& m, const hkSimdFloat32& epsilon)
{
    hkMatrix4f out;
    hkResult result = setInverse(m, out, epsilon);
    if (result.m_enum == HK_SUCCESS) {
        m = out;
    }
    return result;
}

} // namespace __hkMatrix4UtilAlgo
}   // namespace f4m_1419ed410

// @f4 0x1419ed460
// __hkMatrix4UtilAlgo::invert   hkmatrix4util.cpp:137
namespace f4m_1419ed470 {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

class hkSimdDouble64
{
public:
    __m128d m_real;
};

class hkVector4d
{
public:
    __m128d m_quad[2];
};

class __declspec(align(32)) hkMatrix4d
{
public:
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

namespace __hkMatrix4UtilAlgo
{
hkResult setInverse(const hkMatrix4d& m, hkMatrix4d& out, const hkSimdDouble64& epsilon);

// src: PC_PDB_2019 0x1419ed470
hkResult invert(hkMatrix4d& m, const hkSimdDouble64& epsilon)
{
    hkMatrix4d out;
    hkResult res = setInverse(m, out, epsilon);
    if (res.m_enum == HK_SUCCESS)
        m = out;
    return res;
}
}
}   // namespace f4m_1419ed470

// @f4 0x1419ed780
// __hkMatrix4UtilAlgo::setInverse   hkmatrix4util.cpp:262
namespace f4m_1419ed790 {
// This unit's 16-aligned double mask-to-comparison table, as in the SDK headers.
#define hkVector4dComparison_maskToComparison_2 DAT_142df1200
extern "C" { extern __declspec(align(16)) const __int64 DAT_142df1200[8]; }

// src: Havok 2013.2.0 SDK, hkMatrix4Util.cpp
namespace __hkMatrix4UtilAlgo
{
	hkResult setInverse(const hkMatrix4d& m, hkMatrix4d& out, const hkSimdDouble64& epsilon)
	{
		hkVector4d a, b, c;
		hkVector4d r1, r2, r3, tt, tt2;
		hkVector4d sum;
		hkVector4d m0, m1, m2, m3;
		hkVector4d t0, t1;

		hkVector4dComparison pnpn; pnpn.set<hkVector4ComparisonMask::MASK_XZ>();
		hkVector4dComparison npnp; npnp.set<hkVector4ComparisonMask::MASK_YW>();

		const hkVector4d* cols = &(m.getColumn<0>());

		tt = cols[3];
		tt2.setPermutation<hkVectorPermutation::YZWX>(cols[2]);
		c.setMul(tt2, tt);
		t0.setPermutation<hkVectorPermutation::ZWXY>(tt);
		a.setMul(tt2, t0);
		t0.setPermutation<hkVectorPermutation::WXYZ>(tt);
		b.setMul(tt2, t0);

		t0.setPermutation<hkVectorPermutation::YZWX>(a);
		t1.setPermutation<hkVectorPermutation::ZWXY>(c);
		r1.setSub(t0, t1);
		t0.setPermutation<hkVectorPermutation::ZWXY>(b);
		r2.setSub(t0, b);
		t0.setPermutation<hkVectorPermutation::YZWX>(c);
		r3.setSub(a, t0);

		tt = cols[1];
		a.setPermutation<hkVectorPermutation::YZWX>(tt);
		sum.setMul(a, r1);
		b.setPermutation<hkVectorPermutation::ZWXY>(tt);
		sum.addMul(b, r2);
		c.setPermutation<hkVectorPermutation::WXYZ>(tt);
		sum.addMul(c, r3);

		hkVector4d detTmp; detTmp.setMul(sum, cols[0]);

		hkVector4d detTmp2; detTmp2.setFlipSign(detTmp, pnpn);
		hkSimdDouble64 det = detTmp2.horizontalAdd<4>();
		hkSimdDouble64 absDet; absDet.setAbs(det);

		if (absDet.isLess(epsilon))
		{
			return HK_FAILURE;
		}

		m0.setFlipSign(sum, pnpn);

		tt.setPermutation<hkVectorPermutation::YZWX>(cols[0]);
		sum.setMul(tt, r1);
		tt.setPermutation<hkVectorPermutation::YZWX>(tt);
		sum.addMul(tt, r2);
		tt.setPermutation<hkVectorPermutation::YZWX>(tt);
		sum.addMul(tt, r3);
		m1.setFlipSign(sum, npnp);

		tt.setPermutation<hkVectorPermutation::YZWX>(cols[0]);
		a.setMul(tt, b);
		b.setMul(tt, c);
		c.setMul(tt, cols[1]);

		t0.setPermutation<hkVectorPermutation::YZWX>(a);
		t1.setPermutation<hkVectorPermutation::ZWXY>(c);
		r1.setSub(t0, t1);
		t0.setPermutation<hkVectorPermutation::ZWXY>(b);
		r2.setSub(t0, b);
		t0.setPermutation<hkVectorPermutation::YZWX>(c);
		r3.setSub(a, t0);

		tt.setPermutation<hkVectorPermutation::YZWX>(cols[3]);
		sum.setMul(tt, r1);
		tt.setPermutation<hkVectorPermutation::YZWX>(tt);
		sum.addMul(tt, r2);
		tt.setPermutation<hkVectorPermutation::YZWX>(tt);
		sum.addMul(tt, r3);
		m2.setFlipSign(sum, pnpn);

		hkSimdDouble64 recipDet;
		recipDet.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(det);

		m0.mul(recipDet);
		m1.mul(recipDet);
		m2.mul(recipDet);

		tt.setPermutation<hkVectorPermutation::YZWX>(cols[2]);
		sum.setMul(tt, r1);
		tt.setPermutation<hkVectorPermutation::YZWX>(tt);
		sum.addMul(tt, r2);
		tt.setPermutation<hkVectorPermutation::YZWX>(tt);
		sum.addMul(tt, r3);

		m3.setFlipSign(sum, npnp);
		m3.mul(recipDet);

		out.setCols(m0, m1, m2, m3);

		out.transpose();

		return HK_SUCCESS;
	}
}
}   // namespace f4m_1419ed790
