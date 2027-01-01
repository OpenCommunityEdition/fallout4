#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include <intrin.h>

// @f4 0x1419ef230
// hkMath::quadCos   hkssemathfuncs.inl:1415
namespace f4m_1419ef240 {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x1419ef240
__m128 quadCos_1419ef240(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace f4m_1419ef240

// @f4 0x1419ef360
// hkMath::cos   hkssemathfuncs.inl:2124
namespace f4m_1419ef370 {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadCosInl_1419ef370(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x1419ef370
namespace hkMath {
float cos_1419ef370(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl_1419ef370(rr));
}

}  // namespace hkMath
}   // namespace f4m_1419ef370

// @f4 0x1419ef9c0
// hkgpCgoInternal::reset   hkgpcgointernals.cpp:188
namespace f4m_1419ef9d0 {
// Private layouts for the Havok geometry optimizer; not in the shared headers yet.
template <typename K, typename V, typename I, int N> struct hkSortedTree {
    char data[0x30];
    void clear(I mode);
};

struct hkgpCgoInternal {
    struct ICustomMetric {
        virtual void slot0();
        virtual void onReset(hkgpCgoInternal* owner);
    };
    struct VertexInfo {
        char data[0x40];
        ~VertexInfo();
    };
    struct EdgeInfo {
        char data[0x20];
    };
    template <typename T> struct Array {
        T* data;
        int size;
        int capacityAndFlags;
        void clear()
        {
            T* elems = data;
            for (int i = size - 1; i >= 0; --i) {
                elems[i].~T();
            }
            size = 0;
        }
    };
    struct TriangleInfo { char data[0x40]; };
    struct Topology {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void clear();
        char body[0x90 - 8];
    };

    char m_config[0x50];
    ICustomMetric* m_cstMetric;
    void* m_geometry;
    Topology m_topology;
    Array<VertexInfo> m_vertices;
    Array<TriangleInfo> m_triangles;
    Array<EdgeInfo> m_edgesStorage;
    hkSortedTree<EdgeInfo*, EdgeInfo, int, 16> m_edgesTree;
    Array<EdgeInfo*> m_invalidEdges;

    void reset();
};

// src: PC_PDB_2019 0x1419ef9d0
void hkgpCgoInternal::reset()
{
    if (m_cstMetric) {
        m_cstMetric->onReset(this);
    }
    m_geometry = 0;
    m_topology.clear();
    m_vertices.clear();
    m_triangles.clear();
    m_invalidEdges.clear();
    m_edgesTree.clear(0);
    m_edgesStorage.clear();
}
}   // namespace f4m_1419ef9d0

// @f4 0x1419f1590
// hkgpCgoInternal::getBestEdge   hkgpcgointernals.cpp:506
namespace f4m_1419f15a0 {
extern float DAT_142cbf224;

struct hkgpCgoInternal
{
    struct EdgeInfo
    {
        char unk00[0x20];
        float m_error;
    };
    struct TreeNode
    {
        EdgeInfo* m_key;
        int m_left;
        int m_right;
        int m_parent;
        int m_pad;
    };
    struct SortedTree
    {
        TreeNode* m_nodes;
        char pad[0xc];
        int m_root;
    };

    char unk00[0x120];
    SortedTree m_edgesTree;

    // src: PC_PDB_2019 0x1419f15a0
    EdgeInfo* getBestEdge();
};

// src: PC_PDB_2019 0x1419f15a0
hkgpCgoInternal::EdgeInfo* hkgpCgoInternal::getBestEdge()
{
    SortedTree* tree = &m_edgesTree;
    if (m_edgesTree.m_root != 0)
    {
        int node = tree->m_root;
        while (node != 0)
        {
            int left = tree->m_nodes[node].m_left;
            if (left == 0)
                break;
            node = left;
        }
        EdgeInfo* best = m_edgesTree.m_nodes[node].m_key;
        if (DAT_142cbf224 > best->m_error)
            return best;
    }
    return 0;
}
}   // namespace f4m_1419f15a0

// @f4 0x1419f15f0
// hkgpCgoInternal::getErrors   hkgpcgointernals.cpp:521
namespace f4m_1419f1600 {
namespace hkAlgorithm {
    template <typename T>
    class less {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <typename T, typename Cmp>
    void quickSortRecursive(T* pArr, int lo, int hi, Cmp cmp);

    template <typename T, typename Cmp>
    inline void quickSort(T* pArr, int iSize, Cmp cmpLess) {
        if (iSize > 1) {
            quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
        }
    }

    template <typename T>
    inline void quickSort(T* pArr, int iSize) {
        quickSort(pArr, iSize, less<T>());
    }
}

struct Item_9f1600 {
    char pad[0x20];
    float m_val;
};

struct Slot_9f1600 {
    Item_9f1600* m_ptr;
    int m_freeIdx;
    int m_pad0;
    hkUint64 m_pad1;
};

struct Obj_9f1600 {
    char pad[0x120];
    hkArray<Slot_9f1600> m_slots;
    int m_firstFree;
    int m_numActive;

    int getFirst() const {
        for (int i = 1; i < m_slots.getSize(); ++i) {
            if (m_slots[i].m_freeIdx != i) {
                return i;
            }
        }
        return 0;
    }

    int getNext(int idx) const {
        if (idx == 0) {
            return 0;
        }
        for (int i = idx + 1; i < m_slots.getSize(); ++i) {
            if (m_slots[i].m_freeIdx != i) {
                return i;
            }
        }
        return 0;
    }

    void collect(hkArray<float>& out) const;
};

void Obj_9f1600::collect(hkArray<float>& out) const {
    out.clear();
    if (m_numActive == 0) {
        return;
    }
    for (int i = getFirst(); i != 0; i = getNext(i)) {
        out.pushBack(m_slots[i].m_ptr->m_val);
    }
    hkAlgorithm::quickSort(out.begin(), out.getSize());
}
}   // namespace f4m_1419f1600

// @f4 0x1419f20f0
// hkgpCgoInternal::updatePlane   hkgpcgointernals.cpp:822
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419f2100 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

struct hkgpIndexedMeshDefinitions
{
    struct IndexedVertex
    {
        unsigned char m_links[0x10];
        int m_index;
    };

    struct Triangle
    {
        unsigned char m_links[0x10];
        IndexedVertex* m_vertices[3];
        unsigned char m_topology[0x18];
        hkUint64 m_index;
        int m_set;
        int m_material;
        int m_flags;
        int m_lidx;
    };
};

class hkGeometry : public hkReferencedObject
{
public:
    hkArray<hkVector4f> m_vertices;
};

class hkgpCgoInternal
{
public:
    void updatePlane(const hkgpIndexedMeshDefinitions::Triangle* triangle);

private:

    struct TriangleInfo
    {
        hkVector4f m_plane;
        unsigned char m_simplificationData[0x30];
    };

    unsigned char m_configuration[0x2c];
    hkBool m_flipPlanes;
    unsigned char m_meshConfiguration[0x2b];
    hkGeometry* m_geometry;
    unsigned char m_simplifierData[0xa0];
    hkArray<TriangleInfo> m_triangles;
};

// src: PC_PDB_2019 0x1419f2100
void hkgpCgoInternal::updatePlane(const hkgpIndexedMeshDefinitions::Triangle* triangle)
{
    const hkVector4f* positions = m_geometry->m_vertices.begin();
    const hkVector4f& first = positions[triangle->m_vertices[0]->m_index];
    TriangleInfo& triangleInfo = m_triangles[static_cast<int>(triangle->m_index)];
    const bool flipPlane = m_flipPlanes;
    hkVector4f edge1;
    hkVector4f edge2;
    edge1.setSub(positions[triangle->m_vertices[1]->m_index], first);
    edge2.setSub(positions[triangle->m_vertices[2]->m_index], first);
    const int rotateXYZ = _MM_SHUFFLE(3, 0, 2, 1);
    const hkQuadFloat32 a = edge1.getQuad();
    const hkQuadFloat32 b = edge2.getQuad();
    const hkQuadFloat32 cross = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(b, b, rotateXYZ), a),
                                          _mm_mul_ps(_mm_shuffle_ps(a, a, rotateXYZ), b));
    hkVector4f plane(_mm_shuffle_ps(cross, cross, rotateXYZ));
    plane.normalize<3>();
    plane.setPlaneConstant(first);
    triangleInfo.m_plane = plane;
    if (flipPlane)
        triangleInfo.m_plane.setNeg<4>(plane);
}
}   // namespace f4m_1419f2100
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419f2220
// hkgpCgoInternal::computeError   hkgpcgointernals.cpp:831
namespace f4m_1419f2230 {
class hkgpCgoInternal
{
public:
	void computeError(const hkArray<hkVector4f, hkContainerHeapAllocator>& planes, const hkVector4f& vertex, hkSimdFloat32& value) const;
};

// src: PC_PDB_2019 0x1419f2230
void hkgpCgoInternal::computeError(const hkArray<hkVector4f, hkContainerHeapAllocator>& planes, const hkVector4f& vertex, hkSimdFloat32& value) const
{
	hkVector4f x; x.setXYZ_W(vertex, hkVector4f::getConstant<HK_QUADREAL_1>());
	hkVector4f maxDistances; maxDistances.setZero();
	const int numPlanes = planes.getSize();
	int i = 0;
	for (; i < numPlanes - 3; i += 4)
	{
		hkVector4f distances;
		hkVector4UtilImpl<hkFloat32>::dot4_4vs4(planes[i + 0], x, planes[i + 1], x, planes[i + 2], x, planes[i + 3], x, distances);
		distances.mul(distances);
		maxDistances.setMax(maxDistances, distances);
	}
	hkSimdFloat32 maxDistance = maxDistances.horizontalMax<4>();
	for (; i < numPlanes; ++i)
	{
		const hkSimdFloat32 distance = planes[i].dot<4>(x);
		maxDistance.setMax(maxDistance, distance * distance);
	}
	value = maxDistance.sqrt();
}
}   // namespace f4m_1419f2230

