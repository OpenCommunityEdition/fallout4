#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14175ad40
// hkIntVector::getU8<3>   hksseintvector.inl:183
namespace f4m_14175ad50 {
struct Obj_14175ad50
{
    char pad[3];
    unsigned char f;
};

unsigned char hkIntVector_getU8(Obj_14175ad50* p)
{
    return p->f;
}
}   // namespace f4m_14175ad50

// @f4 0x14175ad50
// hkIntVector::getU8<7>   hksseintvector.inl:183
namespace f4m_14175ad60 {
struct Obj_14175ad60
{
    char pad[7];
    unsigned char f;
    unsigned char hkIntVector_getU8_2();
};

unsigned char Obj_14175ad60::hkIntVector_getU8_2()
{
    return f;
}
}   // namespace f4m_14175ad60

// @f4 0x14175ad60
// hkIntVector::getU8<11>   hksseintvector.inl:183
namespace f4m_14175ad70 {
struct Obj_14175ad70
{
    char pad[11];
    unsigned char f;
    unsigned char hkIntVector_getU8_3();
};

unsigned char Obj_14175ad70::hkIntVector_getU8_3()
{
    return f;
}
}   // namespace f4m_14175ad70

// @f4 0x14175ad70
// hkIntVector::setHorizontalMaxS32<4>   hksseintvector.inl:1800
namespace f4m_14175ad80 {
// src: PC_PDB_2019 0x14175ad80

static auto s_fn = &hkIntVector::setHorizontalMaxS32<4>;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_14175ad80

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

// @f4 0x14175afa0
// hkIntVector::loadAsFloat32BitRepresentation   hksseintvector.inl:49
namespace f4m_14175afb0 {
// A 32-byte block whose first 16 bytes form an aligned 128-bit field.
struct Unk32 {
    __m128i unk00;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
};

// Copies the first 16-byte aligned block from src to dst.
void hkIntVector_loadAsFloat32BitRepresentation(Unk32* dst, const Unk32* src) {
    dst->unk00 = src->unk00;
}
}   // namespace f4m_14175afb0

// @f4 0x14175afb0
// hkIntVector::setSubU32   hksseintvector.inl:675
namespace f4m_14175afc0 {
// src: PC_PDB_2019 0x14175afc0

// The Havok packed integer vector is not part of the shared headers, so it is declared here:
// four 32-bit lanes held in one SSE register.
class hkIntVector
{
public:
    void setSubU32(const hkIntVector& a, const hkIntVector& b);

    __m128i m_quad;      // 0x00
};

// Sets this vector to the lane-wise difference of the two arguments, unsigned 32-bit lanes.
void hkIntVector::setSubU32(const hkIntVector& a, const hkIntVector& b)
{
    m_quad = _mm_sub_epi32(a.m_quad, b.m_quad);
}
}   // namespace f4m_14175afc0
