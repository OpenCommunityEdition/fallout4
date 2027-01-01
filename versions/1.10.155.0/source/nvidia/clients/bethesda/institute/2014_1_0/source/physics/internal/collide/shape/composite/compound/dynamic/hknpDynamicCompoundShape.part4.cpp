#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkcdRay.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1415227a0
// hknpDynamicCompoundShape::castRayImpl   hknpdynamiccompoundshape.cpp:196
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415227b0 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t pad_0c;
};

struct TimerBuffer {
    uint64_t pad_00;
    TimerEntry* cursor;
    uint64_t pad_10;
    TimerEntry* end;
};

struct hknpCollisionQueryContext {
    uint8_t pad_00[8];
    void* m_shapeTagCodec;
};

struct hknpRayCastQuery {
    uint8_t pad_00[0x20];
    hkcdRay m_ray;
};

struct hknpQueryFilterData {
    uint8_t pad_00[8];
};

struct hknpShapeQueryInfo {
    uint8_t pad_00[0x28];
    void* m_shapeKeyMask;
};

extern char DAT_142c630d0;
extern __m128 DAT_143828670;
extern uint32_t hkMonitorStream_m_instance;

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    hknpCollisionQueryCollector()
        : m_hints(0)
        , m_earlyOutThreshold(DAT_143828670)
    {
    }
    int32_t m_hints;
    __m128 m_earlyOutThreshold;
};

struct hknpDynamicCompoundShapeTree {
    uint8_t pad_00[0x10];
};

struct hknpDynamicCompoundShapeData {
    uint8_t pad_00[0x10];
    hknpDynamicCompoundShapeTree m_aabbTree;
};

class hknpDynamicCompoundShape {
public:
    uint8_t pad_00[0xb8];
    hknpDynamicCompoundShapeData* m_boundingVolumeData;

    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const;
};

struct hknpCollisionResult;
struct hknpDynamicCompoundShapeInternals {};

template <typename T>
struct hknpCompoundShapeInternals {
    class ScaleAndTransformCollector : public hknpCollisionQueryCollector {
    public:
        __m128 m_scale;
        __m128 m_offset;
        const float* m_transform;
        void* m_child;

        virtual void addHit(const hknpCollisionResult&);
    };

    template <int N>
    struct RayCast {
        const hknpDynamicCompoundShape* m_shape;
        void* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        void* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        ScaleAndTransformCollector m_scaleAndTransformCollector;
    };
};

struct hkcdTreeQueriesStacks {
    struct Dynamic {};
};

template <typename Stack, int StackSize, int Flags>
struct hkcdTreeQueries {
    template <typename Tree, typename Collector>
    static unsigned int visible(const Tree& tree, const hkcdRay& ray, Collector& collector);

    template <typename Tree, typename Collector>
    static void rayCastExternal(const Tree& tree, const hkcdRay& ray, Collector& collector);
};

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

struct hkTimerScope {
    TimerBuffer* m_timers;
    hkTimerScope(const char* label)
        : m_timers((TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance))
    {
        RecordTimer(m_timers, label);
    }
    ~hkTimerScope()
    {
        RecordTimer(m_timers, &DAT_142c630d0);
    }
};

