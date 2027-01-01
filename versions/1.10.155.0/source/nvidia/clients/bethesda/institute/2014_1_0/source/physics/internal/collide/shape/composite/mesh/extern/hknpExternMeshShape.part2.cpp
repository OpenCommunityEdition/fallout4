#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkcdRay.h"
#include <emmintrin.h>
#include <tmmintrin.h>
#include <nmmintrin.h>
#include <intrin.h>
#include <string.h>

// @f4 0x14165d240
// hknpExternMeshShape::buildBoundingVolume   hknpexternmeshshape.cpp:23
namespace f4m_14165d250 {
namespace hkcdDynamicTree {
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
        explicit MetricData(const hkAabb &box) {
            m_center.setAdd(box.m_max, box.m_min);
            m_extent.setSub(box.m_max, box.m_min);
        }
    };
    template <class Codec>
    int metricSelect(const MetricData &leaf, const Codec *a, const Codec *b) const {
        hkVector4f cx, cy, ex, ey;
        const hkAabb ax = a->m_aabb, ay = b->m_aabb;
        cx.setAdd(ax.m_max, ax.m_min);
        ax.getExtents(ex);
        cy.setAdd(ay.m_max, ay.m_min);
        ay.getExtents(ey);
        cx.sub(leaf.m_center);
        ex.add(leaf.m_extent);
        cy.sub(leaf.m_center);
        ey.add(leaf.m_extent);
        cx.mul(cx);
        cy.mul(cy);
        return ex.horizontalAdd<3>() * cx.horizontalAdd<3>() >
               ey.horizontalAdd<3>() * cy.horizontalAdd<3>();
    }
};
typedef hkUint32 NodeId;
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];
};
struct CodecRawUint : CodecRaw<NodeId> {};
typedef CodecRawUint Node;
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
    hkArray<Codec> m_nodes;
    NodeId m_firstFree;
    DynamicStorage() : m_nodes(0) {}
    __forceinline void releaseAll() {
        m_nodes.clearAndDeallocate();
        m_firstFree = 0;
    }
    hkResult reserveNodes(int count);
    NodeId allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        NodeId result = m_firstFree;
        // A free node stores its successor in the first word of its bounds.
        m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(result)].m_aabb);
        return result;
    }
    Codec &node(NodeId id) { return m_nodes.begin()[id]; }
    NodeId id(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    NodeId m_root;
    Tree() { clear(); }
    __forceinline void clear() {
        releaseAll();
        m_numLeaves = m_path = m_root = 0;
    }
    hkResult rebuildBranchSAH(unsigned, hkBool, int, int);
    template <class Other> void copyTo(Other &) const;
    __forceinline void insert(const hkAabb &aabb, unsigned data) {
        NodeId leaf = allocateNode();
        Node &entry = node(leaf);
        entry.m_children[0] = 0;
        entry.m_children[1] = data;
        entry.m_aabb = aabb;
        internalInsert(leaf, m_root);
        ++m_numLeaves;
    }
    __forceinline void internalInsert(NodeId leaf, NodeId insertionPoint) {
        hkAabb bounds = node(leaf).m_aabb;
        NodeId root = insertionPoint;
        if (root) {
            NodeId branch = allocateNode();
            Node *parent = &node(branch);
            Node *sibling = &node(root);
            NodeId left;
            while ((left = sibling->m_children[0]) != 0) {
                Node *children[2] = {&node(left), &node(sibling->m_children[1])};
                sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
                AnisotropicMetric::MetricData metric(bounds);
                sibling = children[metricSelect(metric, children[0], children[1]) != 0];
            }
            NodeId parentId = id(parent);
            if (sibling->m_parent) {
                NodeId old = sibling->m_parent;
                const bool right = node(old).m_children[1] == id(sibling);
                node(old).m_children[right] = parentId;
            } else {
                m_root = parentId;
            }
            parent->m_parent = sibling->m_parent;
            parent->m_children[0] = id(sibling);
            parent->m_children[1] = leaf;
            sibling->m_parent = parentId;
            node(leaf).m_parent = parentId;
            const hkAabb siblingBounds = sibling->m_aabb;
            parent->m_aabb.setUnion(siblingBounds, bounds);
        } else {
            m_root = leaf;
            node(leaf).m_parent = 0;
        }
    }
};
} // namespace hkcdDynamicTree
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> DynamicTree;
namespace hkcdStaticTree {
struct Codec3Axis6 {
    hkUint8 m_xyz[3], m_hiData;
    hkUint16 m_loData;
};
class DynamicStorage6 {
  public:
    hkArray<Codec3Axis6> m_nodes;
};
template <class Storage> class Tree : public Storage {
  public:
    hkAabb m_domain;
    template <class Dynamic> void convertFromDynamicTree(const Dynamic &);
};
class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}
class hkcdSimdTree {
  public:
    hkArray<hkAabb> m_nodes;
    void clear();
    template <class Tree> void buildFromGenericTree(const Tree &);
};
struct hknpExternMeshShapeBuildContext : hkReferencedObject {
    hkUint8 m_buildState[0x48];
    hknpExternMeshShapeBuildContext();
};
struct hknpExternMeshShapeData : hkReferencedObject {
    hkcdStaticTree::DefaultTreeStorage6 m_tree;
    hkcdSimdTree m_simdTree;
    void *m_simdTreeData;
    hknpExternMeshShapeBuildContext *m_buildContext;
    hknpExternMeshShapeData();
};
class hknpExternMeshShapeGeometry : public hkReferencedObject {
  public:
    virtual int getNumTriangles() const = 0;
    virtual void getTriangleVertices(int, hkVector4f *) const = 0;
    virtual hkUint16 getTriangleShapeTag(int) const = 0;
    virtual bool isMutable() const = 0;
};
class hknpExternMeshShape {
  public:
    static hknpExternMeshShapeData *buildBoundingVolume(const hknpExternMeshShapeGeometry *, bool,
                                                        float, hkArray<int> *);
};
namespace hkcdTriangleUtil {
unsigned isDegenerate(hkVector4f const &, hkVector4f const &, hkVector4f const &,
                      hkSimdFloat32 const &);
}
extern void hkArray_swap(hkArray<hkcdDynamicTree::Node> *, hkArray<hkcdDynamicTree::Node> &);

