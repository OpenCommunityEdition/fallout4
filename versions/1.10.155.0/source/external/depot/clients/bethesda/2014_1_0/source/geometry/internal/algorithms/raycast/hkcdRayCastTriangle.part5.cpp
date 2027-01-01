#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1417b9bf0
// hkFourTransposedPointsf::setCross   hkfourtransposedpointsf.inl:440
namespace f4m_1417b9c00 {
class hkFourTransposedPointsf
{
public:
    void setCross(const hkVector4f& n, const hkFourTransposedPointsf& v);

private:
    hkVector4f m_vertices[3];
};

// src: PC_PDB_2019 0x1417b9c00
void hkFourTransposedPointsf::setCross(const hkVector4f& n, const hkFourTransposedPointsf& v)
{
    const hkSimdFloat32 nx = n.getComponent<0>();
    const hkSimdFloat32 ny = n.getComponent<1>();
    const hkSimdFloat32 nz = n.getComponent<2>();

    // Each lane represents a separate cross product with n.
    hkVector4f x;
    hkVector4f y;
    hkVector4f z;
    x.setMul(v.m_vertices[2], ny);
    x.subMul(v.m_vertices[1], nz);
    y.setMul(v.m_vertices[0], nz);
    y.subMul(v.m_vertices[2], nx);
    z.setMul(v.m_vertices[1], nx);
    z.subMul(v.m_vertices[0], ny);

    m_vertices[0] = x;
    m_vertices[1] = y;
    m_vertices[2] = z;
}
}   // namespace f4m_1417b9c00

// @f4 0x142ae1a40
// hkcdRayCastTriangle::`dynamic initializer for 'g_defaultTolerance''   hkcdraycasttriangle.cpp:21
namespace f4m_142ae1a50 {
extern __m128 hkcdRayCastTriangle_g_defaultTolerance;

// Static initializer: all four lanes of the vector constant hold 0.0002f.
void hkcdRayCastTriangle_init_g_defaultTolerance()
{
    float value = 0.0002f;
    __m128 v = _mm_load_ss(&value);
    hkcdRayCastTriangle_g_defaultTolerance = _mm_shuffle_ps(v, v, 0);
}
}   // namespace f4m_142ae1a50

// @f4 0x142ae1a60
// hkcdRayCastTriangle::`dynamic initializer for 'g_tolerance''   hkcdraycasttriangle.cpp:22
namespace f4m_142ae1a70 {
// src: Havok hkVector4 / hkIntVector
struct hkVector4_142ae1a70
{
    __m128 quad;
};

struct hkIntVector_142ae1a70
{
    __m128i quad;
};

extern const hkVector4_142ae1a70 hkcdRayCastTriangle_g_defaultTolerance;
extern hkIntVector_142ae1a70     hkcdRayCastTriangle_g_tolerance;

// Static initialiser: copies a constant vector into its integer twin.
void hkcdRayCastTriangle_init_g_tolerance()
{
    *reinterpret_cast<hkVector4_142ae1a70*>(&hkcdRayCastTriangle_g_tolerance) = hkcdRayCastTriangle_g_defaultTolerance;
}
}   // namespace f4m_142ae1a70
