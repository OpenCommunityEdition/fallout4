#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>

// @f4 0x141980b50
// hkArrayUtil::constructWithArray<hkgpConvexHullImpl::Vertex>   hkarrayutil.inl:52
namespace f4m_141980b60 {
class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkgpConvexHull
{
public:
    struct Vertex
    {
    };
};

struct hkgpAbstractMeshDefinitions
{
    // List item: the links belong to the owning list and are not copied by assignment.
    template<typename T, typename BASE>
    struct Vertex : public BASE
    {
        Vertex() {}
        Vertex(const Vertex&) {}
        Vertex& operator=(const Vertex&) { return *this; }

        T* m_prev;
        T* m_next;
    };
};

class hkgpConvexHullImpl
{
public:
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
};

class hkArrayUtil
{
public:
    // Copy-constructs n objects in place from tcopy[0..n).
    // src: PC_PDB_2019 0x141980b60
    template<typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<false>)
    {
        for (int i = 0; i < n; ++i)
        {
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
        }
    }
};

template void hkArrayUtil::constructWithArray<hkgpConvexHullImpl::Vertex>(hkgpConvexHullImpl::Vertex* t, int n, const hkgpConvexHullImpl::Vertex* tcopy,
                                                                         hkTrait::TraitBool<false>);
}   // namespace f4m_141980b60

// @f4 0x141980d70
// hkAlgorithm::quickSort<hkgpConvexHullImpl::Vertex,hkAlgorithm::less<hkgpConvexHullImpl::Vertex> >   hksort.inl:143
namespace f4m_141980d80 {
// src: PC_PDB_2019 0x141980d80
// hkAlgorithm::quickSort<hkgpConvexHullImpl::Vertex, hkAlgorithm::less<hkgpConvexHullImpl::Vertex>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

class hkgpConvexHullImpl
{
public:
	struct Vertex
	{
	};
};

template void hkAlgorithm::quickSort<hkgpConvexHullImpl::Vertex, hkAlgorithm::less<hkgpConvexHullImpl::Vertex>>(hkgpConvexHullImpl::Vertex* pArr, int iSize, hkAlgorithm::less<hkgpConvexHullImpl::Vertex> cmpLess);
}   // namespace f4m_141980d80

// @f4 0x141980d90
// hkAlgorithm::quickSortRecursive<hkgpConvexHullImpl::Vertex,hkAlgorithm::less<hkgpConvexHullImpl::Vertex> >   hksort.inl:92
namespace f4m_141980da0 {
// src: PC_PDB_2019 0x141980da0

namespace hkgpConvexHullImpl {
struct HullVertexNodeBase {
    void* m_next;
    void* m_prev;
    __forceinline void operator=(const HullVertexNodeBase&) {}
};

struct HullVertex : public HullVertexNodeBase {
    hkVector4f m_source;
    int m_x[3];
    float m_scratch;
    int m_refs;
    int m_index;

    __forceinline int operator<(const HullVertex& o) const {
        for (int k = 0; k < 3; ++k) {
            if (m_x[k] < o.m_x[k]) return 1;
            if (m_x[k] > o.m_x[k]) return 0;
        }
        return 0;
    }
};
}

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
}

typedef hkAlgorithm::less<hkgpConvexHullImpl::HullVertex> CmpFn_t;

template <>
void hkAlgorithm::quickSortRecursive<hkgpConvexHullImpl::HullVertex, CmpFn_t>(
    hkgpConvexHullImpl::HullVertex* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hkgpConvexHullImpl::HullVertex str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hkgpConvexHullImpl::HullVertex* pi = pArr + i;
                hkgpConvexHullImpl::HullVertex* pj = pArr + j;
                __declspec(align(16)) hkgpConvexHullImpl::HullVertex zal;
                zal = *pi;
                *pi = *pj;
                *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace f4m_141980da0

// @f4 0x1419815e0
// hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle,hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpConvexHull::Vertex,hkGeometryProcessing::PoolAllocator<hkgpConvexHullImp   hkgpabstractmesh.inl:50
namespace f4m_1419815f0 {
// src: PC_PDB_2019 0x1419815f0 (declaration types; members are read and written at byte offsets)

uint8_t* hkGeometryProcessing_PoolAllocator_allocateNewPool(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate(uint8_t* self)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x1000) == (uint64_t)0)) {
            r1 = hkGeometryProcessing_PoolAllocator_allocateNewPool(self);
            v0 = r1;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        r2 = hkGeometryProcessing_PoolAllocator_allocateNewPool(self);
        v1 = r2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0x1000);
        *(uint64_t*)(v1 + 0x1000) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x70) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0x1018) = (*(uint32_t*)(v1 + 0x1018) + 1);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x58) = 0xffffffffu;
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x64) = 0xffffffffu;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace f4m_1419815f0

