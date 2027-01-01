#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include <algorithm>
#include <intrin.h>

// @f4 0x141fdd940
// hkcdVertexGeometry::VPolygonCollectionBase::VPolygonCollectionBase   hkcdvertexgeometry.cpp:36
namespace f4m_141fdd950 {
extern uint8_t DAT_142eabd58[];
extern void hkcdPlanarGeometryPrimitives_Collection_clear(void);

uint64_t * hkcdVertexGeometry_VPolygonCollectionBase_ctor(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142eabd58);
  hkcdPlanarGeometryPrimitives_Collection_clear();
  return argument1;
}
}   // namespace f4m_141fdd950

// @f4 0x141fdd980
// hkcdVertexGeometry::VPolygonCollectionBase::VPolygonCollectionBase   hkcdvertexgeometry.cpp:45
namespace f4m_141fdd990 {
extern uint8_t DAT_142eabd58[];
extern void hkcdPlanarGeometryPrimitives_Collection_copy(void);

uint64_t * hkcdVertexGeometry_VPolygonCollectionBase_ctor_2(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142eabd58);
  hkcdPlanarGeometryPrimitives_Collection_copy();
  return argument1;
}
}   // namespace f4m_141fdd990

// @f4 0x141fde190
// hkcdVertexGeometry::createFromPlanarGeometry   hkcdvertexgeometry.cpp:1027
namespace f4m_141fde1a0 {
class Allocator_141fde1a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141fde1a0 hkContainerHeapAllocator_s_alloc;

struct TempBuffer_141fde1a0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkcdPlanarGeometry_getAllPolygons(void* self, TempBuffer_141fde1a0* buffer);
void* hkcdVertexGeometry_createFromPlanarGeometry(void* self, TempBuffer_141fde1a0* buffer);

void* hkcdVertexGeometry_createFromPlanarGeometry_2(void* self)
{
    TempBuffer_141fde1a0 buffer;
    buffer.data = 0;
    buffer.unk08 = 0;
    buffer.count = static_cast<int32_t>(0x80000000u);

    hkcdPlanarGeometry_getAllPolygons(self, &buffer);
    void* result = hkcdVertexGeometry_createFromPlanarGeometry(self, &buffer);

    int32_t count = buffer.count;
    buffer.unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator_141fde1a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer.data, bytes);
    }
    return result;
}
}   // namespace f4m_141fde1a0

// @f4 0x141fe1d70
// hkcdVertexGeometry::remapLines   hkcdvertexgeometry.cpp:505
namespace f4m_141fe1d80 {
// hkcdVertexGeometry::remapLines(const hkArray<int, hkContainerHeapAllocator>& remapTable)
// src: PC_PDB_2019 0x141fe1d80 (Havok/Geometry/Collide/DataStructures/Planar/Geometry/hkcdVertexGeometry.cpp)
// Each edge stores its line index in component 2; replace it with remapTable[lineIndex].

struct hkContainerHeapAllocator;

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

// src: Havok (SSE2 integer vector)
class hkIntVector
{
public:
    template <int I>
    int getComponent() const
    {
        return _mm_cvtsi128_si32(_mm_shuffle_epi32(m_quad, _MM_SHUFFLE(I, I, I, I)));
    }

    template <int I>
    void setComponent(int x)
    {
        m_quad = _mm_insert_epi16(m_quad, x, 2 * I);
        m_quad = _mm_insert_epi16(m_quad, x >> 16, 2 * I + 1);
    }

    __m128i m_quad;
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;
};

// src: Havok (hkBaseObject / hkReferencedObject)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;      // 08
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

// src: Havok (hkcdPlanarEntity)
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntityDebugger* m_debugger;   // 10
};

class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    struct Vertex;
    struct Line;

    // src: PC_PDB_2019 (hkcdVertexGeometry::Edge)
    struct Edge : public hkIntVector
    {
    };

    void remapLines(const hkArray<int, hkContainerHeapAllocator>& remapTable);

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;  // 18
    hkArray<Vertex, hkContainerHeapAllocator> m_vertices;   // 20
    hkArray<Line, hkContainerHeapAllocator> m_lines;        // 30
    hkArray<Edge, hkContainerHeapAllocator> m_edges;        // 40
};

