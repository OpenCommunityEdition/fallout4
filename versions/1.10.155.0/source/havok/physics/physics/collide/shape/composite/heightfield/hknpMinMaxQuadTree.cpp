#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417c2e00
// hknpMinMaxQuadTree::init   hknpminmaxquadtree.cpp:14
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417c2e10 {
#define g_vectorfConstants g_vectorfConstants_f

class hknpMinMaxQuadTree {
public:
  struct MinMaxLevel {
    hkArray<unsigned> m_minMaxData;
    unsigned short m_xRes, m_zRes;
  };
  hkArray<MinMaxLevel> m_coarseTreeData;
  hkVector4f m_offset;
  float m_multiplier, m_invMultiplier;
  void init(int, int, const hkSimdFloat32 &, const hkSimdFloat32 &);
};

// src: PC_PDB_2019 0x1417c2e10
void hknpMinMaxQuadTree::init(int sizeX, int sizeZ,
                              const hkSimdFloat32 &minHeight,
                              const hkSimdFloat32 &maxHeight) {
  m_coarseTreeData.clear();
  sizeX /= 2;
  sizeZ /= 2;
  int levels = 1;
  for (unsigned n = hkMath::max2(sizeX, sizeZ) - 1; n; n >>= 1)
    ++levels;
  m_coarseTreeData.reserveExactly(levels);
  for (int i = 0; i < levels; ++i) {
    MinMaxLevel &level = m_coarseTreeData.expandOne();
    level.m_xRes = (hkUint16)sizeX;
    level.m_zRes = (hkUint16)sizeZ;
    level.m_minMaxData.setSize(sizeX * sizeZ * 4);
    sizeX = (sizeX + 1) / 2;
    sizeZ = (sizeZ + 1) / 2;
  }
  hkSimdFloat32 lo = minHeight - hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  hkSimdFloat32 hi = maxHeight + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  m_offset.setAll(lo);
  hkSimdFloat32 unit;
  unit.setFromFloat(1.0f / 65535.0f);
  m_multiplier = (unit * (hi - lo)).getReal();
  m_invMultiplier = 1.0f / m_multiplier;
}
}   // namespace f4m_1417c2e10
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417c3030
// hknpMinMaxQuadTree::updateRegion   hknpminmaxquadtree.cpp:81
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417c3040 {
#define g_vectorfConstants g_vectorfConstants_f

extern const __m128 DAT_142dbc410;
static __forceinline hkVector4f unpackHeights(hkIntVector words) {
  __m128i high = _mm_srli_epi32(words.m_quad, 16);
  __m128i low = _mm_srli_epi32(_mm_slli_epi32(words.m_quad, 16), 16);
  hkVector4f values;
  values.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(high), DAT_142dbc410),
                             _mm_cvtepi32_ps(low));
  return values;
}
class hknpMinMaxQuadTree {
public:
  struct MinMaxLevel {
    hkArray<unsigned> m_minMaxData;
    unsigned short m_xRes, m_zRes;
    int indexOf(int x, int z) const { return 4 * (m_zRes * x + z); }
    bool contains(int x, int z) const { return x < m_xRes && z < m_zRes; }
    template <bool Minimum> hkUint16 getExtreme(int x, int z) const {
      if (contains(x, z)) {
        const hkUint32 *cell = &m_minMaxData[indexOf(x, z)];
        hkUint32 a = cell[Minimum ? 0 : 2], b = cell[Minimum ? 1 : 3];
        hkUint32 first = a & 65535u, second = b & 65535u;
        hkUint32 highA = a >> 16, highB = b >> 16;
        if (Minimum ? highB < second : highB > second)
          second = highB;
        if (Minimum ? highA < first : highA > first)
          first = highA;
        return static_cast<hkUint16>(
            (Minimum ? first < second : first > second) ? first : second);
      }
      return Minimum ? 65535 : 0;
    }
  };
  hkArray<MinMaxLevel> m_coarseTreeData;
  hkVector4f m_offset;
  float m_multiplier, m_invMultiplier;
  void updateRegion(int, int, int, int, float *, float *);
};

