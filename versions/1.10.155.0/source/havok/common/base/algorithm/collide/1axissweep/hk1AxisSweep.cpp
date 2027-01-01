#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x141984290
// hk1AxisSweep::AabbInt::set   hk1axissweep.cpp:368
namespace f4m_1419842a0 {
extern __m128i simdSignBit;
extern __m128i simdOne;

void hk1AxisSweep_AabbInt_set(__m128i* out, const __m128i* in, uint32_t value)
{
    __m128i lo = _mm_load_si128(in);
    __m128i hi = _mm_load_si128(in + 1);

    __m128i signLo = _mm_srai_epi32(lo, 31);
    __m128i signHi = _mm_srai_epi32(hi, 31);

    signLo = _mm_or_si128(signLo, simdSignBit);
    signHi = _mm_or_si128(signHi, simdSignBit);

    lo = _mm_xor_si128(signLo, lo);
    hi = _mm_xor_si128(signHi, hi);

    lo = _mm_srli_epi32(lo, 1);
    hi = _mm_srli_epi32(hi, 1);

    hi = _mm_add_epi32(hi, simdOne);

    lo = _mm_insert_epi16(lo, (int)value, 6);
    value >>= 16;
    lo = _mm_insert_epi16(lo, (int)value, 7);

    _mm_store_si128(out, lo);
    _mm_store_si128(out + 1, hi);
}
}   // namespace f4m_1419842a0

// @f4 0x141984ba0
// hk1AxisSweep::collide   hk1axissweep.cpp:236
namespace f4m_141984bb0 {
int64_t hk1AxisSweep_collide(int64_t argument1,int argument2,int *argument3,int argument4,int *argument5)
{
  uint32_t *value1;
  int *value2;
  uint32_t value3;
  int value4;
  int value5;
  int value6;
  int value7;
  int *value8;
  int *value9;
  uint32_t value10;
  int *value11;
  uint32_t value12;
  uint32_t value13;
  uint32_t value14;

  argument2 = argument2 + -1;
  value2 = argument3 + (int64_t)argument4 * 2;
  *argument5 = 0;
  value8 = argument3;
  if (0 < argument2) {
    value9 = (int *)(argument1 + 0x18);
    do {
      value3 = value9[-2];
      if ((uint32_t)value9[2] <= value3) {
        value11 = value9 + 0xb;
        do {
          value4 = *value9;
          value5 = value9[-1];
          value7 = value9[-5];
          value6 = value9[-4];
          value10 = (value5 - value11[-8] | value4 - value11[-7] | value11[-3] - value6 |
                    value11[-4] - value7) & 0x80000000;
          value13 = (value4 - value11[1] | value11[5] - value6 | value11[4] - value7 | value5 - *value11)
                    & 0x80000000;
          value12 = (value5 - value11[8] | value4 - value11[9] | value11[0xd] - value6 |
                     value11[0xc] - value7) & 0x80000000;
          value14 = (value5 - value11[0x10] | value4 - value11[0x11] | value11[0x15] - value6 |
                     value11[0x14] - value7) & 0x80000000;
          if ((value10 & value14 & value12 & value13) == 0) {
            if (value10 == 0) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[-6];
                value8 = value8 + 2;
              }
              else {
                *argument5 = *argument5 + 1;
              }
            }
            if ((value13 == 0) && ((uint32_t)value11[-1] <= value3)) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[2];
                value8 = value8 + 2;
              }
              else {
                *argument5 = *argument5 + 1;
              }
            }
            if ((value12 == 0) && ((uint32_t)value11[7] <= value3)) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[10];
                value8 = value8 + 2;
              }
              else {
                *argument5 = *argument5 + 1;
              }
            }
            if ((value14 == 0) && ((uint32_t)value11[0xf] <= value3)) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[0x12];
                value8 = value8 + 2;
              }
              else {
                *argument5 = *argument5 + 1;
              }
            }
          }
          value11 = value11 + 0x20;
          value1 = (uint32_t *)(value11 - 9);
        } while (*value1 <= value3);
      }
      argument2 = argument2 + -1;
      value9 = value9 + 8;
    } while (0 < argument2);
  }
  return ((int64_t)value8 - (int64_t)argument3) >> 3;
}
}   // namespace f4m_141984bb0

