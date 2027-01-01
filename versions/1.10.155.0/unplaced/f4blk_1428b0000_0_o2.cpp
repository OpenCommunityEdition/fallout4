#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>


// 1.10.163: 0x1428b0b80
namespace f4m_1428b0b80 {
namespace FUN_142902a40 {
struct BufferContext {
    BufferContext(void* data, uint64_t size, void* context);
};
}

void* FUN_1428b0b80(void* basePtr, uint64_t size, uint64_t unused, void* context)
{
    uintptr_t base = (uintptr_t)basePtr;
    uintptr_t aligned = base ? (base + 7) & ~(uintptr_t)7 : 0;
    uintptr_t dataEnd = (aligned + 0xef) & ~(uintptr_t)0xf;
    uint64_t remaining = base - dataEnd + size;
    return new ((void*)aligned) FUN_142902a40::BufferContext((void*)dataEnd, remaining, context);
}
}   // namespace f4m_1428b0b80

// 1.10.163: 0x1428b0c20
namespace f4m_1428b0c20 {
namespace Umbra {

struct ActivePlaneSet {
  int count;
  int indices[22];
};

struct CullingVolume {
  float transforms[2][16];
  float planeCoefficients[22][4];
  __m128 equations[22];
  __m128 positiveCornerMasks[22];
  int planeData[3];
  int activeCount;
  int selectionData[9];
  int activePlanes[22];
  __m128 boundsMin, boundsMax;

  static __m128 sum(__m128 product) {
    const __m128 x = _mm_shuffle_ps(product, product, 0);
    const __m128 y = _mm_shuffle_ps(product, product, 0x55);
    const __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    const __m128 w = _mm_shuffle_ps(product, product, 0xff);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
  }
  static __m128 choose(__m128 sign, __m128 low, __m128 high) {
    return _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
  }
};

class ImpShadowCuller {
public:
  __forceinline bool testActivePlanes(__m128 low, __m128 high,
                                      ActivePlaneSet *selection) const {
    const CullingVolume &volume = cullingVolume;
    int count = volume.activeCount;
    const int *indices = volume.activePlanes;
    if (selection) {
      count = selection->count;
      indices = selection->indices;
    }
    const __m128 hi = _mm_cmpgt_ps(low, volume.boundsMax);
    const __m128 lo = _mm_cmpgt_ps(volume.boundsMin, high);
    if (!count)
      return true;
    const __m128 outside = _mm_or_ps(hi, lo);
    __m128 minimum = _mm_setzero_ps();
    while (count >= 4) {
      const int aIndex = indices[0];
      const int bIndex = indices[1];
      const int cIndex = indices[2];
      const int dIndex = indices[3];
      indices += 4;
      const __m128 aMask = volume.positiveCornerMasks[aIndex];
      const __m128 a = volume.sum(_mm_mul_ps(volume.choose(aMask, low, high),
                                             volume.equations[aIndex]));
      const __m128 bMask = volume.positiveCornerMasks[bIndex];
      const __m128 b = volume.sum(_mm_mul_ps(volume.choose(bMask, low, high),
                                             volume.equations[bIndex]));
      const __m128 cMask = volume.positiveCornerMasks[cIndex];
      const __m128 c = volume.sum(_mm_mul_ps(volume.choose(cMask, low, high),
                                             volume.equations[cIndex]));
      const __m128 dMask = volume.positiveCornerMasks[dIndex];
      const __m128 d = volume.sum(_mm_mul_ps(volume.choose(dMask, low, high),
                                             volume.equations[dIndex]));
      minimum =
          _mm_min_ps(minimum, _mm_min_ps(_mm_min_ps(a, b), _mm_min_ps(c, d)));
      count -= 4;
    }
    switch (count) {
    case 3: {
      const int index = *indices;
      ++indices;
      const __m128 sign = volume.positiveCornerMasks[index];
      const __m128 corner =
          _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
      const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
      minimum = _mm_min_ps(minimum, volume.sum(product));
    }
    case 2: {
      const int index = *indices;
      ++indices;
      const __m128 sign = volume.positiveCornerMasks[index];
      const __m128 corner =
          _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
      const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
      minimum = _mm_min_ps(minimum, volume.sum(product));
    }
    case 1: {
      const int index = *indices;
      const __m128 sign = volume.positiveCornerMasks[index];
      const __m128 corner =
          _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
      const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
      minimum = _mm_min_ps(minimum, volume.sum(product));
    }
    }
    return static_cast<bool>(
        _mm_movemask_ps(
            _mm_or_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps()), outside)) == 0);
  }