// @f4 0x141981660
// hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpConvexHull::Vertex,hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl:   hkgpabstractmesh.inl:50
namespace f4m_141981670 {
int64_t hkGeometryProcessing_PoolAllocator_allocateNewPool_2(void);

void Help_1(int64_t * pl1, int64_t * a1)
{
    *pl1 = *(a1 + 1);
    if (a1[1]) {
        *(int64_t **)(a1[1] + 8) = pl1;
    }
    ++*(uint32_t *)((((uint8_t *)a1)) + 0x10);
    *(a1 + 1) = (int64_t)pl1;
}

int64_t * hkgpAbstractMeshDefinitions_List_allocate_2(int64_t *a1)
{
    int64_t * __restrict ret_p2;
    
    {
      int64_t l2;

      l2 = *a1;
      if ((l2 == 0) || (*(int64_t *)(0xa00 + l2) == 0)) {
          l2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_2();
      }
      if (l2 != 0) {
          int64_t *pl1;
          pl1 = *(int64_t **)(0xa00 + l2);
          *(int64_t *)(l2 + 0xa00) = *pl1;
          pl1[8] = l2;
          ++*(uint32_t *)((bool *)l2 + 0xa18);
          *(uint32_t *)((bool *)pl1 + 0x2c) = 0;
          *(uint32_t *)((char *)pl1 + 0x34) = 0xffffffff;
          (&*(1 + pl1))[0] = 0;
          Help_1(pl1, a1);
          { ret_p2 = pl1; goto exit_p2; }
      }
    }
    ret_p2 = (int64_t *)0x0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_141981670

// @f4 0x1419816e0
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle,32,hkContainerHeapAllocator>::allocate   hkgeometryprocessing.h:178
namespace f4m_1419816f0 {
struct Node_1419816f0
{
    Node_1419816f0* next;    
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
    int32_t unk58;           
    int32_t unk5c;           
    int32_t unk60;           
    int32_t unk64;           
    int32_t unk68;           
    int32_t unk6c;           
    void* owner;             
};

struct PoolBlock_1419816f0
{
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
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    uint64_t unk70;  
    uint64_t unk78;  
};

struct Pool_1419816f0
{
    PoolBlock_1419816f0 block000;  
    PoolBlock_1419816f0 block080;  
    PoolBlock_1419816f0 block100;  
    PoolBlock_1419816f0 block180;  
    PoolBlock_1419816f0 block200;  
    PoolBlock_1419816f0 block280;  
    PoolBlock_1419816f0 block300;  
    PoolBlock_1419816f0 block380;  
    PoolBlock_1419816f0 block400;  
    PoolBlock_1419816f0 block480;  
    PoolBlock_1419816f0 block500;  
    PoolBlock_1419816f0 block580;  
    PoolBlock_1419816f0 block600;  
    PoolBlock_1419816f0 block680;  
    PoolBlock_1419816f0 block700;  
    PoolBlock_1419816f0 block780;  
    PoolBlock_1419816f0 block800;  
    PoolBlock_1419816f0 block880;  
    PoolBlock_1419816f0 block900;  
    PoolBlock_1419816f0 block980;  
    PoolBlock_1419816f0 blocka00;  
    PoolBlock_1419816f0 blocka80;  
    PoolBlock_1419816f0 blockb00;  
    PoolBlock_1419816f0 blockb80;  
    PoolBlock_1419816f0 blockc00;  
    PoolBlock_1419816f0 blockc80;  
    PoolBlock_1419816f0 blockd00;  
    PoolBlock_1419816f0 blockd80;  
    PoolBlock_1419816f0 blocke00;  
    PoolBlock_1419816f0 blocke80;  
    PoolBlock_1419816f0 blockf00;  
    PoolBlock_1419816f0 blockf80;  
    Node_1419816f0* head;          
    uint64_t unk1008;              
    uint64_t unk1010;              
    uint32_t count;                
};

struct Owner_1419816f0
{
    Pool_1419816f0* pool;  
};

Pool_1419816f0* hkGeometryProcessing_PoolAllocator_allocateNewPool(Owner_1419816f0* owner);

Node_1419816f0* hkGeometryProcessing_PoolAllocator_allocate(Owner_1419816f0* owner)
{
    Pool_1419816f0* pool = owner->pool;
    if (!pool || !pool->head)
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool(owner);
    if (pool)
    {
        Node_1419816f0* node = pool->head;
        pool->head = node->next;
        node->owner = pool;
        ++pool->count;
        node->unk58 = -1;
        node->unk64 = -1;
        return node;
    }
    return 0;
}
}   // namespace f4m_1419816f0

// @f4 0x141981740
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex,32,hkContainerHeapAllocator>::allocate   hkgeometryprocessing.h:178
namespace f4m_141981750 {
struct Manager_141981750;

struct Node_141981750
{
    Node_141981750* next;             
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint32_t unk28;                   
    uint32_t unk2c;                   
    uint32_t unk30;                   
    uint32_t unk34;                   
    uint32_t unk38;                   
    uint32_t unk3c;                   
    Manager_141981750* owner;         
};

struct Manager_141981750
{
    uint8_t unk00[0xa00];             
    Node_141981750* freeList;         
    uint8_t unkA08[0x10];             
    uint32_t count;                   
};

struct Holder_141981750
{
    Manager_141981750* manager;       
};

Manager_141981750* hkGeometryProcessing_PoolAllocator_allocateNewPool_2();

Node_141981750* hkGeometryProcessing_PoolAllocator_allocate_2(Holder_141981750* holder)
{
    Manager_141981750* manager = holder->manager;

    if (manager == 0 || manager->freeList == 0)
        manager = hkGeometryProcessing_PoolAllocator_allocateNewPool_2();

    if (manager != 0)
    {
        Node_141981750* node = manager->freeList;
        manager->freeList = node->next;
        node->owner = manager;
        ++manager->count;
        node->unk2c = 0;
        node->unk34 = 0xffffffff;
        return node;
    }
    return 0;
}
}   // namespace f4m_141981750

// @f4 0x1419817a0
// hkgpConvexHullImpl::clearHorizon   hkgpconvexhullinternals.h:784
namespace f4m_1419817b0 {
class hkgpConvexHullImpl {
public:
  struct Vertex;
  struct Triangle;
  template <class T, int N> struct Pool {
    char m_blocks[N];
    void *m_free;
    Pool *m_prev, *m_next;
    int m_used;
  };
  typedef Pool<Vertex, 0xa00> VertexPool;
  typedef Pool<Triangle, 0x1000> TrianglePool;
  template <class T, class P> struct Storage {
    struct Item {
      __declspec(align(16)) char m_object[(sizeof(T) + 15) & ~15];
      P *m_pool;
    };
    P *m_pool;
    T *m_first;
    int m_count;
    __forceinline void release(T *p) {
      T *next = p->m_next, *previous = p->m_prev;
      if (next)
        next->m_prev = previous;
      if (previous)
        previous->m_next = next;
      else
        m_first = next;
      --m_count;
      P *pool = reinterpret_cast<Item *>(p)->m_pool;
      if (!--pool->m_used) {
        if (pool->m_prev)
          pool->m_prev->m_next = pool->m_next;
        else
          m_pool = pool->m_next;
        if (pool->m_next)
          pool->m_next->m_prev = pool->m_prev;
        hkContainerHeapAllocator().get(this).blockFree(pool, sizeof(P));
      }
    }
  };
  struct Edge;
  char m_config[16];
  void *m_hull;
  struct Mesh {
    void *vtable;
    hkUint32 referenceInfo[2];
    Storage<Vertex, VertexPool> vertices;
    Storage<Triangle, TrianglePool> triangles;
  } m_mesh;
  char m_geometryProperties[0x1e0 - 0x58];
  int m_dimensions, m_pid;
  void clearHorizon(const Vertex &, const Edge &, Edge &);
};
struct hkgpConvexHullImpl::Vertex {
  Vertex *m_next, *m_prev;
  hkVector4f m_source;
  int m_x[3];
  float m_scratch;
  int m_refs, m_index;
};
struct hkgpConvexHullImpl::Triangle {
  Triangle *m_next, *m_prev;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  struct HullPlane {
    int m_c[3];
    hkInt64 m_d;
    int m_index;
    hkInt64 distance(const Vertex &v) const {
      return hkInt64(m_c[0]) * v.m_x[0] + hkInt64(m_c[1]) * v.m_x[1] +
             hkInt64(m_c[2]) * v.m_x[2] + m_d;
    }
  } m_plane;
  int m_pid, m_index;
};
struct hkgpConvexHullImpl::Edge {
  Triangle *m_triangle;
  int m_index;
  Edge Next() const {
    Edge e;
    e.m_triangle = m_triangle;
    e.m_index = (9 >> (m_index * 2)) & 3;
    return e;
  }
  Edge Prev() const {
    Edge e;
    e.m_triangle = m_triangle;
    e.m_index = (18 >> (m_index * 2)) & 3;
    return e;
  }
  Edge Adjacent() const {
    hkUlong p = m_triangle->m_links[m_index];
    Edge e;
    e.m_index = int(p) & 3;
    e.m_triangle = reinterpret_cast<Triangle *>(p & ~hkUlong(3));
    return e;
  }
  void Unlink() const {
    if (m_triangle->m_links[m_index] & ~hkUlong(3)) {
      Edge other = Adjacent();
      other.m_triangle->m_links[other.m_index] = 0;
    }
    m_triangle->m_links[m_index] = 0;
  }
};

// src: PC_PDB_2019 0x1419817b0
void hkgpConvexHullImpl::clearHorizon(const Vertex &vertex, const Edge &root,
                                      Edge &horizon) {
  if (!root.m_triangle || root.m_triangle->m_pid == m_pid)
    return;
  root.m_triangle->m_pid = m_pid;
  if (root.m_triangle->m_plane.distance(vertex) >= 0) {
    clearHorizon(vertex, root.Adjacent(), horizon);
    clearHorizon(vertex, root.Next().Adjacent(), horizon);
    clearHorizon(vertex, root.Prev().Adjacent(), horizon);
    root.Unlink();
    root.Next().Unlink();
    root.Prev().Unlink();
    Triangle *face = root.m_triangle;
    for (int i = 0; i < 3; ++i) {
      const int &references = face->m_vertices[i]->m_refs;
      --face->m_vertices[i]->m_refs;
      if (!references)
        m_mesh.vertices.release(face->m_vertices[i]);
    }
    m_mesh.triangles.release(face);
  } else
    horizon = root;
}
}   // namespace f4m_1419817b0

// @f4 0x141981ac0
// hkgpConvexHullImpl::computeProjectionPlane   hkgpconvexhullinternals.h:601
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141981ad0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkgpConvexHullImpl
{
public:
    void computeProjectionPlane(const hkVector4f* points, int numPoints, hkVector4f& plane);
};

// src: PC_PDB_2019 0x141981ad0
void hkgpConvexHullImpl::computeProjectionPlane(const hkVector4f* points, int numPoints, hkVector4f& plane)
{
    hkSimdFloat32 areaSquaredThreshold;
    areaSquaredThreshold.setFromFloat(1.0e-5f);
    plane.setZero();
    hkSimdFloat32 bestAreaSquared;
    bestAreaSquared.setZero();

    for (int i = 0; i < numPoints; ++i) {
        const hkVector4f origin = points[i];
        for (int j = i + 1; j < numPoints; ++j) {
            hkVector4f edgeAB;
            edgeAB.setSub(points[j], origin);
            for (int k = j + 1; k < numPoints; ++k) {
                hkVector4f edgeAC;
                edgeAC.setSub(points[k], origin);
                hkVector4f normal;
                normal.setCross(edgeAB, edgeAC);
                const hkSimdFloat32 areaSquared = normal.lengthSquared<3>();
                if (areaSquared.isGreater(bestAreaSquared)) {
                    plane = normal;
                    bestAreaSquared = areaSquared;
                    if (areaSquared.isGreater(areaSquaredThreshold)) {
                        i = j = k = numPoints;
                    }
                }
            }
        }
    }

    if (!plane.normalizeIfNotZero<3>()) {
        plane = hkVector4f::getConstant<HK_QUADREAL_1000>();
    }
    plane.setW(-plane.dot<3>(points[0]));
}
}   // namespace f4m_141981ad0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141981ce0
// hkArrayBase<hkgpConvexHullImpl::Vertex>::copy   hkarray.inl:99
namespace f4m_141981cf0 {
class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkgpConvexHull
{
public:
    struct Vertex
    {
    };
};

struct hkgpAbstractMeshDefinitions
{
    // List item: the links belong to the owning list and are not copied by assignment.
    template<typename T, typename BASE>
    struct Vertex : public BASE
    {
        Vertex& operator=(const Vertex&) { return *this; }

