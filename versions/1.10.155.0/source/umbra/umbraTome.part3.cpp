#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <new>
#include <emmintrin.h>
#include <string.h>
#include <float.h>

// @f4 0x1428e3d40
// ?getCellMap@ImpTile@Umbra@@AEBA?AVBitDataArray@2@XZ
namespace f4m_1428e3d50 {
namespace Umbra
{
class DataPtr
{
 public:
    unsigned int m_offset;
};

class DataArray
{
 public:
    DataArray(const void* base, DataPtr ptr, int elemSize, int count)
        : m_base(base), m_ptr(ptr), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* m_base;
    DataPtr m_ptr;
    int m_elemSize;
    int m_count;
};

class BitDataArray : public DataArray
{
 public:
    BitDataArray(const DataArray& array, int bitOffset, int width) : DataArray(array), m_bitOffset(bitOffset), m_width(width)
    {
    }

    int m_bitOffset;
    int m_width;
};

class ImpTile
{
 private:
    BitDataArray getCellMap() const;

    unsigned char m_header[0x20];
    DataPtr m_cellMap;
};

// src: PDB 1.10.155 0x1428e3d50 (Umbra::ImpTile::getCellMap)
BitDataArray ImpTile::getCellMap() const
{
    return BitDataArray(DataArray(this, m_cellMap, 4, -1), 0, -1);
}
}
}   // namespace f4m_1428e3d50

// @f4 0x1428e3db0
// ?getElem@BitDataArray@Umbra@@QEBAIHH@Z
namespace f4m_1428e3dc0 {
namespace Umbra
{
// Extracts a bit field of the given width that may straddle two 32-bit words.
inline unsigned int ExtractBits(const unsigned int* words, int bit, int width)
{
    unsigned int word = bit >> 5;
    int shift = bit & 31;
    unsigned int low = words[word] >> shift;
    unsigned int high = (words[word + 1] << (32 - shift)) & ~((1u << (31 - shift)) - 1);
    return (high | low) & ((1u << width) - 1);
}

class BitDataArray
{
 public:
    unsigned int Umbra_BitDataArray_getElem(int bit, int width) const;

 private:
    const char* m_base;      // +0x00
    volatile unsigned int m_offset;   // +0x08
    int m_unk0c;             // +0x0c
    int m_unk10;             // +0x10
    int m_unk14;             // +0x14
    volatile int m_bitOffset;         // +0x18
};

// Reads an element of the given bit width at a bit position relative to the array start.
unsigned int BitDataArray::Umbra_BitDataArray_getElem(int bit, int width) const
{
    int position = m_bitOffset + bit;
    bool wide = position >= 0;
    long long idx = wide ? (long long)(position >> 5) : (long long)(position >> 5);
    const unsigned int* data = (const unsigned int*)(m_base + (m_offset + idx * 4));
    unsigned int words[2];
    *(unsigned long long*)words = *(const unsigned long long*)data;
    return ExtractBits(words, position & 31, width);
}
}
}   // namespace f4m_1428e3dc0

// @f4 0x1428e4300
// ?getQuad@Portal@Umbra@@QEBAXAEBVVector3@2@0MAEAV32@111@Z
namespace f4m_1428e4310 {
struct QuadPoint {
    float coord[3];

    QuadPoint& operator=(const QuadPoint& other) {
        coord[0] = other.coord[0];
        coord[1] = other.coord[1];
        coord[2] = other.coord[2];
        return *this;
    }
};

struct QuadWeights {
    __m128 values;

    QuadWeights() {
        _mm_store_ps(values.m128_f32, _mm_setzero_ps());
    }
};

struct PackedQuad {
    unsigned entry : 29;
    unsigned face : 3;
    unsigned short plane;
    unsigned short reserved;
    unsigned minWeights;
    unsigned maxWeights;
};

extern __m128 Umbra_g_intScale;

static float interpolate(float low, float high, float weight) {
    return (1.0f - weight) * low + weight * high;
}

void Umbra_Portal_getQuad(const PackedQuad& packed, const QuadPoint& low, const QuadPoint& high,
                   float margin, QuadPoint& first, QuadPoint& second, QuadPoint& third, QuadPoint& fourth) {
    QuadWeights weights;
    float t;
    int axis = (int(packed.face) & 6) / 2;
    const __m128 plane = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(packed.plane)), Umbra_g_intScale);
    _mm_store_ss(&t, plane);
    const unsigned lower = packed.minWeights;
    const unsigned upper = packed.maxWeights;
    const __m128i quantized = _mm_set_epi32(upper & 0xffff, upper >> 16, lower & 0xffff, lower >> 16);
    weights.values = _mm_mul_ps(_mm_cvtepi32_ps(quantized), Umbra_g_intScale);
    first.coord[axis] = third.coord[axis] = interpolate(low.coord[axis], high.coord[axis], t);
    axis = (axis + 1) % 3;
    first.coord[axis] = interpolate(low.coord[axis], high.coord[axis], weights.values.m128_f32[0]) - margin;
    third.coord[axis] = interpolate(low.coord[axis], high.coord[axis], weights.values.m128_f32[1]) + margin;
    axis = (axis + 1) % 3;
    first.coord[axis] = interpolate(low.coord[axis], high.coord[axis], weights.values.m128_f32[2]) - margin;
    third.coord[axis] = interpolate(low.coord[axis], high.coord[axis], weights.values.m128_f32[3]) + margin;

    const int face = packed.face;
    const int middle = ((face >> 1) + 1) % 3;
    const int last = ((face >> 1) + 2) % 3;
    second = first;
    second.coord[last] = third.coord[last];
    fourth = first;
    fourth.coord[middle] = third.coord[middle];
}
}   // namespace f4m_1428e4310

// @f4 0x1428e4520
// ?getViewTreeDataSize@ImpTile@Umbra@@SAIPEBV12@@Z
namespace f4m_1428e4530 {
namespace Umbra
{
int Umbra_KDTree_getLUTSize(int numNodes);

class DataPtr
{
 public:
    unsigned int m_offset;
};

class DataArray
{
 public:
    DataArray(const void* base, DataPtr ptr, int elemSize, int count)
        : m_base(base), m_ptr(ptr), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* m_base;
    DataPtr m_ptr;
    int m_elemSize;
    int m_count;
};

class SerializedTreeData
{
 public:
    DataArray getTreeData(const void* base) const
    {
        return DataArray(base, m_data, 4, getTreeDataDwords());
    }

    int getTreeDataDwords() const
    {
        int numNodes = m_numNodes;
        return ((numNodes * 2 + 31) >> 5) + (Umbra_KDTree_getLUTSize(numNodes) >> 2);
    }

    int getNumLeaves() const
    {
        return ((int)m_numNodes + 1) / 2;
    }

    int getMapDataDwords() const
    {
        return ((int)m_nodeWidth * getNumLeaves() + 31) >> 5;
    }

    unsigned int m_nodeWidth : 5;
    unsigned int m_numNodes : 27;
    DataPtr m_data;
};

class ImpTile
{
 public:
    static unsigned int getViewTreeDataSize(const ImpTile* tile);

 private:
    unsigned char m_header[0x18];
    SerializedTreeData m_viewTree;
};

// src: PDB 1.10.155 0x1428e4530 (Umbra::ImpTile::getViewTreeDataSize)
unsigned int ImpTile::getViewTreeDataSize(const ImpTile* tile)
{
    return (unsigned int)(tile->m_viewTree.getTreeDataDwords() * sizeof(unsigned int) + tile->m_viewTree.getMapDataDwords() * sizeof(unsigned int));
}
}
}   // namespace f4m_1428e4530