// src: PC_PDB_2019 0x1415227b0
void hknpDynamicCompoundShape::castRayImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpRayCastQuery& query,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* collector) const
{
    hkTimerScope timer("TtCompoundCastRay");

    hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> rc;
    rc.m_shapeKeyMask = targetShapeInfo.m_shapeKeyMask;
    rc.m_targetShapeInfo = &targetShapeInfo;
    rc.m_collector = collector;
    rc.m_shapeTagCodec = queryContext->m_shapeTagCodec;
    rc.m_shape = this;
    rc.m_query = &query;
    rc.m_queryContext = queryContext;
    rc.m_targetShapeFilterData = &targetShapeFilterData;
    if (collector->m_hints & 1)
        hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::visible(
            m_boundingVolumeData->m_aabbTree, query.m_ray, rc);
    else
        hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCastExternal(
            m_boundingVolumeData->m_aabbTree, query.m_ray, rc);
}
}   // namespace f4m_1415227b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415231c0
// hknpDynamicCompoundShape::buildBoundingVolume   hknpdynamiccompoundshape.cpp:71
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415231d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
struct Codec32 {
    hkAabb m_aabb;
    // Free nodes link through the low halfword. Live nodes keep both children in W.
    hkUint16 nextFree() const { return reinterpret_cast<const hkUint16 *>(&m_aabb.m_min)[0]; }
    bool isLeaf() { return getChild(0) == 0; }
    hkUint16 getChild(int i) { return children()[i]; }
    hkUint16 parent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
    void setParent(hkUint16 id) { m_aabb.m_min.setInt24W(id); }
    hkUint16 *children() { return reinterpret_cast<hkUint16 *>(&m_aabb.m_max.m_quad.m128_f32[3]); }
    void getUpperXYZ(hkVector4f &upper) const {
        const __m128i high = _mm_castps_si128(m_aabb.m_max.m_quad);
        upper.m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(high, 4), 4));
    }
    void getAabb(hkAabb &out) const {
        out.m_min = m_aabb.m_min;
        getUpperXYZ(out.m_max);
    }
    void include(const hkAabb &bounds) {
        hkAabb merged;
        merged.m_min.setMin(bounds.m_min, m_aabb.m_min);
        hkVector4f upper;
        getUpperXYZ(upper);
        hkVector4f &lowerBound = m_aabb.m_min;
        hkVector4f &upperBound = m_aabb.m_max;
        merged.m_max.setMax(bounds.m_max, upper);
        lowerBound.setXYZ(merged.m_min);
        upperBound.setXYZ(merged.m_max);
    }
    void setAabb(const hkAabb &bounds) {
        m_aabb.m_min.setXYZ(bounds.m_min);
        m_aabb.m_max.setXYZ(bounds.m_max);
    }
};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    __forceinline int metricSelect(const MetricData &leaf, const Node *a, const Node *b) const {
        hkAabb aabbA, aabbB;
        hkVector4f centerA, extentA, centerB, extentB;
        a->getAabb(aabbA);
        b->getAabb(aabbB);
        centerA.setAdd(aabbA.m_min, aabbA.m_max);
        extentA.setSub(aabbA.m_max, aabbA.m_min);
        centerA.sub(leaf.m_center);
        extentA.add(leaf.m_extent);
        centerB.setAdd(aabbB.m_min, aabbB.m_max);
        extentB.setSub(aabbB.m_max, aabbB.m_min);
        centerB.sub(leaf.m_center);
        extentB.add(leaf.m_extent);
        const hkSimdFloat32 distanceA = centerA.dot<3>(centerA);
        const hkSimdFloat32 costA = distanceA * extentA.horizontalAdd<3>();
        const hkSimdFloat32 distanceB = centerB.dot<3>(centerB);
        const hkSimdFloat32 costB = distanceB * extentB.horizontalAdd<3>();
        return (costA > costB) ? 1 : 0;
    }
};
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
    hkArray<Codec> m_nodes;
    hkUint16 m_firstFree;
    hkResult reserveNodes(int numAdditionalNodes);
    __forceinline hkUint16 allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        const hkUint16 index = m_firstFree;
        m_firstFree = m_nodes[m_firstFree].nextFree();
        return index;
    }
    Codec *node(hkUint16 index) { return &m_nodes[index]; }
    hkUint16 indexOf(const Codec *n) const { return (hkUint16)(n - m_nodes.begin()); }
};
struct DynamicStorage16 : DynamicStorage<0, AnisotropicMetric, Codec32> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUint16 m_root;
    void compactIndices();
    hkResult rebuildBranchSAH(hkUint16 branch, hkBool minimize, int numBins, int bottomUpThreshold);

    __forceinline hkResult rebuildSAH() { return rebuildBranchSAH(m_root, true, 32, 16); }
    __forceinline hkUint16 next(hkUint16 branch, hkUint16 &current) {
        if (current) {
            hkUint16 left = node(current)->getChild(0);
            if (left) {
                return left;
            } else {
                hkUint16 parent = node(current)->parent();
                while (parent != branch && node(parent)->getChild(1) == current) {
                    current = parent;
                    parent = node(current)->parent();
                }
                hkUint16 right = parent ? node(parent)->getChild(1) : current;
                return parent == branch && right == current ? 0 : right;
            }
        }
        return 0;
    }
    __forceinline void collectLeaves(hkArray<hkUint16> &leaves) {
        const hkUint16 branch = m_root;
        if (!branch)
            return;
        if (!node(branch)->isLeaf()) {
            for (hkUint16 i = node(branch)->getChild(0); i; i = next(branch, i))
                if (node(i)->isLeaf())
                    leaves.pushBack(i);
        } else {
            leaves.pushBack(branch);
        }
    }

    __forceinline hkUint16 insert(const hkAabb &aabb, hkUint16 data) {
        const hkUint16 leaf = allocateNode();
        Codec32 *added = node(leaf);
        added->children()[0] = 0;
        added->children()[1] = data;
        added->setAabb(aabb);
        hkAabb bounds;
        node(leaf)->getAabb(bounds);
        const hkUint16 root = m_root;
        if (root) {
            const hkUint16 branch = allocateNode();
            Codec32 *parent = node(branch);
            Codec32 *sibling = node(root);
            hkUint16 left;
            while ((left = sibling->getChild(0)) != 0) {
                MetricData metric;
                metric.m_center.setAdd(bounds.m_min, bounds.m_max);
                metric.m_extent.setSub(bounds.m_max, bounds.m_min);
                Codec32 *children[2] = {node(left), node(sibling->getChild(1))};
                sibling->include(bounds);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            const hkUint16 parentId = indexOf(parent);
            if (sibling->parent()) {
                const hkUint16 previous = sibling->parent();
                const bool right = node(previous)->getChild(1) == indexOf(sibling);
                node(previous)->children()[right] = parentId;
            } else {
                m_root = parentId;
            }
            parent->setParent(sibling->parent());
            parent->children()[0] = indexOf(sibling);
            parent->children()[1] = leaf;
            sibling->setParent(parentId);
            node(leaf)->setParent(parentId);
            hkAabb merged;
            sibling->getAabb(merged);
            merged.includeAabb(bounds);
            parent->setAabb(merged);
        } else {
            m_root = leaf;
            node(leaf)->setParent(0);
        }
        ++m_numLeaves;
        return leaf;
    }
};
struct DefaultTree32Storage : Tree<DynamicStorage16> {
    DefaultTree32Storage();
};
} // namespace hkcdDynamicTree
struct hknpDynamicCompoundShapeTree : hkcdDynamicTree::DefaultTree32Storage {};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    class hkRefCountedProperties *m_properties;
};
template <class T> struct hknpSparseCompactMap {
    hkUint32 m_secondaryKeyMask, m_sencondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape {
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag, m_destructionTag;
    hkUint8 tagData[4];
    hkUint8 m_isFree;
    hkUint8 m_padding[25];
    void calculateAabb(hkAabb &) const;
    __forceinline void setLeafIndex(int leaf) { m_transform.getTranslation().setInt24W(leaf); }
};
template <class T> struct hkFreeListArrayElement {
    T m_pod;
};
template <class T, class Handle, int Growth, class Operations> struct hkFreeListArray {
    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;
    int getCapacity() const { return m_elements.getSize(); }
    const T &operator[](Handle handle) const { return m_elements[handle.value()].m_pod; }
};
struct hknpShapeSignals {
    struct ShapeMutatedSignal {
        void *m_slots;
    } m_shapeMutated;
    struct ShapeDestroyedSignal {
        void *m_slots;
    } m_shapeDestroyed;
};
typedef hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
class hknpCompoundShape : public hknpCompositeShape {
  protected:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};
struct hknpDynamicCompoundShapeData : hkReferencedObject {
    hknpDynamicCompoundShapeTree m_aabbTree;
};
class hknpDynamicCompoundShape : public hknpCompoundShape {
    hknpDynamicCompoundShapeData *m_boundingVolumeData;

  protected:
    void buildBoundingVolume();
    struct Iterator {
        const hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> &instances;
        int index;
        Iterator(const hknpDynamicCompoundShape &s) : instances(s.m_instances), index(-1) { next(); }
        void next() {
            while (hkBool(++index < instances.getCapacity()))
                if (!instances.m_elements[static_cast<short>(index)].m_pod.m_isFree)
                    return;
            index = -1;
        }
        short getIndex() const { return static_cast<short>(index); }
        const hknpShapeInstance &get() const { return instances[hknpShapeInstanceId(getIndex())]; }
    };
};
template <class T> class hkLocalArray : public hkArray<T> {
  public:
    __forceinline hkLocalArray(int capacity) {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data) {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T *m_localMemory;
    int m_initialCapacity;
};

static_assert(sizeof(hknpCompoundShape) == 192, "compound shape size");
static_assert(sizeof(hknpShapeInstance) == 128, "instance stride");
static_assert(sizeof(hknpDynamicCompoundShapeData) == 56, "bounding volume data size");

// src: PC_PDB_2019 0x1415231d0
void hknpDynamicCompoundShape::buildBoundingVolume() {
    hknpDynamicCompoundShapeTree &tree = (m_boundingVolumeData = new hknpDynamicCompoundShapeData)->m_aabbTree;
    tree.reserveNodes(2 * m_instances.getCapacity());
    if (m_instances.getCapacity() > 0) {
        int numInstances = 0;
        for (Iterator it(*this); it.index != -1; it.next()) {
            hkAabb aabb;
            it.get().calculateAabb(aabb);
            tree.insert(aabb, it.getIndex());
            ++numInstances;
        }
        if (tree.rebuildSAH() == HK_SUCCESS)
            tree.compactIndices();

        hkLocalArray<hkUint16> leaves(numInstances);
        tree.collectLeaves(leaves);
        for (int i = 0, count = leaves.getSize(); i < count; ++i) {
            const hkLong leaf = leaves[i];
            const short id = static_cast<short>(tree.m_nodes.begin()[leaf].getChild(1));
            m_instances.m_elements[id].m_pod.setLeafIndex(static_cast<int>(leaf));
        }
    }
}
}   // namespace f4m_1415231d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415268d0
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::calcAabbImpl<hknpDynamicCompoundShapeTree>   hknpcompoundshapeinternals.h:1109
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415268e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
    // 32-byte node: the AABB with the parent index in min.w and the two child indices in max.w.
    struct Codec32
    {
        union
        {
            hkQuadFloat32 m_min;
            struct
            {
                hkReal m_minXYZ[3];
                hkUint32 m_parent;
            };
        };
        union
        {
            hkQuadFloat32 m_max;
            struct
            {
                hkReal m_maxXYZ[3];
                hkUint16 m_children[2];
            };
        };

        bool isInternal() const { return m_children[0] != 0; }
    };

    struct DynamicStorage16
    {
        typedef Codec32 Node;
        typedef hkUint16 Index;

        hkArray<Node> m_nodes;
        Index m_firstFree;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        typedef typename STORAGE::Node Node;
        typedef typename STORAGE::Index Index;

        struct NodeContext
        {
            hkAabb m_aabb;
            const Node* m_node;
            Index m_index;

            bool isInternal() const { return m_node->isInternal(); }
        };

        bool isEmpty() const { return m_root == 0; }

        void initializeRootContext(NodeContext& context) const
        {
            context.m_index = m_root;
            context.m_node = &this->m_nodes[context.m_index];
            hkVector4f max; max.m_quad = context.m_node->m_max;
            context.m_aabb.m_max.setXYZ_0(max);
            context.m_aabb.m_min.m_quad = context.m_node->m_min;
        }

        void fetchChildren(const NodeContext& parent, NodeContext* children) const
        {
            {
                NodeContext& child = children[0];
                child.m_index = parent.m_node->m_children[0];
                child.m_node = &this->m_nodes[child.m_index];
                hkVector4f max; max.m_quad = child.m_node->m_max;
                child.m_aabb.m_max.setXYZ_0(max);
                child.m_aabb.m_min.m_quad = child.m_node->m_min;
            }
            {
                NodeContext& child = children[1];
                child.m_index = parent.m_node->m_children[1];
                child.m_node = &this->m_nodes[child.m_index];
                hkVector4f max; max.m_quad = child.m_node->m_max;
                child.m_aabb.m_max.setXYZ_0(max);
                child.m_aabb.m_min.m_quad = child.m_node->m_min;
            }
        }

        void getDomain(hkAabb& domainAabb) const
        {
            if (m_root)
            {
                const Node& node = this->m_nodes[m_root];
                hkVector4f max; max.m_quad = node.m_max;
                domainAabb.m_max.setXYZ_0(max);
                domainAabb.m_min.m_quad = node.m_min;
            }
            else
                domainAabb.setEmpty();
        }

        int m_numLeaves;
        hkUint32 m_path;
        Index m_root;
    };
}

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>
{
};