// @f4 0x1419f24a0
// hkgpCgoInternal::processVertex   hkgpcgointernals.cpp:887
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1419f24b0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkgpCgo {
  struct Config {
    int m_semantic, m_combinator;
    float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio, m_maxAngleDrift;
    float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
    int m_maxVertices;
    hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
    hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
    void *m_tracker;
    int m_solverAccuracy;
    float m_minDistance, m_minConvergence;
    hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
  };
};
struct hkgpCgoInternal : hkgpCgo {
  Config m_config;
  struct ProcessConfig {
    hkArray<int> m_ring;
    hkArray<hkVector4f> m_planes;
    hkSimdFloat32 m_vtxError, m_vertexW;
    int m_edgeIndices[2];
    hkVector4f m_edgeVertices[2];
    int m_action;
    hkSimdFloat32 m_maxError;
    hkVector4f m_vertex;
  };
  struct ProcessedVertex {
    hkVector4f m_vertex;
    hkSimdFloat32 m_error;
    bool m_valid;
  };
  bool checkInside(const hkArray<hkVector4f> &, const hkVector4f &) const;
  void computeError(const hkArray<hkVector4f> &, const hkVector4f &, hkSimdFloat32 &) const;
  bool processVertex(const ProcessConfig &, const hkVector4f &, ProcessedVertex &) const;
};

inline hkSimdFloat32 hkcdPointSegmentDistanceSquared(const hkVector4f &point, const hkVector4f &lineStart,
                                                     const hkVector4f &lineEnd, hkVector4f *projectionOut) {
  hkVector4f delta, origin;
  delta.setSub(lineStart, lineEnd);
  origin.setSub(lineStart, point);
  hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
  fraction.setClampedZeroOne(fraction);
  hkVector4f &projection = origin;
  projection.subMul(delta, fraction);
  hkSimdFloat32 distanceSq = projection.lengthSquared<3>();
  if (projectionOut) {
    hkVector4f onLine;
    onLine.setAdd(point, projection);
    projectionOut->setXYZ_W(onLine, fraction);
  }
  return distanceSq;
}
// src: PC_PDB_2019 0x1419f24b0
bool hkgpCgoInternal::processVertex(const ProcessConfig &pcfg, const hkVector4f &vertexIn,
                                    ProcessedVertex &vertexOut) const {
  const hkSimdFloat32 maxShrink = hkSimdFloat32::fromFloat(m_config.m_maxShrink);
  const hkSimdFloat32 minDistance = hkSimdFloat32::fromFloat(m_config.m_minDistance);
  const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(m_config.m_maxDistance);
  hkVector4f &vertex = vertexOut.m_vertex;
  vertexOut.m_error = pcfg.m_maxError;
  vertexOut.m_vertex = vertexIn;
  vertexOut.m_valid = false;
  if (m_config.m_project && !checkInside(pcfg.m_planes, vertexIn))
    return false;
  if (!m_config.m_proportionalShrinking && !maxShrink.isEqualZero()) {
    hkVector4f projection;
    hkcdPointSegmentDistanceSquared(vertexOut.m_vertex, pcfg.m_edgeVertices[0], pcfg.m_edgeVertices[1],
                                    &projection);
    vertex.setInterpolate(vertex, projection, maxShrink);
  }
  hkSimdFloat32 error;
  computeError(pcfg.m_planes, vertexOut.m_vertex, error);
  if (m_config.m_useAccumulatedError)
    error.add(pcfg.m_vtxError);
  hkSimdFloat32 limit = pcfg.m_maxError;
  switch (m_config.m_semantic) {
  case 1:
    limit.setInterpolate(minDistance, maxDistance, pcfg.m_vertexW);
    break;
  case 2:
    limit = pcfg.m_vertexW;
    break;
  case 3:
    error.mul(pcfg.m_vertexW);
    break;
  case 4:
    error.add(pcfg.m_vertexW);
    break;
  }
  limit.setMin(limit, pcfg.m_maxError);
  if (error < limit) {
    vertexOut.m_error = error;
    vertexOut.m_valid = true;
    if (m_config.m_proportionalShrinking && !maxShrink.isEqualZero()) {
      hkSimdFloat32 amount = (error / limit) * maxShrink;
      amount.setClampedZeroOne(amount);
      hkVector4f projection;
      hkcdPointSegmentDistanceSquared(vertexOut.m_vertex, pcfg.m_edgeVertices[0], pcfg.m_edgeVertices[1],
                                      &projection);
      vertex.setInterpolate(vertex, projection, amount);
    }
  }
  return vertexOut.m_valid;
}
}   // namespace f4m_1419f24b0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419f2790
// hkgpCgoInternal::checkTwist   hkgpcgointernals.cpp:947
namespace f4m_1419f27a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Layouts: PC_PDB_2019 (hkgpCgoInternal, hkgpIndexedMeshDefinitions, hkGeometry, hkgpCgo::Config).
namespace hkGeometryProcessing
{
    template<class T, int N, class Alloc> struct PoolAllocator
    {
        struct Pool;
        Pool* m_firstPool;
    };
    template<class T, class Alloc> struct HashTable
    {
        hkArray<hkArray<T,Alloc>,Alloc> m_buckets;
        int m_numItems;
    };
}
namespace hkgpAbstractMeshDefinitions
{
    template<class T, class Base, class Pool = hkGeometryProcessing::PoolAllocator<T,32,hkContainerHeapAllocator> >
    struct List
    {
        struct Item : Base { T* m_next; T* m_prev; };
        Pool m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned m_uid;
        T* allocate();
    };
    template<class V, class B> struct Vertex : List<V,B>::Item {};
    template<class T, class B, class P> struct Triangle : List<T,B>::Item
    {
        P m_vertices[3];
        hkUint64 m_links[3];
    };
}
namespace hkgpIndexedMeshDefinitions
{
    struct VertexBase {};
    struct BaseTriangle {};
    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex,VertexBase>
    {
        hkUint64 m_index;
        int m_lidx, m_numRefs;
    };
    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle,BaseTriangle,Vertex*>
    {
        hkUint64 m_index;
        int m_set, m_material, m_flags, m_lidx;
    };

}
struct hkGeometry : hkReferencedObject
{
    struct Triangle { int m_a,m_b,m_c,m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
namespace hkcdTriangleUtil
{
    unsigned isDegenerate(const hkVector4f&,const hkVector4f&,const hkVector4f&,const hkSimdFloat32&);
}
struct hkgpCgo
{
    struct Tracker;
    struct Config
    {
        enum VertexSemantic : int;
        enum VertexCombinator : int;
        enum SolverAccuracy : int;
        VertexSemantic m_semantic;
        VertexCombinator m_combinator;
        float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio, m_maxAngleDrift;
        float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
        int m_maxVertices;
        hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
        hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
        Tracker* m_tracker;
        SolverAccuracy m_solverAccuracy;
        float m_minDistance, m_minConvergence;
        hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
    };
};
struct hkgpCgoInternal : hkgpCgo
{
    struct ICustomMetric;
    struct HTriangle
    {
        hkgpIndexedMeshDefinitions::Triangle* m_triangle;
        const hkgpIndexedMeshDefinitions::Triangle* operator->() const { return m_triangle; }
    };
    Config m_config;
    ICustomMetric* m_cstMetric;
    hkGeometry* m_geometry;

