#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418066a0
// hkGeometryProcessing::generateClusters   hkgeometryprocessing.cpp:754
namespace f4m_1418066b0 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_intVectorConstants g_intVectorConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo
#undef g_intVectorConstants
#undef g_vectorfConstants

// src: PC_PDB_2019 hkGeometryProcessing
struct hkGeometryProcessing
{
    static void generateClusters(const hkArray<hkVector4f, hkContainerHeapAllocator>& data,
        const hkArray<hkSimdFloat32, hkContainerHeapAllocator>* weights, int numClusters,
        hkArray<int, hkContainerHeapAllocator>& clusterIds, int maxIterations);
};

static_assert(sizeof(hkArray<hkVector4f>) == 16, "point array");
static_assert(sizeof(hkArray<hkSimdFloat32>) == 16, "weight array");
static_assert(sizeof(hkArray<int>) == 16, "cluster array");
static_assert(sizeof(hkVector4f) == 16, "point");
static_assert(sizeof(hkSimdFloat32) == 16, "weight");

// src: PC_PDB_2019 0x1418066b0
void hkGeometryProcessing::generateClusters(const hkArray<hkVector4f, hkContainerHeapAllocator>& data,
    const hkArray<hkSimdFloat32, hkContainerHeapAllocator>* weights, int numClusters,
    hkArray<int, hkContainerHeapAllocator>& clusterIds, int maxIterations)
{
    const int numData = data.getSize();
    clusterIds.setSize(numData);
    for (int i = 0; i < numData; ++i)
        clusterIds[i] = i % numClusters;

    hkArray<hkVector4f> sites;
    sites.setSize(numClusters);
    hkArray<hkSimdFloat32> sums;
    sums.setSize(numClusters);
    hkString::memClear16(sites.begin(), numClusters);
    hkString::memClear16(sums.begin(), numClusters);

    for (int iteration = 0; iteration < maxIterations; ++iteration)
    {
        if (weights)
        {
            for (int i = 0; i < numData; ++i)
            {
                int cluster = clusterIds[i];
                const hkSimdFloat32 weight = (*weights)[i];
                sums[cluster].add(weight);
                sites[cluster].addMul(weight, data[i]);
            }
        }
        else
        {
            for (int i = 0; i < numData; ++i)
            {
                int cluster = clusterIds[i];
                sums[cluster].add(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                sites[cluster].add(data[i]);
            }
        }
        for (int cluster = 0; cluster < numClusters; ++cluster)
        {
            hkSimdFloat32 inverse;
            inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(sums[cluster]);
            sites[cluster].mul(inverse);
            sums[cluster].setZero();
        }
        const hkIntVector one = hkIntVector::getConstant<HK_QUADINT_1>();
        int changes = 0;
        for (int i = 0; i < numData; ++i)
        {
            hkSimdFloat32 minDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            hkIntVector bestCluster;
            bestCluster.splatImmediate32<-1>();
            hkIntVector currentCluster;
            currentCluster.setZero();
            for (int cluster = 0; cluster < numClusters; ++cluster)
            {
                hkVector4f delta;
                delta.setSub(data[i], sites[cluster]);
                hkSimdFloat32 distance = delta.lengthSquared<4>();
                hkVector4fComparison closer = distance.less(minDistance);
                bestCluster.setSelect(closer, currentCluster, bestCluster);
                minDistance.setSelect(closer, distance, minDistance);
                hkIntVector nextCluster;
                nextCluster.setAddS32(one, currentCluster);
                currentCluster = nextCluster;
            }
            if (bestCluster.greaterEqualS32(hkIntVector::getConstant<HK_QUADINT_0>()).anyIsSet())
            {
                hkIntVector oldCluster;
                oldCluster.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(&clusterIds[i]));
                if (!oldCluster.equalS32(bestCluster).allAreSet<hkVector4ComparisonMask::MASK_X>())
                    ++changes;
                bestCluster.store<1>(&clusterIds[i]);
            }
        }
        if (changes == 0)
            break;
    }
}
}   // namespace f4m_1418066b0

