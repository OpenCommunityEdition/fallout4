#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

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