    // src: reasoned name (triangle unit normal, inlined twice in checkTwist; no kept copy in the map)
    static inline hkVector4f normal(const hkVector4f* v)
    {
        const hkVector4f origin = v[0];
        hkVector4f a;
        a.setSub(v[1],origin);
        hkVector4f b;
        b.setSub(v[2],origin);
        hkVector4f n;
        n.setCross(a,b);
        n.normalize<3>();
        return n;
    }
    // src: reasoned name (shortest over longest edge length, inlined twice in checkTwist; no kept copy in the map)
    static inline hkSimdFloat32 edgeRatio(const hkVector4f* v)
    {
        hkVector4f a,b,c,sq;
        hkSimdFloat32 aLen, bLen, cLen;
        c.setSub(v[2],v[0]);
        b.setSub(v[1],v[2]);
        a.setSub(v[0],v[1]);
        aLen = a.lengthSquared<3>(); bLen = b.lengthSquared<3>(); cLen = c.lengthSquared<3>();
        sq.set(aLen,bLen,cLen,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkVector4f invLengths;
        invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(sq);
        sq.mul(invLengths);
        const hkSimdFloat32 lo = sq.horizontalMin<3>();
        const hkSimdFloat32 hi = sq.horizontalMax<3>();
        hkSimdFloat32 inv;
        inv.setReciprocal<HK_ACC_23_BIT,HK_DIV_SET_ZERO>(hi);
        return lo*inv;
    }
    bool checkTwist(int index0,int index1,const hkVector4f& vertex,const hkArrayBase<HTriangle>& ring) const;
};
static_assert(sizeof(hkgpCgo::Config)==80 && sizeof(hkGeometry)==48,"input");
static_assert(sizeof(hkgpIndexedMeshDefinitions::Triangle)==88 && sizeof(hkgpIndexedMeshDefinitions::Vertex)==32,"mesh");

// src: PC_PDB_2019 0x1419f27a0
bool hkgpCgoInternal::checkTwist(int index0,int index1,const hkVector4f& vertex,const hkArrayBase<HTriangle>& ring) const
{
    const hkSimdFloat32 degeneratedTolerance = hkSimdFloat32::fromFloat(m_config.m_degenerateTolerance);
    hkSimdFloat32 limit;
    limit.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(),hkSimdFloat32::fromFloat(hkMath::cos(m_config.m_maxAngleDrift)));
    for (int i=0; i<ring.getSize(); ++i)
    {
        hkVector4f orgV[3],newV[3];
        int count = 0;
        // Q14: an unsigned vertex counter gives the game's [offset + face] addressing of m_vertices[j] (int gives [face + offset])
        for (unsigned j=0; j<3; ++j)
        {
            const HTriangle& face = ring[i];
            const int id = int(face->m_vertices[j]->m_index);
            orgV[j] = m_geometry->m_vertices[id];
            newV[j] = orgV[j];
            if (id==index0 || id==index1)
            {
                newV[j] = vertex;
                ++count;
            }
        }
        if (count!=1) continue;
        const bool wasDegenerate = hkcdTriangleUtil::isDegenerate(orgV[0],orgV[1],orgV[2],degeneratedTolerance)!=0;
        const bool isDegenerate = hkcdTriangleUtil::isDegenerate(newV[0],newV[1],newV[2],degeneratedTolerance)!=0;
        if (!wasDegenerate)
        {
            if (isDegenerate) return false;
        }
        else if (!isDegenerate) continue;
        const hkVector4f before = normal(orgV);
        const hkVector4f after = normal(newV);
        if (before.dot<3>(after).isLess(limit)) return false;
        const hkSimdFloat32 minRatio = hkSimdFloat32::fromFloat(m_config.m_minEdgeRatio);
        if (minRatio.isGreaterZero())
        {
            const hkSimdFloat32 original = edgeRatio(orgV);
            const hkSimdFloat32 updated = edgeRatio(newV);
            if (updated.isLess(original) && updated.isLess(minRatio)) return false;
        }
    }
    return true;
}
}   // namespace f4m_1419f27a0

// @f4 0x1419f2dc0
// hkgpCgoInternal::checkInside   hkgpcgointernals.cpp:1012
namespace f4m_1419f2dd0 {
extern const __m128 DAT_143828480;

namespace hkgpCgo { struct Config { unsigned char m_reserved[0x44]; hkReal m_minDistance; }; }
struct hkgpCgoInternal
{
    hkgpCgo::Config m_config;
    bool checkInside(const hkArray<hkVector4f, hkContainerHeapAllocator>& planes,
                     const hkVector4f& vertex) const;
};

// src: PC_PDB_2019 0x1419f2dd0
bool hkgpCgoInternal::checkInside(const hkArray<hkVector4f, hkContainerHeapAllocator>& planes,
                                  const hkVector4f& vertex) const
{
    hkSimdFloat32 minSimd; minSimd.m_real = _mm_load_ps1(&m_config.m_minDistance);
    hkVector4f point;
    point.m_quad = _mm_shuffle_ps(vertex.m_quad, _mm_unpackhi_ps(vertex.m_quad, DAT_143828480), 0xc4);
    hkVector4f minv; minv.setAll(minSimd);
    const int numPlanes = planes.getSize();
    int planeIndex = 0;
    for (hkInt64 i = 0; i < numPlanes - 3; i += 4)
    {
        hkVector4f distances;
        hkVector4Util::dot4_1vs4(point, planes[planeIndex], planes[planeIndex+1],
                                 planes[planeIndex+2], planes[planeIndex+3], distances);
        if (distances.less(minv).anyIsSet()) return false;
        planeIndex += 4;
    }
    for (; planeIndex < numPlanes; ++planeIndex)
    {
        hkSimdFloat32 dot = planes[planeIndex].dot4(point);
        if (dot < minv.getComponent<0>()) return false;
    }
    return true;
}
}   // namespace f4m_1419f2dd0

// @f4 0x1419f3ae0
// hkgpCgoInternal::getEdgeInfo   hkgpcgointernals.cpp:1170
namespace f4m_1419f3af0 {
int64_t hkgpCgoInternal_getEdgeInfo(int64_t argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;
  uint64_t value3;
  int64_t value4;

  value1 = *argument2;
  value4 = (int64_t)(int)argument2[1];
  value2 = *(int64_t *)
           (*(int64_t *)(argument1 + 0x100) + 0x10 +
           (value4 + (int64_t)*(int *)(value1 + 0x40) * 8) * 8);
  if ((value2 == 0) &&
     (value3 = *(uint64_t *)(value1 + 0x28 + value4 * 8) & 0xfffffffffffffffc, value3 != 0)) {
    value2 = *(int64_t *)
             (*(int64_t *)(argument1 + 0x100) + 0x10 +
             ((uint64_t)(*(uint32_t *)(value1 + 0x28 + value4 * 8) & 3) +
             (int64_t)*(int *)(value3 + 0x40) * 8) * 8);
  }
  return value2;
}
}   // namespace f4m_1419f3af0

// @f4 0x1419f3b30
// hkgpCgoInternal::setEdgeInfo   hkgpcgointernals.cpp:1178
namespace f4m_1419f3b40 {
struct Edge
{
    void* m0;
    int m8;
    int m_c;
};

struct EdgeInfo
{
    void* m0;
    void* m8;
};

struct MeshThing
{
    uint8_t pad0[0x40];
    int m40;
};

struct ThisThing
{
    uint8_t pad0[0x100];
    void* m100;
};

void hkgpCgoInternal_setEdgeInfo(ThisThing* apArg1, Edge* apArg2, EdgeInfo* apArg3)
{
    if (apArg3 != 0)
    {
        *apArg3 = *(EdgeInfo*)apArg2;
    }
    __int64 m40 = *(int*)((uint8_t*)apArg2->m0 + 0x40);
    __int64 m8 = apArg2->m8;
    __int64 index = m40 * 8 + m8;
    ((void**)((uint8_t*)apArg1->m100 + 0x10))[index] = apArg3;

    void* element = (uint8_t*)apArg2->m0 + (__int64)apArg2->m8 * 8;
    unsigned __int64 qword = *(unsigned __int64*)((uint8_t*)element + 0x28);
    if ((qword & 0xfffffffffffffffc) != 0)
    {
        MeshThing* ptr = (MeshThing*)(qword & 0xfffffffffffffffc);
        int flags = *(int*)((uint8_t*)element + 0x28) & 3;
        ((void**)((uint8_t*)apArg1->m100 + 0x10))[ptr->m40 * 8 + flags] = 0;
    }
}
}   // namespace f4m_1419f3b40

// @f4 0x1419f3ba0
// hkgpCgoInternal::invalidateEdgeInfo   hkgpcgointernals.cpp:1191
namespace f4m_1419f3bb0 {
struct PtrArray_1419f5d30;

struct Object_1419f3bb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int32_t unk28;
    int32_t unk2c;
};

struct PtrArray_1419f3bb0 {
    Object_1419f3bb0** items;   
    int32_t size;              
    uint32_t sizeAndFlags;     
};

struct Pool_1419f3bb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Owner_1419f3bb0 {
    uint8_t unk000[0x120];
    Pool_1419f3bb0 pool;       
    uint8_t unk150pad[0x150 - 0x120 - 0x20];
    PtrArray_1419f3bb0 array;  
    uint32_t unk158;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PtrArray_1419f5d30*,int32_t);
void hkSortedTree_removeNode(Pool_1419f3bb0* pool, int32_t index);

void hkgpCgoInternal_invalidateEdgeInfo(Owner_1419f3bb0* owner, Object_1419f3bb0* entry)
{
    if (entry == 0)
        return;

    if (entry->unk2c != -1)
        return;

    entry->unk2c = owner->array.size;

    PtrArray_1419f3bb0* array = &owner->array;
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PtrArray_1419f5d30*)array, 8);

    array->items[array->size] = entry;
    ++array->size;

    int32_t index = entry->unk28;
    if (index != 0)
    {
        Pool_1419f3bb0* pool = &owner->pool;
        hkSortedTree_removeNode(pool, index);
        uint32_t freeHead = pool->unk18;
        uint64_t* slot = (uint64_t*)pool->unk00;
        *(uint32_t*)((uint8_t*)slot + index * 24 + 0x10) = freeHead;
        --pool->unk10;
        pool->unk18 = index;
        entry->unk28 = 0;
    }
}
}   // namespace f4m_1419f3bb0