struct hknpDynamicCompoundShapeData : public hkReferencedObject
{
    hknpDynamicCompoundShapeTree m_aabbTree;
};

struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    const void* m_shape;
    hkUint16 m_shapeTag;
    hkUint8 m_destructionTag;
    hkUint8 m_padding[37];
};

class hknpDynamicCompoundShape
{
public:
    void* m_vtable;
    char m_shapeBase[0x58];
    hkArray<hknpShapeInstance> m_instances;
    char m_compoundBase[0x50];
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};

struct hknpDynamicCompoundShapeInternals
{
    static const hknpDynamicCompoundShapeTree* getTree(const hknpDynamicCompoundShape* shape)
    {
        return &shape->m_boundingVolumeData->m_aabbTree;
    }

    static const hknpShapeInstance& getInstance(const hknpDynamicCompoundShape* shape, hkInt16 instanceId)
    {
        return shape->m_instances[instanceId];
    }
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS
{
    template <typename TREE>
    static void calcAabbImpl(const hknpDynamicCompoundShape* shape, hkAabb& aabbOut);
};

extern const char DAT_142dbd810[];
extern const char DAT_142dbd860[];

// src: PC_PDB_2019 0x1415268e0
template <>
template <>
void hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::calcAabbImpl<hknpDynamicCompoundShapeTree>(
    const hknpDynamicCompoundShape* shape, hkAabb& aabbOut)
{
    typedef hknpDynamicCompoundShapeTree TREE;
    aabbOut.setEmpty();
    const TREE* tree = getTree(shape);
    if (!tree->isEmpty())
    {
        hkInplaceArray<TREE::NodeContext, 32> stack;
        tree->initializeRootContext(stack.expandOne());
        do
        {
            TREE::NodeContext node = stack.back();
            stack.popBack();
            if (node.isInternal())
            {
                tree->fetchChildren(node, stack.expandBy(2));
            }
            else
            {
                const hknpShapeInstance& instance = getInstance(shape, node.m_node->m_children[1]);
                // Q14: the instance flags are a hkUint16 in column 0 W; bit 6 = enabled
                if ((hkUint16)((hkUint32)instance.m_transform.getColumn<0>().getInt24W() >> 6) & 1)
                    aabbOut.includeAabb(node.m_aabb);
            }
        } while (stack.getSize());

        if (aabbOut.isEmpty())
        {
            hkStringBuf str;
            str.printf(DAT_142dbd810, shape);
            hkAabb domainAabb;
            tree->getDomain(domainAabb);
            hkVector4f center;
            domainAabb.getCenter(center);
            aabbOut.includePoint(center);
        }
    }
    else
    {
        hkStringBuf str;
        str.printf(DAT_142dbd860, shape);
        aabbOut.includePoint(hkVector4f::getZero());
    }
}
}   // namespace f4m_1415268e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141530b70
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> >::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicT   hkcdtreequeriesinternals.inl:883
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141530b80 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
extern hkUint32 hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];
}