// src: PC_PDB_2019 0x14165d250
hknpExternMeshShapeData *
hknpExternMeshShape::buildBoundingVolume(const hknpExternMeshShapeGeometry *geometry,
                                         bool buildSimdTree, float tolerance,
                                         hkArray<int> *degenerateTriangles) {
    DynamicTree tree;
    const int numTriangles = geometry->getNumTriangles();
    hkSimdFloat32 epsilon;
    epsilon.setFromFloat(tolerance);
    tree.reserveNodes(numTriangles * 2);
    for (int i = 0; i < numTriangles; ++i) {
        hkVector4f vertices[3];
        geometry->getTriangleVertices(i, vertices);
        if (hkcdTriangleUtil::isDegenerate(vertices[0], vertices[1], vertices[2], epsilon)) {
            if (degenerateTriangles)
                degenerateTriangles->pushBack(i);
        } else {
            hkAabb bounds;
            bounds.m_min.setMin(vertices[0], vertices[1]);
            bounds.m_max.setMax(vertices[0], vertices[1]);
            bounds.m_min.setMin(bounds.m_min, vertices[2]);
            bounds.m_max.setMax(bounds.m_max, vertices[2]);
            tree.insert(bounds, i);
        }
    }
    {
        hkResult rebuilt = tree.rebuildBranchSAH(tree.m_root, true, 32, 16);
        if (rebuilt == HK_SUCCESS && tree.m_root) {
            DynamicTree compact;
            tree.copyTo(compact);
            hkArray_swap(&compact.m_nodes, tree.m_nodes);
            unsigned freeNode = compact.m_firstFree;
            compact.m_firstFree = tree.m_firstFree;
            tree.m_firstFree = freeNode;
            tree.m_root = 1;
        }
    }
    hknpExternMeshShapeData *data = new hknpExternMeshShapeData;
    data->m_tree.convertFromDynamicTree(tree);
    data->m_simdTree.clear();
    if (buildSimdTree || geometry->isMutable())
        data->m_simdTree.buildFromGenericTree(data->m_tree);
    if (geometry->isMutable())
        data->m_buildContext = new hknpExternMeshShapeBuildContext;
    return data;
}
}   // namespace f4m_14165d250

// @f4 0x14165e090
// hknpExternMeshShape::queryAabbImpl   hknpexternmeshshape.cpp:192
namespace f4m_14165e0a0 {
// src: RTTI
struct hkcdSimdTree {
  struct Node_14165e0a0 {
    char bounds[112];
    __m128 lx, hx;
  };
  struct LeafCollector_14165e0a0 {
    virtual ~LeafCollector_14165e0a0() {}
    virtual void unk00(const unsigned *, int) = 0;
  };
  int m_storage;
  Node_14165e0a0 *m_nodes;
};

struct MeshTree_14165e0a0 {
  char reference[16];
  char staticTree[48];
  hkcdSimdTree simdTree;
};
struct Shape_14165e0a0 {
  char shapeData[0x68];
  MeshTree_14165e0a0 *tree;
};
struct Context_14165e0a0 {
  void *dispatcher, *codec;
};
struct AabbQuery_14165e0a0 {
  char filter[32];
  hkAabb bounds;
};
struct MeshQuery_14165e0a0 {
  const Shape_14165e0a0 *shape;
  Context_14165e0a0 *context;
  const AabbQuery_14165e0a0 *query;
  const void *queryInfo, *targetInfo, *codec, *filter;
  void *collector;
};
extern void hkcdSimdTree_aabbOverlapsNearMiss(const hkcdSimdTree *, const hkAabb &, MeshQuery_14165e0a0 *,
                          hkAabb &, unsigned);
extern void hkcdSimdTree_aabbOverlaps(const hkcdSimdTree *, const hkAabb &, MeshQuery_14165e0a0 *,
                          unsigned);
extern void hkcdTreeQueries_aabbOverlapsNearMiss(const void *, const hkAabb &, MeshQuery_14165e0a0 *, hkAabb &);
extern void hkcdTreeQueries_unary(const void *, void *, void *);
struct TreeSlot_14165e0a0 {
  hkAabb m_bounds;
  int m_index;
};
// src: PC_PDB_2019 0x140235a70
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  // src: PC_PDB_2019 0x140235a70
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  // src: PC_PDB_2019 0x14023a1e0
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct OverlapWrapper_14165e0a0 {
  MeshQuery_14165e0a0 &m_query;
  hkAabb m_aabb;
};

void hknpExternMeshShape_queryAabbImpl(const Shape_14165e0a0 *shape, Context_14165e0a0 *context, const AabbQuery_14165e0a0 &query,
                   const void *queryInfo, const void *filter,
                   const void *targetInfo, void *collector, hkAabb *nearMiss) {
  MeshTree_14165e0a0 *tree = shape->tree;
  MeshQuery_14165e0a0 callback = {shape,      context,        &query, queryInfo,
                        targetInfo, context->codec, filter, collector};
  if (_mm_movemask_ps(_mm_cmple_ps(tree->simdTree.m_nodes->lx,
                                   tree->simdTree.m_nodes->hx))) {
    if (nearMiss)
      hkcdSimdTree_aabbOverlapsNearMiss(&tree->simdTree, query.bounds, &callback, *nearMiss, 1);
    else
      hkcdSimdTree_aabbOverlaps(&tree->simdTree, query.bounds, &callback, 1);
  } else if (nearMiss)
    hkcdTreeQueries_aabbOverlapsNearMiss(tree->staticTree, query.bounds, &callback, *nearMiss);
  else {
    OverlapWrapper_14165e0a0 wrapper = {callback, query.bounds};
    hkLocalArray<TreeSlot_14165e0a0> stack(64);
    hkcdTreeQueries_unary(tree->staticTree, &stack, &wrapper);
  }
}
}   // namespace f4m_14165e0a0

// @f4 0x14165e2b0
// hknpExternMeshShape::queryAabbImpl   hknpexternmeshshape.cpp:232
namespace f4m_14165e2c0 {
struct hkcdSimdTree {
  struct Node {
    char bounds[112];
    __m128 lx, hx;
  };
  struct LeafCollector {
    virtual ~LeafCollector() {}
    virtual void addLeaves(const unsigned *, int) = 0;
  };
  int m_storage;
  Node *m_nodes;
};

struct MeshTree {
  char reference[16];
  char staticTree[48];
  hkcdSimdTree simdTree;
};
struct Shape {
  char shapeData[0x68];
  MeshTree *tree;
};
struct Context {
  void *dispatcher, *codec;
};
struct AabbQuery {
  char filter[32];
  hkAabb bounds;
};
struct MeshQuery {
  const Shape *shape;
  Context *context;
  const AabbQuery *query;
  const void *queryInfo, *targetInfo, *codec, *filter;
  void *collector;
};
extern void hkcdSimdTree_aabbOverlapsNearMiss_2(const hkcdSimdTree *, const hkAabb &, MeshQuery *,
                          hkAabb &, unsigned);
extern void hkcdSimdTree_aabbOverlaps_2(const hkcdSimdTree *, const hkAabb &, MeshQuery *,
                          unsigned);
extern void hkcdTreeQueries_aabbOverlapsNearMiss_2(const void *, const hkAabb &, MeshQuery *, hkAabb &);
extern void hkcdTreeQueries_unary_2(const void *, void *, void *);
struct TreeSlot {
  hkAabb m_bounds;
  int m_index;
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct OverlapWrapper {
  MeshQuery &m_query;
  hkAabb m_aabb;
};

void hknpExternMeshShape_queryAabbImpl_2(const Shape *shape, Context *context, const AabbQuery &query,
                   const void *queryInfo, const void *filter,
                   const void *targetInfo, void *collector, hkAabb *nearMiss) {
  MeshTree *tree = shape->tree;
  MeshQuery callback = {shape,      context,        &query, queryInfo,
                        targetInfo, context->codec, filter, collector};
  if (_mm_movemask_ps(_mm_cmple_ps(tree->simdTree.m_nodes->lx,
                                   tree->simdTree.m_nodes->hx))) {
    if (nearMiss)
      hkcdSimdTree_aabbOverlapsNearMiss_2(&tree->simdTree, query.bounds, &callback, *nearMiss, 1);
    else
      hkcdSimdTree_aabbOverlaps_2(&tree->simdTree, query.bounds, &callback, 1);
  } else if (nearMiss)
    hkcdTreeQueries_aabbOverlapsNearMiss_2(tree->staticTree, query.bounds, &callback, *nearMiss);
  else {
    OverlapWrapper wrapper = {callback, query.bounds};
    hkLocalArray<TreeSlot> stack(64);
    hkcdTreeQueries_unary_2(tree->staticTree, &stack, &wrapper);
  }
}
}   // namespace f4m_14165e2c0

// @f4 0x141661880
// hkcdSimdTree::aabbOverlapsNearMiss<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> > >   hkcdsimdtree.inl:1200
namespace f4m_141661890 {
// flags: /O2 /GS- /MD /GR
// src: PC_PDB_2019 0x141661890 (port of matched sibling 0x14184bfa0)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
extern "C" {
	extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33];
}

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;
};