// @f4 0x1419f3c70
// hkgpCgoInternal::removeEdgeInfoFromInvalidQueue   hkgpcgointernals.cpp:1206
namespace f4m_1419f3c80 {
template <class T>
inline void copyElements(T* dst, const T* src, int count)
{
    int n = count; while (n > 0) { *dst++ = *src++; --n; }
}

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    T& back() { return m_data[m_size - 1]; }

    void removeAt(int i)
    {
        m_size--;
        if (m_size != i)
        {
            copyElements(m_data + i, m_data + m_size, 1);
        }
    }
};

struct hkgpCgoInternal
{
    struct EdgeInfo
    {
        uint64_t m_edge[2];
        float m_vertex[4];
        float m_error;
        int m_action;
        int m_nodeIndex;
        int m_invalidIndex;
    };

    uint8_t m_config[80];
    void* m_cstMetric;
    void* m_geometry;
    uint8_t m_topology[144];
    hkArrayBase<void*> m_vertices;
    hkArrayBase<void*> m_triangles;
    hkArrayBase<void*> m_edgesStorage;
    uint8_t m_edgesTree[48];
    hkArrayBase<EdgeInfo*> m_invalidEdges;

    void removeEdgeInfoFromInvalidQueue(EdgeInfo* edgeInfo);
};

// src: PC_PDB_2019 0x1419f3c80
void hkgpCgoInternal::removeEdgeInfoFromInvalidQueue(EdgeInfo* edgeInfo)
{
    if (edgeInfo->m_invalidIndex != -1)
    {
        m_invalidEdges.back()->m_invalidIndex = edgeInfo->m_invalidIndex;
        m_invalidEdges.removeAt(edgeInfo->m_invalidIndex);
        edgeInfo->m_invalidIndex = -1;
    }
}
}   // namespace f4m_1419f3c80

// @f4 0x1419f3cd0
// hkgpCgoInternal::getRing   hkgpcgointernals.cpp:1217
namespace f4m_1419f3ce0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkgpCgoInternal;
struct Object2;

struct hkgpCgoInternal
{
    void getRing(int v0, int v1, void* ring) const;
    uint8_t pad0[0xf0];
    Object2* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void computeUnionOfSortedArray_f(void*, void*, void*);

// src: PC_PDB_2019 0x1419f3ce0
void hkgpCgoInternal::getRing(int v0, int v1, void* ring) const
{
    computeUnionOfSortedArray_f((uint8_t*)&this->mf0->m10 + ((__int64)v0 << 6), (uint8_t*)&this->mf0->m10 + ((__int64)v1 << 6), ring);
}
}   // namespace f4m_1419f3ce0

