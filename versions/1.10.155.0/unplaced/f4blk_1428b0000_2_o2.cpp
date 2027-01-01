#include "f4_common.h"
#include <emmintrin.h>
#include <cmath>
#include <xmmintrin.h>
#include <math.h>


// 1.10.163: 0x1428b2120
namespace f4m_1428b2120 {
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
    bool isAABBActivePlanes(__m128 lowArg, __m128 highArg, ActivePlaneSet *selection) const;
    __m128 transforms[15];
    unsigned short depth[128][128];
    __m128 viewport[2];
    CullingVolume cullingVolume;
};

// src: PDB 1.10.155
bool ImpShadowCuller::isAABBActivePlanes(__m128 lowArg, __m128 highArg, ActivePlaneSet *selection) const {
    return testActivePlanes(lowArg, highArg, selection);
}
}
}   // namespace f4m_1428b2120

// 1.10.163: 0x1428b2480
namespace f4m_1428b2480 {
struct ScreenDepth {
  __m128 view[4];
  __m128 columns[4];
  __m128 viewParameters[4];
  __m128 screenScale, screenLimit, depthScale;
  unsigned short depths[128][128];
};

static inline __m128 selectLanes(__m128 mask, __m128 yes, __m128 no) {
  return _mm_or_ps(_mm_and_ps(mask, yes), _mm_andnot_ps(mask, no));
}

bool FUN_1428b2480(const ScreenDepth &buffer, const __m128 &low,
                   const __m128 &high) {
  const __m128 columnX = buffer.columns[0];
  const __m128 columnY = buffer.columns[1];
  const __m128 columnZ = buffer.columns[2];
  const __m128 columnW = buffer.columns[3];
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
  __m128 minimum =
      _mm_add_ps(_mm_add_ps(_mm_add_ps(columnW, selectLanes(mx, hx, lx)),
                            selectLanes(my, hy, ly)),
                 selectLanes(mz, hz, lz));
  __m128 maximum =
      _mm_add_ps(_mm_add_ps(_mm_add_ps(columnW, selectLanes(mx, lx, hx)),
                            selectLanes(my, ly, hy)),
                 selectLanes(mz, lz, hz));

  __m128i bounds, depth;
  _mm_store_si128(&bounds, _mm_setzero_si128());
  depth.m128i_i32[0] = 0;

  // Round the upper bounds outward for the half-open scan.
  __m128 rect = _mm_movelh_ps(minimum, maximum);
  rect = _mm_add_ps(
      _mm_mul_ps(rect, buffer.screenScale),
      _mm_add_ps(buffer.screenScale, _mm_set_ps(1.f, 1.f, 0.f, 0.f)));
  rect = _mm_min_ps(buffer.screenLimit, _mm_max_ps(_mm_setzero_ps(), rect));
  __m128 z =
      _mm_mul_ps(_mm_shuffle_ps(minimum, minimum, 0xaa), buffer.depthScale);
  z = _mm_min_ps(buffer.depthScale, _mm_max_ps(_mm_setzero_ps(), z));
  _mm_store_si128(&bounds, _mm_cvttps_epi32(rect));
  _mm_store_si128(&depth, _mm_cvttps_epi32(z));

  for (int y = bounds.m128i_i32[1]; y < bounds.m128i_i32[3]; ++y)
    for (int x = bounds.m128i_i32[0]; x < bounds.m128i_i32[2]; ++x)
      if (depth.m128i_i32[0] < buffer.depths[y][x])
        return true;
  return false;
}
}   // namespace f4m_1428b2480

// 1.10.163: 0x1428b2b90
namespace f4m_1428b2b90 {
namespace Umbra
{
// src: Reasoned from the mapped tome's record count and relative array offsets.
struct TomeRangeData
{
    uint64_t header[8];
    int recordCount;
    unsigned int firstArrayOffset;
    unsigned int secondArrayOffset;
};

// src: PC_PDB_2019 0x142905060
class MappedTome
{
public:
    uintptr_t mappingHeader[2];
    const TomeRangeData* tome;
    uintptr_t mappingState[3];
};

// src: PC_PDB_2019 0x142905060
class QueryState
{
public:
    void mapTome(MappedTome& mappedTome, int tomeIndex);
};

// src: PC_PDB_2019 0x1428aa720
void calculateTaskRange(int jobIndex, int jobCount, int itemCount, int alignment, int* first,
                        int* count);

// src: Reasoned from the relative offset, record stride, and element count.
struct RecordArraySlice
{
    struct RelativeOffset
    {
        unsigned int bytes;

