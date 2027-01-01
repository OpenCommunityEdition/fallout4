#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141a68be0
// hkbParametricMotionTriangulator::projectVertexToLine   hkbparametricmotiontriangulator.cpp:231
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141a68bf0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatTwo hkMath_hkSse_floatTwo
extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatTwo[4];

typedef struct
{
private:
    // src: PC_PDB_2019 0x141a68bf0
    static float projectVertexToLine(
        hkVector4f const& lineStart,
        hkVector4f const& lineEnd,
        hkVector4f const& point);
} hkbParametricMotionTriangulator;

float hkbParametricMotionTriangulator::projectVertexToLine(
    hkVector4f const& lineStart,
    hkVector4f const& lineEnd,
    hkVector4f const& point)
{
    hkVector4f d; d.setSub(lineEnd, lineStart);
    hkSimdFloat32 lineLength = d.length<3>();
    hkVector4f unitDir; unitDir.setMul(d, d.lengthInverse<3>());
    hkVector4f pvec; pvec.setSub(point, lineStart);
    hkSimdFloat32 proj = unitDir.dot<3>(pvec);
    return proj * lineLength.reciprocal();
}
}   // namespace f4m_141a68bf0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