  __m128 cameraTransforms[4];
  __m128 shadowTransform[4];
  __m128 shadowProjection[4];
  __m128 viewportScale, viewportLimit, depthScale;
  unsigned short depth[128][128];
  __m128 viewport[2];
  CullingVolume cullingVolume;
  int shadowParameters[22];
  bool hasDepthBuffer;

  __forceinline bool testDepth(__m128 low, __m128 high) const {
    const __m128 columnX = shadowTransform[0];
    const __m128 columnY = shadowTransform[1];
    const __m128 columnZ = shadowTransform[2];
    const __m128 columnW = shadowTransform[3];
    const __m128 lxLane = _mm_shuffle_ps(low, low, 0);
    const __m128 lyLane = _mm_shuffle_ps(low, low, 0x55);
    const __m128 lzLane = _mm_shuffle_ps(low, low, 0xaa);
    const __m128 hxLane = _mm_shuffle_ps(high, high, 0);
    const __m128 hyLane = _mm_shuffle_ps(high, high, 0x55);
    const __m128 hzLane = _mm_shuffle_ps(high, high, 0xaa);
    __m128 lx = _mm_mul_ps(lxLane, columnX);
    __m128 ly = _mm_mul_ps(lyLane, columnY);
    __m128 lz = _mm_mul_ps(lzLane, columnZ);
    __m128 hx = _mm_mul_ps(hxLane, columnX);
    __m128 hy = _mm_mul_ps(hyLane, columnY);
    __m128 hz = _mm_mul_ps(hzLane, columnZ);
    __m128 mx = _mm_cmplt_ps(hx, lx), my = _mm_cmplt_ps(hy, ly),
           mz = _mm_cmplt_ps(hz, lz);
    __m128 minimum = _mm_add_ps(
        _mm_add_ps(_mm_add_ps(columnW, CullingVolume::choose(mx, lx, hx)),
                   CullingVolume::choose(my, ly, hy)),
        CullingVolume::choose(mz, lz, hz));
    __m128 maximum = _mm_add_ps(
        _mm_add_ps(_mm_add_ps(columnW, CullingVolume::choose(mx, hx, lx)),
                   CullingVolume::choose(my, hy, ly)),
        CullingVolume::choose(mz, hz, lz));

    __m128i bounds, projectedDepth;
    _mm_store_si128(&bounds, _mm_setzero_si128());
    projectedDepth.m128i_i32[0] = 0;

    // Round the upper bounds outward for the half-open scan.
    __m128 rect = _mm_movelh_ps(minimum, maximum);
    rect =
        _mm_add_ps(_mm_mul_ps(rect, viewportScale),
                   _mm_add_ps(viewportScale, _mm_set_ps(1.f, 1.f, 0.f, 0.f)));
    rect = _mm_min_ps(viewportLimit, _mm_max_ps(_mm_setzero_ps(), rect));
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(minimum, minimum, 0xaa), depthScale);
    z = _mm_min_ps(depthScale, _mm_max_ps(_mm_setzero_ps(), z));
    _mm_store_si128(&bounds, _mm_cvttps_epi32(rect));
    _mm_store_si128(&projectedDepth, _mm_cvttps_epi32(z));

    for (int y = bounds.m128i_i32[1]; y < bounds.m128i_i32[3]; ++y)
      for (int x = bounds.m128i_i32[0]; x < bounds.m128i_i32[2]; ++x)
        if (projectedDepth.m128i_i32[0] < depth[y][x])
          return true;
    return false;
  }
};
} // namespace Umbra

bool FUN_1428b0c20(const Umbra::ImpShadowCuller *culler, __m128 low,
                   __m128 high, Umbra::ActivePlaneSet *planes) {
  return culler->testActivePlanes(low, high, planes) &&
         (!culler->hasDepthBuffer || culler->testDepth(low, high));
}
}   // namespace f4m_1428b0c20
