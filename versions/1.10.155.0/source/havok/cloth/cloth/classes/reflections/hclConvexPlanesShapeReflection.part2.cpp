#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfb220
// finishLoadedObjecthclConvexPlanesShape   hclconvexplanesshapereflection.cpp:75
namespace f4m_141dfb230 {
extern void* DAT_142e882f8[]; // ??_7hclConvexPlanesShape@@6B@

// src: RTTI (hclConvexPlanesShape, finished in place after loading: the type and the vtable)
struct hclConvexPlanesShape_141dfb230
{
    void**   vtable; // 0x00
    uint64_t unk08;
    uint32_t type;   // 0x10
};

void finishLoadedObjecthclConvexPlanesShape_f(hclConvexPlanesShape_141dfb230* shape)
{
    if (shape)
    {
        shape->type = 0xb;
        shape->vtable = DAT_142e882f8;
    }
}
}   // namespace f4m_141dfb230

// @f4 0x141dfb260
// hclConvexPlanesShape::hclConvexPlanesShape   hclconvexplanesshape.h:82
namespace f4m_141dfb270 {
// The hclConvexPlanesShape vtable.  src: RTTI (??_7hclConvexPlanesShape@@6B@)
extern "C" uint8_t DAT_142e882f8[];

// The convex planes shape object being initialised.  src: reasoned name
struct ConvexPlanesShape
{
    void* m_pVtable;      // 0x00
    uint8_t m_auGap08[8];
    int32_t m_iTypeTag;   // 0x10
};

// src: reasoned name — sets the shape up as type 0xb.
ConvexPlanesShape* hclConvexPlanesShape_ctor(ConvexPlanesShape* self)
{
    self->m_pVtable = DAT_142e882f8;
    self->m_iTypeTag = 0xb;
    return self;
}
}   // namespace f4m_141dfb270

// @f4 0x141dfb350
// hclConvexPlanesShape::getClosestPoint4   hclconvexplanesshape.inl:12
namespace f4m_141dfb360 {
// hclConvexPlanesShape::getClosestPoint  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkSimdFloat32* particleRadius,
    unsigned short particleIndex,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkSimdFloat32* signedDistance);

// hclConvexPlanesShape::getClosestPoint4Virtual  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint4Virtual(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkVector4f* particleRadii,
    const unsigned short* particleIndices,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkVector4f* signedDistance)
{
    hkSimdFloat32 particleRadius;
    hkSimdFloat32 dists[4];

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, localPos, &particleRadius, particleIndices[0],
                  pointOnSurface, normal, &dists[0]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0x55);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[1], &particleRadius, particleIndices[1],
                  &pointOnSurface[1], &normal[1], &dists[1]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xAA);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[2], &particleRadius, particleIndices[2],
                  &pointOnSurface[2], &normal[2], &dists[2]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xFF);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[3], &particleRadius, particleIndices[3],
                  &pointOnSurface[3], &normal[3], &dists[3]);

    // Pack the 4 signed distances into one hkVector4f
    signedDistance->m_quad = _mm_movelh_ps(
        _mm_unpacklo_ps(dists[0].m_real, dists[1].m_real),
        _mm_unpacklo_ps(dists[2].m_real, dists[3].m_real));
}
}   // namespace f4m_141dfb360

// @f4 0x141dfb4c0
// hclConvexPlanesShape::getClosestPoint4Virtual   hclconvexplanesshape.h:55
namespace f4m_141dfb4d0 {
// Forward declarations of Havok types (not in shared headers)
struct hkVector4f {
    __m128 m_quad;
};

struct hkSimdFloat32 {
    __m128 m_real;
};

// hclConvexPlanesShape::getClosestPoint  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkSimdFloat32* particleRadius,
    unsigned short particleIndex,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkSimdFloat32* signedDistance);

// hclConvexPlanesShape::getClosestPoint4Virtual  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint4Virtual(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkVector4f* particleRadii,
    const unsigned short* particleIndices,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkVector4f* signedDistance)
{
    hkSimdFloat32 particleRadius;
    hkSimdFloat32 dists[4];

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, localPos, &particleRadius, particleIndices[0],
                  pointOnSurface, normal, &dists[0]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0x55);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[1], &particleRadius, particleIndices[1],
                  &pointOnSurface[1], &normal[1], &dists[1]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xAA);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[2], &particleRadius, particleIndices[2],
                  &pointOnSurface[2], &normal[2], &dists[2]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xFF);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[3], &particleRadius, particleIndices[3],
                  &pointOnSurface[3], &normal[3], &dists[3]);

    // Pack the 4 signed distances into one hkVector4f
    signedDistance->m_quad = _mm_movelh_ps(
        _mm_unpacklo_ps(dists[0].m_real, dists[1].m_real),
        _mm_unpacklo_ps(dists[2].m_real, dists[3].m_real));
}
}   // namespace f4m_141dfb4d0

// @f4 0x141dfb630
// hclConvexPlanesShape::getClosestPointVirtual   hclconvexplanesshape.h:55
namespace f4m_141dfb640 {
void hclConvexPlanesShape_getClosestPoint();

void hclConvexPlanesShape_getClosestPointVirtual(void)
{
    hclConvexPlanesShape_getClosestPoint();
    return;
}
}   // namespace f4m_141dfb640