        T* m_prev;
        T* m_next;
    };
};

class hkgpConvexHullImpl
{
public:
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
};

template<typename T>
class hkArrayBase
{
public:
    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x141981cf0
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpConvexHullImpl::Vertex>::copy(hkgpConvexHullImpl::Vertex* dst, const hkgpConvexHullImpl::Vertex* src, int n);
}   // namespace f4m_141981cf0

// @f4 0x141983830
// hkgpConvexHullImpl::insert   hkgpconvexhullinternals.h:732
namespace f4m_141983840 {
namespace hkGeometryProcessing
{
    template<class T, int N, class Alloc>
    struct PoolAllocator
    {
        struct Item
        {
            __declspec(align(16)) unsigned char m_data[sizeof(T)];
            __declspec(align(16)) void* m_pool;
        };
        struct Pool
        {
            Item m_items[N];
            Item* m_free;
            Pool* m_links[2];
            int m_used;
        };
        Pool* m_firstPool;

        inline T* allocate()
        {
            Pool* p = m_firstPool;
            if (!p || !p->m_free)
                p = allocateNewPool();
            if (p)
            {
                Item* item = p->m_free;
                p->m_free = *reinterpret_cast<Item**>(item->m_data);
                item->m_pool = p;
                ++p->m_used;
                return new (item->m_data) T();
            }
            return 0;
        }
    private:
        Pool* allocateNewPool();
    };
}

namespace hkgpAbstractMeshDefinitions
{
    template<class T, class Base, class Pool = hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >
    struct List
    {
        struct Item : Base
        {
            T* m_next;
            T* m_prev;
            inline void operator=(const Item&) {}
        };
        Pool m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned m_uid;