// @f4 0x1419f4260
// hkcdPointSegmentDistanceSquared   hkcddistancepointline.inl:37
namespace f4m_1419f4270 {
// Same point-segment projection as the verified Havok twin.
hkSimdFloat32 hkcdPointSegmentDistanceSquared_f(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
}   // namespace f4m_1419f4270

// @f4 0x1419f43e0
// computePlaneSafe   hkgpcgointernals.cpp:64
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419f43f0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x1419f43f0
void computePlaneSafe(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                      bool invert, hkVector4f& plane)
{
    hkVector4f edgeAB;
    edgeAB.setSub(b, a);
    hkVector4f edgeAC;
    edgeAC.setSub(c, a);

    hkVector4f normal;
    normal.setCross(edgeAB, edgeAC);
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    if (invert)
        plane.setNeg<4>(plane);
}
}   // namespace f4m_1419f43f0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419f45d0
// projectOnPlanes   hkgpcgointernals.cpp:86
namespace f4m_1419f45e0 {
extern __m128 DAT_143828470;

struct Vector4List_1419f45e0
{
    __m128* data;
    int32_t count;
};

void projectOnPlanes_f(Vector4List_1419f45e0* list, const __m128* input, __m128* output)
{
    __m128 acc = *input;
    int64_t count = list->count;
    if (count > 0)
    {
        __m128* data = list->data;
        __m128 limit = DAT_143828470;
        do
        {
            __m128 v = *data;
            data++;

            __m128 product = _mm_mul_ps(v, acc);
            __m128 swapped = _mm_unpackhi_ps(product, v);
            product = _mm_shuffle_ps(product, swapped, 0xc4);

            __m128 half = _mm_shuffle_ps(product, product, 0x4e);
            half = _mm_add_ps(half, product);
            __m128 quarter = _mm_shuffle_ps(half, half, 0xb1);
            quarter = _mm_add_ps(quarter, half);

            __m128 clamped = _mm_min_ps(limit, quarter);
            acc = _mm_sub_ps(acc, _mm_mul_ps(clamped, v));

            --count;
        } while (count != 0);
    }
    *output = acc;
}
}   // namespace f4m_1419f45e0

// @f4 0x1419f4650
// computeUnionOfSortedArray<hkgpCgoInternal::HTriangle>   hkgpcgointernals.cpp:46
namespace f4m_1419f4660 {
// src: PC_PDB_2019 0x1419f4660

struct hkResult {
    int m_value;

    hkResult() {}
    hkResult(const hkResult& other) : m_value(other.m_value) {}
};

class hkMemoryAllocator {
public:
    int m_unused;
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& allocator, void* data, int capacity, int alignment);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkgpCgoInternal {

struct HTriangle {
    int m_data[4];
};

struct SortedArray {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayCollector {
    SortedArray* m_output;

    ArrayCollector(SortedArray& output) : m_output(&output) {}
};

} // namespace hkgpCgoInternal

using hkgpCgoInternal::SortedArray;
using hkgpCgoInternal::ArrayCollector;

void computeUnionOfSortedArray_2(const SortedArray& a, const SortedArray& b, ArrayCollector& collector);

void computeUnionOfSortedArray_f(const SortedArray& a, const SortedArray& b, SortedArray& output)
{
    int capacity = output.m_capacityAndFlags & 0x3fffffff;
    output.m_size = 0;
    int total = a.m_size + b.m_size;
    if (capacity < total) {
        int newCapacity = total;
        int grown = capacity + capacity;
        if (newCapacity < grown) {
            newCapacity = grown;
        }
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &output.m_data, newCapacity, 8);
    }
    computeUnionOfSortedArray_2(a, b, ArrayCollector(output));
}
}   // namespace f4m_1419f4660

// @f4 0x1419f46e0
// computeUnionOfSortedArray<int>   hkgpcgointernals.cpp:46
namespace f4m_1419f46f0 {
struct HashSlot_1419f5d90;
struct HashTable_1419f5d90;

struct Counter_1419f46f0
{
    int unk00;      
    int unk04;      
    int value;      
};

struct Table_1419f46f0
{
    int unk00;      
    int unk04;      
    int unk08;      
    int count;      
};

struct Slot_1419f46f0
{
    Table_1419f46f0* table;      
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1419f5d90*,void*,HashTable_1419f5d90*,int,int);
void* computeUnionOfSortedArray_3(Counter_1419f46f0* first, Counter_1419f46f0* second, Slot_1419f46f0* slot);

void* computeUnionOfSortedArray_4(Counter_1419f46f0* first, Counter_1419f46f0* second, Table_1419f46f0* table)
{
    int count = table->count;
    table->unk08 = 0;
    int capacity = first->value + second->value;
    count &= 0x3fffffff;

    Slot_1419f46f0 slot;
    if (count < capacity)
    {
        int doubled = count + count;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1419f5d90*)&slot, &hkContainerHeapAllocator_s_alloc, (HashTable_1419f5d90*)table, capacity, 4);
    }

    slot.table = table;
    return computeUnionOfSortedArray_3(first, second, &slot);
}
}   // namespace f4m_1419f46f0

// @f4 0x1419f4770
// computeUnionOfSortedArray<hkgpCgoInternal::HTriangle,hkgpCgoInternal::ArrayCollector<hkgpCgoInternal::HTriangle> >   hkgpcgointernals.cpp:27
namespace f4m_1419f4780 {
namespace hkgpIndexedMeshDefinitions {
struct Triangle {
  char topology[64];
  hkUlong m_index;
};
} // namespace hkgpIndexedMeshDefinitions
namespace hkgpCgoInternal {
struct HTriangle {
  hkgpIndexedMeshDefinitions::Triangle *m_triangle;
};
template <class T> struct ArrayCollector {
  hkArray<T> &m_items;
  void operator()(const T &item) const { m_items.pushBack(item); }
};
} // namespace hkgpCgoInternal
using namespace hkgpCgoInternal;
template <class T, class C>
void computeUnionOfSortedArray(const hkArray<T> &a, const hkArray<T> &b,
                               C &collector);
// src: PC_PDB_2019 0x1419f4780
template <>
void computeUnionOfSortedArray(const hkArray<HTriangle> &a,
                               const hkArray<HTriangle> &b,
                               ArrayCollector<HTriangle> &collector) {
  int i = 0, j = 0;
  const int nb = b.getSize();
  const int na = a.getSize();
  while (i < na && j < nb) {
    const HTriangle &lhs = a[i];
    const HTriangle &rhs = b[j];
    const hkUlong aIndex = lhs.m_triangle->m_index;
    const hkUlong bIndex = rhs.m_triangle->m_index;
    if (aIndex < bIndex) {
      collector(lhs);
      ++i;
    } else if (bIndex < aIndex) {
      collector(rhs);
      ++j;
    } else {
      collector(lhs);
      ++i;
      ++j;
    }
  }
  while (i < na)
    collector(a[i++]);
  while (j < nb)
    collector(b[j++]);
}
}   // namespace f4m_1419f4780

// @f4 0x1419f49d0
// computeUnionOfSortedArray<int,hkgpCgoInternal::ArrayCollector<int> >   hkgpcgointernals.cpp:27
namespace f4m_1419f49e0 {
namespace hkgpCgoInternal
{
template <typename T>
struct ArrayCollector
{
    hkArray<T>* m_array;