void hkcdVertexGeometry::remapLines(const hkArray<int, hkContainerHeapAllocator>& remapTable)
{
    for (int i = m_edges.m_size - 1; i >= 0; i--)
    {
        Edge& edge = m_edges.m_data[i];
        edge.setComponent<2>(remapTable.m_data[edge.getComponent<2>()]);
    }
}
}   // namespace f4m_141fe1d80

// @f4 0x141fe1f60
// hkcdVertexGeometry::getAllPolygonIds   hkcdvertexgeometry.cpp:905
namespace f4m_141fe1f70 {
// Havok: collects the ids of every polygon of a vertex geometry.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7200
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    const T& operator[](int i) const { return m_data[i]; }

    // src: PC_PDB_2019 (hkArray<VPolygonId>::pushBack 0x141fe9010)
    void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// A typed integer id.  src: PC_PDB_2019 (class name)
template <class T, T INVALID_VALUE, class Discriminant>
struct hkHandle {
    hkHandle() {}
    explicit hkHandle(T value) : m_value(value) {}

    bool isValid() const { return m_value != INVALID_VALUE; }
    T value() const { return m_value; }

    T m_value;
};

// src: Havok (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok
    int16_t m_referenceCount;    // src: Havok
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

// src: RTTI
class hkcdPlanarEntity : public hkReferencedObject {
public:
    hkcdPlanarEntityDebugger* m_debugger;  // src: reasoned name
};

// src: RTTI
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
    // Polygon storage: blocks of 32-bit words, each either a free block or a polygon.  src: RTTI
    class VPolygonCollectionBase : public hkReferencedObject {
    public:
        // src: PC_PDB_2019 (struct name)
        struct VPolygonIdDiscriminant {};

        typedef hkHandle<uint32_t, 0, VPolygonIdDiscriminant> VPolygonId;

        // src: reasoned name
        enum {
            FLAG_FREE_BLOCK = 0x80000000,  // src: reasoned name
            FLAG_END = 0x40000000          // src: reasoned name
        };

        // src: reasoned name
        VPolygonId getNextPolygonId(VPolygonId polyId) const
        {
            int id = polyId.value();
            const int maxId = m_storage.getSize() - 4;
            do {
                const uint32_t* block = &m_storage[id];
                if (!(block[0] & FLAG_FREE_BLOCK)) {
                    while (!(m_storage[id++] & FLAG_END)) {
                    }
                } else {
                    id += block[2];
                }
            } while ((uint32_t)id < (uint32_t)maxId && (m_storage[id] & FLAG_FREE_BLOCK));
            return VPolygonId((uint32_t)id < (uint32_t)maxId ? id : 0);
        }

        // src: reasoned name
        VPolygonId getFirstPolygonId() const { return getNextPolygonId(VPolygonId(0)); }

        hkArray<uint32_t> m_storage;  // src: reasoned name
    };

    // src: RTTI
    class VPolygonCollection : public VPolygonCollectionBase {
    };

    typedef VPolygonCollectionBase::VPolygonId VPolygonId;

    // src: PC_PDB_2019 0x141fe1f70
    void getAllPolygonIds(hkArray<VPolygonId>& polygonIdsOut);

    hkcdPlanarGeometryPlanesCollection* m_planes;  // src: reasoned name
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    VPolygonCollection m_polys;  // src: reasoned name
};

// src: PC_PDB_2019 0x141fe1f70
void hkcdVertexGeometry::getAllPolygonIds(hkArray<VPolygonId>& polygonIdsOut)
{
    for (VPolygonId polyId = m_polys.getFirstPolygonId(); polyId.isValid(); polyId = m_polys.getNextPolygonId(polyId)) {
        polygonIdsOut.pushBack(polyId);
    }
}
}   // namespace f4m_141fe1f70

// @f4 0x141fe20a0
// hkcdVertexGeometryImpl::vecLess_XYZ   hkcdvertexgeometry.cpp:77
namespace f4m_141fe20b0 {
struct hkIntVectorData
{
    __m128i values;     // three integer coordinates
};

// Sort order of the integer lines in hkcdVertexGeometry::weldLines: by the third coordinate, then the second, then the first.
unsigned int hkcdVertexGeometryImpl_vecLess_XYZ(const hkIntVectorData& left, const hkIntVectorData& right)
{
    const __m128i leftValues = left.values;
    const __m128i rightValues = right.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}
}   // namespace f4m_141fe20b0