struct hkcdSimdTree : hkBaseObject
{
	enum
	{
		UNARY_STACK_SIZE = 256
	};

	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		template <int I>
		__forceinline hkUint32 getChildData() const { return m_data[I]; }
	};

	struct TransposedAabb : hkcdFourAabb
	{
		__forceinline TransposedAabb() {}
		__forceinline TransposedAabb(const hkAabb& aabb)
		{
			splat(aabb);
		}

		__forceinline void splat(const hkAabb& aabb)
		{
			m_lx.setBroadcast<0>(aabb.m_min);
			m_ly.setBroadcast<1>(aabb.m_min);
			m_lz.setBroadcast<2>(aabb.m_min);
			m_hx.setBroadcast<0>(aabb.m_max);
			m_hy.setBroadcast<1>(aabb.m_max);
			m_hz.setBroadcast<2>(aabb.m_max);
		}

		__forceinline void gatherInner(hkAabb* __restrict out) const
		{
			out->m_min.set(
				m_lx.horizontalMax<4>(),
				m_ly.horizontalMax<4>(),
				m_lz.horizontalMax<4>(),
				hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			out->m_max.set(
				m_hx.horizontalMin<4>(),
				m_hy.horizontalMin<4>(),
				m_hz.horizontalMin<4>(),
				hkSimdFloat32::getConstant<HK_QUADREAL_0>());
		}
	};

	struct LeafCollector
	{
		virtual ~LeafCollector();
		virtual void addLeaves(const unsigned int* leaves, int numLeaves);
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;

	template <typename QUERY>
	void aabbOverlapsNearMiss(const hkAabb& aabb, QUERY& query, hkAabb& nearMissAabb, unsigned int root) const;
};

namespace hkcdSimdTreeUtils
{
	template <int MASK>
	__forceinline void updateNmp(
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		if (MASK != 0)
		{
			hkVector4f dxMin; dxMin.setSub(node->m_lx, query->m_hx);
			hkVector4f dxMax; dxMax.setSub(node->m_hx, query->m_lx);
			hkVector4f dyMin; dyMin.setSub(node->m_ly, query->m_hy);
			hkVector4f dyMax; dyMax.setSub(node->m_hy, query->m_ly);
			hkVector4f dzMin; dzMin.setSub(node->m_lz, query->m_hz);
			hkVector4f dzMax; dzMax.setSub(node->m_hz, query->m_lz);

			const hkVector4f zero = hkVector4f::getZero();
			hkVector4f dx; dx.setMin(zero, dxMax); dx.setMax(dx, dxMin);
			hkVector4f dy; dy.setMin(zero, dyMax); dy.setMax(dy, dyMin);
			hkVector4f dz; dz.setMin(zero, dzMax); dz.setMax(dz, dzMin);

			hkVector4fComparison sx = dx.lessZero();
			hkVector4fComparison sy = dy.lessZero();
			hkVector4fComparison sz = dz.lessZero();

			hkVector4f dx2; dx2.setMul(dx, dx);
			hkVector4f dy2; dy2.setMul(dy, dy);
			hkVector4f dz2; dz2.setMul(dz, dz);

			hkVector4f posMax; posMax.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
			hkVector4f negMax; negMax.setAll(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

			hkVector4f infX; infX.setSelect(sx, negMax, posMax);
			hkVector4f infY; infY.setSelect(sy, negMax, posMax);
			hkVector4f infZ; infZ.setSelect(sz, negMax, posMax);

			hkVector4f planeX; planeX.setSelect(sx, query->m_lx, query->m_hx); planeX.add(dx);
			hkVector4f planeY; planeY.setSelect(sy, query->m_ly, query->m_hy); planeY.add(dy);
			hkVector4f planeZ; planeZ.setSelect(sz, query->m_lz, query->m_hz); planeZ.add(dz);

			hkVector4fComparison ignore; ignore.set<(hkVector4ComparisonMask::Mask)(~MASK & 15)>();

			hkVector4fComparison notMaxX;
			notMaxX.setOr(dx2.less(dy2), dx2.less(dz2));
			notMaxX.setOr(notMaxX, ignore);

			hkVector4fComparison notMaxY;
			notMaxY.setOr(dy2.less(dx2), dy2.less(dz2));
			notMaxY.setOr(notMaxY, ignore);

			hkVector4fComparison notMaxZ;
			notMaxZ.setOr(dz2.less(dx2), dz2.less(dy2));
			notMaxZ.setOr(notMaxZ, ignore);

			planeX.setSelect(notMaxX, infX, planeX);
			planeY.setSelect(notMaxY, infY, planeY);
			planeZ.setSelect(notMaxZ, infZ, planeZ);

			hkVector4f p1X; p1X.setSelect(sx, posMax, negMax);
			hkVector4f p1Y; p1Y.setSelect(sy, posMax, negMax);
			hkVector4f p1Z; p1Z.setSelect(sz, posMax, negMax);

			hkVector4f loX; loX.setMin(planeX, p1X);
			hkVector4f loY; loY.setMin(planeY, p1Y);
			hkVector4f loZ; loZ.setMin(planeZ, p1Z);

			hkVector4f hiX; hiX.setMax(planeX, p1X);
			hkVector4f hiY; hiY.setMax(planeY, p1Y);
			hkVector4f hiZ; hiZ.setMax(planeZ, p1Z);

			nmp->m_lx.setMax(loX, nmp->m_lx);
			nmp->m_ly.setMax(loY, nmp->m_ly);
			nmp->m_lz.setMax(loZ, nmp->m_lz);

			nmp->m_hx.setMin(hiX, nmp->m_hx);
			nmp->m_hy.setMin(hiY, nmp->m_hy);
			nmp->m_hz.setMin(hiZ, nmp->m_hz);
		}
	}

	template <int MASK>
	__forceinline unsigned int updateNmpAndPush(
		unsigned int*& stack,
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		updateNmp<15 ^ MASK>(node, query, nmp);
		if (MASK & 1) { *stack++ = node->getChildData<0>(); }
		if (MASK & 2) { *stack++ = node->getChildData<1>(); }
		if (MASK & 4) { *stack++ = node->getChildData<2>(); }
		if (MASK & 8) { *stack++ = node->getChildData<3>(); }
		return *--stack;
	}

	__forceinline unsigned int updateNmpAndPush(
		int mask,
		unsigned int*& stack,
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		switch (mask & 0xf)
		{
		case 1: return updateNmpAndPush<1>(stack, node, query, nmp);
		case 2: return updateNmpAndPush<2>(stack, node, query, nmp);
		case 3: return updateNmpAndPush<3>(stack, node, query, nmp);
		case 4: return updateNmpAndPush<4>(stack, node, query, nmp);
		case 5: return updateNmpAndPush<5>(stack, node, query, nmp);
		case 6: return updateNmpAndPush<6>(stack, node, query, nmp);
		case 7: return updateNmpAndPush<7>(stack, node, query, nmp);
		case 8: return updateNmpAndPush<8>(stack, node, query, nmp);
		case 9: return updateNmpAndPush<9>(stack, node, query, nmp);
		case 10: return updateNmpAndPush<10>(stack, node, query, nmp);
		case 11: return updateNmpAndPush<11>(stack, node, query, nmp);
		case 12: return updateNmpAndPush<12>(stack, node, query, nmp);
		case 13: return updateNmpAndPush<13>(stack, node, query, nmp);
		case 14: return updateNmpAndPush<14>(stack, node, query, nmp);
		default: return updateNmpAndPush<15>(stack, node, query, nmp);
		}
	}
}

struct hknpCollisionQueryType
{
	enum Enum
	{
		AABB_QUERY = 5
	};
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	void* m_properties;
	void* m_mutationSignals;

	__forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};

struct hknpShapeKeyPath
{
	__forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
	{
		const int size = m_size + numSubKeyBits;
		hkUint32 shiftedSubkey = ((subKey + 1) << (sizeof(hkUint32) * 8 - size)) - 1;
		hkUint32 maskedOldKey = hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key;
		return shiftedSubkey | maskedOldKey;
	}

	__forceinline hkUint32 getKey() const { return m_key; }

	hkUint32 m_key;
	int m_size;
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) { clear(); }
	__forceinline void clear() { m_materialId = hknpMaterialId::invalid(); m_collisionFilterInfo = 0; m_userData = 0; }

	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
};

struct hknpBodyIdDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant>
{
	__forceinline hknpBodyId() {}
	__forceinline explicit hknpBodyId(hkUint32 v) { m_value = v; }
};

class hknpBody
{
public:
	hkUint8 m_pad0[0x60];
	hknpBodyId m_id;
};


class hknpCollisionFilter : public hkReferencedObject
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};

	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
		const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
		const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const = 0;
	virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
		hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hkUint32> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;

		__forceinline BodyInfo()
		{
			m_bodyId = hknpBodyId(0x7fffffff);
			m_shapeKey = 0xffffffff;
			m_shapeMaterialId = hknpMaterialId::invalid();
			m_shapeCollisionFilterInfo = 0;
			m_shapeUserData = 0;
		}
		__forceinline void clear()
		{
			m_bodyId = hknpBodyId(0x7fffffff);
			m_shapeKey = 0xffffffff;
			m_shapeMaterialId = hknpMaterialId::invalid();
			m_shapeCollisionFilterInfo = 0;
			m_shapeUserData = 0;
		}
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e38f;
		m_queryBodyInfo.clear();
		m_hitBodyInfo.clear();
		m_queryType = 0;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	int m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void vf01();
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpExternMeshShapeGeometry
{
public:
	virtual ~hknpExternMeshShapeGeometry();
	virtual void pad1();
	virtual void pad2();
	virtual void pad3();
	virtual void pad4();
	virtual void pad5();
	virtual hkUint16 getShapeTag(hkUint32 leafKey) const;
};