        RelativeOffset(unsigned int bytes) : bytes(bytes) {}
        operator unsigned int() const { return bytes; }
    };

    RecordArraySlice(const TomeRangeData* base, const RelativeOffset& offset, unsigned int stride, int count)
        : base(base), offset(offset), stride(stride), count(count)
    {
    }

    RecordArraySlice subrange(int first, int length) const
    {
        return RecordArraySlice(base, offset + first * stride, stride, length);
    }

    const TomeRangeData* base;
    RelativeOffset offset;
    unsigned int stride;
    int count;
};

// src: Reasoned from the resulting array address and element count.
struct RecordArrayView
{
    void* context;
    const char* data;
    int count;

    void set(const RecordArraySlice& slice)
    {
        data = slice.offset == 0 ? nullptr : reinterpret_cast<const char*>(slice.base) + slice.offset;
        count = data ? slice.count : 0;
        _mm_prefetch(data, _MM_HINT_T0);
    }
};

// src: Reasoned from selecting a tome and preparing its record arrays.
struct TomeRangeIterator
{
    QueryState* query;
    int recordCount;
    int firstRecord;
    int jobIndex;
    int jobCount;
    MappedTome mappedTome;
    int tomeCursor;
    int tomesRemaining;
    int nextTomeIndex;
    const TomeRangeData* currentTome;
    bool splitTome;
    unsigned int firstCursor;
    unsigned int secondCursor;
    bool hasSecond;
    RecordArrayView firstArray;
    RecordArrayView secondArray;
};
}

// src: Reasoned from advancing the mapped tome and preparing its record arrays.
void advanceTomeRange(Umbra::TomeRangeIterator* iterator)
{
    using namespace Umbra;

    int& count = iterator->recordCount;
    int& first = iterator->firstRecord;
    if (iterator->splitTome) {
        calculateTaskRange(iterator->jobIndex, iterator->jobCount,
                           iterator->currentTome->recordCount, 2, &first, &count);
        --iterator->tomesRemaining;
    } else {
        do {
            iterator->query->mapTome(iterator->mappedTome, iterator->nextTomeIndex);
            const TomeRangeData* mapped = iterator->mappedTome.tome;
            first = 0;
            iterator->currentTome = mapped;
            const int mappedCount = mapped->recordCount;
            ++iterator->nextTomeIndex;
            --iterator->tomesRemaining;
            count = mappedCount;
        } while (count == 0 && iterator->tomesRemaining != 0);
    }

    const TomeRangeData* tome = iterator->currentTome;
    RecordArraySlice firstArray(tome, tome->firstArrayOffset, 24, tome->recordCount);
    RecordArraySlice secondArray(tome, tome->secondArrayOffset, 32, tome->recordCount);
    if (firstArray.offset) {
        firstArray = firstArray.subrange(first, count);
    }
    if (secondArray.offset) {
        secondArray = secondArray.subrange(first, count);
    }

    iterator->hasSecond = secondArray.offset != 0;
    iterator->firstArray.set(firstArray);
    iterator->secondArray.set(secondArray);
}
}   // namespace f4m_1428b2b90

// 1.10.163: 0x1428b2e50
namespace f4m_1428b2e50 {
namespace Umbra
{
class Vector3
{
 public:
    float lengthSqr() const
    {
        return x * x + y * y + z * z;
    }

    Vector3 normalized(float len) const;

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 0x1428b2e50 (Umbra::Vector3::normalized)
Vector3 Vector3::normalized(float len) const
{
    Vector3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    double l = v.lengthSqr();
    if (l == 0.0)
        return v;
    double s = len / sqrt(l);
    v.x = (float)(v.x * s);
    v.y = (float)(v.y * s);
    v.z = (float)(v.z * s);
    return v;
}
}
}   // namespace f4m_1428b2e50