        T* allocate();
        inline T* allocateInline()
        {
            T* t = m_allocator.allocate();
            if (t)
            {
                t->m_prev = 0;
                t->m_next = m_used;
                if (m_used) m_used->m_prev = t;
                ++m_numUsed;
                m_used = t;
            }
            return t;
        }
    };

    template<class V, class B>
    struct Vertex : List<V, B>::Item {};

    template<class T, class B, class P>
    struct Triangle : List<T, B>::Item
    {
        P m_vertices[3];
        hkUint64 m_links[3];
    };
}

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        bool m_allowLowerDimensions;
        bool m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        bool m_setSourceIndices;
        bool m_buildIndices;
        bool m_buildMassProperties;
        bool m_sortInputs;
        bool m_internalInputs;
        bool m_checkForDegeneratedMassProperties;
        bool m_ensurePlaneEnclosing;
    };
    struct Vertex {};
    struct Triangle {};
};

template<class E, class V, class T, class Alloc>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef typename hkgpAbstractMeshDefinitions::List<V, hkgpConvexHull::Vertex>::Item Item;
    hkgpAbstractMeshDefinitions::List<V, Item> m_vertices;
    hkgpAbstractMeshDefinitions::List<T, Item> m_triangles;
};

namespace hkgpTopology
{
    template<class E, class V, class T, class P>
    struct Edge
    {
        T* m_triangle;
        unsigned m_index;
    };
}