class hknpCompositeShape : public hknpShape
{
public:
	hkUint32 m_shapeTagCodecInfo;
	hkUint32 m_pad34;
	hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
	const hknpExternMeshShapeGeometry* m_geometry;

	__forceinline const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }
};

struct hknpAabbQueryUtil
{
	static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
		hkArray<unsigned int, hkContainerHeapAllocator>* collector)
	{
		const hkUint32 k = shapeKey;
		hkPadSpu<hkUint32> key(k);
		hkPadSpu<hkUint32> key2(key);
		collector->pushBack(key2);
	}

	static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
		const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData,
		hkArray<unsigned int, hkContainerHeapAllocator>* collector)
	{
		hkUint32 a0 = shapeKey;
		hkUint32 a1 = a0;
		hkUint32 a2 = a1;
		hkUint32 a3 = a2;
		hkUint32 a4 = a3;
		hkUint32 a5 = a4;
		hkUint32 a6 = a5;
		hkUint32 a7 = a6;
		hkUint32 a8 = a7;
		hkUint32 a9 = a8;
		hkUint32 a10 = a9;
		hkUint32 a11 = a10;
		hkUint32 a12 = a11;
		const hkUint32 k = shapeKey;
		hkPadSpu<hkUint32> key(k);
		hkPadSpu<hkUint32> key2(key);
		collector->pushBack(key2);
	}

	static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
		const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::AABB_QUERY;
		hit.m_queryBodyInfo.m_bodyId = (queryBody ? queryBody->m_id : hknpBodyId(0x7fffffff));
		hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
		hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
		hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
		hit.m_hitBodyInfo.m_bodyId = (targetBody ? targetBody->m_id : hknpBodyId(0x7fffffff));
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
		hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
		hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
		collector->addHit(hit);
	}

	static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::AABB_QUERY;
		hit.m_queryBodyInfo.m_bodyId = (queryBody ? queryBody->m_id : hknpBodyId(0x7fffffff));
		hit.m_hitBodyInfo.m_bodyId = (targetBody ? targetBody->m_id : hknpBodyId(0x7fffffff));
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		collector->addHit(hit);
	}
};

namespace hknpExternMeshShapeInternals
{
	struct BaseQuery
	{
		const hknpExternMeshShape* m_targetShape;
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : BaseQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		COLLECTOR* m_collector;

		__forceinline void processLeaf(hkUint32 leafData)
		{
			const hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(leafData, m_targetShape->getNumShapeKeyBits());

			if (m_queryContext->m_shapeTagCodec)
			{
				hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
				const hkUint16 targetShapeTag = m_targetShape->getGeometry()->getShapeTag(leafData);
				m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::AABB_QUERY, m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape, m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);

				if (m_query->m_filter)
				{
					hknpCollisionFilter::FilterInput shapeFilterInputA;
					shapeFilterInputA.m_filterData.clear();
					shapeFilterInputA.m_filterData = m_query->m_filterData;
					shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
					shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					shapeFilterInputA.m_shapeKey = hkPadSpu<hkUint32>(m_queryShapeInfo->m_shapeKeyPath.getKey());
					shapeFilterInputA.m_shape = 0;

					hknpCollisionFilter::FilterInput shapeFilterInputB;
					shapeFilterInputB.m_filterData.clear();
					shapeFilterInputB.m_filterData = targetChildShapeFilterData;
					shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
					shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					shapeFilterInputB.m_parentShape = m_targetShape;
					shapeFilterInputB.m_shapeKey = hkPadSpu<hkUint32>(targetShapeKey);
					shapeFilterInputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB_QUERY, true,
							shapeFilterInputA, shapeFilterInputB))
					{
						return;
					}
				}

				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey,
					m_query->m_filterData, targetChildShapeFilterData, m_collector);
			}
			else
			{
				hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
			}
		}

		__forceinline void processSimdTreeLeaf(hkUint32 leafData)
		{
			processLeaf(leafData);
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			switch (count)
			{
			case 4:
				processSimdTreeLeaf(leaves.getU32<3>());
			case 3:
				processSimdTreeLeaf(leaves.getU32<2>());
			case 2:
				processSimdTreeLeaf(leaves.getU32<1>());
			case 1:
				processSimdTreeLeaf(leaves.getU32<0>());
			default:
				break;
			}
		}
	};
}