    __forceinline void operator()(const T& value)
    {
        m_array->pushBack(value);
    }
};
}

template <typename T, typename Collector>
void computeUnionOfSortedArray(const hkArray<T>& a, const hkArray<T>& b, Collector& collector);

// src: PC_PDB_2019 0x1419f49e0
template <>
void computeUnionOfSortedArray<int, hkgpCgoInternal::ArrayCollector<int> >(
    const hkArray<int>& a, const hkArray<int>& b, hkgpCgoInternal::ArrayCollector<int>& collector)
{
    const int aSize = a.getSize();
    const int bSize = b.getSize();
    int i = 0;
    int j = 0;
    while (i < aSize && j < bSize)
    {
        if (a[i] < b[j])
        {
            collector(a[i]);
            ++i;
        }
        else if (b[j] < a[i])
        {
            collector(b[j]);
            ++j;
        }
        else
        {
            collector(a[i]);
            ++i;
            ++j;
        }
    }

    for (; i < aSize; ++i)
        collector(a[i]);
    for (; j < bSize; ++j)
        collector(b[j]);
}
}   // namespace f4m_1419f49e0

// @f4 0x1419f4e90
// hkAlgorithm::quickSort<hkgpCgoInternal::HTriangle,hkAlgorithm::less<hkgpCgoInternal::HTriangle> >   hksort.inl:143
namespace f4m_1419f4ea0 {
// src: PC_PDB_2019 0x1419f4ea0

class HTriangle {
public:
    void* m_triangle;
};

class Less {
};

extern void hkAlgorithm_quickSortRecursive_4(HTriangle* pArr, int iFirst, int iLast, Less cmpLess);

void hkAlgorithm_quickSort_3(HTriangle* pArr, int iSize, Less cmpLess) {
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_4(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_1419f4ea0

// @f4 0x1419f51b0
// hkAlgorithm::quickSortRecursive<hkgpCgoInternal::HTriangle,hkAlgorithm::less<hkgpCgoInternal::HTriangle> >   hksort.inl:92
namespace f4m_1419f51c0 {
namespace hkgpCgoInternal {

struct Triangle {
    uint64_t uiPad00[8];
    uint64_t uiKey;
};

struct HTriangle {
    Triangle* pTriangle;
};

}

namespace hkAlgorithm {

template <typename T>
struct less {
    bool operator()(const T& arA, const T& arB) const {
        return arA.pTriangle->uiKey < arB.pTriangle->uiKey;
    }
};

void hkAlgorithm_quickSortRecursive_4(
    hkgpCgoInternal::HTriangle* pArr,
    int d,
    int h,
    less<hkgpCgoInternal::HTriangle> cmpLess)
{
    begin:
    int i = h;
    int j = d;
    hkgpCgoInternal::HTriangle str = pArr[(d + h) >> 1];

    do
    {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j)
        {
            if (i != j)
            {
                hkgpCgoInternal::HTriangle zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i)
    {
        hkAlgorithm_quickSortRecursive_4(pArr, d, i, cmpLess);
    }
    if (j < h)
    {
        d = j;
        goto begin;
    }
}

}
}   // namespace f4m_1419f51c0

// @f4 0x1419f5390
// hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::traverseMinMax<hkgpCgoInternal::ErrorCollector>   hksortedtree.inl:224
namespace f4m_1419f53a0 {
extern const float DAT_142cbf224;

namespace hkgpCgoInternal
{
    // src: PDB 1.10.155
    struct EdgeInfo
    {
        char m_edge[0x10];       // hkgpIndexedMeshDefinitions::Edge
        hkVector4f m_vertex;     // midpoint of the edge
        float m_error;           // collapse error
    };

    // src: PDB 1.10.155
    struct ErrorCollector
    {
        hkArray<float, hkContainerHeapAllocator> m_values;
    };
}

// src: PDB 1.10.155
template <typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
    int m_size;
    INDEX m_root;
};

typedef hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16> Tree;

void hkSortedTree_traverseMinMax(const Tree* tree, hkgpCgoInternal::ErrorCollector* functor, int root)
{
    const float maxError = DAT_142cbf224;

    for (;;)
    {
        if (root == 0)
            root = tree->m_root;

        if (root == 0)
            return;

        const Tree::Node& node = tree->m_nodes[root];

        if (node.m_children[0] != 0)
            hkSortedTree_traverseMinMax(tree, functor, node.m_children[0]);

        if (node.m_value->m_error < maxError)
            functor->m_values.pushBack(node.m_value->m_error);

        if (node.m_children[1] == 0)
            return;

        root = node.m_children[1];
    }
}
}   // namespace f4m_1419f53a0

// @f4 0x1419f56c0
// hkgpCgoInternal::ErrorCollector::~ErrorCollector
namespace f4m_1419f56d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419f56d0)

struct hkMemoryAllocator_1419f56d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419f56d0 {
    uint32_t f;
};

template <typename T>
struct hkArray_1419f56d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419f56d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419f56d0<Elem_1419f56d0>;
}   // namespace f4m_1419f56d0

// @f4 0x1419f5830
// hkgpIndexedMesh::EdgeBarrier::operator delete   hkgpindexedmesh.h:122
namespace f4m_1419f5840 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpIndexedMesh_EdgeBarrier_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1419f5840

// @f4 0x1419f5870
// hkgpCgoInternal::ICollapse::operator delete   hkgpcgointernals.h:133
namespace f4m_1419f5880 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkgpCgoInternal_ICollapse_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419f5880

// @f4 0x1419f5c00
// hkgpIndexedMesh::EdgeBarrier::`scalar deleting destructor'
namespace f4m_1419f5c10 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142df14a8[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMesh_EdgeBarrier_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142df14a8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1419f5c10

// @f4 0x1419f5c40
// hkgpCgoInternal::ICollapse::`scalar deleting destructor'
namespace f4m_1419f5c50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142de1458[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpCgoInternal_ICollapse_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142de1458);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace f4m_1419f5c50

// @f4 0x1419f65b0
// hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::insert   hksortedtree.inl:60
namespace f4m_1419f65c0 {
void hkSortedTree_preAllocateNodes(int64_t *a1,int a2);
void hkSortedTree_insertNode(int64_t *a1,int a2);

int32_t hkSortedTree_insert(int64_t *a1,int64_t *a2)
{
  if ((int32_t)a1[3] == 0) {
    hkSortedTree_preAllocateNodes(a1,0x10);
  }
  int32_t i1 = (int32_t)a1[3];
  int64_t nodes = a1[0];
  uint32_t freeIndex = *(uint32_t*)((uint8_t*)nodes + ((int64_t)(int32_t)a1[3] + (int64_t)(int32_t)a1[3] * 2) * 8 + 0x10);
  *(int32_t*)((uint8_t*)a1 + 0x18) = (int32_t)freeIndex;
  *(int64_t*)((uint8_t*)nodes + ((int64_t)i1 + (int64_t)i1 * 2) * 8) = *a2;
  hkSortedTree_insertNode(a1,i1);
  ++*(int32_t*)((uint8_t*)a1 + 0x10);
  return i1;
}
}   // namespace f4m_1419f65c0

// @f4 0x1419f6710
// hkgpIndexedMesh::EdgeBarrier::isBlocked   hkgpindexedmesh.h:125
namespace f4m_1419f6720 {
// src: PC_PDB_2019 0x1419f6720 - only the declarations this function needs.
namespace hkgpIndexedMeshDefinitions {

struct Edge {
    uint64_t data[2];  // size 0x10
};

} // namespace hkgpIndexedMeshDefinitions

namespace hkgpIndexedMesh {

// src: PC_PDB_2019 0x1419f6720 - barrier interface, virtual function slot 1.
struct EdgeBarrier {
    virtual bool isBlocked(hkgpIndexedMeshDefinitions::Edge e) const;
};

} // namespace hkgpIndexedMesh

bool hkgpIndexedMesh::EdgeBarrier::isBlocked(hkgpIndexedMeshDefinitions::Edge e) const // src: PC_PDB_2019 0x1419f6720
{
    return false;
}
}   // namespace f4m_1419f6720

// @f4 0x1419f6800
// hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::remove   hksortedtree.inl:98
namespace f4m_1419f6810 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
};

void hkSortedTree_removeNode(void*, int);

void hkSortedTree_remove(Object* apArg1, int apArg2)
{
    hkSortedTree_removeNode(apArg1, apArg2);
    (*(int*)((uint8_t*)apArg1->m0 + (3 * (__int64)apArg2) * 8 + 0x10)) = apArg1->m18;
    int value2;
    value2 = apArg1->m18;
    apArg1->m18 = apArg2;
    --apArg1->m10;
}
}   // namespace f4m_1419f6810