class hkFourTransposedPointsf;

class hkgpConvexHullImpl
{
public:
    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;

        Vertex() : m_scratch(0.0f), m_index(-1) {}
    };

    struct Plane
    {
        int m_c[3];
        hkInt64 m_d;
        int m_index;

        Plane() : m_index(-1) {}

        hkInt64 evaluate(const Vertex& x) const
        {
            return hkInt64(m_c[1]) * x.m_x[1] + hkInt64(m_c[2]) * x.m_x[2]
                 + hkInt64(m_c[0]) * x.m_x[0] + m_d;
        }

        __forceinline void set(const Vertex& o, const Vertex& a, const Vertex& b)
        {
            const int ox = o.m_x[0];
            const int oy = o.m_x[1];
            const int oz = o.m_x[2];
            const int ax = a.m_x[0] - ox;
            const int ay = a.m_x[1] - oy;
            const int az = a.m_x[2] - oz;
            const int bx = b.m_x[0] - ox;
            const int by = b.m_x[1] - oy;
            const int bz = b.m_x[2] - oz;
            m_c[0] = bz * ay - by * az;
            m_c[1] = bx * az - bz * ax;
            m_c[2] = by * ax - bx * ay;
            m_d = 0;
            if (m_c[0] | m_c[1] | m_c[2])
            {
                m_d = -(hkInt64(m_c[0]) * o.m_x[0]
                      + hkInt64(m_c[1]) * o.m_x[1]
                      + hkInt64(m_c[2]) * o.m_x[2]);
            }
        }
    };

    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        Plane m_plane;
        int m_pid;
        int m_index;

        Triangle() : m_index(-1) {}

        __forceinline void set(Vertex* v, Vertex* a, Vertex* b)
        {
            m_vertices[0] = v;
            m_vertices[1] = a;
            m_vertices[2] = b;
            m_pid = 0;
            m_index = -1;
            ++v->m_refs;
            ++a->m_refs;
            ++b->m_refs;
            m_plane.set(*v, *a, *b);
        }
    };

    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge(Triangle* t = 0, unsigned side = 0)
        {
            m_triangle = t;
            m_index = side;
        }

        int index() const { return int(m_index); }
        int nextIndex() const { return (9 >> (index() * 2)) & 3; }
        Edge next() const { return Edge(m_triangle, nextIndex()); }
        hkUint64 tag() const { return hkUlong(m_triangle) + m_index; }
        bool linked() const { return (m_triangle->m_links[index()] & ~hkUlong(3)) != 0; }

        Edge opposite() const
        {
            const hkUint64 link = m_triangle->m_links[index()];
            return Edge(reinterpret_cast<Triangle*>(link & ~hkUlong(3)), unsigned(link & 3));
        }

        void nextBoundary()
        {
            Edge e = next();
            while (e.linked())
            {
                e = e.opposite().next();
            }
            *this = e;
        }

        Vertex* start() const { return m_triangle->m_vertices[index()]; }
        Vertex* end() const { return m_triangle->m_vertices[nextIndex()]; }

        void bind(const Edge& other) const
        {
            m_triangle->m_links[index()] = other.tag();
            if (other.m_triangle)
            {
                other.m_triangle->m_links[other.index()] = tag();
            }
        }
    };

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4f> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    int m_dimensions;
    int m_pid;
    unsigned m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;

    __forceinline void initFace(Triangle* face, Vertex* v, const Edge& horizon)
    {
        face->set(v, horizon.end(), horizon.start());
        horizon.bind(Edge(face, 1));
    }

    void clearHorizon(const Vertex& vertex, const Edge& root, Edge& horizon);
    bool insert(const Vertex& x);
};