// @f4 0x141808870
// hkGeometryProcessing::subdivideGeometry   hkgeometryprocessing.cpp:1047
namespace f4m_141808880 {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;

        void set(int a, int b, int c, int material)
        {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }
    };

    hkArray<hkVector4> m_vertices;
    hkArray<Triangle> m_triangles;
};

namespace hkGeometryProcessingInternals
{
struct HashedEdgeValue
{
    int m_a;
    int m_b;
    int m_vertex;

    HashedEdgeValue() : m_a(-1), m_b(-1), m_vertex(-1) {}

    HashedEdgeValue(int a, int b) : m_a(hkMath::min2(a, b)), m_b(hkMath::max2(a, b)), m_vertex(-1) {}

    bool operator==(const HashedEdgeValue& other) const { return other.m_a == m_a && other.m_b == m_b; }

    int getHash() const { return ((m_a * 423229u) ^ (m_b * 1808033u)) & 0x7fffffff; }
};
}

class hkGeometryProcessing
{
public:
    template <typename T, typename Allocator = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        explicit __forceinline HashTable(int numBuckets) : m_numEntries(0) { setBucketsCount(numBuckets); }

        __forceinline void setBucketsCount(int numBuckets)
        {
            m_buckets.clear();
            m_numEntries = 0;
            m_buckets.setSize(numBuckets);
            for (int i = 0; i < numBuckets; ++i) {
                m_buckets[i].clear();
            }
        }

        T* find(int hash, const T& key)
        {
            hkArray<T, Allocator>& bucket = m_buckets[unsigned(hash) % m_buckets.getSize()];
            const int index = bucket.indexOf(key);
            T* result;
            if (index == -1) {
                result = 0;
            } else {
                result = &bucket[index];
            }
            return result;
        }

        __forceinline T* insert(int hash, const T& value)
        {
            ++m_numEntries;
            hkArray<T, Allocator>& bucket = m_buckets[unsigned(hash) % m_buckets.getSize()];
            bucket.expandOne() = value;
            return &bucket.back();
        }

    private:
        hkArray<hkArray<T, Allocator>, Allocator> m_buckets;
        int m_numEntries;
    };

    static void subdivideGeometry(hkGeometry& geometry);
};

extern "C" const __m128 DAT_143828570;

// src: PC_PDB_2019 0x141808880
void hkGeometryProcessing::subdivideGeometry(hkGeometry& geometry)
{
    using hkGeometryProcessingInternals::HashedEdgeValue;
    HashTable<HashedEdgeValue> edges(geometry.m_triangles.getSize());
    const int numTriangles = geometry.m_triangles.getSize();
    for (int i = 0; i < numTriangles; ++i) {
        hkGeometry::Triangle* children = geometry.m_triangles.expandBy(3);
        hkGeometry::Triangle& triangle = geometry.m_triangles[i];
        int midpoints[3] = {-1, -1, -1};
        const int vertices[3] = {triangle.m_a, triangle.m_b, triangle.m_c};
        for (int current = 0, previous = 2; current < 3; previous = current++) {
            HashedEdgeValue key(vertices[previous], vertices[current]);
            const int hash = key.getHash();
            HashedEdgeValue* edge = edges.find(hash, key);
            if (!edge) {
                key.m_vertex = geometry.m_vertices.getSize();
                hkVector4 midpoint;
                midpoint.setInterpolate(geometry.m_vertices[key.m_a], geometry.m_vertices[key.m_b],
                                        hkSimdReal::convert(DAT_143828570));
                geometry.m_vertices.pushBack(midpoint);
                edge = edges.insert(hash, key);
            }
            midpoints[previous] = edge->m_vertex;
        }
        children[0].set(vertices[0], midpoints[0], midpoints[2], triangle.m_material);
        children[1].set(vertices[1], midpoints[1], midpoints[0], triangle.m_material);
        children[2].set(vertices[2], midpoints[2], midpoints[1], triangle.m_material);
        triangle.m_a = midpoints[0];
        triangle.m_b = midpoints[1];
        triangle.m_c = midpoints[2];
    }
}
}   // namespace f4m_141808880