// @f4 0x141985270
// hk1AxisSweep::sortAabbs   hk1axissweep.cpp:312
namespace f4m_141985280 {
// src: PC_PDB_2019 0x141985280

class hkRadixSort {
public:
    struct SortData32 {
        union {
            hkUint32 m_key;
            hkUint8 m_keys[4];
        };
        hkUint32 m_userData;
    };

    static void __cdecl sort32(SortData32* data, int numData, SortData32* buffer);
};

class hk1AxisSweep {
public:
    struct AabbInt : public hkAabbUint32 {
    };

    static void __cdecl sortAabbs(
        AabbInt* aabbs,
        int size,
        hkArrayBase<hkRadixSort::SortData32>& sortArray,
        hkArrayBase<AabbInt>& sortedAabbs);
};

void __cdecl hk1AxisSweep::sortAabbs(
    AabbInt* aabbs,
    int size,
    hkArrayBase<hkRadixSort::SortData32>& sortArray,
    hkArrayBase<AabbInt>& sortedAabbs)
{
    const int paddedSize = (size + 3) & ~3;
    for (int i = 0; i < paddedSize; ++i) {
        hkRadixSort::SortData32& sd = sortArray[i];
        const hkUint32 minX = aabbs[i].m_min[0];
        sd.m_userData = i;
        sd.m_key = minX;
    }
    hkRadixSort::sort32(sortArray.begin(), paddedSize, reinterpret_cast<hkRadixSort::SortData32*>(sortedAabbs.begin()));
    for (int i = 0; i < size; ++i) {
        const hkUint32 idx = sortArray[i].m_userData;
        hkString::memCpy16<sizeof(AabbInt)>(&sortedAabbs[i], &aabbs[idx]);
    }
    hkString::memCpy16(aabbs, sortedAabbs.begin(), static_cast<int>((size * sizeof(AabbInt)) >> 4));
}
}   // namespace f4m_141985280

// @f4 0x1419853d0
// hk1AxisSweep_arrayAppendPair<1>   hk1axissweep.cpp:40
namespace f4m_1419853e0 {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hk1AxisSweep_arrayAppendPair_f(int64_t argument1,int64_t argument2,int64_t *argument3)
{
  uint32_t *value1;

  if (*(uint32_t *)(argument3 + 1) == (*(uint32_t *)((int64_t)argument3 + 0xc) & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(argument3), (uint64_t)(8));
  }
  value1 = (uint32_t *)(*argument3 + (int64_t)(int)argument3[1] * 8);
  *(int *)(argument3 + 1) = (int)argument3[1] + 1;
  *value1 = *(uint32_t *)(argument2 + 0xc);
  value1[1] = *(uint32_t *)(argument1 + 0xc);
  return;
}
}   // namespace f4m_1419853e0

// @f4 0x141985440
// hk1AxisSweep_arrayAppendPair<0>   hk1axissweep.cpp:40
namespace f4m_141985450 {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hk1AxisSweep_arrayAppendPair_2(int64_t argument1,int64_t argument2,int64_t *argument3)
{
  uint32_t *value1;

  if (*(uint32_t *)(argument3 + 1) == (*(uint32_t *)((int64_t)argument3 + 0xc) & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(argument3), (uint64_t)(8));
  }
  value1 = (uint32_t *)(*argument3 + (int64_t)(int)argument3[1] * 8);
  *(int *)(argument3 + 1) = (int)argument3[1] + 1;
  *value1 = *(uint32_t *)(argument1 + 0xc);
  value1[1] = *(uint32_t *)(argument2 + 0xc);
  return;
}
}   // namespace f4m_141985450