// src: PC_PDB_2019 0x141983840
bool hkgpConvexHullImpl::insert(const Vertex& x)
{
    Triangle* t = m_mesh.m_triangles.m_used;
    for (; t; t = t->m_next)
    {
        if (t->m_plane.evaluate(x) > 0)
            break;
    }
    if (!t)
        return false;

    Vertex* v = m_mesh.m_vertices.allocate();
    Edge horizon;
    *v = x;
    v->m_refs = 0;
    ++m_pid;

    clearHorizon(*v, Edge(t, 0), horizon);
    while (horizon.linked())
    {
        horizon = horizon.next();
    }

    Triangle* first = 0;
    Triangle* last = 0;
    const hkUint64 start = horizon.tag();
    for (;;)
    {
        horizon.nextBoundary();
        if (start == horizon.tag())
            break;

        Triangle* face = m_mesh.m_triangles.allocateInline();
        initFace(face, v, horizon);
        if (last)
            Edge(last, 0).bind(Edge(face, 2));
        else
            first = face;
        last = face;
    }

    Triangle* face = m_mesh.m_triangles.allocate();
    initFace(face, v, horizon);
    Edge(last, 0).bind(Edge(face, 2));
    Edge(face, 0).bind(Edge(first, 2));
    return true;
}
}   // namespace f4m_141983840

// @f4 0x141983d60
// hkgpConvexHullImpl::makeTriangle   hkgpconvexhullinternals.h:426
namespace f4m_141983d70 {
struct hkgpConvexHullImpl
{
    struct Vertex;
    struct Plane;
    struct Triangle;

    static bool makeTriangle(Vertex* a, Vertex* b, Vertex* c, Triangle* t);
};

struct hkgpConvexHullImpl::Vertex
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    int m_x[3];             // pdb: int[12B] m_x (integer coordinates)
    float m_scratch;
    int m_refs;
    int m_index;
};