template <>
void hkcdSimdTree::aabbOverlapsNearMiss<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >>(const hkAabb& aabb, hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >& query, hkAabb& nearMissAabb, unsigned int root) const
{
	TransposedAabb aabbT(aabb);
	TransposedAabb nmpT(nearMissAabb);
	hkUint32 stack[UNARY_STACK_SIZE];
	stack[UNARY_STACK_SIZE - 1] = 0xcf213844u;
	hkUint32* top = stack;
	*top++ = root << 1;
	do
	{
		hkUint32 cur = *--top;
		for (;;)
		{
			if (false == (cur & 1))
			{
				const Node& node = m_nodes[cur >> 1];
				hkVector4fComparison cx; cx.setOr(aabbT.m_lx.greater(node.m_hx), aabbT.m_hx.less(node.m_lx));
				hkVector4fComparison cy; cy.setOr(aabbT.m_ly.greater(node.m_hy), aabbT.m_hy.less(node.m_ly));
				hkVector4fComparison cz; cz.setOr(aabbT.m_lz.greater(node.m_hz), aabbT.m_hz.less(node.m_lz));
				hkVector4fComparison cxy; cxy.setOr(cx, cy);
				hkVector4fComparison cxyz; cxyz.setOr(cxy, cz);
				hkVector4fComparison overlaps; overlaps.setNot(cxyz);
				if (overlaps.anyIsSet<hkVector4ComparisonMask::MASK_XYZW>())
				{
					cur = hkcdSimdTreeUtils::updateNmpAndPush(overlaps.getMask(), top, &node, &aabbT, &nmpT);
					continue;
				}
				else
				{
					hkcdSimdTreeUtils::updateNmp<15>(&node, &aabbT, &nmpT);
					break;
				}
			}
			else
			{
				query.processSimdTreeLeaf(cur >> 1);
				break;
			}
		}
	}
	while (top != stack);
	nmpT.gatherInner(&nearMissAabb);
	if (stack[UNARY_STACK_SIZE - 1] != 0xcf213844u)
	{
		do
		{
			char assertBuf[0x200];
			hkErrStream ostr(assertBuf, 0x200);
			ostr << "Stack overflow";
			if (hkError::messageError((int)0xca3f6c0f, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x4e5))
			{
				__debugbreak();
			}
		} while (0);
	}
}
}   // namespace f4m_141661890

// @f4 0x1416730c0
// hkcdSimdTreeUtils::aabbOverlaps_Trampoline<0,hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >   hkcdsimdtree.inl:746
namespace f4m_1416730d0 {
struct hknpCpuFeatures {
    unsigned int m_words[5];
    unsigned int m_flags;
};

extern "C" {
    extern const hknpCpuFeatures* hkSingleton_s_instance;
    extern const union { float f[4]; __m128 q; } DAT_143828730;
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
    extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
    extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[32];
    extern const char DAT_142dbe540[];
}














static __forceinline void splitOverlap(hkVector4fComparison ov, const hkVector4fComparison& isInt, hkVector4fComparison& ovInt, hkVector4fComparison& ovLeaf) {
    ovInt.setAnd(isInt, ov);
    ovLeaf.setAndNot(ov, isInt);
}
static __forceinline void storeIntVec(unsigned int* dst, hkIntVector v) {
    v.storeNotAligned<4>(dst);
}

struct hkcdSimdTree {
    struct Node {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkUint32 m_data[4];
    };
    void* m_alloc;
    const Node* m_nodes;
    int m_numNodes;
    int m_capacityAndFlags;
};

struct hknpBodyId {
    unsigned int m_serialAndIndex;
    __forceinline hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
    __forceinline explicit hknpBodyId(unsigned int v) : m_serialAndIndex(v) {}
};

struct hknpBody {
    unsigned char m_fields[0x60];
    hknpBodyId m_id;
};

struct hknpMaterialGeom {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void u5();
    virtual unsigned short getMaterialId(unsigned int leafIdx);
};

struct hknpExternMeshShape {
    unsigned char m_header[0x12];
    unsigned char m_numShapeKeyBits;
    unsigned char m_fields[0x4d];
    hknpMaterialGeom* m_geometry;
};

struct hknpFilterInfo {
    void* m_unused;
    void* m_filter;
};

struct hknpCollisionFilterData {
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
};

struct hknpMaterialFilter {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void filter(unsigned short matId, int queryType, const hknpBody* body, const void* rootShape, const void* leafShape, unsigned int shapeKey, void* unused, hknpCollisionFilterData* outData);
};

struct hknpFilterInput {
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
    const hknpBody* m_body;
    const void* m_rootShape;
    const void* m_leafShape;
    unsigned int m_shapeKey;
    unsigned int m_pad1;
    void* m_extra;
    __forceinline hknpFilterInput() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionFilterObj {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual bool isCollisionEnabled(int queryType, bool flag, const hknpFilterInput* a, const hknpFilterInput* b);
};

struct hknpCollisionFilterContext {
    hknpCollisionFilterObj* m_filter;
    hknpCollisionFilterData m_filterData;
};

struct hknpQueryTarget {
    const hknpBody* m_body;
    const void* m_rootShape;
    const void* m_leafShape;
    unsigned int m_key;
    int m_usedBits;
};

struct hknpCollisionResult {
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    unsigned int m_pad0;
    hknpBodyId m_queryBodyId;
    unsigned short m_queryMatId;
    unsigned short m_pad1;
    unsigned int m_queryShapeKey;
    unsigned int m_queryFilterInfo;
    unsigned long long m_queryUserData;
    hknpBodyId m_hitBodyId;
    unsigned short m_hitMatId;
    unsigned short m_pad2;
    unsigned int m_hitShapeKey;
    unsigned int m_hitFilterInfo;
    unsigned long long m_hitUserData;
    unsigned long long m_queryType;

    __forceinline hknpCollisionResult() {
        m_fraction = 3.40282e38f;
        m_queryBodyId = hknpBodyId(0x7fffffffu);
        m_position.m_quad = _mm_setzero_ps();
        m_normal.m_quad = _mm_setzero_ps();
        m_queryShapeKey = 0xffffffffu;
        m_queryMatId = 0xffff;
        m_queryFilterInfo = 0;
        m_queryUserData = 0;
        m_hitBodyId = hknpBodyId(0x7fffffffu);
        m_hitShapeKey = 0xffffffffu;
        m_hitMatId = 0xffff;
        m_hitFilterInfo = 0;
        m_hitUserData = 0;
        m_queryType = 5;
    }
};

class hknpCollisionQueryCollector {
public:
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void addHit(const hknpCollisionResult& result);
};

namespace hknpExternMeshShapeInternals {
    template <typename COLLECTOR>
    struct AabbOverlaps {
        const hknpExternMeshShape* m_shape;
        const hknpFilterInfo* m_filterInfo;
        const hknpCollisionFilterContext* m_collisionFilter;
        const hknpQueryTarget* m_queryTarget;
        const hknpQueryTarget* m_hitTarget;
        hknpMaterialFilter* m_materialFilter;
        const hknpCollisionFilterData* m_defaultFilterData;
        COLLECTOR* m_collector;

