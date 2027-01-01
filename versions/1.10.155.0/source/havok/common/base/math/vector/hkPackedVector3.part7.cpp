#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14175af90
// hkVector4UtilImpl<double>::convertVector   hkssevector4util_d.inl:542
namespace f4m_14175afa0 {
struct DoubleQuad_14175afa0
{
    double x;   
    double y;   
    double z;   
    double w;   
};

void hkVector4UtilImpl_convertVector(const DoubleQuad_14175afa0* src, __m128* dst)
{
    __m128 hi = _mm_cvtpd_ps(*(const __m128d*)&src->z);
    __m128 lo = _mm_cvtpd_ps(*(const __m128d*)&src->x);
    *dst = _mm_movelh_ps(lo, hi);
}
}   // namespace f4m_14175afa0
