#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <math.h>
#include <DirectXMath.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141b8fdc0
// NiTransform::MakeIdentity   nitransform.cpp:38
namespace f4m_141b8fdd0 {
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;      // NiPoint3::ZERO

class NiPoint4
{
public:
    __m128 m_pt;
};

class NiMatrix3
{
public:
    NiMatrix3(__m128 aRow0, __m128 aRow1, __m128 aRow2)
    {
        m_pEntry[0].m_pt = aRow0;
        m_pEntry[1].m_pt = aRow1;
        m_pEntry[2].m_pt = aRow2;
    }

    NiPoint4 m_pEntry[3];
};

// the identity rows (1,0,0,0) (0,1,0,0) (0,0,1,0)
extern const __m128 DirectX_g_XMIdentityR0;
extern const __m128 DirectX_g_XMIdentityR1;
extern const __m128 DirectX_g_XMIdentityR2;

class NiTransform
{
public:
    void MakeIdentity();

    NiMatrix3 m_Rotate;         // 0x00
    NiPoint3 m_Translate;       // 0x30
    float m_fScale;             // 0x3c
};

// src: PC_PDB_2019 0x141b8fdd0
void NiTransform::MakeIdentity()
{
    m_Rotate = NiMatrix3(DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2);
    m_Translate = NiPoint3_ZERO;
    m_fScale = 1.0f;
}
}   // namespace f4m_141b8fdd0

// @f4 0x141b8ff70
// NiTransform::TransformPoints   nitransform.cpp:70
namespace f4m_141b8ff80 {
class NiTransform {
public:
    void TransformPoints(unsigned short count, const float* input, float* output) const;

private:
    float m_rotation[3][4];
    NiPoint3 m_translation;
    float m_scale;
};

// src: PC_PDB_2019 0x141b8ff80
void NiTransform::TransformPoints(unsigned short count, const float* input, float* output) const
{
    for (unsigned short i = 0; i < count; ++i, input += 3, output += 3) {
        output[0] = (input[0] * m_rotation[0][0] + input[1] * m_rotation[1][0] +
                     m_rotation[2][0] * input[2]) * m_scale + m_translation.x;
        output[1] = (input[1] * m_rotation[1][1] + m_rotation[0][1] * input[0] +
                     m_rotation[2][1] * input[2]) * m_scale + m_translation.y;
        output[2] = (input[1] * m_rotation[1][2] + input[0] * m_rotation[0][2] +
                     input[2] * m_rotation[2][2]) * m_scale + m_translation.z;
    }
}
}   // namespace f4m_141b8ff80

// @f4 0x142aee8e0
// `dynamic initializer for 'NiTransform::IDENTITY''   nitransform.cpp:24
namespace f4m_142aee8f0 {
extern __m128 DAT_142c4c7e0;
extern __m128 DAT_142c66a90;
extern __m128 DAT_142c68f30;
extern __m128 DAT_142de1f50;
extern __m128 NiTransform_IDENTITY;
extern __m128 DAT_145c08dc0;
extern __m128 DAT_145c08dd0;
extern __m128 DAT_145c08de0;

__m128 init_IDENTITY()
{
    NiTransform_IDENTITY = DAT_142c68f30;
    DAT_145c08de0 = DAT_142de1f50;
    DAT_145c08dc0 = DAT_142c4c7e0;
    DAT_145c08dd0 = DAT_142c66a90;
    return DAT_142de1f50;
}
}   // namespace f4m_142aee8f0

// @f4 0x142aee920
// `dynamic initializer for 'NiTransform::PlayerAdjust''   nitransform.cpp:34
namespace f4m_142aee930 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float NiTransform_PlayerAdjust;
extern float DAT_145c08e34;
extern float DAT_145c08e38;

void init_PlayerAdjust()
{
    NiTransform_PlayerAdjust = NiPoint3_ZERO;
    DAT_145c08e34 = DAT_145c08da4;
    DAT_145c08e38 = DAT_145c08da8;
}
}   // namespace f4m_142aee930

// @f4 0x142aee960
// `dynamic initializer for 'NiTransform::ZERO''   nitransform.cpp:31
namespace f4m_142aee970 {
extern __declspec(align(16)) unsigned char g_145c08df0[];
extern __declspec(align(16)) unsigned char g_145c08e00[];
extern __declspec(align(16)) unsigned char g_145c08e10[];
extern __declspec(align(16)) unsigned char g_145c08e20[];

// Zeroes four aligned 16-byte globals and returns 0.0f.
// Q14: each zero is spelled differently so cl keeps three separate xorps registers (as in the original).
float init_ZERO(void)
{
    __m128 zA = _mm_setzero_ps();
    __m128 zB = _mm_set1_ps(0.0f);
    __m128 zC = _mm_set_ps(0.0f, 0.0f, 0.0f, 0.0f);
    *(__m128*)g_145c08df0 = zA;
    *(__m128*)g_145c08e00 = zB;
    *(__m128*)g_145c08e10 = zC;
    *(__m128*)g_145c08e20 = zA;
    return _mm_cvtss_f32(zA);
}
}   // namespace f4m_142aee970