class hknpShape;
class hknpCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpDynamicCompoundShapeInternals;
struct hknpCollisionQueryDispatcherBase;


struct hkMonitorStreamLite {
    struct Entry {
        const char* m_name;
        hkUint32 m_ticks;
        hkUint32 m_pad0c;
    };
    void* m_pad00;
    Entry* m_end;
    void* m_pad10;
    Entry* m_capacityEnd;
};

__forceinline void timerMark(hkMonitorStreamLite* ms, const char* name)
{
    if (ms->m_end < ms->m_capacityEnd) {
        hkMonitorStreamLite::Entry* e = ms->m_end;
        e->m_name = name;
        e->m_ticks = static_cast<hkUint32>(__rdtsc());
        ms->m_end = e + 1;
    }
}

struct hknpCollisionQueryType {
    enum Enum {
        QUERY_AABB = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        GET_CLOSEST_POINTS = 3
    };
};

struct hknpMaterialIdDiscriminant {};
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff)
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {}
};

struct hknpShapeKeyPath {
    hkUint32 m_key;
    hkInt32 m_size;

    __forceinline hknpShapeKeyPath()
        : m_key(0xffffffffu)
        , m_size(0)
    {}

    __forceinline void append(hkUint32 key, int numBits) {
        const hkInt32 oldSize = m_size;
        const hkUint8 newSize = static_cast<hkUint8>(oldSize + numBits);
        __assume(newSize <= 32);
        m_key = (((key + 1) << static_cast<hkUint8>(32 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[oldSize]);
        m_size += numBits;
    }
};

class hknpBody;

struct hknpShapeKeyMask {
    void* m_vtable;
    hkUint64 m_pad08;
    hknpShapeKeyMask** m_childMasks;
    hkUint64 m_pad18;
    const hkUint32* m_enabledBits;
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    hkUint32 m_parentShapeSize;
    hkUint32 m_f34;
    hkUint32 m_f38;
    hkUint32 m_pad3c;
    hkVector4f m_v40;
    hkVector4f m_v50;

    __forceinline hknpShapeQueryInfo()
        : m_shapeKeyPath()
    {}

    __forceinline hknpShapeQueryInfo& operator=(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = nullptr;
        m_f34 = o.m_f34;
        m_f38 = o.m_f38;
        m_v40 = o.m_v40;
        m_v50 = o.m_v50;
        m_parentShapeSize = o.m_parentShapeSize;
        return *this;
    }
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hkUint8 m_pad19[7];
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    __forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction) {
        hkVector4f d;
        d.setXYZ_W(direction, fraction);
        d.zeroIfTrue(d.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
        inv.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_direction = d;
        m_invDirection = inv;
    }
};

struct hknpRayCastQuery : public hknpCollisionQuery {
    hkcdRay m_ray;
    hkVector4f m_v50;
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        hkUint32 m_pad2c;
        const hknpShape* m_shape;
    };

    virtual void vslot4() = 0;
    virtual bool isCollisionEnabled(
        hknpCollisionQueryType::Enum queryType,
        bool queryAndTargetSwapped,
        const FilterInput& inputA,
        const FilterInput& inputB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterData) const = 0;
    virtual void decode(
        hkUint16 shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        hkUint32 shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* dataOut) const = 0;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    virtual void addHit(const void* hit) = 0;
    virtual bool hasHit() const = 0;

    hkInt32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

class hknpShape : public hkReferencedObject {
public:
    virtual int getType() const = 0;
    virtual int calcSize() const = 0;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const = 0;
    virtual void* getMutationSignals() = 0;
    virtual int getNumberOfSupportVertices() const = 0;
    virtual const void* getSupportVertices(void*, int) const = 0;
    virtual void getSupportingVertex(const hkVector4f&, void*) const = 0;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, void*) const = 0;
    virtual int getNumberOfFaces() const = 0;
    virtual void getFaceInfo(int, hkVector4f&, int&) const = 0;
    virtual int getFaceVertices(int, hkVector4f&, void*) const = 0;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const void*, bool, int, hkVector4f&, int&) const = 0;
    virtual float calcMinAngleBetweenFaces() const = 0;
    virtual void getSignedDistances(const void*, void*) const = 0;
    virtual int getSignedDistanceContacts(const void*, float, int, void*) const = 0;
    virtual hknpShapeKeyMask* createShapeKeyMask() const = 0;
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const void*) const = 0;
    virtual int getLeafShapes(const hkUint32*, int, void*) const = 0;
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const = 0;

    hkUint8 m_flags;
    hkUint8 m_type;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
};

struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_pad5c[0x24];

    __forceinline hkUint32 getFlags() const {
        return reinterpret_cast<const hkUint32*>(&m_transform)[3];
    }
};

class hknpCompoundShape : public hknpShape {
public:
    hkUint8 m_pad18[0x48];
    hknpShapeInstance* m_instances;
};

struct hknpCompoundShapeRayCastChildCollector {
    void* m_vtable;
    hkInt32 m_hints;
    hkUint32 m_pad0c;
    hkSimdFloat32 m_earlyOutThreshold;
    hkVector4f m_scale;
    hkVector4f m_invScale;
    const hkTransformf* m_childToWorld;
    hknpCollisionQueryCollector* m_parentCollector;
};

namespace hkcdStaticTree {
class DynamicStorage6 {
public:
    struct Node {
        hkUint8 m_aabb[3];
        hkUint8 m_dataHi;
        hkUint16 m_dataLo;
    };
};

template <typename STORAGE>
struct Tree {
    struct Slot {
        hkUint32 m_data;
    };
    struct NodeContext {
        hkAabb m_aabb;
        hkInt32 m_index;
        hkUint32 m_pad24[3];
        const typename STORAGE::Node* m_node;
    };
    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

namespace hkcdDynamicTree {
struct DynamicStorage16 {
    struct Node {
        hkUint8 m_pad[0x1e];
        hkUint16 m_data;
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;
        const typename STORAGE::Node* m_node;
    };
    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {};
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> {};

namespace hkcdTreeQueriesStacks {
template <int N, typename SLOT>
struct Dynamic {};
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct RayCastWrapperExternal {
        QUERY* m_query;

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf) const;
    };

