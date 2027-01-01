#include "f4_common.h"
#include <xmmintrin.h>
#include <immintrin.h>
#include <stdint.h>
#include <emmintrin.h>


// 1.10.163: 0x1428ac030
namespace f4m_1428ac030 {
// The maximum of the x and y components of two vectors, in the low lane.
__m128 FUN_1428ac030(const __m128* a, const __m128* b)
{
    __m128 v = _mm_max_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_max_ps(v, _mm_movehl_ps(v, v));
}
}   // namespace f4m_1428ac030

// 1.10.163: 0x1428ac050
namespace f4m_1428ac050 {
// The minimum of the x and y components of two vectors, in the low lane.
__m128 FUN_1428ac050(const __m128* a, const __m128* b)
{
    __m128 v = _mm_min_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_min_ps(v, _mm_movehl_ps(v, v));
}
}   // namespace f4m_1428ac050

// 1.10.163: 0x1428ac070
namespace f4m_1428ac070 {
__m128 CalcFourVectorPairExtrema(const __m128* a, const __m128* b, const __m128* c, const __m128* d) // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_1428ac070

// 1.10.163: 0x1428ac480
namespace f4m_1428ac480 {
namespace Umbra {

class ImpCameraTransform
{
public:
    ImpCameraTransform& operator=(const ImpCameraTransform& other);
};

// The 4-byte aligned address of the implementation inside its storage.
inline ImpCameraTransform* GetImplementation(const void* storage)
{
    return !storage ? NULL : reinterpret_cast<ImpCameraTransform*>((reinterpret_cast<uintptr_t>(storage) + 3) & ~static_cast<uintptr_t>(3));
}

// Copies the camera transform kept in one storage block to another.
void FUN_1428ac480(void* destination, const void* source)
{
    ImpCameraTransform* target = GetImplementation(destination);
    const ImpCameraTransform* origin = GetImplementation(source);
    *target = *origin;
}

}
}   // namespace f4m_1428ac480

// 1.10.163: 0x1428ac850
namespace f4m_1428ac850 {
struct PlaneSelection {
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

  __m128 sampleProduct(int id, __m128 lo, __m128 hi) const {
    __m128 mask = positiveCornerMasks[id];
    __m128 corner = _mm_or_ps(_mm_andnot_ps(mask, lo), _mm_and_ps(mask, hi));
    return _mm_mul_ps(corner, equations[id]);
  }
  struct PlaneGroup {
    __m128 samples[4];
  };
  static __m128 sum(__m128 product) {
    const __m128 x = _mm_shuffle_ps(product, product, 0);
    const __m128 y = _mm_shuffle_ps(product, product, 0x55);
    const __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    const __m128 w = _mm_shuffle_ps(product, product, 0xff);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
  }
};

bool FUN_1428ac850(const CullingVolume &volume, const PlaneSelection *selection,
                   const __m128 &lowArg, const __m128 &highArg) {
  int count = volume.activeCount;
  const int *indices = volume.activePlanes;
  if (selection) {
    count = selection->count;
    indices = selection->indices;
  }
  if (!count)
    return true;
  const __m128 low = lowArg, high = highArg;
  const __m128 lo = _mm_cmpgt_ps(volume.boundsMin, high);
  const __m128 hi = _mm_cmpgt_ps(low, volume.boundsMax);
  const __m128 outside = _mm_or_ps(hi, lo);
  __m128 minimum = _mm_setzero_ps();
  while (count >= 4) {
    const int aIndex = indices[0];
    const int bIndex = indices[1];
    const int cIndex = indices[2];
    const int dIndex = indices[3];
    indices += 4;
    CullingVolume::PlaneGroup group;
    group.samples[0] = volume.sampleProduct(aIndex, low, high);
    group.samples[1] = volume.sampleProduct(bIndex, low, high);
    group.samples[2] = volume.sampleProduct(cIndex, low, high);
    group.samples[3] = volume.sampleProduct(dIndex, low, high);
    const __m128 a = volume.sum(group.samples[0]);
    const __m128 b = volume.sum(group.samples[1]);
    const __m128 c = volume.sum(group.samples[2]);
    const __m128 d = volume.sum(group.samples[3]);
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
  return !_mm_movemask_ps(
      _mm_or_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps()), outside));
}
}   // namespace f4m_1428ac850

// 1.10.163: 0x1428acba0
namespace f4m_1428acba0 {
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
    static __m128 dot(__m128 a, __m128 b) {
        return sum(_mm_mul_ps(a, b));
    }
};