// @f4 0x141808fc0
// hkGeometryProcessing::laplacianSmoothing   hkgeometryprocessing.cpp:1096
namespace f4m_141808fd0 {
struct hkGeometry : hkReferencedObject {
  struct Triangle {
    int m_a, m_b, m_c, m_material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};
namespace hkgpIndexedMeshDefinitions {
struct Vertex {
  Vertex *m_next, *m_prev;
  union {
    hkUlong m_uid;
    int m_index;
  };
};
struct Triangle {
  Triangle *m_next, *m_prev;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  int m_index;
};
struct Edge {
  Triangle *triangle;
  int index;
  Vertex *start() const { return triangle->m_vertices[index]; }
  Vertex *end() const {
    return triangle->m_vertices[(hkLong(9) >> (2 * index)) & 3];
  }
  static int compareVertices(const Vertex *a, const Vertex *b) {
    return a->m_uid < b->m_uid ? -1 : a->m_uid > b->m_uid ? 1 : 0;
  }
  Edge nextEdge() const {
    Edge e = {triangle, (9 >> (2 * index)) & 3};
    return e;
  }
  Edge nextFace() const {
    Edge e = {triangle->m_next, 0};
    return e;
  }
  bool hasTwin() const { return (triangle->m_links[index] & ~hkUlong(3)) != 0; }
  bool isMaster() const {
    int order = compareVertices(start(), end());
    if (order < 0)
      return true;
    if (order > 0)
      return false;
    return true;
  }
};
} // namespace hkgpIndexedMeshDefinitions
template <class E, class V, class T, class A>
class hkgpAbstractMesh : public hkReferencedObject {
public:
  template <class Item> struct List {
    void *m_allocator;
    Item *m_first;
    int m_size;
  };
  List<V> m_vertices;
  List<T> m_triangles;
  class EdgeIterator {
    void hkgpAbstractMesh_EdgeIterator_next();

  public:
    E m_edge;
    EdgeIterator(E first) : m_edge(first) {
      if (first.triangle && !first.isMaster() && first.hasTwin())
        hkgpAbstractMesh_EdgeIterator_next();
    }
    operator const void *() const { return m_edge.triangle ? this : 0; }
    void operator++() { hkgpAbstractMesh_EdgeIterator_next(); }
  };
  EdgeIterator getEdgeIterator() const {
    E first = {m_triangles.m_first, 0};
    return EdgeIterator(first);
  }
};
class hkgpIndexedMesh
    : public hkgpAbstractMesh<
          hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex,
          hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator> {
public:
  char m_mapsAndSets[0x50];
  hkgpIndexedMesh();
  virtual ~hkgpIndexedMesh();
  void appendFromGeometry(const hkGeometry &);
};
typedef hkgpAbstractMesh<
    hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex,
    hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>
    Mesh;

// @f4-second-body 0x14180ff80
template <> void Mesh::EdgeIterator::hkgpAbstractMesh_EdgeIterator_next() {
  if (!m_edge.triangle)
    return;
  do {
    do {
      m_edge = m_edge.nextEdge();
    } while (m_edge.index && !m_edge.isMaster() && m_edge.hasTwin());
    if (m_edge.index && (m_edge.isMaster() || !m_edge.hasTwin()))
      return;
    m_edge = m_edge.nextFace();
  } while (m_edge.triangle && !m_edge.isMaster() && m_edge.hasTwin());
}

extern const hkVector4f DAT_143828470;

class hkGeometryProcessing {
public:
  static void laplacianSmoothing(hkGeometry &, int, float);
};

// src: PC_PDB_2019 0x141808fd0
void hkGeometryProcessing::laplacianSmoothing(hkGeometry &geometry,
                                              int iterations, float factor) {
  hkArray<hkVector4f> vertices;
  vertices.setSize(geometry.m_vertices.getSize(), DAT_143828470);
  hkArray<int> counts;
  counts.setSize(geometry.m_vertices.getSize(), 0);
  hkgpIndexedMesh mesh;
  mesh.appendFromGeometry(geometry);
  hkSimdFloat32 blend = hkSimdFloat32::fromFloat(factor);

  for (int n = 0; n < iterations; ++n) {
    for (Mesh::EdgeIterator it = mesh.getEdgeIterator(); it; ++it) {
      const hkgpIndexedMeshDefinitions::Edge &edge = it.m_edge;
      vertices[edge.start()->m_index].add(geometry.m_vertices[edge.end()->m_index]);
      ++counts[edge.start()->m_index];
      vertices[edge.end()->m_index].add(geometry.m_vertices[edge.start()->m_index]);
      ++counts[edge.end()->m_index];
    }

    hkArray<hkVector4f> &sums = vertices;
    hkArray<int> &neighborCounts = counts;
    hkArray<hkVector4f> &positions = geometry.m_vertices;
    for (int i = 0; i < sums.getSize(); ++i) {
      if (neighborCounts[i] > 0) {
        hkVector4f &sum = sums[i];
        hkSimdFloat32 degree;
        degree.setFromInt32(neighborCounts[i]);
        hkSimdFloat32 scale;
        scale.setReciprocal(degree);
        sum.mul(scale);
        positions[i].setInterpolate(positions[i], sums[i], blend);
        neighborCounts[i] = 0;
        sums[i].setZero();
      }
    }
  }
}
}   // namespace f4m_141808fd0

// @f4 0x14180bd70
// hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>::HashTable<hkGeometryProcessingInternals::HashedEdgeValue,hkContainerHeapAllocator>   hkgeometryprocessing.h:98
namespace f4m_14180bd80 {
namespace hkGeometryProcessingInternals
{
    // An edge key and the value stored for it (12 bytes).
    struct HashedEdgeValue
    {
        int m_vertexA;
        int m_vertexB;
        int m_value;
    };
}

struct hkGeometryProcessing
{
    // A table of buckets, each an array of the items whose hash falls into it.
    template <typename T, typename ALLOCATOR>
    struct HashTable
    {
        HashTable(int numBuckets);