    template <typename QUERY>
    struct VisibilityWrapper {
        QUERY* m_query;
        hkUint8 m_pad08[0x38];
        hkBool m_keepGoing;

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline {
        template <typename TREE, typename STACK2, typename VISITOR>
        static void processLeaf(
            const TREE& tree,
            STACK2& stack,
            VISITOR& visitor,
            const typename TREE::NodeContext& leaf);
    };
};

template <typename Internals>
class hknpCompoundShapeInternals {
public:
    template <int N>
    struct RayCast {
        const hknpCompoundShape* m_shape;
        const hknpShapeKeyMask* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        hknpCompoundShapeRayCastChildCollector m_childCollector;

        template <typename NODE_CONTEXT>
        bool processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray);
    };
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1> StaticRayCast1;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0> StaticRayCast0;
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> DynamicRayCast0;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext DynamicNodeContext;

__forceinline void setMulTransform(hkTransformf& out, const hkTransformf& a, const hkTransformf& b)
{
    const hkRotationf rot = a.getRotation();
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&b);
    for (int i = 3; i >= 0; i--) {
        dst[i]._setRotatedDir(rot, src[i]);
    }
    out.getTranslation().add(a.getTranslation());
}

template <typename RAYCAST>
__forceinline bool rayFilterAllows(
    RAYCAST* rc,
    const hknpQueryFilterData& filterData,
    hkUint32 shapeKey,
    const hknpShape* childShape)
{
    const hknpCollisionFilter* filter = rc->m_query->m_filter;
    if (filter == nullptr) {
        return true;
    }
    hknpCollisionFilter::FilterInput inputA;
    inputA.m_filterData = hknpQueryFilterData();
    inputA.m_filterData.m_materialId = rc->m_query->m_filterData.m_materialId;
    inputA.m_filterData.m_collisionFilterInfo = rc->m_query->m_filterData.m_collisionFilterInfo;
    inputA.m_filterData.m_userData = rc->m_query->m_filterData.m_userData;
    inputA.m_body = nullptr;
    inputA.m_rootShape = nullptr;
    inputA.m_parentShape = nullptr;
    inputA.m_shapeKey = 0xffffffffu;
    inputA.m_shape = nullptr;

    hknpCollisionFilter::FilterInput inputB;
    inputB.m_filterData = filterData;
    inputB.m_body = rc->m_targetShapeInfo->m_body;
    inputB.m_rootShape = rc->m_targetShapeInfo->m_rootShape;
    inputB.m_parentShape = rc->m_shape;
    inputB.m_shapeKey = shapeKey;
    inputB.m_shape = childShape;

    return filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, inputA, inputB);
}

template <bool USE_MASK, typename RAYCAST>
__forceinline void castRayIntoInstance(
    RAYCAST* rc,
    const hknpShapeInstance& instance,
    hkInt32 instanceId,
    const hknpShape* childShape,
    const hknpQueryFilterData& filterData,
    const hknpShapeKeyPath& path)
{
    const hkVector4f scale = instance.m_scale;
    hkVector4f invScale;
    invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(scale);
    hkTransformf childToWorld;
    setMulTransform(childToWorld, *rc->m_targetShapeInfo->m_shapeToWorld, instance.m_transform);
    const hknpRayCastQuery* query = rc->m_query;
    hknpCollisionQueryCollector* collector = rc->m_collector;
    hknpRayCastQuery localQuery = *query;

    hkVector4f localOrigin;
    {
        hkVector4f t0;
        t0.setSub(query->m_ray.m_origin, instance.m_transform.getTranslation());
        const hkMatrix3f& r = instance.m_transform.getRotation();
        hkVector4f c0 = r.getColumn<0>();
        hkVector4f c1 = r.getColumn<1>();
        hkVector4f c2 = r.getColumn<2>();
        const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
        c2.m_quad = ctmp;
        const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
        const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
        const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
        localOrigin.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0.m_quad, b0), _mm_mul_ps(c1.m_quad, b1)), _mm_mul_ps(b2, c2.m_quad));
    }
    localOrigin.mul(invScale);

    hkVector4f localDir;
    localDir._setRotatedInverseDir(instance.m_transform.getRotation(), query->m_ray.m_direction);
    localDir.mul(invScale);
    localQuery.m_ray.setDirection(localDir, collector->m_earlyOutThreshold);
    localQuery.m_ray.m_origin = localOrigin;
    hkTransformf identity;
    identity = *reinterpret_cast<const hkTransformf*>(&g_vectorfConstants[HK_QUADREAL_1000]);
    hknpShapeQueryInfo childInfo;
    childInfo = *rc->m_targetShapeInfo;
    childInfo.m_shapeToWorld = &identity;
    childInfo.m_parentShape = rc->m_shape;
    childInfo.m_shapeKeyPath = path;
    const hknpShapeKeyMask* childMask = (USE_MASK && rc->m_shapeKeyMask != nullptr) ? rc->m_shapeKeyMask->m_childMasks[instanceId] : nullptr;
    childInfo.m_shapeKeyMask = childMask;

    hknpCompoundShapeRayCastChildCollector& cc = rc->m_childCollector;
    cc.m_parentCollector = collector;
    cc.m_childToWorld = &childToWorld;
    cc.m_scale = scale;
    cc.m_invScale = invScale;
    cc.m_hints = collector->m_hints;
    cc.m_earlyOutThreshold = collector->m_earlyOutThreshold;

    childShape->castRayImpl(
        rc->m_queryContext,
        localQuery,
        filterData,
        childInfo,
        reinterpret_cast<hknpCollisionQueryCollector*>(&cc));
}