// @f4 0x1419854b0
// hk1AxisSweep_arrayScanList<1>   hk1axissweep.cpp:57
namespace f4m_1419854c0 {
struct hkKeyPair {
  hkUint32 m_keyA, m_keyB;
};
class hk1AxisSweep {
public:
  struct AabbInt : hkAabbUint32 {
    hkUint32 getKey() const {
      return *reinterpret_cast<const hkUint32 *>(m_expansionMin);
    }
    hkUint32 yzDisjoint(const AabbInt &other) const {
      return ((m_max[1] - other.m_min[1]) | (m_max[2] - other.m_min[2]) |
              (other.m_max[1] - m_min[1]) | (other.m_max[2] - m_min[2])) &
             0x80000000u;
    }
    void addPair(const AabbInt &other, hkArray<hkKeyPair> &out) const {
      hkKeyPair &pair = out.expandOne();
      pair.m_keyA = getKey();
      pair.m_keyB = other.getKey();
    }
  };
};

template <int Flip>
void hk1AxisSweep_arrayScanList(const hk1AxisSweep::AabbInt &,
                                const hk1AxisSweep::AabbInt *__restrict,
                                hkArray<hkKeyPair> &);
// src: PC_PDB_2019 0x1419854c0
template <>
void hk1AxisSweep_arrayScanList<1>(const hk1AxisSweep::AabbInt &query,
                                   const hk1AxisSweep::AabbInt *__restrict sxyz,
                                   hkArray<hkKeyPair> &pairsOut) {
  const hkUint32 maxX = query.m_max[0];
  while (sxyz[0].m_min[0] <= maxX) {
    hkUint32 d0 = query.yzDisjoint(sxyz[0]), d1 = query.yzDisjoint(sxyz[1]);
    hkUint32 d2 = query.yzDisjoint(sxyz[2]), d3 = query.yzDisjoint(sxyz[3]);
    if (!(d0 & d1 & d2 & d3)) {
      if (!d0)
        sxyz[0].addPair(query, pairsOut);
      if (!d1 && sxyz[1].m_min[0] <= maxX)
        sxyz[1].addPair(query, pairsOut);
      if (!d2 && sxyz[2].m_min[0] <= maxX)
        sxyz[2].addPair(query, pairsOut);
      if (!d3 && sxyz[3].m_min[0] <= maxX)
        sxyz[3].addPair(query, pairsOut);
    }
    sxyz += 4;
  }
}
}   // namespace f4m_1419854c0

// @f4 0x141985700
// hk1AxisSweep_arrayScanList<0>   hk1axissweep.cpp:57
namespace f4m_141985710 {
// src: PC_PDB_2019 0x141985710
struct hkKeyPair
{
    hkUint32 m_keyA; // src: reasoned name for the query key
    hkUint32 m_keyB; // src: reasoned name for the candidate key
};

// src: PC_PDB_2019 0x141985710
class hk1AxisSweep
{
public:
    struct AabbInt : public hkAabbUint32
    {
        hkUint32 yzDisjoint(const AabbInt& other) const // src: reasoned name for the Y and Z separation test
        {
            // A negative coordinate difference marks separation along that axis.
            const hkUint32 maxY = m_max[1];
            const hkUint32 maxZ = m_max[2];
            const hkUint32 minY = m_min[1];
            const hkUint32 minZ = m_min[2];
            const hkUint32 otherMinY = other.m_min[1];
            const hkUint32 otherMinZ = other.m_min[2];
            const hkUint32 otherMaxY = other.m_max[1];
            const hkUint32 otherMaxZ = other.m_max[2];
            return ((maxY - otherMinY) | (maxZ - otherMinZ) | (otherMaxY - minY) | (otherMaxZ - minZ)) & 0x80000000u;
        }