struct hkgpConvexHullImpl::Plane
{
    int m_n[3];             // guessed name: integer normal x, y, z
    int iUnknown0C;         // meaning unknown
    int64_t m_d;            // guessed name: plane offset
    uint64_t uiUnknown18;   // meaning unknown
};

struct hkgpConvexHullImpl::Triangle
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    Vertex* m_vertices[3];  // guessed name: corner vertices (base class field)
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    Plane m_plane;
    int m_pid;
    int m_index;
};

// src: PC_PDB_2019 0x141983d70
bool hkgpConvexHullImpl::makeTriangle(Vertex* a, Vertex* b, Vertex* c, Triangle* t)
{
    t->m_vertices[0] = a;
    t->m_vertices[1] = b;
    t->m_vertices[2] = c;
    t->m_pid = 0;
    t->m_index = -1;

    Plane& p = t->m_plane;
    a->m_refs++;
    b->m_refs++;
    c->m_refs++;

    const int ab[3] = { b->m_x[0] - a->m_x[0], b->m_x[1] - a->m_x[1], b->m_x[2] - a->m_x[2] };
    const int ac[3] = { c->m_x[0] - a->m_x[0], c->m_x[1] - a->m_x[1], c->m_x[2] - a->m_x[2] };

    p.m_n[0] = ab[1] * ac[2] - ab[2] * ac[1];
    p.m_n[1] = ab[2] * ac[0] - ab[0] * ac[2];
    p.m_n[2] = ab[0] * ac[1] - ab[1] * ac[0];
    p.m_d = 0;
    if (p.m_n[0] | p.m_n[1] | p.m_n[2])
    {
        p.m_d = -((int64_t)p.m_n[0] * a->m_x[0] + (int64_t)p.m_n[1] * a->m_x[1] + (int64_t)p.m_n[2] * a->m_x[2]);
        return true;
    }
    return false;
}
}   // namespace f4m_141983d70

// @f4 0x141983ed0
// hkgpConvexHullImpl::nextHorizon   hkgpconvexhullinternals.h:774
namespace f4m_141983ee0 {
class hkgpConvexHullImpl {
public:
    struct Triangle {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uintptr_t m_links[3];
    };

    struct Edge {
        Triangle* m_triangle;
        int m_index;

        Edge() {}
        Edge(Triangle* t, int i) : m_triangle(t), m_index(i) {}

        static int ip1mod3(int i) {
            return (9 >> (i + i)) & 3;
        }

        Edge next() const {
            return Edge(m_triangle, ip1mod3(m_index));
        }

        Edge link() const {
            uintptr_t raw = m_triangle->m_links[m_index];
            return Edge(reinterpret_cast<Triangle*>(raw & ~uintptr_t(3)), static_cast<int>(raw & 3));
        }

        bool isBound() const {
            return (m_triangle->m_links[m_index] & ~uintptr_t(3)) != 0;
        }
    };

    static Edge nextHorizon(const Edge& horizon);
};

// src: PC_PDB_2019 0x141983ee0
hkgpConvexHullImpl::Edge hkgpConvexHullImpl::nextHorizon(const Edge& horizon) {
    Edge e;
    e.m_triangle = horizon.m_triangle;
    e.m_index = Edge::ip1mod3(horizon.m_index);
    while (e.isBound()) {
        e = e.link().next();
    }
    return e;
}
}   // namespace f4m_141983ee0