__forceinline hkInt32 readInstanceId(const StaticNodeContext& leaf) {
    const hkcdStaticTree::DynamicStorage6::Node* node = leaf.m_node;
    return (node->m_dataHi << 16) | node->m_dataLo;
}

__forceinline hkInt32 readInstanceId(const DynamicNodeContext& leaf) {
    return leaf.m_node->m_data;
}

template <bool USE_MASK>
__forceinline bool checkLeafMask(const hknpShapeKeyMask* leafMask, const StaticNodeContext& leaf) {
    if (USE_MASK && leafMask != nullptr) {
        const hkInt32 index = leaf.m_index;
        if (((leafMask->m_enabledBits[index / 32] >> (index % 32)) & 1) == 0) {
            return false;
        }
    }
    return true;
}

template <bool USE_MASK>
__forceinline bool checkLeafMask(const hknpShapeKeyMask* /*leafMask*/, const DynamicNodeContext& /*leaf*/) {
    return true;
}

struct ScopeTimer {
    hkMonitorStreamLite* m_ms;
    const char* m_endName;
    __forceinline ScopeTimer(hkMonitorStreamLite* ms, const char* s, const char* e) : m_ms(ms), m_endName(e) { timerMark(m_ms, s); }
    __forceinline ~ScopeTimer() { timerMark(m_ms, m_endName); }
};

