#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142008a90
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_142008aa0 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_142008aa0

// @f4 0x142008ac0
// hkMath::sqrt   hkssemathfuncs.inl:220
namespace f4m_142008ad0 {
float hkMath_sqrt(const float r)
{
    __m128 value = _mm_load_ss(&r);
    return _mm_cvtss_f32(_mm_sqrt_ss(value));
}
}   // namespace f4m_142008ad0

// @f4 0x142008ae0
// hkMath::atan2   hkmathfuncs.h:280
namespace f4m_142008af0 {
void atan2f_f();

void hkMath_atan2(void)
{
    atan2f_f();
    return;
}
}   // namespace f4m_142008af0

// @f4 0x142008d40
// BSCustomUtils::Lerp   bscustomutils.cpp:98
namespace f4m_142008d50 {
// src: PC_PDB_2019 0x142008d50

namespace BSCustomUtils
{
    // Linear interpolation from aValue1 to aValue2, aPct of the way.
    // src: PC_PDB_2019 0x142008d50
    float Lerp(float aValue1, float aValue2, float aPct)
    {
        return aValue1 + (aValue2 - aValue1) * aPct;
    }
}
}   // namespace f4m_142008d50

// @f4 0x142008e40
// BSCustomUtils::DrawDebugVector   bscustomutils.cpp:124
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_142008e50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
    void displayArrow(const hkVector4f& from, const hkVector4f& dir, unsigned int color, int id, int tag);
};
extern hkDebugDisplay* hkSingleton_s_instance;   // hkSingleton<hkDebugDisplay>::s_instance
extern int hkDebugDisplayProcess_m_tag;               // debug display tag

namespace BSCustomUtils {
void DrawDebugVector(const hkVector4f &arVectorC, const hkVector4f &arPosC, float aScale, int aiColor);
}

// src: PC_PDB_2019 0x142008e50
void BSCustomUtils::DrawDebugVector(const hkVector4f &arVectorC, const hkVector4f &arPosC, float aScale, int aiColor) {
    hkVector4f end;
    end.setAddMul(arPosC, arVectorC, hkSimdFloat32(aScale));
    hkSingleton_s_instance->displayLine(arPosC, end, aiColor, 0, hkDebugDisplayProcess_m_tag);
    hkVector4f arrow;
    arrow.setMul(arVectorC, hkSimdFloat32(10.0f));
    hkSingleton_s_instance->displayArrow(end, arrow, aiColor, 0, hkDebugDisplayProcess_m_tag);
}
}   // namespace f4m_142008e50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142008ee0
// BSCustomUtils::DrawDebugTripod   bscustomutils.cpp:146
namespace f4m_142008ef0 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkQuaternionf {
public:
    hkVector4f m_vec;
};

class hkRotationf {
public:
    void set(const hkQuaternionf& q);
    const hkVector4f& getColumn(int i) const { return m_col[i]; }

    hkVector4f m_col[3];
};

class hkQsTransformf {
public:
    bool isOk(float epsilon) const;

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

namespace BSCustomUtils {
void DrawDebugVector(const hkVector4f& arVector, const hkVector4f& arOrigin, float aScale, int aiColor);
void DrawDebugTripod(const hkQsTransformf& arTransC, float aScale);

// src: PC_PDB_2019 0x142008ef0
void DrawDebugTripod(const hkQsTransformf& arTransC, float aScale) {
    if (arTransC.isOk(1e-3f)) {
        hkRotationf rot;
        rot.set(arTransC.m_rotation);
        DrawDebugVector(rot.getColumn(0), arTransC.m_translation, aScale, static_cast<int>(0xFFB84949));
        DrawDebugVector(rot.getColumn(1), arTransC.m_translation, aScale, static_cast<int>(0xFF49B84B));
        DrawDebugVector(rot.getColumn(2), arTransC.m_translation, aScale, static_cast<int>(0xFF4982B8));
    }
}
} // namespace BSCustomUtils
}   // namespace f4m_142008ef0