        hkUint32 getKey() const // src: reasoned name for the packed sweep key
        {
            // The sweep stores its key in the minimum expansion bytes and shift.
            hkUint32 key;
            memcpy(&key, m_expansionMin, sizeof(key));
            return key;
        }
    };
};

template <int>
void hk1AxisSweep_arrayScanList(const hk1AxisSweep::AabbInt& query, const hk1AxisSweep::AabbInt* __restrict sxyz,
                               hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut);

// src: PC_PDB_2019 0x141985710
template <>
void hk1AxisSweep_arrayScanList<0>(const hk1AxisSweep::AabbInt& query, const hk1AxisSweep::AabbInt* __restrict sxyz,
                                  hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    const hkUint32 maxX = query.m_max[0];
    if (sxyz->m_min[0] <= maxX) {
        do {
            const hkUint32 separation0 = query.yzDisjoint(sxyz[0]);
            const hkUint32 separation1 = query.yzDisjoint(sxyz[1]);
            const hkUint32 separation2 = query.yzDisjoint(sxyz[2]);
            const hkUint32 separation3 = query.yzDisjoint(sxyz[3]);

            if (!(separation0 & separation1 & separation2 & separation3)) {
                if (!separation0) {
                    hkKeyPair& pair = pairsOut.expandOne();
                    pair.m_keyA = query.getKey();
                    pair.m_keyB = sxyz[0].getKey();
                }
                if (!separation1 && sxyz[1].m_min[0] <= maxX) {
                    hkKeyPair& pair = pairsOut.expandOne();
                    pair.m_keyA = query.getKey();
                    pair.m_keyB = sxyz[1].getKey();
                }
                if (!separation2 && sxyz[2].m_min[0] <= maxX) {
                    hkKeyPair& pair = pairsOut.expandOne();
                    pair.m_keyA = query.getKey();
                    pair.m_keyB = sxyz[2].getKey();
                }
                if (!separation3 && sxyz[3].m_min[0] <= maxX) {
                    hkKeyPair& pair = pairsOut.expandOne();
                    pair.m_keyA = query.getKey();
                    pair.m_keyB = sxyz[3].getKey();
                }
            }
            sxyz += 4;
        } while (sxyz->m_min[0] <= maxX);
    }
}
}   // namespace f4m_141985710

// @f4 0x141985950
// hk1AxisSweep_scanList<1>   hk1axissweep.cpp:108
namespace f4m_141985960 {
struct AabbInt
{
    uint32_t minX;
    int32_t minY;
    int32_t minZ;
    uint32_t key;
    uint32_t maxX;
    int32_t maxY;
    int32_t maxZ;
    uint32_t pad;
};

struct hkKeyPair
{
    uint32_t m_keyA;
    uint32_t m_keyB;
};

struct PadSpuInt
{
    int m_storage;
};

static inline uint32_t overlapYZ(const AabbInt& query, const AabbInt& box)
{
    return ((query.maxY - box.minY) | (query.maxZ - box.minZ) | (box.maxY - query.minY) | (box.maxZ - query.minZ)) & 0x80000000;
}

hkKeyPair* hk1AxisSweep_scanList_f(const AabbInt& query, const AabbInt* __restrict sxyz, hkKeyPair* __restrict pairsOut, const hkKeyPair* __restrict end, PadSpuInt& numPairsSkipped)
{
    uint32_t qMaxX = query.maxX;
    if (sxyz[0].minX <= qMaxX)
    {
        do
        {
            uint32_t c0 = overlapYZ(query, sxyz[0]);
            uint32_t c1 = overlapYZ(query, sxyz[1]);
            uint32_t c2 = overlapYZ(query, sxyz[2]);
            uint32_t c3 = overlapYZ(query, sxyz[3]);
            if ((c0 & c1 & c2 & c3) == 0)
            {
                if (c0 == 0)
                {
                    if (pairsOut < end)
                    {
                        pairsOut->m_keyA = sxyz[0].key;
                        pairsOut->m_keyB = query.key;
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped.m_storage++;
                    }
                }
                if (c1 == 0 && sxyz[1].minX <= qMaxX)
                {
                    if (pairsOut < end)
                    {
                        pairsOut->m_keyA = sxyz[1].key;
                        pairsOut->m_keyB = query.key;
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped.m_storage++;
                    }
                }
                if (c2 == 0 && sxyz[2].minX <= qMaxX)
                {
                    if (pairsOut < end)
                    {
                        pairsOut->m_keyA = sxyz[2].key;
                        pairsOut->m_keyB = query.key;
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped.m_storage++;
                    }
                }
                if (c3 == 0 && sxyz[3].minX <= qMaxX)
                {
                    if (pairsOut < end)
                    {
                        pairsOut->m_keyA = sxyz[3].key;
                        pairsOut->m_keyB = query.key;
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped.m_storage++;
                    }
                }
            }
            sxyz += 4;
        } while (sxyz[0].minX <= qMaxX);
    }
    return pairsOut;
}
}   // namespace f4m_141985960