// @f4 0x141fe20e0
// hkcdVertexGeometryImpl::vertexLess   hkcdvertexgeometry.cpp:89
namespace f4m_141fe20f0 {
struct WeldVertex
{
    __m128i values;     // three integer coordinates
};

// Sort order of hkcdVertexGeometry::weldIdenticalVertices: by the third coordinate, then the second, then the first.
unsigned int hkcdVertexGeometryImpl_vertexLess(const WeldVertex& left, const WeldVertex& right)
{
    const __m128i leftValues = left.values;
    const __m128i rightValues = right.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}
}   // namespace f4m_141fe20f0

// @f4 0x141fe2120
// hkcdVertexGeometryImpl::lineLess   hkcdvertexgeometry.cpp:97
namespace f4m_141fe2130 {
struct Line
{
    __m128i values;     // three integer coordinates
};

// Sort order of hkcdVertexGeometry::weldIdenticalLines: by the third coordinate, then the second, then the first.
unsigned int hkcdVertexGeometryImpl_lineLess(const Line& left, const Line& right)
{
    const __m128i leftValues = left.values;
    const __m128i rightValues = right.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}
}   // namespace f4m_141fe2130

// @f4 0x141fe2160
// hkcdVertexGeometryImpl::edgeLess   hkcdvertexgeometry.cpp:105
namespace f4m_141fe2170 {
struct Edge
{
    __m128i values;     // three integer coordinates
};

// Sort order of hkcdVertexGeometry::weldIdenticalEdges: by the third coordinate, then the second, then the first.
unsigned int hkcdVertexGeometryImpl_edgeLess(const Edge& left, const Edge& right)
{
    const __m128i leftValues = left.values;
    const __m128i rightValues = right.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}
}   // namespace f4m_141fe2170

// @f4 0x141fe2e20
// hkcdVertexGeometryImpl::computePolygonsAabbs   hkcdvertexgeometry.cpp:161
namespace f4m_141fe2e30 {
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntity : public hkReferencedObject {
  hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
  typedef hkHandle<unsigned, 0xffffffffu, struct EdgeIdDiscriminant> EdgeId;
  typedef hkHandle<unsigned, 0, struct VPolygonIdDiscriminant> VPolygonId;
  enum { FLIPPED_EDGE_FLAG = 1 << 28, EDGE_ID_MASK = 0x1fffffff };
  struct VPolygon {
    unsigned m_materialId, m_userData;
    EdgeId getBoundaryEdgeId(int i) const {
      return EdgeId((&m_userData)[1 + i] & EDGE_ID_MASK);
    }
  };
  struct Edge {
    hkIntVector m_data;
  };
  struct VPolygonCollection : public hkReferencedObject {
    hkArray<unsigned> m_storage;

    struct Block {
      unsigned previousBlock, nextBlock, size;
      bool isFree() const { return previousBlock >> 31; }
    };
    const Block *blockAt(unsigned address) const {
      return reinterpret_cast<const Block *>(&m_storage[int(address)]);
    }
    const VPolygon &accessPolygon(VPolygonId polygon) const {
      return *reinterpret_cast<const VPolygon *>(&m_storage[polygon.value()]);
    }
    VPolygonId getNextPolygonId(VPolygonId polygon) const {
      return VPolygonId(next(polygon.valueUnchecked()));
    }
    unsigned next(unsigned address) const {
      const unsigned limit = m_storage.getSize() - 4;
      do {
        const Block *block = blockAt(address);
        if (!block->isFree()) {
          while (!(m_storage[address++] & 0x40000000u)) {
          }
        } else {
          address += block->size;
        }
      } while (address < limit && blockAt(address)->isFree());
      return address < limit ? address : 0;
    }
    int numBoundaryEdges(VPolygonId id) const {
      const unsigned *edges = &m_storage[id.value() + 1];
      int count = 0;
      while (!(edges[count++] & 0x20000000u)) {
      }
      return count - 1;
    }
  };
  struct GeometryVertex {
    hkIntVector m_planes;
    hkIntVector m_pos;
  };
  struct Line;
  hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
  hkArray<GeometryVertex> m_vertices;
  hkArray<Line> m_lines;
  hkArray<Edge> m_edges;
  VPolygonCollection m_polys;
};

struct hk1AxisSweep {
  struct AabbInt : hkAabbUint32 {};
};
namespace hkcdVertexGeometryImpl {
typedef hk1AxisSweep::AabbInt PolygonAabb;
// src: PC_PDB_2019 0x141fe2e30
void computePolygonsAabbs(const hkcdVertexGeometry &geomIn,
                          hkArray<PolygonAabb> &polyAabbsOut) {
  typedef hkcdVertexGeometry::VPolygonId Id;
  const hkcdVertexGeometry::VPolygonCollection &polygons = geomIn.m_polys;
  for (Id id = polygons.getNextPolygonId(Id(0)); id.isValid();
       id = polygons.getNextPolygonId(id)) {
    const hkcdVertexGeometry::VPolygon &polygon = polygons.accessPolygon(id);
    const int numEdges = polygons.numBoundaryEdges(id);

    PolygonAabb bounds;
    hkIntVector &lo = *reinterpret_cast<hkIntVector *>(bounds.m_min),
                &hi = *reinterpret_cast<hkIntVector *>(bounds.m_max);
    lo.setAll(0x7fffffff);
    hkIntVector zero;
    zero.setZero();
    hi.setSubU32(zero, lo);
    for (int i = 0; i < numEdges; ++i) {
      int edgeId = polygon.getBoundaryEdgeId(i).value();
      const hkcdVertexGeometry::Edge &edge =
          geomIn.m_edges[edgeId & ~hkcdVertexGeometry::FLIPPED_EDGE_FLAG];
      int vertex = edge.m_data.getComponent((edgeId >> 28) & 1);
      const hkIntVector &p = geomIn.m_vertices[vertex].m_pos;
      lo.setMinS32(lo, p);
      hi.setMaxS32(hi, p);
    }
    hkIntVector one;
    one.setAll(1);
    lo.setSubU32(lo, one);
    hi.setAddU32(hi, one);
    lo.setComponent<3>(id.value());

    polyAabbsOut.pushBack(bounds);
  }
}
}
}   // namespace f4m_141fe2e30