class ImpShadowCuller {
public:
    __forceinline bool testActivePlanes(__m128 low, __m128 high, ActivePlaneSet *selection) const {
    const CullingVolume &volume = cullingVolume;
    int count = volume.activeCount;
    const int *indices = volume.activePlanes;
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
        const __m128 a = volume.dot(volume.choose(aMask, low, high), volume.equations[aIndex]);
        const __m128 bMask = volume.positiveCornerMasks[bIndex];
        const __m128 b = volume.dot(volume.choose(bMask, low, high), volume.equations[bIndex]);
        const __m128 cMask = volume.positiveCornerMasks[cIndex];
        const __m128 c = volume.dot(volume.choose(cMask, low, high), volume.equations[cIndex]);
        const __m128 dMask = volume.positiveCornerMasks[dIndex];
        const __m128 d = volume.dot(volume.choose(dMask, low, high), volume.equations[dIndex]);
        minimum = _mm_min_ps(minimum, _mm_min_ps(_mm_min_ps(a, b), _mm_min_ps(c, d)));
        count -= 4;
    }
    switch (count) {
    case 3: {
        const int index = *indices;
        ++indices;
        const __m128 sign = volume.positiveCornerMasks[index];
        const __m128 corner = _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
        const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
        minimum = _mm_min_ps(minimum, volume.sum(product));
    }
    case 2: {
        const int index = *indices;
        ++indices;
        const __m128 sign = volume.positiveCornerMasks[index];
        const __m128 corner = _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
        const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
        minimum = _mm_min_ps(minimum, volume.sum(product));
    }
    case 1: {
        const int index = *indices;
        const __m128 sign = volume.positiveCornerMasks[index];
        const __m128 corner = _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
        const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
        minimum = _mm_min_ps(minimum, volume.sum(product));
    }
    }
    return static_cast<bool>(_mm_movemask_ps(_mm_or_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps()), outside)) ==
                              0);
}
    bool FUN_1428acba0(__m128 lowArg, __m128 highArg, ActivePlaneSet *selection) const;
    CullingVolume cullingVolume;
};

// src: PDB 1.10.155
bool ImpShadowCuller::FUN_1428acba0(__m128 lowArg, __m128 highArg, ActivePlaneSet *selection) const {
    return testActivePlanes(lowArg, highArg, selection);
}
}
}   // namespace f4m_1428acba0

// 1.10.163: 0x1428acf20
namespace f4m_1428acf20 {
void UmbraMatrix4x4Transpose(float (*m)[4]);

namespace Umbra
{
enum MatrixFormat
{
    MF_COLUMN_MAJOR = 0,
    MF_ROW_MAJOR = 1
};

class Matrix4x4
{
 public:
    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = &m[0][0];
        const float* s = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

class Vector4
{
 public:
    Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw)
    {
    }

    float dot(const Vector4& o) const
    {
        return x * o.x + y * o.y + z * o.z + w * o.w;
    }

    float x;
    float y;
    float z;
    float w;
};

class ImpCameraTransform
{
 public:
    void FUN_1429017a0();

    Matrix4x4 m_cameraToClip;
    unsigned char m_pad40[0x1b4 - 0x40];
    bool m_dirty;
};

class CameraTransform
{
 public:
    enum DepthRange
    {
        DEPTHRANGE_ZERO_TO_ONE = 0,
        DEPTHRANGE_MINUS_ONE_TO_ONE = 1
    };

    void get(Matrix4x4& out, DepthRange depthRange, MatrixFormat format) const;

 private:
    ImpCameraTransform* getImp() const
    {
        return !this ? 0 : (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
    }

    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428acf20 (Umbra::CameraTransform::get)
void CameraTransform::get(Matrix4x4& out, DepthRange depthRange, MatrixFormat format) const
{
    ImpCameraTransform* imp = getImp();
    if (imp->m_dirty)
        imp->FUN_1429017a0();
    out = imp->m_cameraToClip;
    if (depthRange == DEPTHRANGE_MINUS_ONE_TO_ONE)
    {
        const Matrix4x4& m = imp->m_cameraToClip;
        Vector4 row(0.0f, 0.0f, 2.0f, -1.0f);
        for (int j = 0; j < 4; j++)
            out.m[2][j] = Vector4(m.m[0][j], m.m[1][j], m.m[2][j], m.m[3][j]).dot(row);
    }
    if (format == MF_COLUMN_MAJOR)
        UmbraMatrix4x4Transpose(out.m);
}
}
}   // namespace f4m_1428acf20