// @f4 0x141985b10
// hk1AxisSweep_scanList<0>   hk1axissweep.cpp:108
namespace f4m_141985b20 {
namespace hk1AxisSweep
{
struct AabbInt  // src: PDB 1.10.155
{
    unsigned int m_min[3];
    unsigned int m_expansionMin;
    unsigned int m_max[3];
    unsigned int m_expansionMax;
};
}

struct hkKeyPair  // src: PDB 1.10.155
{
    unsigned int m_keyA;
    unsigned int m_keyB;
};

template <class T>
struct hkPadSpu  // src: PDB 1.10.155
{
    T m_storage;
};

template <int AXIS>
hkKeyPair* hk1AxisSweep_scanList(  // src: PC_PDB_2019 0x141985b20
    hk1AxisSweep::AabbInt const& query,
    hk1AxisSweep::AabbInt const* sxyz,
    hkKeyPair* pairsOut,
    hkKeyPair const* end,
    hkPadSpu<int>& numPairsSkipped)
{
    unsigned int sweepMax = query.m_max[0];
    if (sxyz->m_min[0] > sweepMax)
        return pairsOut;

    unsigned int const* box = &sxyz[1].m_min[1];
    do
    {
        unsigned int qmax2 = query.m_max[2];
        unsigned int qmax1 = query.m_max[1];
        unsigned int sep0 = ((box[-3] - query.m_min[2]) | (box[-4] - query.m_min[1]) |
                             (qmax1 - box[-8]) | (qmax2 - box[-7])) & 0x80000000u;
        unsigned int sep1 = ((qmax1 - box[0]) | (box[5] - query.m_min[2]) |
                             (box[4] - query.m_min[1]) | (qmax2 - box[1])) & 0x80000000u;
        unsigned int sep2 = ((box[13] - query.m_min[2]) | (box[12] - query.m_min[1]) |
                             (qmax2 - box[9]) | (qmax1 - box[8])) & 0x80000000u;
        unsigned int sep3 = ((box[21] - query.m_min[2]) | (box[20] - query.m_min[1]) |
                             (qmax2 - box[17]) | (qmax1 - box[16])) & 0x80000000u;

        if ((sep0 & sep1 & sep2 & sep3) == 0)
        {
            if (sep0 == 0)
            {
                if (pairsOut < end)
                {
                    ++pairsOut;
                    pairsOut[-1].m_keyA = query.m_expansionMin;
                    pairsOut[-1].m_keyB = box[-6];
                }
                else
                {
                    ++numPairsSkipped.m_storage;
                }
            }
            if (sep1 == 0 && box[-1] <= sweepMax)
            {
                if (pairsOut < end)
                {
                    ++pairsOut;
                    pairsOut[-1].m_keyA = query.m_expansionMin;
                    pairsOut[-1].m_keyB = box[2];
                }
                else
                {
                    ++numPairsSkipped.m_storage;
                }
            }
            if (sep2 == 0 && box[7] <= sweepMax)
            {
                if (pairsOut < end)
                {
                    ++pairsOut;
                    pairsOut[-1].m_keyA = query.m_expansionMin;
                    pairsOut[-1].m_keyB = box[10];
                }
                else
                {
                    ++numPairsSkipped.m_storage;
                }
            }
            if (sep3 == 0 && box[15] <= sweepMax)
            {
                if (pairsOut < end)
                {
                    ++pairsOut;
                    pairsOut[-1].m_keyA = query.m_expansionMin;
                    pairsOut[-1].m_keyB = box[18];
                }
                else
                {
                    ++numPairsSkipped.m_storage;
                }
            }
        }
        box += 32;
    } while (box[-9] <= sweepMax);

    return pairsOut;
}

template hkKeyPair* hk1AxisSweep_scanList<0>(
    hk1AxisSweep::AabbInt const&, hk1AxisSweep::AabbInt const*,
    hkKeyPair*, hkKeyPair const*, hkPadSpu<int>&);
}   // namespace f4m_141985b20