// src: PC_PDB_2019 0x1417c3040
void hknpMinMaxQuadTree::updateRegion(int x0, int z0, int x1, int z1,
                                      float *newMinOut, float *newMaxOut) {
  for (int level = 1; level < m_coarseTreeData.getSize(); ++level) {
    MinMaxLevel &dst = m_coarseTreeData[level];
    x0 /= 2;
    x1 /= 2;
    z0 /= 2;
    z1 /= 2;
    for (int x = x0; x <= x1; ++x) {
      int cx = 2 * x;
      for (int z = z0; z <= z1; ++z) {

        int cz = 2 * z;
        hkUint16 min0 = m_coarseTreeData[level - 1].getExtreme<true>(cx, cz);
        hkUint16 min1 =
            m_coarseTreeData[level - 1].getExtreme<true>(cx + 1, cz);
        hkUint16 min2 =
            m_coarseTreeData[level - 1].getExtreme<true>(cx + 1, cz + 1);
        hkUint16 min3 =
            m_coarseTreeData[level - 1].getExtreme<true>(cx, cz + 1);
        hkUint16 max0 = m_coarseTreeData[level - 1].getExtreme<false>(cx, cz);
        hkUint16 max1 =
            m_coarseTreeData[level - 1].getExtreme<false>(cx + 1, cz);
        hkUint16 max2 =
            m_coarseTreeData[level - 1].getExtreme<false>(cx + 1, cz + 1);
        hkUint16 max3 =
            m_coarseTreeData[level - 1].getExtreme<false>(cx, cz + 1);
        int index = 4 * (x * dst.m_zRes + z);
        dst.m_minMaxData[index] = min0 | (hkUint32(min1) << 16);
        dst.m_minMaxData[index + 1] = min2 | (hkUint32(min3) << 16);
        dst.m_minMaxData[index + 2] = max0 | (hkUint32(max1) << 16);
        dst.m_minMaxData[index + 3] = max2 | (hkUint32(max3) << 16);
      }
    }
  }
  hkVector4f minHeights, maxHeights;
  minHeights.setZero();
  maxHeights.setZero();
  const MinMaxLevel &root = m_coarseTreeData.back();
  if (static_cast<hkUint16>(0) < root.m_xRes &&
      static_cast<hkUint16>(0) < root.m_zRes) {
    hkSimdFloat32 scale = hkSimdFloat32::fromFloat(m_multiplier);
    hkIntVector data, zero, low, high;
    data.loadNotAligned<4>(root.m_minMaxData.begin());
    zero.setZero();
    low.setCombineHead16To32(zero, data);

    minHeights = unpackHeights(low);
    minHeights.setAddMul(m_offset, minHeights, scale);
    high.setCombineTail16To32(zero, data);
    maxHeights = unpackHeights(high);
    maxHeights.setAddMul(m_offset, maxHeights, scale);
  }
  *newMinOut = minHeights.horizontalMin<4>().getReal();
  *newMaxOut = maxHeights.horizontalMax<4>().getReal();
}
}   // namespace f4m_1417c3040
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417c3740
// hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_expandOne   hkarray.inl:361
namespace f4m_1417c3750 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x1417c3750
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkArray<unsigned int, hkContainerHeapAllocator> m_minMaxData;
        hkUint16                                        m_xRes;
        hkUint16                                        m_zRes;
    };
};

template hknpMinMaxQuadTree::MinMaxLevel& hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_1417c3750

// @f4 0x1417c37b0
// hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_reserveExactly   hkarray.inl:65
namespace f4m_1417c37c0 {
struct HashSlot_1417c37c0
{
    uint32_t value;
};

struct HashTable_1417c37c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1417c37c0* slot, void* key, HashTable_1417c37c0* table, int capacity, int mode);

HashSlot_1417c37c0* hkArrayBase_reserveExactly(HashTable_1417c37c0* table, HashSlot_1417c37c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417c37c0

// @f4 0x1417c3800
// hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1417c3810 {
// src: PC_PDB_2019 0x1417c3810

class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase()
        : m_data(nullptr), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    T& expandOne();
};

class hknpMinMaxQuadTree {
public:
    struct MinMaxLevel {
        hkArray<unsigned int, hkContainerHeapAllocator> m_minMaxData;
        unsigned short m_xRes;
        unsigned short m_zRes;
    };
};

template <>
hknpMinMaxQuadTree::MinMaxLevel& hkArray<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator>::expandOne() {
    if (m_size == (m_capacityAndFlags & CAPACITY_MASK)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hknpMinMaxQuadTree::MinMaxLevel));
    }
    new (&m_data[m_size]) hknpMinMaxQuadTree::MinMaxLevel();
    return m_data[m_size++];
}
}   // namespace f4m_1417c3810

// @f4 0x1417c3880
// hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_1417c3890 {
struct HashSlot_1417c37c0;
struct HashTable_1417c37c0;

extern uint8_t hkContainerHeapAllocator_s_alloc;

struct SourceObject_1417c3890 {
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    int length;      
};
void hkArrayUtil_reserve(HashSlot_1417c37c0*,void*,HashTable_1417c37c0*,int,int);

int* hkArray_reserveExactly(SourceObject_1417c3890* source, int* out, int limit)
{
    int length = source->length & 0x3fffffff;
    if (length < limit) {
        hkArrayUtil_reserve((HashSlot_1417c37c0*)out, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable_1417c37c0*)source, limit, 0x18);
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace f4m_1417c3890