        static __forceinline unsigned int composeShapeKeySizeof(unsigned int baseKey, int usedBits, unsigned int leafIdx, unsigned char numBits) {
            unsigned int totalBits = (unsigned int)numBits + (unsigned int)usedBits;
            return (((leafIdx + 1u) << ((sizeof(unsigned int) * 8) - (totalBits & 0xffu))) - 1u) | (baseKey & hknpShapeKeyPath_usedBitsMaskTable[usedBits]);
        }

        static __forceinline hknpBodyId getBodyId(const hknpBody* body) {
            return body ? body->m_id : hknpBodyId();
        }

        static __forceinline void addFilteredHit(const hknpBody* queryBody, const hknpBody* hitBody, const hknpCollisionFilterData& queryFilter, COLLECTOR* collector, unsigned int shapeKey, const hknpCollisionFilterData& hitFilter) {
            hknpCollisionResult res;
            res.m_queryBodyId = getBodyId(queryBody);
            res.m_queryMatId = queryFilter.m_materialId;
            res.m_queryFilterInfo = queryFilter.m_collisionFilterInfo;
            res.m_queryUserData = queryFilter.m_userData;
            res.m_hitBodyId = getBodyId(hitBody);
            res.m_hitShapeKey = shapeKey;
            res.m_hitMatId = hitFilter.m_materialId;
            res.m_hitFilterInfo = hitFilter.m_collisionFilterInfo;
            res.m_hitUserData = hitFilter.m_userData;
            collector->addHit(res);
        }

        __forceinline void processLeaf(unsigned int leafIdx) {
            unsigned int shapeKey = composeShapeKeySizeof(m_hitTarget->m_key, m_hitTarget->m_usedBits, leafIdx, m_shape->m_numShapeKeyBits);

            if (m_filterInfo->m_filter != 0) {
                hknpCollisionFilterData fdata = *m_defaultFilterData;
                unsigned short matId = m_shape->m_geometry->getMaterialId(leafIdx);
                m_materialFilter->filter(matId, 5, m_hitTarget->m_body, m_hitTarget->m_rootShape, m_shape, shapeKey, 0, &fdata);

                if (m_collisionFilter->m_filter != 0) {
                    hknpFilterInput inA;
                    const hknpCollisionFilterContext* cf = m_collisionFilter;
                    inA.m_materialId = cf->m_filterData.m_materialId;
                    inA.m_collisionFilterInfo = cf->m_filterData.m_collisionFilterInfo;
                    inA.m_userData = cf->m_filterData.m_userData;
                    inA.m_body = m_queryTarget->m_body;
                    inA.m_rootShape = m_queryTarget->m_rootShape;
                    inA.m_leafShape = m_queryTarget->m_leafShape;
                    inA.m_shapeKey = m_queryTarget->m_key;
                    inA.m_extra = 0;

                    hknpFilterInput inB;
                    inB.m_materialId = fdata.m_materialId;
                    inB.m_collisionFilterInfo = fdata.m_collisionFilterInfo;
                    inB.m_userData = fdata.m_userData;
                    inB.m_body = m_hitTarget->m_body;
                    inB.m_rootShape = m_hitTarget->m_rootShape;
                    inB.m_leafShape = m_shape;
                    inB.m_shapeKey = shapeKey;
                    inB.m_extra = 0;

                    if (!m_collisionFilter->m_filter->isCollisionEnabled(5, true, &inA, &inB)) {
                        return;
                    }
                }

                addFilteredHit(m_queryTarget->m_body, m_hitTarget->m_body, m_collisionFilter->m_filterData, m_collector, shapeKey, fdata);
            } else {
                const hknpBody* hitBody = m_hitTarget->m_body;
                const hknpBody* queryBody = m_queryTarget->m_body;
                COLLECTOR* col = m_collector;
                hknpCollisionResult res;
                res.m_queryBodyId = getBodyId(queryBody);
                res.m_hitBodyId = getBodyId(hitBody);
                res.m_hitShapeKey = shapeKey;
                col->addHit(res);
            }
        }
    };
}

namespace hkcdSimdTreeUtils {
    struct TransposedAabb {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;

        __forceinline hkVector4fComparison overlaps(const hkcdSimdTree::Node& n) const {
            hkVector4fComparison oy, ox, oz;
            oy.setAnd(m_ly.lessEqual(n.m_hy), n.m_ly.lessEqual(m_hy));
            ox.setAnd(m_lx.lessEqual(n.m_hx), n.m_lx.lessEqual(m_hx));
            oz.setAnd(n.m_hz.greaterEqual(m_lz), n.m_lz.lessEqual(m_hz));
            oy.setAnd(oy, ox);
            oy.setAnd(oy, oz);
            return oy;
        }
    };

    // Compare helpers in the shape of the Havok 2014.1 SDK (Common/Base/Math/Vector/hkVectorSort.h).
    struct hkVectorSort {
        template <hkMathSortDir ORDER>
        static __forceinline hkVector4Comparison vectorCompareT(const hkIntVector& a, const hkIntVector& b) { return (ORDER == HK_SORT_ASCENDING) ? a.compareLessThanS32(b) : b.compareLessThanS32(a); }

        template <hkMathSortDir ORDER>
        static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b) { return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a); }
    };

    struct CompactAndCount_SSE42 {
        static __forceinline int compact(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector& valsOut) {
            int m = mask.getMask();
            int cnt = (int)_mm_popcnt_u32((unsigned int)m);
            valsOut.m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
            return cnt;
        }
    };