// @f4 0x141985cd0
// hkArray<hk1AxisSweep::AabbInt,hkContainerTempAllocator>::hkArray<hk1AxisSweep::AabbInt,hkContainerTempAllocator>   hkarray.inl:540
namespace f4m_141985ce0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_141985ce0()
{
    return hkContainerTempAllocator_s_alloc;
}

struct Element_141985ce0 {
    char bytes[0x20];
};

struct Array_141985ce0 {
    Element_141985ce0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141985ce0 (hkArray<hk1AxisSweep::AabbInt,hkContainerTempAllocator>::hkArray<hk1AxisSweep::AabbInt,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_141985ce0* hkArray_ctor(Array_141985ce0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_141985ce0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_141985ce0);
        data = (Element_141985ce0*)getAllocator_141985ce0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_141985ce0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_141985ce0

// @f4 0x141985dd0
// hkArray<hk1AxisSweep::AabbInt,hkContainerTempAllocator>::~hkArray<hk1AxisSweep::AabbInt,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141985de0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141985de0)

struct hkMemoryAllocator_141985de0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141985de0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141985de0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141985de0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141985de0<Elem_141985de0>;
}   // namespace f4m_141985de0

// @f4 0x141985e30
// hkArray<hkRadixSort::SortData32,hkContainerTempAllocator>::~hkArray<hkRadixSort::SortData32,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141985e40 {
// src: PC_PDB_2019 0x140060630 (twin 0x141985e40)

struct hkMemoryAllocator_141985e40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141985e40 {
    uint64_t f;
};

template <typename T>
struct hkArray_141985e40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141985e40*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141985e40<Elem_141985e40>;
}   // namespace f4m_141985e40

// @f4 0x141985e90
// hkArrayBase<hkKeyPair>::_expandOne   hkarray.inl:361
namespace f4m_141985ea0 {
// src: PC_PDB_2019 0x141985ea0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkKeyPair
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141985ea0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkKeyPair>;
}   // namespace f4m_141985ea0

// @f4 0x141985ee0
// hkArray<hk1AxisSweep::AabbInt,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141985ef0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141985ef0)

struct hkMemoryAllocator_141985ef0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141985ef0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141985ef0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141985ef0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141985ef0<Elem_141985ef0>;
}   // namespace f4m_141985ef0

// @f4 0x141985f40
// hkArray<hkRadixSort::SortData32,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141985f50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141985f50)

struct hkMemoryAllocator_141985f50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141985f50 {
    uint64_t f;
};

template <typename T>
struct hkArray_141985f50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141985f50*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141985f50<Elem_141985f50>;
}   // namespace f4m_141985f50

// @f4 0x141985fa0
// hkArray<hkKeyPair,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141985fb0 {
struct QwordArray_141985fb0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray_141985fb0* array, uint32_t itemSize);

uint64_t* hkArray_expandOne(QwordArray_141985fb0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141985fb0