template <bool USE_MASK, typename RAYCAST, typename NODE_CONTEXT>
__forceinline void processRayCastLeaf(RAYCAST* rc, const NODE_CONTEXT& leaf)
{
    if (!checkLeafMask<USE_MASK>(rc->m_shapeKeyMask, leaf)) {
        return;
    }

    const hkInt32 instanceId = readInstanceId(leaf);
    const hknpShapeInstance& instance = rc->m_shape->m_instances[static_cast<hkInt16>(instanceId)];
    if ((static_cast<hkUint8>(instance.getFlags() >> 6) & 1) == 0) {
        return;
    }

    {
    const hknpShape* childShape = instance.m_shape;
    hknpQueryFilterData filterData = *rc->m_targetShapeFilterData;
    hknpShapeKeyPath path = rc->m_targetShapeInfo->m_shapeKeyPath;
    path.append(static_cast<hkUint32>(instanceId), rc->m_shape->m_numShapeKeyBits);

    if (rc->m_queryContext->m_shapeTagCodec != nullptr) {
        rc->m_targetShapeTagCodec->decode(
            instance.m_shapeTag,
            hknpCollisionQueryType::RAY_CAST,
            rc->m_targetShapeInfo->m_body,
            rc->m_targetShapeInfo->m_rootShape,
            rc->m_shape,
            path.m_key,
            childShape,
            &filterData);

        if (!rayFilterAllows(rc, filterData, path.m_key, childShape)) {
            return;
        }
    }

    castRayIntoInstance<USE_MASK>(rc, instance, instanceId, childShape, filterData, path);
    }
}

template <bool USE_MASK, typename RAYCAST, typename NODE_CONTEXT>
__forceinline hkBool processRayCastLeafKeepGoing(RAYCAST* rc, const NODE_CONTEXT& leaf)
{
    processRayCastLeaf<USE_MASK>(rc, leaf);
    return !rc->m_collector->hasHit();
}

template <> template <> template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapperExternal<DynamicRayCast0>::processLeaf<DynamicNodeContext>(const DynamicNodeContext& leaf) const {
    DynamicRayCast0* rc = m_query;
    hkMonitorStreamLite* ms = static_cast<hkMonitorStreamLite*>(TlsGetValue(hkMonitorStream_m_instance));
    ScopeTimer _t(ms, "TtprocessLeaf", DAT_142c630d0);
    processRayCastLeaf<false>(rc, leaf);
    rc->m_collector->hasHit();
}
}   // namespace f4m_141530b80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