    struct CompactAndCount_GenericSimd {
        static __forceinline int compact(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector& valsOut) {
            __m128 kw = _mm_load_ps(DAT_143828730.f);
            int m = mask.getMask();
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(kw, mask.m_mask);

            hkIntVector yxwz_v; yxwz_v.m_quad = _mm_shuffle_epi32(vals.m_quad, 0xb1);
            hkVector4f yxwz_k; yxwz_k.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, 0xb1);
            hkVector4f yyww; yyww.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, 0xf5);
            hkVector4f xxzz; xxzz.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, 0xa0);
            hkVector4fComparison c1 = hkVectorSort::vectorCompareT<HK_SORT_DESCENDING>(yyww, xxzz);
            hkVector4f k1; k1.setSelect(c1, yxwz_k, keys);
            hkIntVector v1; v1.setSelect(c1, yxwz_v, vals);

            hkIntVector zwxy_v; zwxy_v.m_quad = _mm_shuffle_epi32(v1.m_quad, 0x4e);
            hkVector4f zwxy_k; zwxy_k.m_quad = _mm_shuffle_ps(k1.m_quad, k1.m_quad, 0x4e);
            hkVector4f zwzw; zwzw.m_quad = _mm_movehl_ps(k1.m_quad, k1.m_quad);
            hkVector4f xyxy; xyxy.m_quad = _mm_movelh_ps(k1.m_quad, k1.m_quad);
            hkVector4fComparison c2 = hkVectorSort::vectorCompareT<HK_SORT_DESCENDING>(zwzw, xyxy);
            hkVector4f k2; k2.setSelect(c2, zwxy_k, k1);
            hkIntVector v2; v2.setSelect(c2, zwxy_v, v1);

            hkIntVector xzyw_v; xzyw_v.m_quad = _mm_shuffle_epi32(v2.m_quad, 0xd8);
            hkVector4f xzzw; xzzw.m_quad = _mm_shuffle_ps(k2.m_quad, k2.m_quad, 0xe8);
            hkVector4f xyyw; xyyw.m_quad = _mm_shuffle_ps(k2.m_quad, k2.m_quad, 0xd4);
            hkVector4fComparison c3 = hkVectorSort::vectorCompareT<HK_SORT_DESCENDING>(xzzw, xyyw);
            valsOut.setSelect(c3, xzyw_v, v2);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[m];
        }
    };

    template <typename QUERY>
    static __forceinline void emitLeaves(QUERY& query, const hkIntVector& leafIds, int nLeaf) {
        switch (nLeaf) {
            case 4: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0xff)));
            case 3: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0xaa)));
            case 2: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0x55)));
            case 1: query.processLeaf((unsigned int)_mm_cvtsi128_si32(leafIds.m_quad));
            default: break;
        }
    }

    static __forceinline hkVector4fComparison nodeOverlaps(const TransposedAabb& aabb, const hkcdSimdTree::Node& n) {
        return aabb.overlaps(n);
    }

    template <typename COMPACT, typename QUERY>
    static __forceinline void traverseLoop(
        const hkcdSimdTree::Node* nodes,
        const TransposedAabb& aabb,
        QUERY& query,
        unsigned int* stack,
        unsigned int* top)
    {
        hkIntVector zero;
        zero.setZero();
        long long count = 1;
        do {
            if ((unsigned long long)count >= 2) {
                const unsigned int index0 = top[-2];
                const unsigned int index1 = top[-1];
                const hkcdSimdTree::Node& n0 = nodes[index0];
                const hkcdSimdTree::Node& n1 = nodes[index1];

                hkIntVector data0;
                data0.load<4>(n0.m_data);
                hkIntVector sh0;
                sh0.setShiftRight32<1>(data0);
                hkIntVector flag0;
                flag0.setShiftLeft32<31>(data0);
                hkVector4fComparison isInt0 = flag0.compareEqualS32(zero);
                hkVector4fComparison ov0 = nodeOverlaps(aabb, n0);
                hkVector4fComparison ovInt0, ovLeaf0;
                splitOverlap(ov0, isInt0, ovInt0, ovLeaf0);
                hkIntVector intIds0;
                int nInt0 = COMPACT::compact(ovInt0, sh0, intIds0);
                storeIntVec(top - 2, intIds0);
                top = (top + nInt0) - 2;
                hkIntVector leafIds0;
                int nLeaf0 = COMPACT::compact(ovLeaf0, sh0, leafIds0);
                emitLeaves(query, leafIds0, nLeaf0);

                hkIntVector data1;
                data1.load<4>(n1.m_data);
                hkIntVector sh1;
                sh1.setShiftRight32<1>(data1);
                hkIntVector flag1;
                flag1.setShiftLeft32<31>(data1);
                hkVector4fComparison isInt1 = flag1.compareEqualS32(zero);
                hkVector4fComparison ov1 = nodeOverlaps(aabb, n1);
                hkVector4fComparison ovInt1, ovLeaf1;
                splitOverlap(ov1, isInt1, ovInt1, ovLeaf1);
                hkIntVector intIds1;
                int nInt1 = COMPACT::compact(ovInt1, sh1, intIds1);
                storeIntVec(top, intIds1);
                top += nInt1;
                hkIntVector leafIds1;
                int nLeaf1 = COMPACT::compact(ovLeaf1, sh1, leafIds1);
                emitLeaves(query, leafIds1, nLeaf1);
            } else {
                const hkcdSimdTree::Node& n0 = nodes[*--top];
                hkIntVector data0;
                data0.load<4>(n0.m_data);
                hkIntVector sh0;
                sh0.setShiftRight32<1>(data0);
                hkIntVector flag0;
                flag0.setShiftLeft32<31>(data0);
                hkVector4fComparison isInt0 = flag0.compareEqualS32(zero);
                hkVector4fComparison ov0 = nodeOverlaps(aabb, n0);
                hkVector4fComparison ovInt0, ovLeaf0;
                splitOverlap(ov0, isInt0, ovInt0, ovLeaf0);
                hkIntVector intIds0;
                int nInt0 = COMPACT::compact(ovInt0, sh0, intIds0);
                storeIntVec(top, intIds0);
                top += nInt0;
                hkIntVector leafIds0;
                int nLeaf0 = COMPACT::compact(ovLeaf0, sh0, leafIds0);
                emitLeaves(query, leafIds0, nLeaf0);
            }
            count = top - stack;
        } while (count != 0);
    }

    template <int N, typename QUERY>
    void aabbOverlaps_Trampoline(
        const hkcdSimdTree* tree,
        const TransposedAabb& aabbT,
        QUERY& query,
        unsigned int root);

    // src: PC_PDB_2019 0x1416730d0
    template <>
    void aabbOverlaps_Trampoline<0, hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >(
        const hkcdSimdTree* tree,
        const TransposedAabb& aabbT,
        hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>& query,
        unsigned int root)
    {
        unsigned int buffer[256];
        unsigned int* top = buffer;
        const hkcdSimdTree::Node* nodes = tree->m_nodes;
        buffer[255] = 0xcf213844u;
        *top++ = root;

        if ((hkSingleton_s_instance->m_flags & 0x820040u) == 0x820040u) {
            traverseLoop<CompactAndCount_SSE42>(nodes, aabbT, query, buffer, top);
        } else {
            traverseLoop<CompactAndCount_GenericSimd>(nodes, aabbT, query, buffer, top);
        }

        if (buffer[255] != 0xcf213844u) {
            char assertBuf[0x200];
            hkErrStream ostr(assertBuf, 0x200);
            ostr << "Stack overflow";
            if (hkError::messageError((int)0xca3f6c0f, assertBuf, DAT_142dbe540, 0x2f3)) {
                __debugbreak();
            }
        }
    }
}
}   // namespace f4m_1416730d0