// @f4 0x141fe51a0
// hkAlgorithm::quickSort<hkcdVertexGeometryImpl::VertexPlanePair,hkcdVertexGeometryImpl::VertexPlanePairLess>   hksort.inl:143
namespace f4m_141fe51b0 {
extern void hkAlgorithm_quickSortRecursive(uint64_t, uint64_t, uint32_t, uint64_t);

void hkAlgorithm_quickSort(uint64_t argument1,int argument2,uint64_t *argument3)
{
  uint64_t frame28[3];

  if (1 < argument2) {
    frame28[0] = *argument3;
    frame28[1] = argument3[1];
    frame28[2] = argument3[2];
    hkAlgorithm_quickSortRecursive((uint64_t)(argument1), (uint64_t)(0), (uint32_t)(argument2 + -1), (uint64_t)(frame28));
  }
  return;
}
}   // namespace f4m_141fe51b0

// @f4 0x141fe51e0
// hkAlgorithm::quickSortRecursive<hkcdVertexGeometry::Edge,unsigned int (__cdecl*)(hkcdVertexGeometry::Edge const &,hkcdVertexGeometry::Edge const &)>   hksort.inl:92
namespace f4m_141fe51f0 {
// src: PDB 1.10.155

struct __declspec(align(16)) Geom_141fe51f0 { __m128i v; };

void quickSortRecursive_141fe51f0(
    Geom_141fe51f0* pArr,
    int d,
    int h,
    uint32_t (*cmpLess)(const Geom_141fe51f0&, const Geom_141fe51f0&))
{
    int i, j;
    __declspec(align(16)) Geom_141fe51f0 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Geom_141fe51f0 zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141fe51f0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141fe51f0

// @f4 0x141fe53a0
// hkAlgorithm::quickSortRecursive<hkcdVertexGeometry::Line,unsigned int (__cdecl*)(hkcdVertexGeometry::Line const &,hkcdVertexGeometry::Line const &)>   hksort.inl:92
namespace f4m_141fe53b0 {
// src: PDB 1.10.155

struct __declspec(align(16)) Geom_141fe53b0 { __m128i v; };

void quickSortRecursive_141fe53b0(
    Geom_141fe53b0* pArr,
    int d,
    int h,
    uint32_t (*cmpLess)(const Geom_141fe53b0&, const Geom_141fe53b0&))
{
    int i, j;
    __declspec(align(16)) Geom_141fe53b0 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Geom_141fe53b0 zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141fe53b0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141fe53b0

// @f4 0x141fe5560
// hkAlgorithm::quickSortRecursive<hkcdVertexGeometry::Vertex,unsigned int (__cdecl*)(hkcdVertexGeometry::Vertex const &,hkcdVertexGeometry::Vertex const &)>   hksort.inl:92
namespace f4m_141fe5570 {
// src: PDB 1.10.155

struct __declspec(align(16)) Vert_141fe5570 { __m128 a; __m128 b; };

template <class T>
static __forceinline void hkSwapB(T& a, T& b) {
    __declspec(align(16)) T t = b;
    b = a;
    a = t;
}

void quickSortRecursive_141fe5570(
    Vert_141fe5570* pArr,
    int d,
    int h,
    uint32_t (*cmpLess)(const Vert_141fe5570&, const Vert_141fe5570&))
{
    int i, j;
    __declspec(align(16)) Vert_141fe5570 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Vert_141fe5570& a = pArr[i];
                Vert_141fe5570& b = pArr[j];
                __declspec(align(16)) Vert_141fe5570 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141fe5570(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141fe5570

// @f4 0x141fe5730
// hkAlgorithm::quickSortRecursive<hkcdVertexGeometryImpl::VertexLinePair,bool (__cdecl*)(hkcdVertexGeometryImpl::VertexLinePair const &,hkcdVertexGeometryImpl::VertexLinePair const &)>   hksort.inl:92
namespace f4m_141fe5740 {
// src: PC_PDB_2019 0x141fe5740

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

struct hkcdVertexGeometry { struct LineIdDiscriminant {}; };
namespace hkcdVertexGeometryImpl { struct VertexLinePair { int m_vtxId; hkHandle<uint32_t, 4294967295U, hkcdVertexGeometry::LineIdDiscriminant> m_lineId; }; }
typedef bool (*CmpFn)(const hkcdVertexGeometryImpl::VertexLinePair&, const hkcdVertexGeometryImpl::VertexLinePair&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkcdVertexGeometryImpl::VertexLinePair, CmpFn>(hkcdVertexGeometryImpl::VertexLinePair* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkcdVertexGeometryImpl::VertexLinePair str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkcdVertexGeometryImpl::VertexLinePair zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace f4m_141fe5740

// @f4 0x141fe58e0
// hkAlgorithm::quickSortRecursive<hkcdVertexGeometryImpl::VertexPlanePair,hkcdVertexGeometryImpl::VertexPlanePairLess>   hksort.inl:92
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141fe58f0 {
// src: PC_PDB_2019 0x141fe58f0
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    hkVector4f m_offsetAndScale;
    hkArray<Plane, hkContainerHeapAllocator> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;

    __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const {
        const Plane& src = m_planes[planeId.value() & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG];
        if (planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG) {
            planeOut.setOpposite(src);
        } else {
            planeOut = src;
        }
    }
};

namespace hkcdVertexGeometryImpl {
struct VertexPlanePair {
    hkcdPlanarGeometryPrimitives::PlaneId m_planeId;
    int m_vertexIdx;
};
}

namespace hkcdVertexGeometryImpl {
struct VertexPlanePairLess {
    const hkcdPlanarGeometryPrimitives::Plane& m_edgePlane0;
    const hkcdPlanarGeometryPrimitives::Plane& m_edgePlane1;
    const hkcdPlanarGeometryPlanesCollection* m_geomPlanes;
    __forceinline VertexPlanePairLess(const VertexPlanePairLess& o)
        : m_edgePlane0(o.m_edgePlane0), m_edgePlane1(o.m_edgePlane1), m_geomPlanes(o.m_geomPlanes) {}

    __forceinline hkBool32 operator()(const VertexPlanePair& pairA, const VertexPlanePair& pairB) const {
        hkcdPlanarGeometryPrimitives::Plane planeA;
        m_geomPlanes->getPlane(pairA.m_planeId, planeA);
        hkcdPlanarGeometryPrimitives::Plane planeB;
        m_geomPlanes->getPlane(pairB.m_planeId, planeB);
        return (hkcdPlanarGeometryPredicates::orientation(m_edgePlane0, m_edgePlane1, planeA, planeB) &
                hkcdPlanarGeometryPredicates::ORIENTATION_MASK) == hkcdPlanarGeometryPredicates::BEHIND;
    }
};
}

namespace hkAlgorithm {
template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}

template <>
void hkAlgorithm::quickSortRecursive<hkcdVertexGeometryImpl::VertexPlanePair, hkcdVertexGeometryImpl::VertexPlanePairLess>(
    hkcdVertexGeometryImpl::VertexPlanePair* pArr, int d, int h, hkcdVertexGeometryImpl::VertexPlanePairLess cmpLess) {
    int i, j;
    hkcdVertexGeometryImpl::VertexPlanePair str, zal;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace f4m_141fe58f0
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fe6640
// hkcdVertexGeometry::VPolygonCollection::VPolygonCollection
namespace f4m_141fe6650 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hkcdVertexGeometry_VPolygonCollectionBase_ctor(ConstructedObject* object);

extern const char DAT_142eabd80;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hkcdVertexGeometry_VPolygonCollection_ctor(ConstructedObject* object)
{
    hkcdVertexGeometry_VPolygonCollectionBase_ctor(object);
    object->vtable = &DAT_142eabd80;
    return object;
}
}   // namespace f4m_141fe6650

// @f4 0x141fe66c0
// hkArray<hkHandle<unsigned int,4294967295,hkcdVertexGeometry::EdgeIdDiscriminant>,hkContainerHeapAllocator>::~hkArray<hkHandle<unsigned int,4294967295,hkcdVertexGeometry::EdgeIdDiscriminant>,hkContaine   hkarray.inl:533
namespace f4m_141fe66d0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141fe66d0

// @f4 0x141fe6a40
// hkcdVertexGeometry::VPolygonCollection::~VPolygonCollection
namespace f4m_141fe6a50 {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator1415d86a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator1415d86a0 hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct IntBuffer1415d86a0 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkcdVertexGeometry_VPolygonCollection_dtor(IntBuffer1415d86a0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator1415d86a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141fe6a50

// @f4 0x141fe6aa0
// hkcdVertexGeometry::VPolygonCollectionBase::~VPolygonCollectionBase
namespace f4m_141fe6ab0 {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator1415d86a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator1415d86a0 hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct IntBuffer1415d86a0 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkcdVertexGeometry_VPolygonCollectionBase_dtor(IntBuffer1415d86a0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator1415d86a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141fe6ab0

// @f4 0x141fe6b00
// hkcdVertexGeometry::operator new   hkcdvertexgeometry.h:21
namespace f4m_141fe6b10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkcdVertexGeometry_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fe6b10

// @f4 0x141fe6b30
// hkcdVertexGeometry::VPolygonCollection::operator delete   hkcdvertexgeometry.h:191
namespace f4m_141fe6b40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkcdVertexGeometry_VPolygonCollection_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141fe6b40

// @f4 0x141fe6b80
// hkcdVertexGeometry::VPolygonCollectionBase::operator delete   hkcdvertexgeometry.h:133
namespace f4m_141fe6b90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
namespace hkcdPlanarGeometryPrimitives { template <int N> class Collection : public hkReferencedObject {}; }
namespace hkcdVertexGeometry {
class VPolygonCollectionBase : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    static void operator delete(void* p, size_t nbytes);
};
}

// src: PC_PDB_2019 0x141fe6b90 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkcdVertexGeometry::VPolygonCollectionBase::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace f4m_141fe6b90

// @f4 0x141fe6bd0
// hkcdVertexGeometry::operator delete   hkcdvertexgeometry.h:21
namespace f4m_141fe6be0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkcdVertexGeometry_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141fe6be0

// @f4 0x141fe6d70
// hkcdVertexGeometryImpl::VertexPlanePairLess::operator()   hkcdvertexgeometry.cpp:315
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141fe6d80 {
// src: PC_PDB_2019 0x141fe6d80
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    hkVector4f m_offsetAndScale;
    hkArray<Plane, hkContainerHeapAllocator> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;

    __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const {
        const int id = planeId.value();
        const Plane& src = m_planes[id & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG];
        if (id & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG) {
            planeOut.setOpposite(src);
        } else {
            planeOut = src;
        }
    }
};

namespace hkcdVertexGeometryImpl {
struct VertexPlanePair {
    hkcdPlanarGeometryPrimitives::PlaneId m_planeId;
    int m_vertexIdx;
};
}

namespace hkcdVertexGeometryImpl {
struct VertexPlanePairLess {
    const hkcdPlanarGeometryPrimitives::Plane& m_edgePlane0;
    const hkcdPlanarGeometryPrimitives::Plane& m_edgePlane1;
    const hkcdPlanarGeometryPlanesCollection* m_geomPlanes;

    hkBool32 operator()(const VertexPlanePair& pairA, const VertexPlanePair& pairB) const;
};

hkBool32 VertexPlanePairLess::operator()(const VertexPlanePair& pairA, const VertexPlanePair& pairB) const {
    hkcdPlanarGeometryPrimitives::Plane planeA;
    m_geomPlanes->getPlane(pairA.m_planeId, planeA);
    hkcdPlanarGeometryPrimitives::Plane planeB;
    m_geomPlanes->getPlane(pairB.m_planeId, planeB);
    return (hkcdPlanarGeometryPredicates::orientation(m_edgePlane0, m_edgePlane1, planeA, planeB) &
            hkcdPlanarGeometryPredicates::ORIENTATION_MASK) == hkcdPlanarGeometryPredicates::BEHIND;
}
}
}   // namespace f4m_141fe6d80
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fe71b0
// hkcdVertexGeometry::VPolygonCollection::`scalar deleting destructor'
namespace f4m_141fe71c0 {
// src: placeholder name hkcdVertexGeometry_VPolygonCollection_scalar_deleting_destructor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkHeapStub { virtual void v0(); virtual void v1(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkHeapStub *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct hkDerivedStub_141fe71c0 {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdVertexGeometry_VPolygonCollection_scalar_deleting_destructor(hkDerivedStub_141fe71c0 *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (static_cast<void *>(self)) hkBaseObject();
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_141fe71c0

// @f4 0x141fe7250
// hkcdVertexGeometry::VPolygonCollectionBase::`scalar deleting destructor'
namespace f4m_141fe7260 {
// src: placeholder name hkcdVertexGeometry_VPolygonCollectionBase_scalar_deleting_destructor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkHeapStub { virtual void v0(); virtual void v1(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkHeapStub *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct hkDerivedStub_141fe7260 {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdVertexGeometry_VPolygonCollectionBase_scalar_deleting_destructor(hkDerivedStub_141fe7260 *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (static_cast<void *>(self)) hkBaseObject();
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_141fe7260

// @f4 0x141fe72f0
// hkcdVertexGeometry::`scalar deleting destructor'
namespace f4m_141fe7300 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdVertexGeometry_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141fe7300(hkObj* self, uint32_t flags) {
    hkcdVertexGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xde0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141fe7300

// @f4 0x141fe7350
// hkArrayBase<hkHandle<unsigned int,4294967295,hkcdVertexGeometry::EdgeIdDiscriminant> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141fe7360 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe7360)

struct hkMemoryAllocator_141fe7360 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141fe7360 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141fe7360 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141fe7360& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141fe7360<Elem_141fe7360>;
}   // namespace f4m_141fe7360

// @f4 0x141fe7800
// hkArrayBase<hkHandle<unsigned int,4294967295,hkcdVertexGeometry::EdgeIdDiscriminant> >::_pushBack   hkarray.inl:274
namespace f4m_141fe7810 {
class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    template <typename T>
    static void constructWithCopy(T* p, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            p[i] = tcopy;
    }
};

namespace hkcdVertexGeometry
{
    struct EdgeIdDiscriminant;
}

template <typename T, T invalid, typename D>
struct hkHandle
{
    T m_value;
};

template <typename T>
class hkArrayBase
{
public:
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// src: PC_PDB_2019 0x141fe7810
template <>
void hkArrayBase<hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant> >::_pushBack(
    hkMemoryAllocator& alloc, const hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, this, sizeof(t));
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, t);
    ++m_size;
}
}   // namespace f4m_141fe7810

// @f4 0x141fe7970
// hkArrayBase<hkHandle<unsigned int,4294967295,hkcdVertexGeometry::EdgeIdDiscriminant> >::_reserve   hkarray.inl:76
namespace f4m_141fe7980 {
struct HashSlot_141fe7980
{
    uint32_t value;
};

struct HashTable_141fe7980
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141fe7980* slot, void* key, HashTable_141fe7980* table, int capacity, int mode);

HashSlot_141fe7980* hkArrayBase_reserve(HashTable_141fe7980* table, HashSlot_141fe7980* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141fe7980

// @f4 0x141fe7b00
// hkArrayBase<hkHandle<unsigned int,4294967295,hkcdVertexGeometry::EdgeIdDiscriminant> >::_setSize   hkarray.inl:310
namespace f4m_141fe7b10 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141fe7b10 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7b10
template <>
void hkArrayBase<Elem_141fe7b10>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141fe7b10)));
    }
    m_size = n;
}
}   // namespace f4m_141fe7b10

// @f4 0x141fe7e80
// hkArray<hkHandle<unsigned int,4294967295,hkcdVertexGeometry::EdgeIdDiscriminant>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141fe7e90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7e90)

struct hkMemoryAllocator_141fe7e90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141fe7e90 {
    uint32_t f;
};

template <typename T>
struct hkArray_141fe7e90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe7e90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe7e90<Elem_141fe7e90>;
}   // namespace f4m_141fe7e90

// @f4 0x141fe8780
// hkcdVertexGeometryImpl::VertexLinePair::less   hkcdvertexgeometry.cpp:150
namespace f4m_141fe8790 {
struct Entry_141fe8790 { unsigned char unknown[4]; unsigned key; };

bool hkcdVertexGeometryImpl_VertexLinePair_less(const Entry_141fe8790* left, const Entry_141fe8790* right)
{
    return left->key < right->key;
}
}   // namespace f4m_141fe8790

// @f4 0x141fe9050
// hkArray<hkHandle<unsigned int,4294967295,hkcdVertexGeometry::EdgeIdDiscriminant>,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141fe9060 {
// src: PC_PDB_2019 0x141fe9060
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdVertexGeometry { public: struct EdgeIdDiscriminant; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace f4m_141fe9060

// @f4 0x141fe94a0
// hkArray<hkHandle<unsigned int,4294967295,hkcdVertexGeometry::EdgeIdDiscriminant>,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141fe94b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141fe94b0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141fe94b0 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fe94b0
template <>
void hkArray<Elem_141fe94b0, Alloc_141fe94b0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fe94b0::get(), this, newCap, static_cast<int>(sizeof(Elem_141fe94b0)));
    }
    m_size = n;
}
}   // namespace f4m_141fe94b0

// @f4 0x141fe96a0
// hkArray<hkcdVertexGeometry::Edge,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141fe96b0 {
void hkArray_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141fe96b0

// @f4 0x141fe96d0
// hkArray<hkcdVertexGeometry::Line,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141fe96e0 {
void hkArray_swap_2(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141fe96e0

// @f4 0x141fe9700
// hkArray<hkcdVertexGeometry::Vertex,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141fe9710 {
void hkArray_swap_3(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141fe9710

// @f4 0x141fe9750
// hkHandle<unsigned int,4294967295,hkcdVertexGeometry::EdgeIdDiscriminant>::value   hkhandle.h:67
namespace f4m_141fe9760 {
// hkHandle_value_2: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_value_2(int* self)
{
    return *self;
}
}   // namespace f4m_141fe9760

// @f4 0x141fe9760
// hkHandle<unsigned int,4294967295,hkcdVertexGeometry::LineIdDiscriminant>::value   hkhandle.h:67
namespace f4m_141fe9770 {
// hkHandle_value_3: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_value_3(int* self)
{
    return *self;
}
}   // namespace f4m_141fe9770

// @f4 0x141fe9780
// hkHandle<unsigned int,4294967295,hkcdVertexGeometry::EdgeIdDiscriminant>::valueUnchecked   hkhandle.h:69
namespace f4m_141fe9790 {
// hkHandle_valueUnchecked_2: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_valueUnchecked_2(int* self)
{
    return *self;
}
}   // namespace f4m_141fe9790

// @f4 0x141fe9790
// hkHandle<unsigned int,4294967295,hkcdVertexGeometry::LineIdDiscriminant>::valueUnchecked   hkhandle.h:69
namespace f4m_141fe97a0 {
// hkHandle_valueUnchecked_3: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_valueUnchecked_3(int* self)
{
    return *self;
}
}   // namespace f4m_141fe97a0