// @f4 0x1419f6920
// hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::removeNode   hksortedtree.inl:287
namespace f4m_1419f6930 {
// src: PC_PDB_2019 0x1419f6930

struct  hkSortedTreeBase
{
	 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkSortedTreeBase)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkSortedTreeBase)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;

	
	
	
	struct CompareValues
	{
		template <typename T>
		static __forceinline int	compare(const T& a, const T& b) { return a < b ? -1 : (b < a ? 1 : 0); }
	};

	
	struct ComparePointers
	{
		template <typename T>
		static __forceinline int	compare(const T& a, const T& b) { return (*a) < (*b) ? -1 : ((*b) < (*a) ? 1 : 0); }
	};

	
	struct Prng
	{
		
		__forceinline				Prng() { reset(); }
		__forceinline void		reset()	{ m_x=123456789; m_y=234567891; m_z=345678912; m_w=456789123; m_c=0; }
		__forceinline hkUint32	nextUint32();
		__forceinline hkInt32		nextInt32() { return hkInt32(nextUint32() >> 1); }
		
		hkUint32	m_x, m_y, m_z, m_w, m_c;
	};
};


template <typename T, typename COMP = hkSortedTreeBase::CompareValues, typename INDEX = int, int GROWTH = 16>
struct	hkSortedTree : hkSortedTreeBase
{
	 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkSortedTree)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkSortedTree)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;

	
	struct Node
	{
		T		m_value;		
		INDEX	m_children[2];	
		INDEX	m_parent;		
	};	

	
								hkSortedTree(int numNodes = 0) { clear(numNodes); }

	
	__forceinline void					clear(int numNodes = 0);
	
	
	__forceinline int			getSize() const { return m_size; }

	
	__forceinline void					preAllocateNodes(int count);
	
	
	__forceinline INDEX				insert(const T& value);

	
	__forceinline void					update(INDEX nodeIndex);

	
	__forceinline void					update(INDEX nodeIndex, const T& newValue);
	
	
	__forceinline void					remove(INDEX nodeIndex);
	
	
	
	__forceinline void					optimize(int count = 0, int iterations = 1);
	
	
	__forceinline INDEX				find(const T& value) const;

	
	__forceinline INDEX				find(const T& value, INDEX& closest, int& iterations) const;
	
	
	__forceinline INDEX		getRoot() const { return m_root; }
	
	
	__forceinline	const Node&	getNode(INDEX index) const { return m_nodes[index]; }
	
	
	__forceinline	const T&	getValue(INDEX index) const { return getNode(index).m_value; }

	
	__forceinline	T&			getValue(INDEX index) { return m_nodes[index].m_value; }

	
	__forceinline INDEX				getMin() const;
	
	
	__forceinline INDEX				getMax() const;
	
	
	__forceinline INDEX				getFirst() const;
	
	
	__forceinline INDEX				getNext(INDEX nodeIndex) const;

	
	template <typename FUNCTOR>
	__forceinline void					traverseMinMax(FUNCTOR& functor, INDEX root = 0) const;

	
	template <typename FUNCTOR>
	__forceinline void					traverseMaxMin(FUNCTOR& functor, INDEX root = 0) const;

	
	
	
	
	
	__forceinline void					insertNode(INDEX nodeIndex);
	
	
	__forceinline void					removeNode(INDEX nodeIndex);

	
	__forceinline bool					checkIntegrity() const;
	
	hkArray<Node>	m_nodes;	
	int				m_size;		
	INDEX			m_root;		
	INDEX			m_free;		
	Prng			m_prng;		
};