        hkArray<hkArray<T, ALLOCATOR>, ALLOCATOR> m_buckets;
        int m_numItems;
    };
};

// src: PC_PDB_2019 0x14180bd80
template <typename T, typename ALLOCATOR>
hkGeometryProcessing::HashTable<T, ALLOCATOR>::HashTable(int numBuckets) : m_numItems(0)
{
    m_buckets.clear();
    m_numItems = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; i++)
    {
        m_buckets[i].clear();
    }
}

template struct hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>;
}   // namespace f4m_14180bd80

// @f4 0x14180c3e0
// hkcdTreeQueriesStacks::Dynamic<64,unsigned int>::~Dynamic<64,unsigned int>   hkcdtreequeriesstacks.inl:62
namespace f4m_14180c3f0 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x14180c3f0
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_14180c3f0
{
	char m_pad[4];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			A& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_pLocal;
	int m_iLocalSize;

	~hkLocalArray()
	{
		if (m_pLocal == this->m_data)
			this->m_size = 0;

		hkLifoAllocator::free(m_pLocal, m_iLocalSize * (int)sizeof(T));
	}
};

template class hkLocalArray<Elem_14180c3f0>;
}   // namespace f4m_14180c3f0

// @f4 0x14180c4a0
// hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>::~Dynamic<64,unsigned __int64>   hkcdtreequeriesstacks.inl:62
namespace f4m_14180c4b0 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x14180c4b0
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_14180c4b0
{
	char m_pad[8];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			A& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_pLocal;
	int m_iLocalSize;

	~hkLocalArray()
	{
		if (m_pLocal == this->m_data)
			this->m_size = 0;

		hkLifoAllocator::free(m_pLocal, m_iLocalSize * (int)sizeof(T));
	}
};

template class hkLocalArray<Elem_14180c4b0>;
}   // namespace f4m_14180c4b0

// @f4 0x14180cbd0
// hkLocalArray<unsigned __int64>::~hkLocalArray<unsigned __int64>   hklocalarray.h:54
namespace f4m_14180cbe0 {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14180cbe0
template <>
hkLocalArray<unsigned __int64>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_14180cbe0