// @f4 0x1419840b0
// hkgpConvexHullImpl::removeTriangle   hkgpconvexhullinternals.h:439
namespace f4m_1419840c0 {
class hkgpConvexHullImpl;
class hkgpConvexHullImpl {
public:
    struct Triangle;
public:
    void removeTriangle(hkgpConvexHullImpl::Triangle * t);
};

extern uint8_t * hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x1419840c0
void hkgpConvexHullImpl::removeTriangle(hkgpConvexHullImpl::Triangle * t)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)t;
    int *v1;
    int64_t v2;
    int64_t *v3;
    int64_t *v4;
    struct { uint8_t *v; } w_v5;
    int64_t v6;

    w_v5.v = a1 + 0x10;
    v6 = 3;
    do {
        v2 = *(int64_t *)w_v5.v;
        v1 = (int *)(v2 + 0x30);
        *v1 = *v1 + -1;
        if (*(int *)(v2 + 0x30) == 0) {
            v3 = *(int64_t **)w_v5.v;
            v2 = *v3;
            v4 = (int64_t *)v3[1];
            if (v2 != 0) {
                *(int64_t **)(v2 + 8) = v4;
            }
            if (v4 != (int64_t *)0x0) {
                *v4 = v2;
            }
            else {
                *(int64_t *)(self + 0x30) = v2;
            }
            *(int *)(self + 0x38) = *(int *)(self + 0x38) + -1;
            v2 = v3[8];
            v1 = (int *)(v2 + 0xa18);
            *v1 = *v1 + -1;
            if (*v1 == 0) {
                if (*(int64_t *)(v2 + 0xa08) != 0) {
                    *(uint64_t *)(*(int64_t *)(v2 + 0xa08) + 0xa10) = *(uint64_t *)(v2 + 0xa10);
                }
                else {
                    *(uint64_t *)(self + 0x28) = *(uint64_t *)(v2 + 0xa10);
                }
                if (*(int64_t *)(v2 + 0xa10) != 0) {
                    *(uint64_t *)(*(int64_t *)(v2 + 0xa10) + 0xa08) = *(uint64_t *)(v2 + 0xa08);
                }
                (*(void (**)(uint8_t * *, int64_t, uint64_t))(hkContainerHeapAllocator_s_alloc + 0x10))(&hkContainerHeapAllocator_s_alloc,v2,0xa20);
            }
        }
        w_v5.v = w_v5.v + 8;
        v6 = v6 + -1;
    } while (v6 != 0);
    v6 = *(int64_t *)a1;
    v3 = *(int64_t **)(a1 + 8);
    if (v6 != 0) {
        *(int64_t **)(v6 + 8) = v3;
    }
    if (v3 != (int64_t *)0x0) {
        *v3 = v6;
    }
    else {
        *(int64_t *)(self + 0x48) = v6;
    }
    *(int *)(self + 0x50) = *(int *)(self + 0x50) + -1;
    v6 = *(int64_t *)(a1 + 0x70);
    v1 = (int *)(v6 + 0x1018);
    *v1 = *v1 + -1;
    if (*v1 == 0) {
        if (*(int64_t *)(v6 + 0x1008) != 0) {
            *(uint64_t *)(*(int64_t *)(v6 + 0x1008) + 0x1010) = *(uint64_t *)(v6 + 0x1010);
        }
        else {
            *(uint64_t *)(self + 0x40) = *(uint64_t *)(v6 + 0x1010);
        }
        if (*(int64_t *)(v6 + 0x1010) != 0) {
            *(uint64_t *)(*(int64_t *)(v6 + 0x1010) + 0x1008) = *(uint64_t *)(v6 + 0x1008);
        }
        (*(void (**)(uint8_t * *, int64_t, uint64_t))(hkContainerHeapAllocator_s_alloc + 0x10))(&hkContainerHeapAllocator_s_alloc,v6,0x1020);
    }
    return;
}
}   // namespace f4m_1419840c0

// @f4 0x141984220
// hkArray<hkgpConvexHullImpl::Vertex,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141984230 {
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
}   // namespace f4m_141984230

// @f4 0x141984250
// hkgpTopology::Edge<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpConvexHullImpl::Triangle,hkgpConvexHullImpl::Vertex *>::unbind   hkgptopology.inl:76
namespace f4m_141984260 {
namespace hkgpConvexHullImpl {
struct Edge;
struct Vertex;
struct Triangle {
    Triangle* previous;
    Triangle* next;
    Vertex* vertices[3];
    uintptr_t links[3];
};
}

namespace hkgpTopology {
template<class E, class V, class T, class P> class Edge {
public:
    T* triangle;
    int index;

    Edge opposite() const {
        uintptr_t link = triangle->links[index];
        Edge other;
        other.index = static_cast<int>(link) & 3;
        other.triangle = reinterpret_cast<T*>(link & ~uintptr_t(3));
        return other;
    }
    void clear() const { triangle->links[index] = 0; }
    void unbind() const;
};
using namespace hkgpConvexHullImpl;
// src: PC_PDB_2019 0x141984260
template<> void Edge<hkgpConvexHullImpl::Edge, Vertex, Triangle, Vertex*>::unbind() const {
    if (opposite().triangle)
        opposite().clear();
    clear();
}
}
}   // namespace f4m_141984260