__forceinline hkUint32	hkSortedTreeBase::Prng::nextUint32()
{
	m_y ^= (m_y<<5);
	m_y ^= (m_y>>7);
	m_y ^= (m_y<<22);
	const hkInt32 t = (hkInt32) (m_z + m_w + m_c);
	m_z =	m_w;
	m_c =	t < 0 ? 1 : 0;
	m_w =	(hkUint32) (t & 2147483647);
	m_x +=	1411392427;

	return m_x + m_y + m_w;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void					hkSortedTree<T,COMP,INDEX,GROWTH>::clear(int numNodes)
{
	m_root = 0;
	m_free = 0;
	m_size = 0;
	m_prng.reset();
	m_nodes.clearAndDeallocate();
	m_nodes.expandOne();
	preAllocateNodes(numNodes);
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void	hkSortedTree<T,COMP,INDEX,GROWTH>::preAllocateNodes(int count)
{
	if(count)
	{
		const int	first = m_nodes.getSize();
		const int	last = first + count-1;
		m_nodes.expandBy(count);
		for(int i=first; i< last; ++i)
		{
			m_nodes[i].m_parent			=	i+1;
			m_nodes[i].m_children[0]	=	(INDEX)i;
		}
		m_nodes[last].m_parent		= m_free;
		m_nodes[last].m_children[0]	= (INDEX)last;
		m_free = first;	
	}		
}
	

template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::insert(const T& value)
{
	if(!m_free) preAllocateNodes(GROWTH);

	INDEX	nodeIndex = m_free; m_free = m_nodes[m_free].m_parent;
		
	m_nodes[nodeIndex].m_value = value;

	insertNode(nodeIndex);

	++m_size;

	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void		hkSortedTree<T,COMP,INDEX,GROWTH>::update(INDEX nodeIndex)
{
	;

	removeNode(nodeIndex);
	insertNode(nodeIndex);
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void		hkSortedTree<T,COMP,INDEX,GROWTH>::update(INDEX nodeIndex, const T& newValue)
{
	;

	removeNode(nodeIndex);
	m_nodes[nodeIndex].m_value = newValue;
	insertNode(nodeIndex);
}
	

template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void		hkSortedTree<T,COMP,INDEX,GROWTH>::remove(INDEX nodeIndex)
{
	;

	removeNode(nodeIndex);
		
	m_nodes[nodeIndex].m_parent	=	m_free;
	m_free						=	nodeIndex;
	--m_size;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void		hkSortedTree<T,COMP,INDEX,GROWTH>::optimize(int count, int iterations)
{
	if(count <= 0) count = getSize();

	hkArray<INDEX>	nodes; nodes.reserve(count);
	for(int iteration = 0; iteration < iterations; ++iteration)
	{
		for(int i=0; i<count && m_root; ++i)
		{
			const hkUint32	path = m_prng.nextUint32();
			INDEX			nodeIndex = m_root;
			for(hkUint32 j=0; ;++j)
			{
				const int	side = (path >> (j&31)) & 1;
				const INDEX	next = m_nodes[nodeIndex].m_children[side];
				if(next)
					nodeIndex = next;
				else
					break;
			}
			nodes.pushBackUnchecked(nodeIndex);
			removeNode(nodeIndex);
		}

		while(nodes.getSize())
		{
			const int j = m_prng.nextInt32() % nodes.getSize();
			insertNode(nodes[j]);
			nodes.removeAt(j);
		}
	}
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::find(const T& value) const
{
	INDEX	nodeIndex = m_root;
	while(nodeIndex)
	{
		const Node&	node = m_nodes[nodeIndex];
		const int	comp = COMP::compare(value, node.m_value);
			
		if(comp == 0)		break;
		else if(comp < 0)	nodeIndex = node.m_children[0];
		else				nodeIndex = node.m_children[1];

	}
	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::find(const T& value, INDEX& closest, int& iterations) const
{
	INDEX	nodeIndex = m_root;
	closest		=	nodeIndex;
	iterations	=	0;
	while(nodeIndex)
	{
		++iterations;

		const Node&	node = m_nodes[nodeIndex];
		const int	comp = COMP::compare(value, node.m_value);
			
		if(comp == 0)		break;
		else if(comp < 0)	closest = nodeIndex , nodeIndex = node.m_children[0];
		else				closest = nodeIndex , nodeIndex = node.m_children[1];

	}
	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::getMin() const
{
	INDEX	nodeIndex = m_root;
	while(nodeIndex && m_nodes[nodeIndex].m_children[0]) nodeIndex = m_nodes[nodeIndex].m_children[0];
	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::getMax() const
{
	INDEX	nodeIndex = m_root;
	while(nodeIndex && m_nodes[nodeIndex].m_children[1]) nodeIndex = m_nodes[nodeIndex].m_children[1];
	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX		hkSortedTree<T,COMP,INDEX,GROWTH>::getFirst() const
{
	for(int i=1; i<m_nodes.getSize(); ++i) if(m_nodes[i].m_children[0] != (INDEX)i) return (INDEX)i;
	return 0;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX		hkSortedTree<T,COMP,INDEX,GROWTH>::getNext(INDEX nodeIndex) const
{
	if(nodeIndex)
	{
		for(int i=nodeIndex+1; i<m_nodes.getSize(); ++i) if(m_nodes[i].m_children[0] != (INDEX)i) return (INDEX)i;
	}
	return 0;	
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
template <typename FUNCTOR>
__forceinline void			hkSortedTree<T,COMP,INDEX,GROWTH>::traverseMinMax(FUNCTOR& functor, INDEX root) const
{
	if(!root) root = m_root;
	if(root)
	{
		const Node& node = m_nodes[root];
		if(node.m_children[0]) traverseMinMax(functor, node.m_children[0]);
		functor(root, node.m_value);
		if(node.m_children[1]) traverseMinMax(functor, node.m_children[1]);
	}
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
template <typename FUNCTOR>
__forceinline void			hkSortedTree<T,COMP,INDEX,GROWTH>::traverseMaxMin(FUNCTOR& functor, INDEX root) const
{
	if(!root) root = m_root;
	if(root)
	{
		const Node& node = m_nodes[root];
		if(node.m_children[1]) traverseMaxMin(functor, node.m_children[1]);
		functor(root, node.m_value);
		if(node.m_children[0]) traverseMaxMin(functor, node.m_children[0]);
	}
}
	

template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void	hkSortedTree<T,COMP,INDEX,GROWTH>::insertNode(INDEX nodeIndex)
{
	Node&	node = m_nodes[nodeIndex];
	if(m_root)
	{
		INDEX	parentIndex = m_root;
		for(;;)
		{
			Node&		parent = m_nodes[parentIndex];
			const int	side = COMP::compare(node.m_value, parent.m_value) < 0 ? 0 : 1;
				
			if(parent.m_children[side])
			{
				parentIndex = parent.m_children[side];
			}
			else
			{
				parent.m_children[side]	=	nodeIndex;
				node.m_parent			=	parentIndex;
				break;
			}
		}
	}
	else
	{
		m_root			=	nodeIndex;
		node.m_parent	=	0;
	}
	node.m_children[0] =
	node.m_children[1] = 0;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void	hkSortedTree<T,COMP,INDEX,GROWTH>::removeNode(INDEX nodeIndex)
{
	Node&	node = m_nodes[nodeIndex];
	INDEX	parentIndex = node.m_parent;
	INDEX&	parentRef = parentIndex ? (m_nodes[parentIndex].m_children[0] == nodeIndex ? m_nodes[parentIndex].m_children[0] : m_nodes[parentIndex].m_children[1]) : m_root;
		
	if(node.m_children[0])
	{
		if(node.m_children[1])
		{
			const int	side = m_prng.nextInt32() & 1;
			const int	opp = 1 - side;
				
			INDEX		sideIndex = node.m_children[side];
			while(m_nodes[sideIndex].m_children[opp]) sideIndex = m_nodes[sideIndex].m_children[opp];
				
			m_nodes[sideIndex].m_children[opp]		=	node.m_children[opp];
			m_nodes[node.m_children[opp]].m_parent	=	sideIndex;

			parentRef					=	node.m_children[side];
			m_nodes[parentRef].m_parent	=	parentIndex;
		}
		else
		{
			parentRef					=	node.m_children[0];
			m_nodes[parentRef].m_parent	=	parentIndex;
		}
	}
	else
	{
		if(node.m_children[1])
		{
			parentRef					=	node.m_children[1];
			m_nodes[parentRef].m_parent	=	parentIndex;
		}
		else
		{
			parentRef	=	0;
		}
	}

	node.m_parent		= 0;
	node.m_children[0]	= nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline bool			hkSortedTree<T,COMP,INDEX,GROWTH>::checkIntegrity() const
{
	INDEX		minValue = getFirst();
	INDEX		maxValue = getFirst();
	const char*	error = 0;

	

	for(INDEX i=getFirst(); i && !error; i=getNext(i))
	{
		const Node&	node = m_nodes[i];
		
		if(COMP::compare(node.m_value,m_nodes[minValue].m_value) < 0) minValue = i;
		if(COMP::compare(node.m_value,m_nodes[maxValue].m_value) > 0) maxValue = i;

		if(COMP::compare(m_nodes[find(node.m_value)].m_value , node.m_value) != 0)
			{ error = "Failed to lookup by value."; goto catchError; };
		
		if(node.m_children[0])
		{
			const Node&	c0 = m_nodes[node.m_children[0]];
			if(c0.m_parent != i)
				{ error = "Invalid link with left child."; goto catchError; };
			if(COMP::compare(node.m_value, c0.m_value) < 0)
				{ error = "Invalid left value wrt. parent."; goto catchError; };
		}
		if(node.m_children[1])
		{
			const Node&	c1 = m_nodes[node.m_children[1]];
			if(c1.m_parent != i)
				{ error = "Invalid link with right child."; goto catchError; };
			if(COMP::compare(node.m_value, c1.m_value) > 0)	
				{ error = "Invalid right child value wrt. parent."; goto catchError; };
		}
	}

	if(minValue && maxValue)
	{
		if(COMP::compare(getValue(minValue) , getValue(getMin())) != 0)
			{ error = "Invalid min-bound."; goto catchError; };
		if(COMP::compare(getValue(maxValue) , getValue(getMax())) != 0)
			{ error = "Invalid max-bound."; goto catchError; };
	}

	return true;

	
	catchError: {}

	;

	return false;
}

namespace hkgpCgoInternal { struct EdgeInfo { unsigned long long x; }; }
void (hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkSortedTreeBase::CompareValues, int, 10>::* g_rm)(int) = &hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkSortedTreeBase::CompareValues, int, 10>::removeNode;
}   // namespace f4m_1419f6930

// @f4 0x1419f6ae0
// hkgpCgoInternal::ICollapse::removeVertex   hkgpcgointernals.h:138
namespace f4m_1419f6af0 {
namespace hkgpIndexedMeshDefinitions {
struct Vertex;
}

namespace hkgpCgoInternal {

class ICollapse {
public:
    virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex);
};

} // namespace hkgpCgoInternal

// src: PC_PDB_2019 0x1419f6af0
void hkgpCgoInternal::ICollapse::removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex) {}
}   // namespace f4m_1419f6af0