// @f4 0x14167bbb0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::convertFromDynamicTree<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> >   hkcdstatictree.inl:15
#pragma push_macro("g_vectorfConstants")
namespace f4m_14167bbc0 {
#define g_vectorfConstants g_vectorfConstants_f

namespace hkcdDynamicTree {
struct CodecRawUint {
  hkAabb m_aabb;
  unsigned m_parent, m_children[2];
};
struct DynamicStorage32 {
  hkArray<CodecRawUint> m_nodes;
  unsigned m_firstFree;
  DynamicStorage32() : m_firstFree(0) {}
};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path, m_root;
  Tree() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_path = 0;
    m_numLeaves = 0;
  }
  template <class Other> void copyTo(Other &output) const;
};
} // namespace hkcdDynamicTree
namespace hkcdStaticTree {
struct Codec3Axis {
  unsigned char m_xyz[3];
  static void pack(const hkAabb &, const hkAabb &, Codec3Axis &);
  static void unpack(const hkAabb &, const Codec3Axis &, hkAabb &);
};
struct Codec3Axis6 : Codec3Axis {
  unsigned char m_hiData;
  unsigned short m_loData;
  void setData(int data) {
    m_hiData = static_cast<unsigned char>((data >> 16) & 0x7f);
    m_loData = static_cast<unsigned short>(data);
  }
  void setDelta(int delta) {
    int data = delta >> 1;
    m_hiData = static_cast<unsigned char>((data >> 16) | 0x80);
    m_loData = static_cast<unsigned short>(data);
  }
};
class DynamicStorage6 {
public:
  hkArray<Codec3Axis6> m_nodes;
};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
  template <class DynamicTree>
  void convertFromDynamicTree(const DynamicTree &dTree);
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> DynamicTree;
template <>
template <>
// src: PC_PDB_2019 0x14167bbc0
void Tree<DynamicStorage6>::convertFromDynamicTree<DynamicTree>(
    const DynamicTree &dTree) {
  m_nodes.clear();
  m_domain.setEmpty();
  if (!dTree.m_numLeaves)
    return;
  DynamicTree tree;
  dTree.copyTo(tree);
  const int count = tree.m_numLeaves * 2 - 1;
  hkArray<hkAabb> bounds(count + 1);
  bounds[0] = tree.m_nodes[1].m_aabb;
  m_nodes.setSize(count);
  m_domain = bounds[0];
  Codec3Axis6 *nodes = m_nodes.begin();
  const hkcdDynamicTree::CodecRawUint *next = tree.m_nodes.begin();
  for (int i = 0; i < count; ++i) {
    const hkcdDynamicTree::CodecRawUint &node = next[i + 1];
    hkAabb child = node.m_aabb;
    const hkAabb &parent = bounds[node.m_parent];
    int data = node.m_children[1];
    Codec3Axis6 &out = nodes[i];
    Codec3Axis::pack(parent, child, out);
    Codec3Axis::unpack(parent, out, bounds[i + 1]);
    if (node.m_children[0])
      nodes[i].setDelta(data - i - 1);
    else
      nodes[i].setData(data);
  }
}
} // namespace hkcdStaticTree
}   // namespace f4m_14167bbc0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141684fe0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShape   hkcdtreequeries.inl:84
namespace f4m_141684ff0 {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
    extern unsigned long hkMemoryRouter_s_memoryRouter;
}

struct hkMemoryAllocator {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void blockFree(void* p, int numBytes);
};

struct hkContainerHeapAllocatorObj : public hkMemoryAllocator {};
extern "C" hkContainerHeapAllocatorObj hkContainerHeapAllocator_s_alloc;

struct hkLifoAllocator {
    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    int m_pad0;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytes);

public:
    __forceinline void* fastBlockAlloc(int numBytes) {
        int aligned = (numBytes + 0x7f) & ~0x7f;
        char* next = m_cur + aligned;
        if (aligned <= m_slabSize && next <= m_end) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(aligned);
    }

    __forceinline void fastBlockFree(void* p, int numBytes) {
        int aligned = (numBytes + 0xf) & ~0xf;
        if (numBytes <= m_slabSize && (char*)p + aligned == m_cur && m_firstNonLifoEnd != p) {
            m_cur = (char*)p;
        } else {
            slowBlockFree(p, aligned);
        }
    }
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hknpExternMeshShapeInternals {
    template <typename T>
    struct AabbOverlaps {};
}

namespace hkcdStaticTree {
    class DefaultTreeStorage6 {};
    class DynamicStorage6 {};

    template <typename Storage>
    struct Tree {
        struct Slot {
            unsigned int m_data[12];
        };
    };
}

namespace hkcdTreeQueriesStacks {
    template <int SIZE, typename T>
    struct Dynamic {
        T* m_data;
        int m_size;
        int m_capacityAndFlags;
        void* m_initialMemory;
        int m_initialCapacity;

        __forceinline Dynamic() {
            m_data = 0;
            m_size = 0;
            m_capacityAndFlags = (int)0x80000000;
            m_initialCapacity = SIZE;
            hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* mem = alloc->fastBlockAlloc(SIZE * (int)sizeof(T));
            m_data = (T*)mem;
            m_initialMemory = mem;
            m_capacityAndFlags = (int)(0x80000000 | SIZE);
        }

        __forceinline ~Dynamic() {
            void* p = m_initialMemory;
            if (p == m_data) {
                m_size = 0;
            }
            int numBytes = ((m_initialCapacity * (int)sizeof(T)) + 0x7f) & ~0x7f;
            hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            alloc->fastBlockFree(p, numBytes);
            m_size = 0;
            if ((m_capacityAndFlags & (int)0x80000000) == 0) {
                ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
            }
        }
    };
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {};

    template <typename TREE, typename STACK_TYPE, typename QUERY>
    static void unary(const TREE& tree, STACK_TYPE& stack, QUERY& query);

    template <typename TREE, typename QUERY>
    static void unary(const TREE& tree, QUERY& query);
};

// src: PC_PDB_2019 0x141684ff0
template <>
template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticTree::DefaultTreeStorage6,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<
        hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > > >(
    const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<
        hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > >& query)
{
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> stack;
    unary(tree, stack, query);
}
}   // namespace f4m_141684ff0

// @f4 0x14168d650
// hknpExternMeshShapeData::hknpExternMeshShapeData   hknpexternmeshshapeinternals.h:48
namespace f4m_14168d660 {
// Havok's g_vectorfConstants[HK_QUADREAL_MAX] (the table itself is not in the shared symbol map).
extern const hkQuadFloat32 DAT_143828660;

class hknpExternMeshShapeBuildContext;

namespace hkcdStaticTree {
    // A compressed tree node (6-byte AABB encoding).  src: PC_PDB_2019 (struct name).  Reasoned layout.
    struct Codec3Axis6 {
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    // The nodes of a static tree and the domain they are quantized in.  src: PC_PDB_2019 (struct layout)
    struct DefaultTreeStorage6 {
        DefaultTreeStorage6()
        {
            // hkAabb::setEmpty(), with the HK_QUADREAL_MAX constant named as data.
            m_domain.m_min.m_quad = DAT_143828660;
            m_domain.m_max.setNeg<4>(m_domain.m_min);
        }

        hkArray<Codec3Axis6> m_nodes;
        hkAabb m_domain;
    };
}

// A SIMD-friendly AABB tree.  src: PC_PDB_2019 (class name and member)
class hkcdSimdTree {
public:
    struct Node {
        hkVector4 m_lx;
    };

    hkcdSimdTree() { clear(); }
    virtual ~hkcdSimdTree();

    void clear();

    hkArray<Node> m_nodes;
};

// src: PC_PDB_2019 (struct layout)
struct hknpExternMeshShapeData : public hkReferencedObject {
    hknpExternMeshShapeData();

    hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;
    hkcdSimdTree m_simdTree;
    hknpExternMeshShapeBuildContext* m_buildContext;
};

// src: PC_PDB_2019 0x14168d660
hknpExternMeshShapeData::hknpExternMeshShapeData() : m_buildContext(nullptr)
{
}
}   // namespace f4m_14168d660
