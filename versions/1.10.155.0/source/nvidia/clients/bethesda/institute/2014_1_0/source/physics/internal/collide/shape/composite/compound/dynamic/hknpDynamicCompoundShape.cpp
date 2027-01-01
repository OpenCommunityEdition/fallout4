#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <utility>
#include <windows.h>

// @f4 0x141522200
// hknpDynamicCompoundShape::optimize   hknpdynamiccompoundshape.cpp:117
namespace f4m_141522210 {
namespace hkcdDynamicTree {
struct DynamicStorage16;
template <class T>
struct Tree {
    void optimizeIncremental(int, int);
};
}

struct TreeHolder {
    char m_space[0x10];
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> tree;
};

struct TreeOwner {
    char m_space[0xc0];
    TreeHolder* m_treeHolder;
};

void hknpDynamicCompoundShape_optimize(void* p) {
    TreeHolder* holder = ((TreeOwner*)p)->m_treeHolder;
    int count = 1;
    holder->tree.optimizeIncremental(count, count + 1);
}
}   // namespace f4m_141522210

// @f4 0x141522220
// hknpDynamicCompoundShape::rebuild   hknpdynamiccompoundshape.cpp:108
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141522230 {
// hknpDynamicCompoundShape::rebuild: rebuild the instance tree with SAH, compact it, then record each leaf's node
// index in the instance it refers to.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 32-byte node with 16-bit links: an AABB whose minimum's w holds the parent and
    // whose maximum's w holds the two children (a leaf has no first child and keeps its data in the second).
    struct Node16
    {
        hkReal m_min[3];
        hkUint16 m_parent;
        hkUint16 m_pad;
        hkReal m_max[3];
        hkUint16 m_children[2];
    };

    struct DynamicStorage16
    {
        typedef hkUint16 Index;
        typedef Node16 Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes.begin()[i]; }

        hkArray<Node> m_nodes;
        Index m_firstFree;
        int m_numLeaves;
        hkUint64 m_path;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (isInternal(node))
            {
                return getChild(node, 0);
            }
            Index prev = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && getChild(parent, 1) == prev)
            {
                prev = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? getChild(parent, 1) : prev;
            if (parent == root && next == prev)
            {
                return 0;
            }
            return next;
        }

        template <typename COLLECTOR>
        __forceinline void collectLeavesWithCollector(Index node, COLLECTOR& collector) const
        {
            if (node)
            {
                if (isInternal(node))
                {
                    const Index parent = node;
                    node = getChild(parent, 0);
                    while (node)
                    {
                        if (!isInternal(node))
                        {
                            collector.append(*this, node);
                        }
                        const Index next = nextLeftNode(parent, node);
                        node = next;
                    }
                }
                else
                {
                    collector.append(*this, node);
                }
            }
        }

        hkResult rebuildBranchSAH(Index branch, hkBool updateParents, int maxLeavesPerBranch, int sahLeaves);
        void compactIndices();

        Index m_root;
    };
};

// Private stand-in: only the instance array (+0x60, 0x80-byte instances) is touched here.
struct hknpDynamicCompoundShapeInstanceStandIn
{
    hkUint8 m_pad0[0x3c];
    hkUint32 m_leafIndex;
    hkUint8 m_pad40[0x40];
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> hkcdDynamicTree16;

// Private stand-in for the referenced object holding the instance bounding volume tree.
struct hknpDynamicCompoundShapeTreeStandIn : public hkReferencedObject
{
    hkcdDynamicTree16 m_tree;
};

class hknpDynamicCompoundShape
{
public:
    void rebuild();

    hkUint8 m_pad0[0x60];
    hknpDynamicCompoundShapeInstanceStandIn* m_instances;
    hkUint8 m_pad68[0x58];
    hknpDynamicCompoundShapeTreeStandIn* m_boundingVolumeData;
};

struct hknpDynamicCompoundShapeInternals
{
    // Private stand-in: stores each leaf's node index (tagged 0x3f000000) in the instance the leaf refers to.
    struct UpdateNodeToLeafMapping
    {
        template <typename TREE>
        __forceinline void append(const TREE& tree, typename TREE::Index leaf)
        {
            const hkInt16 instanceId = (hkInt16)tree.getChild(leaf, 1);
            m_shape->m_instances[instanceId].m_leafIndex = leaf | 0x3f000000;
        }

        hknpDynamicCompoundShape* m_shape;
    };
};

// src: PC_PDB_2019 0x141522230
void hknpDynamicCompoundShape::rebuild()
{
    hkcdDynamicTree16& tree = m_boundingVolumeData->m_tree;
    const hkResult result = tree.rebuildBranchSAH(tree.m_root, true, 32, 16);
    if (result == HK_SUCCESS)
    {
        tree.compactIndices();
    }
    hknpDynamicCompoundShapeInternals::UpdateNodeToLeafMapping mapping;
    mapping.m_shape = this;
    m_boundingVolumeData->m_tree.collectLeavesWithCollector(m_boundingVolumeData->m_tree.m_root, mapping);
}
}   // namespace f4m_141522230
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141522750
// hknpDynamicCompoundShape::getInstanceAabb   hknpdynamiccompoundshape.cpp:184
namespace f4m_141522760 {
struct Record_141522760 {
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint64_t unk18;       
    uint64_t unk20;       
    uint64_t unk28;       
    uint64_t unk30;       
    uint32_t unk38;       
    uint16_t unk3c;       
    uint16_t unk3e;       
    uint64_t unk40;       
    uint64_t unk48;       
    uint64_t unk50;       
    uint64_t unk58;       
    uint64_t unk60;       
    uint64_t unk68;       
    uint64_t unk70;       
    uint64_t unk78;       
};

struct Value_141522760 {
    __m128 head;                 
    uint32_t unk10;              
    uint32_t unk14;              
    uint32_t unk18;              
};

struct Table_141522760 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    Value_141522760* values;        
};

struct Source_141522760 {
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
    Record_141522760* records;      
    uint64_t unk68;                 
    uint64_t unk70;                 
    uint64_t unk78;                 
    uint64_t unk80;                 
    uint64_t unk88;                 
    uint64_t unk90;                 
    uint64_t unk98;                 
    uint64_t unka0;                 
    uint64_t unka8;                 
    uint64_t unkb0;                 
    uint64_t unkb8;                 
    Table_141522760* table;         
};

void hknpDynamicCompoundShape_getInstanceAabb(Source_141522760* source, int16_t index, Value_141522760* out)
{
    uint16_t tableIndex = source->records[index].unk3c;
    const Value_141522760& value = source->table->values[tableIndex];

    __m128i tail = _mm_load_si128(reinterpret_cast<const __m128i*>(&value.unk10));
    _mm_store_ps(reinterpret_cast<float*>(&out->unk10),
                 _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(tail, 4), 4)));
    out->head = value.head;
}
}   // namespace f4m_141522760

// @f4 0x141523010
// hknpDynamicCompoundShape::getClosestPointsImpl   hknpdynamiccompoundshape.cpp:215
namespace f4m_141523020 {
extern "C" uint32_t hkMonitorStream_m_instance;
extern "C" const char DAT_142c630d0[];
extern "C" const __m128 DAT_143828470;

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

















class hknpBody;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpQueryFilterData;
struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;

class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

struct hknpDynamicCompoundShapeTree {
    uint64_t m_treeWords[5];
};

class hknpDynamicCompoundShapeData : public hkReferencedObject {
public:
    hknpDynamicCompoundShapeTree m_tree;
};

struct hknpCompoundShapeBody {
    uint64_t m_compoundWords[18];
};

class hknpDynamicCompoundShape : public hknpShape {
public:
    hknpCompoundShapeBody m_compound;
    hknpDynamicCompoundShapeData* m_boundingVolumeData;

    static void getClosestPointsImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpDynamicCompoundShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector);
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline void getTransformWithScale(const hkTransformf& T, hkTransformf& out) const
    {
        __m128 s = m_shapeScale.m_quad;
        __m128 sx = _mm_shuffle_ps(s, s, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 sy = _mm_shuffle_ps(s, s, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 sz = _mm_shuffle_ps(s, s, _MM_SHUFFLE(2, 2, 2, 2));
        out.getColumn(0).m_quad = _mm_mul_ps(sx, T.getColumn(0).m_quad);
        out.getColumn(1).m_quad = _mm_mul_ps(sy, T.getColumn(1).m_quad);
        out.getColumn(2).m_quad = _mm_mul_ps(sz, T.getColumn(2).m_quad);
        out.getTranslation().m_quad = _mm_add_ps(m_shapeScaleOffset.m_quad, T.getTranslation().m_quad);
    }
};

struct hknpCollisionQuery {
    uint64_t m_queryWords[4];
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdTreeQueriesStacks {
    struct Dynamic;
}

template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(const TREE& tree, const hkAabb& aabb, QUERY& query, const hkSimdFloat32& maxDistSq);
};

struct hknpDynamicCompoundShapeInternals {};

template <class INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS {
    template <int FILTER>
    struct Accessor {
        const hknpDynamicCompoundShape* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const hknpDynamicCompoundShape& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER>
    struct ClosestPointsToConvexQuery : public Accessor<FILTER> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        __forceinline void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const hknpDynamicCompoundShape& targetShape,
            const hknpQueryFilterData& targetShapeFilterData,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget,
            bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector)
        {
            Accessor<FILTER>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_queryToTarget = queryToTarget;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
        }
    };
};

// src: PC_PDB_2019 0x141523020
void hknpDynamicCompoundShape::getClosestPointsImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpDynamicCompoundShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtCompoundGetClosestPoints");

    const hknpDynamicCompoundShape& compoundShape = *targetShape;
    hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ClosestPointsToConvexQuery<0> treeQuery;
    treeQuery.initialize(queryContext, query, queryShapeInfo, compoundShape, targetShapeFilterData, targetShapeInfo,
                         queryToTarget, queryAndTargetSwapped, collector);

    hkTransformf queryToTargetScaled;
    queryShapeInfo.getTransformWithScale(queryToTarget, queryToTargetScaled);

    hkAabb queryAabb;
    query.m_shape->calcAabb(queryToTargetScaled, queryAabb);

    hkSimdFloat32 maxDistSq;
    __m128 d = _mm_max_ps(DAT_143828470, collector->m_earlyOutThreshold.m_real);
    maxDistSq.m_real = _mm_mul_ps(d, d);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        compoundShape.m_boundingVolumeData->m_tree, queryAabb, treeQuery, maxDistSq);

    TimerCommand(stream, DAT_142c630d0);
}
}   // namespace f4m_141523020

// @f4 0x141523d80
// hknpDynamicCompoundShape::removeInstancesFromBoundingVolume   hknpdynamiccompoundshape.cpp:136
namespace f4m_141523d90 {

template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
template<class T0> struct hkFreeListArrayElement;
class hkRefCountedProperties;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct Codec32;
}
namespace hkcdDynamicTree {
    class DefaultTree32Storage;
}
namespace hkcdDynamicTree {
    struct DynamicStorage16;
}
struct hknpCollisionDispatchType;
class hknpCompositeShape;
class hknpCompoundShape;
class hknpDynamicCompoundShape;
struct hknpDynamicCompoundShapeData;
struct hknpDynamicCompoundShapeTree;
class hknpShape;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
class hknpShapeSignals;
template<> struct hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>
{
    hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};
struct hknpCollisionDispatchType
{
    enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
};
template<> class hknpSparseCompactMap<unsigned short>
{
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};
struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<hknpShape const > m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
    unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
    virtual ~hkSlot();
    hkPtrAndInt<hkSlot,unsigned int,3> m_next;
    void* m_object;
};
struct hkSignal
{
    hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
struct hkSignal0 : public hkSignal
{
};
template<> struct hkSignal1<unsigned char> : public hkSignal
{
};
class hknpShapeSignals
{
public:
    struct ShapeDestroyedSignal;
    struct ShapeMutatedSignal;
    struct ShapeMutatedSignal : public hkSignal1<unsigned char>
    {
    };
    struct ShapeDestroyedSignal : public hkSignal0
    {
    };
    hknpShapeSignals::ShapeMutatedSignal m_shapeMutated;
    hknpShapeSignals::ShapeDestroyedSignal m_shapeDestroyed;
};
class hknpCompoundShape : public hknpCompositeShape
{
public:
    hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};
class hknpDynamicCompoundShape : public hknpCompoundShape
{
public:
protected:
    void removeInstancesFromBoundingVolume(hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> const * instanceIds, int numIds);
public:
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};
class hkRefCountedProperties
{
public:
    struct Entry;
    struct Entry
    {
        hkRefPtr<hkReferencedObject> m_object;
        unsigned short m_key;
        unsigned short m_flags;
    };
    hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator> m_entries;
};
struct hknpShapeInstanceIdDiscriminant
{
};
namespace hkcdDynamicTree {
    struct Codec32
    {
        hkAabb m_aabb;
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator> m_nodes;
        unsigned short m_firstFree;
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::Codec32> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStorage16 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::Codec32>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStorage16> : public hkcdDynamicTree::DynamicStorage16
    {
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned short m_root;
    };
}
namespace hkcdDynamicTree {
    class DefaultTree32Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>
    {
    public:
    };
}
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::DefaultTree32Storage
{
};
struct hknpDynamicCompoundShapeData : public hkReferencedObject
{
    hknpDynamicCompoundShapeTree m_aabbTree;
};

typedef hknpSparseCompactMap<unsigned short> hkl_t7;
typedef hkSignal1<unsigned char> hkl_t13;
typedef hkPtrAndInt<hkSlot,unsigned int,3> hkl_t16;
template<class V> struct hkFreeListArrayElement { V m_pod; };   // src: Havok 2014 SDK Common/Base/Container/FreeListArray/hkFreeListArray.h (hkFreeListArrayElement)

namespace hkcdDynamicTree {
typedef Tree<DynamicStorage16> Tree16;
typedef Codec32 Node;

static inline Node* getNode(Tree16& t, unsigned short i) { return t.m_nodes.begin() + i; }
static inline unsigned short getIndex(Tree16& t, const Node* n) { return (unsigned short)(n - t.m_nodes.begin()); }
static inline unsigned short getParent(const Node* n) { return (unsigned short)n->m_aabb.m_min.getInt24W(); }
static inline void setParent(Node* n, unsigned short p) { n->m_aabb.m_min.setInt24W(p); }
static inline unsigned short getChild(const Node* n, int i) { return ((const unsigned short*)&n->m_aabb.m_max)[6 + i]; }
static inline void setChild(Node* n, int i, unsigned short c) { ((unsigned short*)&n->m_aabb.m_max)[6 + i] = c; }
static inline void getAabb(const Node* n, hkAabb& out) { out.m_max.setXYZ_0(n->m_aabb.m_max); out.m_min = n->m_aabb.m_min; }
static inline void releaseNode(Tree16& t, unsigned short i) {
    *reinterpret_cast<unsigned short*>(&t.m_nodes[(int)i]) = t.m_firstFree;
    t.m_firstFree = i;
}
static inline int internalIndex(Tree16& t, unsigned short parent, unsigned short child) {
    return getChild(getNode(t, parent), 1) == child;
}
static inline void replaceChild(Tree16& t, unsigned short parent, unsigned short oldChild, unsigned short newChild) {
    setChild(getNode(t, parent), internalIndex(t, parent, oldChild), newChild);
}
static inline hkBool32 updateContain(Tree16& t, unsigned short index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    getAabb(getNode(t, getChild(n, 0)), u);
    hkAabb c1;
    getAabb(getNode(t, getChild(n, 1)), c1);
    u.m_min.setMin(u.m_min, c1.m_min);
    u.m_max.setMax(u.m_max, c1.m_max);
    n->m_aabb.m_min.setXYZ(u.m_min);
    n->m_aabb.m_max.setXYZ(u.m_max);
    return u.contains(aabb);
}
static inline void remove(Tree16& t, unsigned short leaf) {
    hkAabb aabb;
    getAabb(getNode(t, leaf), aabb);
    if (leaf != t.m_root) {
        Node* lf = getNode(t, leaf);
        Node* parent = getNode(t, getParent(lf));
        Node* sibling = getNode(t, getChild(parent, 1 - internalIndex(t, getParent(lf), leaf)));
        if (getParent(parent)) {
            setParent(sibling, getParent(parent));
            replaceChild(t, getParent(parent), getParent(lf), getIndex(t, sibling));
            releaseNode(t, getParent(lf));
            parent = getNode(t, getParent(sibling));
            do {
                unsigned short newParent = getParent(parent);
                unsigned short index = getIndex(t, parent);
                if (updateContain(t, index, aabb))
                    break;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, t.m_root);
            t.m_root = getIndex(t, sibling);
            setParent(sibling, 0);
        }
    } else {
        t.m_root = 0;
    }
    releaseNode(t, leaf);
    --t.m_numLeaves;
}
}

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.h:307 and .inl:1119 internalRemove, inlined)
void hknpDynamicCompoundShape::removeInstancesFromBoundingVolume(const hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>* instanceIds, int numIds)
{
    for (int i = 0; i < numIds; i++) {
        hknpShapeInstance& instance = m_instances.m_elements[instanceIds[i].value()].m_pod;
        hkcdDynamicTree::remove(m_boundingVolumeData->m_aabbTree, (unsigned short)instance.m_transform.getTranslation().getInt24W());
        instance.m_transform.getTranslation().setInt24W(0xffffff);
    }
}


}   // namespace f4m_141523d90

// @f4 0x141523ff0
// hknpDynamicCompoundShape::updateInstancesInBoundingVolume   hknpdynamiccompoundshape.cpp:146
namespace f4m_141524000 {
struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

template <class T>
struct hknpSparseCompactMap
{
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

struct hknpShapeInstance
{
    hkTransformf m_transform;                  // 0x00
    hkVector4f m_scale;                        // 0x40
    const hknpShape* m_shape;                  // 0x50
    hkUint16 m_shapeTag;                       // 0x58
    hkUint16 m_destructionTag;                 // 0x5a
    hkUint8 m_padding[0x80 - 0x5c];
    void calculateAabb(hkAabb& aabb) const;
};

template <class T, class Id, int BlockSize, class Operations>
class hkFreeListArray
{
    hkArray<T> m_elements;
    int m_firstFree;
public:
    const T& operator[](Id id) const { return m_elements[id.value()]; }
};

struct hknpShapeSignals
{
    void* m_shapeMutated;
    void* m_shapeDestroyed;
};

class hknpCompoundShape : public hknpCompositeShape
{
protected:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};

namespace hkcdDynamicTree
{
    struct Codec32
    {
        // Q14: max is written before min; the game's refit loop loads each node's max first.
        void getAabb(hkAabb& aabbOut) const
        {
            aabbOut.m_max.setXYZ_0(m_aabb.m_max);
            aabbOut.m_min = m_aabb.m_min;
        }

        void setAabb(const hkAabb& aabb)
        {
            m_aabb.m_min.setXYZ(aabb.m_min);
            m_aabb.m_max.setXYZ(aabb.m_max);
        }

        hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
        hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }

        hkAabb m_aabb;
    };
}

class hknpDynamicCompoundShapeTree
{
public:
    hkArray<hkcdDynamicTree::Codec32> m_nodes;

    void shrinkRefitUpdate(hkUint16 leafIndex, const hkAabb& aabb)
    {
        hkcdDynamicTree::Codec32& leaf = m_nodes[leafIndex];
        leaf.setAabb(aabb);

        hkUint16 parent = leaf.getParent();
        while (parent)
        {
            hkcdDynamicTree::Codec32& node = m_nodes[parent];
            hkAabb previous; node.getAabb(previous);
            hkAabb merged; m_nodes[node.getChild(0)].getAabb(merged);
            hkAabb right; m_nodes[node.getChild(1)].getAabb(right);
            merged.includeAabb(right); // Q14: merge in place, as the game's register use shows
            node.setAabb(merged);
            if (merged.equals(previous)) break;
            parent = m_nodes[parent].getParent();
        }
    }
};

class hknpDynamicCompoundShapeData : public hkReferencedObject
{
public:
    hknpDynamicCompoundShapeTree m_aabbTree;
};

class hknpDynamicCompoundShape : public hknpCompoundShape
{
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
protected:
    void updateInstancesInBoundingVolume(const hknpShapeInstanceId* instanceIds, int numIds);
};

// src: PC_PDB_2019 0x141524000
void hknpDynamicCompoundShape::updateInstancesInBoundingVolume(
    const hknpShapeInstanceId* instanceIds, int numIds)
{
    for (int i = 0; i < numIds; ++i)
    {
        const hknpShapeInstance& instance = m_instances[instanceIds[i]];
        hkAabb aabb;
        instance.calculateAabb(aabb);
        m_boundingVolumeData->m_aabbTree.shrinkRefitUpdate(
            instance.m_transform.getTranslation().getInt16W(), aabb);
    }
}
}   // namespace f4m_141524000

// @f4 0x1415241c0
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_1415241d0 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_1415241d0 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1415241d0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f q0; q0.setSubMul(d0, e0, t.getComponent<0>());
            hkVector4f q1; q1.setSubMul(d1, e1, t.getComponent<1>());
            hkVector4f q2; q2.setSubMul(d2, e2, t.getComponent<2>());

            hkSimdFloat32 l1 = q1.dot<3>(q1);
            hkSimdFloat32 l0 = q0.dot<3>(q0);
            hkVector4f q01; q01.setSelect(l0.less(l1), q0, q1);
            hkSimdFloat32 lb = q01.dot<3>(q01);
            hkSimdFloat32 l2 = q2.dot<3>(q2);
            q01.setSelect(lb.less(l2), q01, q2);
            closest.m_quad = _mm_sub_ps((&p.m_quad)[0], q01.m_quad);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_1415241d0
}   // namespace f4m_1415241d0

// @f4 0x141524c20
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_141524c30 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_141524c30
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection_141524c30
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape_141524c30
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_141524c30* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_141524c30
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_141524c30
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context_141524c30
{
    Context_141524c30(const Context_141524c30& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_141524c30 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_141524c30
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_141524c30
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_141524c30* shape,
                         unsigned int key, ChildShape_141524c30* child, void** queryData);
};

struct Walker_141524c30
{
    void* dispatcher;                       // 0x00
    ChildListener_141524c30* listener;      // 0x08
    ChildShape_141524c30* childShape;       // 0x10
};

struct ChildData_141524c30
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_141524c30
{
    ChildData_141524c30 lower;
    ChildData_141524c30 upper;
};

void hknpTriangleShape_setVertices(ChildShape_141524c30* child, ChildData_141524c30* data, ChildData_141524c30* out0,
                   ChildData_141524c30* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_141524c30* walker, Query_141524c30* query, Context_141524c30* context,
                   const Filter_141524c30* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_141524c30* walker, const Query_141524c30* query, const Context_141524c30* context,
                   const Filter_141524c30* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_141524c30* shape = (Shape_141524c30*)query->shape;
    ChildCollection_141524c30* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_141524c30 data;
        children->GetChild(i, &data);
        ChildShape_141524c30* child = walker->childShape;
        ChildBounds_141524c30 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_141524c30 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_141524c30 childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace f4m_141524c30

// @f4 0x141524e60
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_141524e70 {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4 DAT_143828680;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const uint8_t newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 diff = _mm_sub_ps(instance.m_scale.m_quad, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        __m128 scale = instance.m_scale.m_quad;
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, DAT_143828680.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace f4m_141524e70

// @f4 0x1415251a0
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_1415251b0 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_1415251b0

// @f4 0x1415261c0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbCastExternal<hknpDynamicCompoundShapeTree,hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ShapeCast<0> >   hkcdtreequeries.inl:409
namespace f4m_1415261d0 {
struct hkMemoryAllocator_1415261d0 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary(const void* tree, void* stack, void* wrapper);
}

struct Elem_1415261d0 {
    uint8_t raw[2];
};

struct hkLifoAllocator_1415261d0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_1415261d0 {
    Elem_1415261d0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_1415261d0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_1415261d0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_1415261d0* lifo = static_cast<hkLifoAllocator_1415261d0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_1415261d0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_1415261d0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_1415261d0*>(cur);
        } else {
            mem = static_cast<Elem_1415261d0*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_1415261d0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_1415261d0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_1415261d0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_1415261d0* lifo = static_cast<hkLifoAllocator_1415261d0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415261d0*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_1415261d0)));
        }
    }
};

struct Ray_1415261d0 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_1415261d0 {
    void* collector;
    uint64_t pad08;
    Ray_1415261d0 ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x1415261d0
void hkcdTreeQueries_aabbCast_1415261d0(const void* tree, const Ray_1415261d0& ray, const __m128& halfExtents, void* collector) {
    Wrapper_1415261d0 w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray_1415261d0 stack(0x40);
    hkcdTreeQueries_unary(tree, &stack, &w);
}
}   // namespace f4m_1415261d0

// @f4 0x141526620
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNoEarlyExit<hknpDynamicCompoundShapeTree,hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0,hkArray<unsigne   hkcdtreequeries.inl:240
namespace f4m_141526630 {
struct hkMemoryAllocator_141526630 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_2(const void* tree, void* stack, void* wrapper);
}

struct Elem_141526630 {
    uint8_t raw[2];
};

struct hkLifoAllocator_141526630 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141526630 {
    Elem_141526630* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141526630* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141526630(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141526630* lifo = static_cast<hkLifoAllocator_141526630*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141526630))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141526630* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141526630*>(cur);
        } else {
            mem = static_cast<Elem_141526630*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141526630() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141526630* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141526630))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141526630* lifo = static_cast<hkLifoAllocator_141526630*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141526630*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141526630)));
        }
    }
};

struct Aabb_141526630 {
    __m128 minV;
    __m128 maxV;
};

struct Wrapper_141526630 {
    void* collector;
    uint64_t pad08;
    Aabb_141526630 aabb;
};

// Allocates a LIFO-backed traversal stack and runs an AABB overlap tree query.
// src: PC_PDB_2019 0x141526630
void hkcdTreeQueries_aabbOverlaps_141526630(const void* tree, const Aabb_141526630& aabb, void* collector) {
    Wrapper_141526630 w;
    w.collector = collector;
    w.aabb = aabb;
    hkLocalArray_141526630 stack(0x40);
    hkcdTreeQueries_unary_2(tree, &stack, &w);
}
}   // namespace f4m_141526630

// @f4 0x141526760
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNoEarlyExit<hknpDynamicCompoundShapeTree,hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0,hknpCollisionQu   hkcdtreequeries.inl:240
namespace f4m_141526770 {
struct hkMemoryAllocator_141526770 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_3(const void* tree, void* stack, void* wrapper);
}

struct Elem_141526770 {
    uint8_t raw[2];
};

struct hkLifoAllocator_141526770 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141526770 {
    Elem_141526770* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141526770* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141526770(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141526770* lifo = static_cast<hkLifoAllocator_141526770*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141526770))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141526770* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141526770*>(cur);
        } else {
            mem = static_cast<Elem_141526770*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141526770() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141526770* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141526770))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141526770* lifo = static_cast<hkLifoAllocator_141526770*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141526770*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141526770)));
        }
    }
};

struct Aabb_141526770 {
    __m128 minV;
    __m128 maxV;
};

struct Wrapper_141526770 {
    void* collector;
    uint64_t pad08;
    Aabb_141526770 aabb;
};

// Allocates a LIFO-backed traversal stack and runs an AABB overlap tree query.
// src: PC_PDB_2019 0x141526770
void hkcdTreeQueries_aabbOverlaps_141526770(const void* tree, const Aabb_141526770& aabb, void* collector) {
    Wrapper_141526770 w;
    w.collector = collector;
    w.aabb = aabb;
    hkLocalArray_141526770 stack(0x40);
    hkcdTreeQueries_unary_3(tree, &stack, &w);
}
}   // namespace f4m_141526770

// @f4 0x141526d20
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShap   hkcdtreequeriesinternals.inl:123
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141526d30 {
// twin propagate: copied from matched 0x141527a60 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141527a60
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x48];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int hkcdTreeQueries_IfProcessChildren_call(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141526d30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141526e70
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpDynamicComp   hkcdtreequeriesinternals.inl:123
namespace f4m_141526e80 {
struct NodeCtx_141526e80 {
    hkAabb child0;
    hkVector4f pad20;
    hkAabb child1;
};

struct Query_141526e80 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx_141526e80& ctx);
};

// src: PC_PDB_2019 0x141526e80
int Query_141526e80::Call(const NodeCtx_141526e80& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141526e80

// @f4 0x141526f60
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpDynamicComp   hkcdtreequeriesinternals.inl:123
namespace f4m_141526f70 {
struct NodeCtx_141526f70 {
    hkAabb child0;
    hkVector4f pad20;
    hkAabb child1;
};

struct Query_141526f70 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx_141526f70& ctx);
};

// src: PC_PDB_2019 0x141526f70
int Query_141526f70::Call(const NodeCtx_141526f70& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141526f70

// @f4 0x1415271c0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShape   hkcdtreequeriesinternals.inl:123
namespace f4m_1415271d0 {
// src: PC_PDB_2019 0x1415271d0
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

class hknpDynamicCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    const hkSimdReal& earlyOut = w.m_query->m_collector->m_earlyOutHitFraction;
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal ex[2];
    ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
    ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(ex[0]);
    const bool hit1 = entry1.isLessEqual(ex[1]);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
    w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
    }

class hkcdDynamicTree
{
public:
    class Codec32;
    class DynamicStorage16
    {
    public:
        typedef Codec32 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const typename STORAGE::Node* m_node;
            hkUint16 m_index;
        };
    };
};

class hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            return hkcdRayCastProcessChildrenStandIn(*this, children);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext NodeContext6;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperExt, hknpDynamicCompoundShapeTree>::call<NodeContext6>(
    RayCastWrapperExt& q, const NodeContext6* c)
{
    return (IfProcessChildrenResult)Member::call(q, c);
}
}   // namespace f4m_1415271d0

// @f4 0x141527580
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpDynamicComp   hkcdtreequeriesinternals.inl:132
namespace f4m_141527590 {
struct NodeCtx_141527590 {
    hkAabb child0;
    hkVector4f pad20;
    hkAabb child1;
};

struct Query_141527590 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx_141527590& ctx);
};

// src: PC_PDB_2019 0x141527590
int Query_141527590::Call(NodeCtx_141527590& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141527590

// @f4 0x141527660
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpDynamicComp   hkcdtreequeriesinternals.inl:132
namespace f4m_141527670 {
struct NodeCtx_141527670 {
    hkAabb child0;
    hkVector4f pad20;
    hkAabb child1;
};

struct Query_141527670 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx_141527670& ctx);
};

// src: PC_PDB_2019 0x141527670
int Query_141527670::Call(NodeCtx_141527670& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141527670

// @f4 0x141527a50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShap   hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141527a60 {
// src: PC_PDB_2019 0x141527a60
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x48];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int IfProcessChildren_Member_call(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141527a60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141527c50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShape   hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141527c60 {
// src: PC_PDB_2019 0x141527c60
// hkcdTreeQueries<Dynamic,64,0>::IfProcessChildren<RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0>>,
// hknpDynamicCompoundShapeTree>::Member::call (processChildren forced inline).
// Havok 2014.1 unit (hknpDynamicCompoundShape): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

struct hknpDynamicCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    const hkSimdReal& earlyOut = w.m_query->m_collector->m_earlyOutHitFraction;
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
    hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(exit0);
    const bool hit1 = entry1.isLessEqual(exit1);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
    w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
    }

class hkcdDynamicTree
{
public:
    class Codec32;
    struct DynamicStorage16
    {
    public:
        typedef Codec32 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const typename STORAGE::Node* m_node;
            hkUint16 m_index;
        };
    };
};

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            const hkSimdReal& earlyOut = this->m_query->m_collector->m_earlyOutHitFraction;
            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, children[0].m_aabb, entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, children[1].m_aabb, entry1, tMax1);
            hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
            hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(exit0);
            const bool hit1 = entry1.isLessEqual(exit1);
            const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext NodeContext6;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperExt, hknpDynamicCompoundShapeTree>::Member::call<NodeContext6>(
    RayCastWrapperExt& q, const NodeContext6* children)
{
    return q.processChildren<hknpDynamicCompoundShapeTree>(children);
}
}   // namespace f4m_141527c60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415283a0
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::castRayImpl<0>   hknpcompoundshapeinternals.h:1161
namespace f4m_1415283b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct Context {
    uint8_t field_00[8];
    void* field_08;
};

struct Source {
    uint8_t field_00[0x20];
    uint8_t field_20[0x10];
};

struct Settings {
    uint8_t field_00[0x28];
    void* field_28;
};

struct Flagged {
    uint8_t field_00[8];
    uint8_t flags;
};

struct Table {
    uint8_t field_00[0x10];
    uint8_t field_10[0x10];
};

struct Target {
    uint8_t field_00[0xc0];
    Table* table;
};

extern char DAT_142c630d0;
extern char DAT_142dbd8c8;
extern char DAT_142c4a7c0;
extern __m128 DAT_143828670;
extern uint32_t hkMonitorStream_m_instance;

// Query state laid out before the polymorphic part of the object.
struct hknpCollisionQueryCollector {
    Target* target;
    void* field_08;
    Context* context;
    Source* source;
    void* field_20;
    Settings* settings;
    void* field_30;
    Flagged* field_38;
};

// src: Havok 2014.1.0 SDK (hkBaseObject: a class whose only state is its vtable pointer)
struct hkBaseObject {
    const void* vtable;
};

struct ScaleAndTransformCollector : hknpCollisionQueryCollector, hkBaseObject {
    int32_t field_48;
    __m128 field_50;
    __m128 scale;
    __m128 offset;
    const float* transform;
    void* child;
};

void hkcdTreeQueries_visible(void* table, void* source, ScaleAndTransformCollector* collector);
void hkcdTreeQueries_rayCastExternal(void* table, void* source, ScaleAndTransformCollector* collector);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

void hknpCompoundShapeInternals_castRayImpl(Context* context, Source* source, Target* target, Settings* settings, void* first, Flagged* flagged)
{
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtCompoundCastRay");

    ScaleAndTransformCollector collector;
    collector.vtable = &DAT_142dbd8c8;
    collector.field_50 = DAT_143828670;
    collector.field_08 = settings->field_28;
    collector.field_38 = flagged;
    collector.field_30 = first;
    collector.field_20 = context->field_08;
    collector.field_48 = 0;
    collector.target = target;
    collector.source = source;
    collector.context = context;
    collector.settings = settings;
    if (flagged->flags & 1)
        hkcdTreeQueries_visible(target->table->field_10, source->field_20, &collector);
    else
        hkcdTreeQueries_rayCastExternal(target->table->field_10, source->field_20, &collector);
    collector.vtable = &DAT_142c4a7c0;

    RecordTimer(timers, &DAT_142c630d0);
}
}   // namespace f4m_1415283b0

// @f4 0x141528830
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::closest<hknpDynamicCompoundShapeTree,hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ClosestPointsToConvexQuery<0> >   hkcdtreequeries.inl:433
namespace f4m_141528840 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Thread-local slot of the per-thread memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct SimdReal
{
    __m128 real;
    SimdReal() {}
    void operator=(const SimdReal& v) { real = v.real; }
};

// Constant 0.5 in every lane.
extern SimdReal DAT_143828570;

struct Vector4
{
    __m128 quad;
    Vector4() {}
    void operator=(const Vector4& v) { quad = v.quad; }
    void SetAdd(const Vector4& a, const Vector4& b) { quad = _mm_add_ps(a.quad, b.quad); }
    void SetSub(const Vector4& a, const Vector4& b) { quad = _mm_sub_ps(a.quad, b.quad); }
    void SetMul(const Vector4& v, const SimdReal& s) { quad = _mm_mul_ps(v.quad, s.real); }
};

struct Aabb
{
    Vector4 min;
    Vector4 max;
    void GetCenter(Vector4& center) const
    {
        Vector4 sum;
        sum.SetAdd(min, max);
        center.SetMul(sum, DAT_143828570);
    }
    void GetHalfExtents(Vector4& halfExtents) const
    {
        Vector4 extents;
        extents.SetSub(max, min);
        halfExtents.SetMul(extents, DAT_143828570);
    }
};

// Per-thread last-in-first-out allocator used for temporary stack memory.
struct LifoAllocator
{
    const void* const* vtable;
    void* impl;
    int slabSize;
    char* cur;
    char* end;
    char* firstNonLifoEnd;

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    void hkLifoAllocator_slowBlockFree(void* p, int numBytes);

    void* Allocate(int numBytes)
    {
        char* p = cur;
        char* next = p + numBytes;
        if (numBytes <= slabSize && next <= end)
        {
            cur = next;
            return p;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    void Free(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(p) + alignedSize == cur && firstNonLifoEnd != p)
            cur = static_cast<char*>(p);
        else
            hkLifoAllocator_slowBlockFree(p, alignedSize);
    }
};

struct MemoryRouter
{
    LifoAllocator stack;
};

inline LifoAllocator& GetStackAllocator()
{
    return static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->stack;
}

class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int numBytes);
    virtual void BlockFree(void* p, int numBytes);
    virtual void* BufAlloc(int& numBytes);
    virtual void BufFree(void* p, int numBytes);
};

// Heap allocator used by containers.
extern MemoryAllocator hkContainerHeapAllocator_s_alloc;

// Growable array of 16-bit values on the container heap.
struct UInt16Array
{
    uint16_t* data;
    int size;
    int capacityAndFlags;

    UInt16Array() : data(0), size(0), capacityAndFlags(0x80000000) {}

    void Destroy()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            MemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->BufFree(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

inline void* AllocateStack(int numBytes)
{
    return GetStackAllocator().Allocate(numBytes);
}

inline void DeallocateStack(void* p, int numBytes)
{
    GetStackAllocator().Free(p, numBytes);
}

// Array of node indices whose first block lives on the thread's stack allocator.
struct NodeStack : UInt16Array
{
    uint16_t* localMemory;
    int initialCapacity;

    NodeStack(int capacity)
    {
        initialCapacity = capacity;
        data = static_cast<uint16_t*>(AllocateStack((capacity * 2 + 127) & ~127));
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    void ReleaseLocalMemory()
    {
        if (localMemory == data)
            size = 0;
        DeallocateStack(localMemory, (initialCapacity * 2 + 127) & ~127);
    }
};

struct DynamicTree;
struct ClosestCollector;

// Query state for the closest-node search of an AABB against the tree.
struct AabbClosestQuery
{
    ClosestCollector* collector;
    Aabb aabb;
    Vector4 center;
    Vector4 halfExtents;
    SimdReal distance;
    int hits;
};

void hkcdTreeQueries_unary_4(const DynamicTree* tree, NodeStack& stack, AabbClosestQuery& query);

SimdReal hkcdTreeQueries_closest(const DynamicTree* tree, const Aabb& aabb, ClosestCollector* collector, const SimdReal& maxDistance)
{
    AabbClosestQuery query;
    query.collector = collector;
    aabb.GetCenter(query.center);
    aabb.GetHalfExtents(query.halfExtents);
    query.aabb = aabb;
    query.hits = 0;
    query.distance = maxDistance;
    NodeStack stack(64);
    hkcdTreeQueries_unary_4(tree, stack, query);
    // The stack has no destructor: release its block, then the array.
    stack.ReleaseLocalMemory();
    stack.Destroy();
    return query.distance;
}
}   // namespace f4m_141528840

// @f4 0x1415289c0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::collectLeavesWithCollector<hknpDynamicCompoundShapeInternals::UpdateNodeToLeafMapping>   hkcddynamictree.inl:1492
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415289d0 {
// hkcdDynamicTree::Tree<DynamicStorage16>::collectLeavesWithCollector<UpdateNodeToLeafMapping>: walk the leaves
// under a node left to right without a stack and record each leaf's node index in the shape instance it refers to.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 32-byte node with 16-bit links: an AABB whose minimum's w holds the parent and
    // whose maximum's w holds the two children (a leaf has no first child and keeps its data in the second).
    struct Node16
    {
        hkReal m_min[3];
        hkUint16 m_parent;
        hkUint16 m_pad;
        hkReal m_max[3];
        hkUint16 m_children[2];
    };

    struct DynamicStorage16
    {
        typedef hkUint16 Index;
        typedef Node16 Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (isInternal(node))
            {
                return getChild(node, 0);
            }
            Index prev = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && getChild(parent, 1) == prev)
            {
                prev = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? getChild(parent, 1) : prev;
            if (parent == root && next == prev)
            {
                return 0;
            }
            return next;
        }

        template <typename COLLECTOR>
        void collectLeavesWithCollector(Index node, COLLECTOR& collector) const;
    };
};

// Private stand-in: only the instance array (+0x60, 0x80-byte instances) is touched here.
struct hknpDynamicCompoundShapeInstanceStandIn
{
    hkUint8 m_pad0[0x3c];
    hkUint32 m_leafIndex;
    hkUint8 m_pad40[0x40];
};

class hknpDynamicCompoundShape
{
public:
    hkUint8 m_pad0[0x60];
    hknpDynamicCompoundShapeInstanceStandIn* m_instances;
};

struct hknpDynamicCompoundShapeInternals
{
    // Private stand-in: stores each leaf's node index (tagged 0x3f000000) in the instance the leaf refers to.
    struct UpdateNodeToLeafMapping
    {
        template <typename TREE>
        __forceinline void append(const TREE& tree, typename TREE::Index leaf)
        {
            const hkInt16 instanceId = (hkInt16)tree.getChild(leaf, 1);
            m_shape->m_instances[instanceId].m_leafIndex = leaf | 0x3f000000;
        }

        hknpDynamicCompoundShape* m_shape;
    };
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> hkcdDynamicTree16;

// src: PC_PDB_2019 0x1415289d0
template <>
template <>
void hkcdDynamicTree16::collectLeavesWithCollector<hknpDynamicCompoundShapeInternals::UpdateNodeToLeafMapping>(Index node, hknpDynamicCompoundShapeInternals::UpdateNodeToLeafMapping& collector) const
{
    if (node)
    {
        if (isInternal(node))
        {
            const Index parent = node;
            node = getChild(parent, 0);
            while (node)
            {
                if (!isInternal(node))
                {
                    collector.append(*this, node);
                }
                const Index next = nextLeftNode(parent, node);
                node = next;
            }
        }
        else
        {
            collector.append(*this, node);
        }
    }
}
}   // namespace f4m_1415289d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141528eb0
// hkArrayUtil::destruct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin>   hkarrayutil.inl:66
namespace f4m_141528ec0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void bufFree(void* pointer, int32_t bytes);
};

struct hkContainerHeapAllocator {
    __forceinline hkMemoryAllocator& Get() {
        return *reinterpret_cast<hkMemoryAllocator*>(this);
    }

    void* vtable;
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
struct hkArray {
    __forceinline ~hkArray() {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0) {
            hkContainerHeapAllocator_s_alloc.Get().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct Section {
    hkArray<uint16_t> indices;
    uint8_t unk10[0x30];
};

// Destroys count sections, last first.
void hkArrayUtil_destruct(Section* sections, int32_t count) {
    for (int32_t i = count - 1; i >= 0; --i) {
        sections[i].~Section();
    }
}
}   // namespace f4m_141528ec0

// @f4 0x141528f30
// hkArrayUtil::destruct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask>   hkarrayutil.inl:66
namespace f4m_141528f40 {
class FUN_141528f40_Allocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Free(void* block, uint32_t size);
};

extern FUN_141528f40_Allocator hkContainerHeapAllocator_s_alloc;

struct FUN_141528f40_Element {
    void* data;
    uint32_t unknown8;
    uint32_t capacity;
    char unknown10[8];

    void Clear()
    {
        unknown8 = 0;
        if ((int)capacity >= 0) {
            FUN_141528f40_Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->Free(data, (capacity & 0x3fffffff) * 2);
        }
        data = 0;
        capacity = 0x80000000;
    }
};

// Clears the first count elements, last to first, freeing each one's heap block.
void hkArrayUtil_destruct_2(FUN_141528f40_Element* elements, int count)
{
    for (int index = count - 1; index >= 0; index--) {
        elements[index].Clear();
    }
}
}   // namespace f4m_141528f40

// @f4 0x141529360
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_141529370 {
struct hkVector4_141529370
{
    __m128 m_quad;
};

struct hkTransform_141529370
{
    hkVector4_141529370 m_col0;
    hkVector4_141529370 m_col1;
    hkVector4_141529370 m_col2;
    hkVector4_141529370 m_translation;
};

struct QueryFilterData_141529370
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_141529370 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_141529370 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_141529370 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_141529370* queryFilterData, void* targetShape, hkTransform_141529370* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_141529370* targetFilterData, void* queryInfo, const hkTransform_141529370* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_141529370 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_141529370

// @f4 0x1415294e0
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::getClosestPointsImpl<0>   hknpcompoundshapeinternals.h:1228
namespace f4m_1415294f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMonitorStream_m_instance;
extern "C" const char DAT_142c630d0[];
extern "C" const __m128 DAT_143828470;

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

class hkVector4f {
public:
    __m128 m_quad;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;

    __forceinline void operator=(const hkTransformf& other)
    {
        m_rotation.m_col0.m_quad = other.m_rotation.m_col0.m_quad;
        m_rotation.m_col1.m_quad = other.m_rotation.m_col1.m_quad;
        m_rotation.m_col2.m_quad = other.m_rotation.m_col2.m_quad;
        m_translation.m_quad = other.m_translation.m_quad;
    }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpQueryFilterData;

class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

struct hknpDynamicCompoundShapeTree {
    uint64_t m_treeWords[5];
};

class hknpDynamicCompoundShapeData : public hkReferencedObject {
public:
    hknpDynamicCompoundShapeTree m_tree;
};

struct hknpCompoundShapeBody {
    uint64_t m_compoundWords[18];
};

class hknpDynamicCompoundShape : public hknpShape {
public:
    hknpCompoundShapeBody m_compound;
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline void getTransformWithScale(const hkTransformf& T, hkTransformf& out) const
    {
        __m128 s = m_shapeScale.m_quad;
        __m128 sx = _mm_shuffle_ps(s, s, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 sy = _mm_shuffle_ps(s, s, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 sz = _mm_shuffle_ps(s, s, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_rotation.m_col0.m_quad = _mm_mul_ps(sx, T.m_rotation.m_col0.m_quad);
        out.m_rotation.m_col1.m_quad = _mm_mul_ps(sy, T.m_rotation.m_col1.m_quad);
        out.m_rotation.m_col2.m_quad = _mm_mul_ps(sz, T.m_rotation.m_col2.m_quad);
        out.m_translation.m_quad = _mm_add_ps(m_shapeScaleOffset.m_quad, T.m_translation.m_quad);
    }
};

struct hknpCollisionQuery {
    uint64_t m_queryWords[4];
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdTreeQueriesStacks {
    struct Dynamic;
}

template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(const TREE& tree, const hkAabb& aabb, QUERY& query, const hkSimdFloat32& maxDistSq);
};

struct hknpDynamicCompoundShapeInternals {};

template <class INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS {
    template <int FILTER>
    struct Accessor {
        const hknpDynamicCompoundShape* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const hknpDynamicCompoundShape& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER>
    struct ClosestPointsToConvexQuery : public Accessor<FILTER> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        __forceinline void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const hknpDynamicCompoundShape& targetShape,
            const hknpQueryFilterData& targetShapeFilterData,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget,
            bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector)
        {
            Accessor<FILTER>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_queryToTarget = queryToTarget;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
        }
    };

    template <int FILTER>
    static void getClosestPointsImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x1415294f0
template <>
template <>
void hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::getClosestPointsImpl<0>(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtCompoundGetClosestPoints");

    const hknpDynamicCompoundShape& compoundShape = *static_cast<const hknpDynamicCompoundShape*>(targetShape);
    ClosestPointsToConvexQuery<0> treeQuery;
    treeQuery.initialize(queryContext, query, queryShapeInfo, compoundShape, targetShapeFilterData, targetShapeInfo,
                         queryToTarget, queryAndTargetSwapped, collector);

    hkTransformf queryToTargetScaled;
    queryShapeInfo.getTransformWithScale(queryToTarget, queryToTargetScaled);

    hkAabb queryAabb;
    query.m_shape->calcAabb(queryToTargetScaled, queryAabb);

    hkSimdFloat32 maxDistSq;
    __m128 d = _mm_max_ps(DAT_143828470, collector->m_earlyOutThreshold.m_real);
    maxDistSq.m_real = _mm_mul_ps(d, d);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        compoundShape.m_boundingVolumeData->m_tree, queryAabb, treeQuery, maxDistSq);

    TimerCommand(stream, DAT_142c630d0);
}
}   // namespace f4m_1415294f0

// @f4 0x1415296a0
// hkAllocateStack<unsigned short>   hkmemoryrouter.h:370
namespace f4m_1415296b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint16_t Elem;

Elem* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_1415296b0

// @f4 0x1415296f0
// hkDeallocateStack<unsigned short>   hkmemoryrouter.h:383
namespace f4m_141529700 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<uint16_t>(uint16_t* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(uint16_t)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141529700

// @f4 0x141529760
// hknpCompoundShapeAabbOverlapsProcessInstance<hkArray<unsigned int,hkContainerHeapAllocator> >   hknpcompoundshapeinternals.h:105
namespace f4m_141529770 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline hknpShapeKey getKey() const { return m_key; }

    __forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hknpShapeKey> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void init();
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpDynamicCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);

__forceinline void _transformAabbIntoLocalSpace(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; worldToLocalRotation._setTranspose(localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    localCenter._setTransformedInversePos(localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}
}

namespace hkcdDynamicTree
{
struct Codec32
{
    __forceinline hkUint32 getData() const { return m_children[1]; }

    float m_min[3];
    hkUint32 m_parent;
    float m_max[3];
    hkUint16 m_children[2];
};

struct DynamicStorage16;

template <class STORAGE>
struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const Codec32* m_node;
        hkUint16 m_index;
    };
};
}

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkAabbUtil::_transformAabbIntoLocalSpace(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

class hknpDynamicCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpDynamicCompoundShape* m_shape;
        const void* m_unk08;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

// Builds on earlier contributors' 10-row exact-size drafts (H039/H050/H055 probes). Final fixes: the filter pointer
// copied into an hkPadSpu local, hknpQueryFilterData materialId assigned in the ctor body, the nmp result built as
// hkAabb copy + expandBy, and getNumShapeKeyBits() returning hkUint8.
// src: PC_PDB_2019 0x141529770
template void hknpCompoundShapeAabbOverlapsProcessInstance<hkArray<unsigned int, hkContainerHeapAllocator> >(const hknpCompoundShape* compoundShape,
    const hknpShape* shape, int instanceIndex, const hknpShapeInstance& instance, const hknpShapeKeyMask* shapeKeyMask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* data, hkAabb* __restrict nmp, hkArray<unsigned int, hkContainerHeapAllocator>* collector);
}   // namespace f4m_141529770

// @f4 0x14152a230
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::insert<unsigned short>   hkcddynamictree.inl:19
namespace f4m_14152a240 {
namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.m_min.setMin(a.m_min, b.m_min); m_aabb.m_max.setMax(a.m_max, b.m_max); }
		__forceinline hkBool32 isInternal() const { return hkBool32(m_children[0]); }
		__forceinline T getParent() const { return m_parent; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<hkUint32>
	{
	};

	struct CodecRawUlong : public CodecRaw<hkUlong>
	{
	};


	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_max.setXYZ_0(m_aabb.m_max); aabb.m_min = m_aabb.m_min; }
		__forceinline void setAabb(const hkAabb& aabb) { m_aabb.m_min.setXYZ(aabb.m_min); m_aabb.m_max.setXYZ(aabb.m_max); }
		__forceinline void include(const hkAabb& aabb)
		{
			hkVector4 mi; mi.setMin(aabb.m_min, m_aabb.m_min);
			hkVector4 ma; ma.setXYZ_0(m_aabb.m_max);
			ma.setMax(aabb.m_max, ma);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkVector4 mi; mi.setMin(a.m_min, b.m_min);
			hkVector4 ma; ma.setMax(a.m_max, b.m_max);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline hkBool32 isInternal() const { return getChild(0); }
		__forceinline Index getParent() const { return Index(m_aabb.m_min.getInt16W()); }
		__forceinline Index getChild(int i) const { return reinterpret_cast<const Index*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setParent(const Index& i) { m_aabb.m_min.setInt24W(i); }
		__forceinline void setChild(int i, const Index& c) { reinterpret_cast<Index*>(&m_aabb.m_max)[6 + i] = c; }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(MetricData& metricData, const hkAabb& aabb) const
		{
			aabb.getCenter2(metricData.m_center);
			aabb.getExtents(metricData.m_extent);
		}

		template <typename NODE>
		inline int metricSelect(const MetricData& metricData, const NODE* __restrict x, const NODE* __restrict y) const
		{
			hkAabb ax; x->getAabb(ax);
			hkAabb ay; ay.m_max.setZero(); // Q14: dead early store, kept for the bytes (sets the operand order of the second centre sum)
			y->getAabb(ay);
			hkVector4 cx; ax.getCenter2(cx); cx.sub(metricData.m_center);
			hkVector4 cy; ay.getCenter2(cy); cy.sub(metricData.m_center);
			hkVector4 ex; ax.getExtents(ex); ex.add(metricData.m_extent);
			hkVector4 ey; ay.getExtents(ey); ey.add(metricData.m_extent);
			return (cx.lengthSquared<3>() * ex.horizontalAdd<3>()).isGreater(cy.lengthSquared<3>() * ey.horizontalAdd<3>()) ? 1 : 0;
		}
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(Index i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node* n) const { return Index(n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const Index newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const Index*>(&m_nodes[m_firstFree]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};


	// Modelled body of the real same-unit DynamicStorage::reserveNodes (0x1415419a0): it gives c2 the callee summary
	// (result written through its pointer, never kept). It is not the compared function.
	template <int N, typename METRIC, typename CODEC>
	hkResult DynamicStorage<N, METRIC, CODEC>::reserveNodes(int numNodes)
	{
		if (numNodes)
		{
			const int firstNode = hkMath::max2(m_nodes.getSize(), 1);
			if (m_nodes.reserve(m_nodes.getSize() + numNodes + 1) != HK_SUCCESS)
			{
				return HK_FAILURE;
			}
			const int oldSize = m_nodes.getSize();
			m_nodes.expandBy(m_nodes.getCapacity() - oldSize);
			hkString::memSet(m_nodes.begin() + oldSize, 0, (m_nodes.getSize() - oldSize) * int(sizeof(Node)));
			const int lastNode = m_nodes.getSize() - 1;
			for (int i = firstNode; i <= lastNode; ++i)
			{
				*reinterpret_cast<Index*>(&m_nodes[i]) = (i < lastNode) ? Index(i + 1) : m_firstFree;
			}
			m_firstFree = Index(firstNode);
		}
		return HK_SUCCESS;
	}

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

		__forceinline void replaceChild(Index parent, Index child, Index newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).getChild(1) == child, newChild);
		}
	public:
		template <typename T> Index insert(const hkAabb& aabb, T data);
	protected:
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint)
		{
			hkAabb leafAabb; leafAabb.m_min.setZero(); // Q14: dead early store, kept for the bytes (sets the operand order of the leaf centre sum)
			this->getNode(leafIndex).getAabb(leafAabb);
			internalInsert(leafIndex, insertionPoint, leafAabb);
		}
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb)
		{
			if (insertionPoint)
			{
				Node* newParent = &this->getNode(this->allocateNode());
				Node* sibling = &this->getNode(insertionPoint);
				if (sibling->isInternal())
				{
					AnisotropicMetric::MetricData metric; this->metricInitialize(metric, leafAabb);
					do
					{
						Node* children[2] = { &this->getNode(sibling->getChild(0)), &this->getNode(sibling->getChild(1)) };
						sibling->include(leafAabb);
						sibling = children[this->metricSelect(metric, children[0], children[1])];
					} while (sibling->isInternal());
				}
				const Index newParentIndex = this->getIndex(newParent);
				if (sibling->getParent())
				{
					replaceChild(sibling->getParent(), this->getIndex(sibling), newParentIndex);
				}
				else
				{
					m_root = newParentIndex;
				}
				newParent->setParent(sibling->getParent());
				newParent->setChild(0, this->getIndex(sibling));
				newParent->setChild(1, leafIndex);
				sibling->setParent(newParentIndex);
				this->getNode(leafIndex).setParent(newParentIndex);
				hkAabb aabb; sibling->getAabb(aabb);
				newParent->merge(aabb, leafAabb);
			}
			else
			{
				m_root = leafIndex;
				this->getNode(leafIndex).setParent(0);
			}
		}

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x14152a240
	template <>
	template <>
	Tree<DynamicStorage16>::Index Tree<DynamicStorage16>::insert<hkUint16>(const hkAabb& aabb, hkUint16 data)
	{
		const Index leaf = this->allocateNode();
		Node& node = this->getNode(leaf);
		node.setChild(0, 0);
		node.setChild(1, data);
		node.setAabb(aabb);
		internalInsert(leaf, m_root);
		m_numLeaves++;
		return leaf;
	}
}
}   // namespace f4m_14152a240

// @f4 0x14152a620
// hkcdDynamicTree::AnisotropicMetric::metricSelect<hkcdDynamicTree::Codec32>   hkcddynamictreemetrics.h:107
namespace f4m_14152a630 {
// src: Havok (hkBool32: zero = false, anything else = true)
typedef unsigned int hkBool32;

// src: Havok (hkSimdRealf, SSE)
class hkSimdReal
{
public:
    __forceinline hkSimdReal operator*(const hkSimdReal& r) const { hkSimdReal s; s.m_real = _mm_mul_ps(m_real, r.m_real); return s; }
    __forceinline hkBool32 operator>(const hkSimdReal& r) const { return _mm_ucomigt_ss(m_real, r.m_real); }

    __m128 m_real;
};

// src: Havok (hkVector4f, SSE)
class hkVector4
{
public:
    __forceinline void setAdd(const hkVector4& a, const hkVector4& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4& a, const hkVector4& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }
    __forceinline void add(const hkVector4& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }
    __forceinline void sub(const hkVector4& a) { m_quad = _mm_sub_ps(m_quad, a.m_quad); }
    __forceinline void setXYZ_0(const hkVector4& xyz) { m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(xyz.m_quad), 4), 4)); }

    __forceinline hkSimdReal horizontalAdd3() const
    {
        const __m128 x = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        hkSimdReal s;
        s.m_real = _mm_add_ps(_mm_add_ps(x, y), z);
        return s;
    }

    __forceinline hkSimdReal lengthSquared3() const
    {
        hkVector4 sq;
        sq.m_quad = _mm_mul_ps(m_quad, m_quad);
        return sq.horizontalAdd3();
    }

    __m128 m_quad;
};

// src: Havok (hkAabb)
struct hkAabb
{
    __forceinline void getCenter2(hkVector4& c) const { c.setAdd(m_min, m_max); }
    __forceinline void getExtents(hkVector4& e) const { e.setSub(m_max, m_min); }

    hkVector4 m_min;    // 00
    hkVector4 m_max;    // 10
};

// src: PC_PDB_2019 (hkcdDynamicTree, Havok/Physics/Internal/Collide/Shape/Composite/Compound/Dynamic/hknpDynamicCompoundShape.cpp)
struct hkcdDynamicTree
{
    // src: PC_PDB_2019 (hkcdDynamicTree::Codec32: the w lanes of the box hold node links)
    struct Codec32
    {
        __forceinline void getAabb(hkAabb& aabb) const
        {
            aabb.m_min = m_aabb.m_min;
            aabb.m_max.setXYZ_0(m_aabb.m_max);
        }

        hkAabb m_aabb;    // 00
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::AnisotropicMetric)
    struct AnisotropicMetric
    {
        struct MetricData
        {
            hkVector4 m_center;    // 00
            hkVector4 m_extent;    // 10
        };

        template <class CODEC>
        int metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const;
    };
};

// src: PC_PDB_2019 0x14152a630
// Picks the child whose box (grown by the query extent, weighted by its squared distance from the query centre)
// costs more: 1 for x, 0 for y.
template <class CODEC>
int hkcdDynamicTree::AnisotropicMetric::metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const
{
    hkAabb xAabb; x->getAabb(xAabb);
    hkAabb yAabb; y->getAabb(yAabb);

    hkVector4 cx; xAabb.getCenter2(cx);
    cx.sub(metricData.m_center);
    hkVector4 cy; yAabb.getCenter2(cy);
    cy.sub(metricData.m_center);
    hkVector4 ey; yAabb.getExtents(ey);
    ey.add(metricData.m_extent);
    hkVector4 ex; xAabb.getExtents(ex);
    ex.add(metricData.m_extent);

    return (cx.lengthSquared3() * ex.horizontalAdd3()) > (cy.lengthSquared3() * ey.horizontalAdd3()) ? 1 : 0;
}

template int hkcdDynamicTree::AnisotropicMetric::metricSelect<hkcdDynamicTree::Codec32>(const MetricData& metricData, const hkcdDynamicTree::Codec32* __restrict x, const hkcdDynamicTree::Codec32* __restrict y) const;
}   // namespace f4m_14152a630

// @f4 0x14152a750
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ShapeCast<0> >::processChildren<hknpDynamicCompoundShapeTre   hkcdtreequeriesinternals.inl:1133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14152a760 {
// twin propagate: copied from matched 0x141527a60 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141527a60
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x48];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int hkcdTreeQueries_AabbCastWrapperExternal_processChildren(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_14152a760
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14152a950
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> >::processChildren<hknpDynamicCompoundShapeTree,h   hkcdtreequeriesinternals.inl:854
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14152a960 {
// src: PC_PDB_2019 0x14152a960
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0>>
// ::processChildren<hknpDynamicCompoundShapeTree> (out of line).
// Havok 2014.1 unit (hknpDynamicCompoundShape): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

struct hknpDynamicCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    const hkSimdReal& earlyOut = w.m_query->m_collector->m_earlyOutHitFraction;
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
    hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(exit0);
    const bool hit1 = entry1.isLessEqual(exit1);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
    w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
    }

class hkcdDynamicTree
{
public:
    class Codec32;
    struct DynamicStorage16
    {
    public:
        typedef Codec32 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const typename STORAGE::Node* m_node;
            hkUint16 m_index;
        };
    };
};

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            return hkcdRayCastProcessChildrenStandIn(*this, children);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext NodeContext6;

template <>
template <>
template <>
int RayCastWrapperExt::processChildren<hknpDynamicCompoundShapeTree, NodeContext6>(const NodeContext6* children) const
{
    return hkcdRayCastProcessChildrenStandIn(*this, children);
}
}   // namespace f4m_14152a960
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14152aa70
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeI   hkcddynamictree.inl:1682
namespace f4m_14152aa80 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];
}

class hknpShape;
class hknpCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpDynamicCompoundShapeInternals {};
class hknpBody;
class hkcdVertex;

struct hknpShapeType {
    enum Enum {
        CONVEX_POLYTOPE = 0
    };
};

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
    hknpMaterialId m_materialId;       // 0x00
    hkUint32 m_collisionFilterInfo;    // 0x04
    hkUint64 m_userData;               // 0x08

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff)
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {}
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04

    __forceinline hknpShapeKeyPath()
        : m_key(0xffffffffu)
        , m_size(0)
    {}

    __forceinline void append(hkUint32 key, hkUint8 numBits) {
        const hkInt32 oldSize = m_size;
        const int newSize = numBits + oldSize;
        __assume(newSize <= 32);
        m_key = (((key + 1) << static_cast<hkUint8>(32 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[oldSize]);
        m_size += numBits;
    }
};

struct hknpShapeKeyMask {
    void* m_vtable;                            // 0x00
    hkUint64 m_pad08;                          // 0x08
    hknpShapeKeyMask** m_childMasks;           // 0x10
    hkUint64 m_pad18;                          // 0x18
    const hkUint32* m_enabledBits;             // 0x20
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const hknpShape* m_rootShape;             // 0x08
    const hknpShape* m_parentShape;           // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_shapeKeyMask;   // 0x28
    hkReal m_convexRadius;                    // 0x30
    hkUint32 m_isScaled;                      // 0x34
    hkUint32 m_scaleMode;                     // 0x38
    hkUint32 m_pad3c;                         // 0x3c
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50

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
        m_isScaled = o.m_isScaled;
        m_scaleMode = o.m_scaleMode;
        m_scale = o.m_scale;
        m_offset = o.m_offset;
        *reinterpret_cast<hkUint32*>(&m_convexRadius) = *reinterpret_cast<const hkUint32*>(&o.m_convexRadius);
        return *this;
    }
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hkcdRay {
    hkVector4f m_origin;                       // 0x00
    hkVector4f m_direction;                    // 0x10 (w = fraction)
    hkVector4f m_invDirection;                 // 0x20 (w = int24 sign mask)

    __forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction) {
        hkVector4f zero; zero.setZero();
        hkVector4f d;
        d.setXYZ_W(direction, fraction);
        d.zeroIfTrue(d.equal(zero));
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
        inv.setInt24W(d.greaterEqual(zero).getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_direction = d;
        m_invDirection = inv;
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;                  // 0x20
    hkUint8 m_pad28[0x08];                     // 0x28
    hkcdRay m_ray;                             // 0x30
    hkUint8 m_pad60[0x20];                     // 0x60
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;      // 0x00
        const hknpBody* m_body;                // 0x10
        const hknpShape* m_rootShape;          // 0x18
        const hknpShape* m_parentShape;        // 0x20
        hkUint32 m_shapeKey;                   // 0x28
        hkUint32 m_pad2c;                      // 0x2c
        const hknpShape* m_shape;              // 0x30
    };

    virtual void vslot4() = 0;                 // 0x20
    virtual bool isCollisionEnabled(           // 0x28
        hknpCollisionQueryType::Enum queryType,
        bool queryAndTargetSwapped,
        const FilterInput& inputA,
        const FilterInput& inputB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(    // 0x20
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterData) const = 0;
    virtual void decode(                       // 0x28
        hkUint16 shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        hkUint32 shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* dataOut) const = 0;
};

class hknpCollisionQueryCollector;

struct hknpCollisionQueryDispatcherBase {
    void castShape(
        struct hknpCollisionQueryContext* queryContext,
        const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& bToA,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;  // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;        // 0x08
};

struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1
    };

    virtual int getType() const = 0;                                         // 0x20
    virtual int calcSize() const = 0;                                        // 0x28
    virtual void calcAabb(const hkTransformf&, hkAabb&) const = 0;           // 0x30
    virtual void* getMutationSignals() = 0;                                  // 0x38
    virtual int getNumberOfSupportVertices() const = 0;                      // 0x40
    virtual const void* getSupportVertices(void*, int) const = 0;            // 0x48
    virtual void getSupportingVertex(const hkVector4f&, void*) const = 0;    // 0x50
    virtual void convertVertexIdsToVertices(const hkUint8*, int, void*) const = 0; // 0x58
    virtual int getNumberOfFaces() const = 0;                                // 0x60
    virtual void getFaceInfo(int, hkVector4f&, int&) const = 0;              // 0x68
    virtual int getFaceVertices(int, hkVector4f&, void*) const = 0;          // 0x70
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const void*, bool, int, hkVector4f&, int&) const = 0; // 0x78
    virtual float calcMinAngleBetweenFaces() const = 0;                      // 0x80
    virtual void getSignedDistances(const void*, void*) const = 0;           // 0x88
    virtual int getSignedDistanceContacts(const void*, float, int, void*) const = 0; // 0x90
    virtual hknpShapeKeyMask* createShapeKeyMask() const = 0;                // 0x98
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const void*) const = 0; // 0xa0
    virtual int getLeafShapes(const hkUint32*, int, void*) const = 0;        // 0xa8

    hkUint8 m_flags;             // 0x10
    hkUint8 m_type;              // 0x11
    hkUint8 m_numShapeKeyBits;   // 0x12
    hkUint8 m_dispatchType;      // 0x13
    hkReal m_convexRadius;       // 0x14
    hkUint8 m_pad18[0x18];       // 0x18
    union {
        struct {
            hkUint16 m_numVertices;      // 0x30
            hkUint16 m_verticesOffset;   // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeUtil {
    static void __cdecl calcScalingParameters(
        hknpShapeType::Enum type,
        const hkcdVertex* __restrict vertices,
        int numVertices,
        hknpShape::ScaleMode scaleMode,
        hkVector4f* __restrict scaleInOut,
        hkReal* __restrict radiusInOut,
        hkVector4f* __restrict offsetOut);
};

struct hknpShapeInstance {
    hkTransformf m_transform;    // 0x00
    hkVector4f m_scale;          // 0x40
    const hknpShape* m_shape;    // 0x50
    hkUint16 m_shapeTag;         // 0x58
    hkUint16 m_destructionTag;   // 0x5a
    hkUint8 m_pad5c[0x24];       // 0x5c

    __forceinline hkUint32 getFlags() const {
        return reinterpret_cast<const hkUint32*>(&m_transform)[3];
    }
};

class hknpCompoundShape : public hknpShape {
public:
    hkUint8 m_pad38[0x28];                     // 0x38
    hknpShapeInstance* m_instances;            // 0x60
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
    struct Slot {};

    struct NodeContext {
        hkAabb m_aabb;                         // 0x00
        hkInt32 m_index;                       // 0x20
        hkUint32 m_pad24[3];                   // 0x24
        const typename STORAGE::Node* m_node;  // 0x30

        __forceinline hkInt32 getInstanceId() const {
            return (m_node->m_dataHi << 16) | m_node->m_dataLo;
        }
    };

    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

namespace hkcdDynamicTree {
struct DynamicStorage16 {
    struct Node {
        hkUint8 m_pad00[0x1e];
        hkUint16 m_data;
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;                         // 0x00
        const typename STORAGE::Node* m_node;  // 0x20
        hkInt32 m_index;                       // 0x28

        __forceinline hkInt32 getInstanceId() const {
            return m_node->m_data;
        }
    };

    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {};
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> {};

namespace hkcdTreeQueriesStacks {
template <int STACK_SIZE, typename STACK_ITEM>
struct Dynamic {
    hkUint8 m_pad[0x20];
};
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct AabbCastWrapperExternal {
        QUERY* m_query;

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf) const;
    };

    template <typename OUTER, int MODE>
    struct UnaryTrampoline {
        template <typename TREE, typename STACKT, typename WRAPPER>
        static void processLeaf(
            const TREE& tree,
            STACKT& stack,
            WRAPPER& visitor,
            const typename TREE::NodeContext& leaf);
    };
};

template <typename Internals>
class hknpCompoundShapeInternals {
public:
    template <int N>
    struct ShapeCast {
        const hknpCompoundShape* m_shape;                      // 0x00
        const hknpShapeKeyMask* m_shapeKeyMask;                // 0x08
        hknpCollisionQueryContext* m_queryContext;             // 0x10
        const hknpShapeCastQuery* m_query;                     // 0x18
        const hknpShapeQueryInfo* m_queryShapeInfo;            // 0x20
        const hknpQueryFilterData* m_targetShapeFilterData;    // 0x28
        const hknpShapeQueryInfo* m_targetShapeInfo;           // 0x30
        const hknpShapeTagCodec* m_targetShapeTagCodec;        // 0x38
        bool m_queryAndTargetSwapped;                          // 0x40
        hknpCollisionQueryCollector* m_collector;              // 0x48
        hknpCollisionQueryCollector* m_startCollector;         // 0x50

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray);
    };
};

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

__forceinline void setMulInverseMulBtoA(hkTransformf& out, const hkTransformf& bTa, const hkTransformf& bTc)
{
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&bTc);
    hkVector4f c0 = bTa.getRotation().getColumn<0>();
    hkVector4f c1 = bTa.getRotation().getColumn<1>();
    hkVector4f c2 = bTa.getRotation().getColumn<2>();
    const hkQuadFloat32 _tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(_tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, _tmp), c2.m_quad, 0xd4);
    c2.m_quad = _ctmp;
    int i = 3;
    do {
        const hkVector4f& b = src[i];
        const hkQuadFloat32 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0x55);
        const hkQuadFloat32 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0x00);
        const hkQuadFloat32 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0xaa);
        const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
        const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
        const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
        dst[i].m_quad = _mm_add_ps(_mm_add_ps(r1, r0), r2);
    } while (--i >= 0);
    hkVector4f h;
    h.setSub(bTc.getTranslation(), bTa.getTranslation());
    {
        const hkRotationf& br = bTa.getRotation();
        hkVector4f bc0 = br.getColumn<0>();
        hkVector4f bc1 = br.getColumn<1>();
        hkVector4f bc2 = br.getColumn<2>();
        const hkQuadFloat32 _t = _mm_unpacklo_ps(bc0.m_quad, bc1.m_quad);
        const hkQuadFloat32 _ct = _mm_shuffle_ps(_mm_unpackhi_ps(bc0.m_quad, bc1.m_quad), bc2.m_quad, 0xe4);
        bc0.m_quad = _mm_movelh_ps(_t, bc2.m_quad);
        bc1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(bc0.m_quad, _t), bc2.m_quad, 0xd4);
        bc2.m_quad = _ct;
        const hkQuadFloat32 b0 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0x00);
        const hkQuadFloat32 b1 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0x55);
        const hkQuadFloat32 b2 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0xaa);
        out.getTranslation().m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(bc1.m_quad, b1), _mm_mul_ps(bc0.m_quad, b0)), _mm_mul_ps(bc2.m_quad, b2));
    }
}

template <typename ShapeCastT>
__forceinline bool shapeCastFilterAllows(
    ShapeCastT* sc,
    const hknpQueryFilterData& filterData,
    hkUint32 shapeKey,
    const hknpShape* childShape)
{
    const hknpCollisionFilter* filter = sc->m_query->m_filter;
    if (filter == nullptr) {
        return true;
    }
    hknpCollisionFilter::FilterInput inputA;
    inputA.m_filterData = hknpQueryFilterData();
    inputA.m_filterData.m_materialId = sc->m_query->m_filterData.m_materialId;
    inputA.m_filterData.m_collisionFilterInfo = sc->m_query->m_filterData.m_collisionFilterInfo;
    inputA.m_filterData.m_userData = sc->m_query->m_filterData.m_userData;
    inputA.m_body = sc->m_queryShapeInfo->m_body;
    inputA.m_rootShape = sc->m_queryShapeInfo->m_rootShape;
    inputA.m_parentShape = sc->m_queryShapeInfo->m_parentShape;
    inputA.m_shapeKey = sc->m_queryShapeInfo->m_shapeKeyPath.m_key;
    inputA.m_shape = sc->m_query->m_shape;

    hknpCollisionFilter::FilterInput inputB;
    inputB.m_filterData = filterData;
    inputB.m_body = sc->m_targetShapeInfo->m_body;
    inputB.m_rootShape = sc->m_targetShapeInfo->m_rootShape;
    inputB.m_parentShape = sc->m_shape;
    inputB.m_shapeKey = shapeKey;
    inputB.m_shape = childShape;

    return filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !sc->m_queryAndTargetSwapped, inputA, inputB);
}

template <int USE_MASK, typename ShapeCastT>
__forceinline void castShapeBody(ShapeCastT* sc, const hknpShapeInstance& instance, hkInt32 instanceId)
{
    const hknpCompoundShape* compound = sc->m_shape;
    const hknpShape* childShape = instance.m_shape;
    hknpQueryFilterData filterData = *sc->m_targetShapeFilterData;
    hknpShapeKeyPath path = sc->m_targetShapeInfo->m_shapeKeyPath;
    path.append(static_cast<hkUint32>(instanceId), compound->m_numShapeKeyBits);

    if (sc->m_queryContext->m_shapeTagCodec != nullptr) {
        sc->m_targetShapeTagCodec->decode(
            instance.m_shapeTag,
            hknpCollisionQueryType::SHAPE_CAST,
            sc->m_targetShapeInfo->m_body,
            sc->m_targetShapeInfo->m_rootShape,
            compound,
            path.m_key,
            childShape,
            &filterData);

        if (!shapeCastFilterAllows(sc, filterData, path.m_key, childShape)) {
            return;
        }
    }

    hkTransformf childToWorld;
    setMulTransform(childToWorld, *sc->m_targetShapeInfo->m_shapeToWorld, instance.m_transform);

    const hkVector4f zeroVec = hkVector4f::getConstant<HK_QUADREAL_0>();
    const hkSimdFloat32 zeroFrac = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    hknpShapeCastQuery localQuery = *sc->m_query;
    hkVector4f localDir;
    const hkRotationf& r = instance.m_transform.getRotation();
    hkVector4f c0 = r.getColumn<0>();
    hkVector4f c1 = r.getColumn<1>();
    hkVector4f c2 = r.getColumn<2>();
    {
        const hkQuadFloat32 _tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, (((3) << 6) | ((2) << 4) | ((1) << 2) | ((0))));
        c0.m_quad = _mm_movelh_ps(_tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, _tmp), c2.m_quad, (((3) << 6) | ((1) << 4) | ((1) << 2) | ((0))));
        c2.m_quad = _ctmp;
    }
    const hkQuadFloat32 bq = sc->m_query->m_ray.m_direction.m_quad;
    const hkQuadFloat32 b0 = _mm_shuffle_ps(bq, bq, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(bq, bq, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(bq, bq, 0xaa);
    localQuery.m_ray.m_origin = zeroVec;
    localDir.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0.m_quad, b0), _mm_mul_ps(c1.m_quad, b1)), _mm_mul_ps(c2.m_quad, b2));
    localQuery.m_ray.setDirection(localDir, zeroFrac);
    hknpShapeQueryInfo childInfo;

    childInfo = *sc->m_targetShapeInfo;
    childInfo.m_shapeToWorld = &childToWorld;
    childInfo.m_parentShape = sc->m_shape;
    childInfo.m_shapeKeyPath = path;
    const hknpShapeKeyMask* childMask = nullptr;
    if (USE_MASK && sc->m_shapeKeyMask != nullptr) {
        childMask = sc->m_shapeKeyMask->m_childMasks[instanceId];
    }
    childInfo.m_shapeKeyMask = childMask;
    childInfo.m_convexRadius = childShape->m_convexRadius;

    const hkVector4f scale = instance.m_scale;
    if (!scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        int scaleMode = ~(instance.getFlags() >> 5) & 1;
        childInfo.m_isScaled = 1;
        childInfo.m_scale = scale;
        childInfo.m_offset.setZero();
        childInfo.m_scaleMode = scaleMode;
        if (childShape->m_flags & 1) {
            const hkcdVertex* verts = childShape->getVertices();
            int numVerts = childShape->m_numVertices;
            hknpShapeUtil::calcScalingParameters(
                static_cast<hknpShapeType::Enum>(childShape->getType()),
                verts,
                numVerts,
                static_cast<hknpShape::ScaleMode>(scaleMode),
                &childInfo.m_scale,
                &childInfo.m_convexRadius,
                &childInfo.m_offset);
        }
    }

    hkTransformf bToA;
    bToA._setMulInverseMul(childToWorld, *sc->m_queryShapeInfo->m_shapeToWorld);

    sc->m_queryContext->m_dispatcher->castShape(
        sc->m_queryContext,
        localQuery,
        *sc->m_queryShapeInfo,
        childShape,
        filterData,
        childInfo,
        bToA,
        sc->m_queryAndTargetSwapped,
        sc->m_collector,
        sc->m_startCollector);
}

template <typename ShapeCastT, typename NodeContextT, int USE_MASK>
__forceinline void processShapeCastLeaf(ShapeCastT* sc, const NodeContextT& leaf)
{
    if (USE_MASK) {
        const hknpShapeKeyMask* leafMask = sc->m_shapeKeyMask;
        if (leafMask != nullptr) {
            const hkInt32 index = leaf.m_index;
            if (((leafMask->m_enabledBits[index / 32] >> (index % 32)) & 1) == 0) {
                return;
            }
        }
    }

    const hknpCompoundShape* compound = sc->m_shape;
    const hkInt32 instanceId = leaf.getInstanceId();
    const hknpShapeInstance& instance = compound->m_instances[static_cast<hkInt16>(instanceId)];
    if ((static_cast<hkUint8>(instance.getFlags() >> 6) & 1) == 0) {
        return;
    }

    castShapeBody<USE_MASK>(sc, instance, instanceId);
}


// src: PC_PDB_2019 0x14152aa80
template <>
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ShapeCast<0> > >(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ShapeCast<0> >& visitor,
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext& leaf) const
{
    processShapeCastLeaf<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ShapeCast<0>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext, 0>(visitor.m_query, leaf);
}
}   // namespace f4m_14152aa80

// @f4 0x14152b0a0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpDynamicCompou   hkcddynamictree.inl:1682
namespace f4m_14152b0b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline hknpShapeKey getKey() const { return m_key; }

    __forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hknpShapeKey> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void init();
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpDynamicCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    hkQuadFloat32& col2 = c2.m_quad;
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), col2, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    localCenter._setTransformedInversePos(localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}

namespace hkcdDynamicTree
{
struct Codec32
{
    __forceinline hkUint32 getData() const { return m_children[1]; }

    float m_min[3];
    hkUint32 m_parent;
    float m_max[3];
    hkUint16 m_children[2];
};

struct DynamicStorage16;

template <class STORAGE>
struct Tree
{

    struct NodeContext
    {
        hkAabb m_aabb;
        const Codec32* m_node;
        hkUint16 m_index;
    };

    template <typename QUERY>
    void processLeaf(QUERY& q, const NodeContext& leaf) const;
};
}

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

struct hknpDynamicCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpDynamicCompoundShape* m_shape;
        const void* m_unk08;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        template <typename NODE_CONTEXT>
        __forceinline void processLeafNmp(const NODE_CONTEXT& leaf, hkAabb* nmp)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, nmp,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeafNmp(leaf, &m_nearMissAabb);
        }

        hkAabb m_aabb;
        hkAabb m_nearMissAabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator> > QueryT;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext NodeContextT;

typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<QueryT> WrapperT;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> TreeT;

// NearMissAabb wrapper version of 0x14152bbd0: the leaf passes &m_nearMissAabb as the nmp. Built on the matched
// out-of-line instance 0x141529770 (earlier contributors' H039/H050/H055/H187 work). The prelude's transpose is a
// private copy that reads column 2 through a local reference for the unpackhi shuffle (found by the source permuter on
// 0x14152f200); with the nmp live the prelude's own _setTransformedInversePos gives the game's order.
// getNumShapeKeyBits() returns int in this unit.
// src: PC_PDB_2019 0x14152b0b0
template <>
template <>
void TreeT::processLeaf<WrapperT>(WrapperT& q, const TreeT::NodeContext& leaf) const
{
    q.processLeaf(leaf);
}
}   // namespace f4m_14152b0b0

// @f4 0x14152bbc0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpDynamicCompoun   hkcddynamictree.inl:1682
namespace f4m_14152bbd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline hknpShapeKey getKey() const { return m_key; }

    __forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hknpShapeKey> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void init();
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpDynamicCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    hkQuadFloat32& col2 = c2.m_quad;
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), col2, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    hkTransformedInversePosStandIn(localCenter, localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}

namespace hkcdDynamicTree
{
struct Codec32
{
    __forceinline hkUint32 getData() const { return m_children[1]; }

    float m_min[3];
    hkUint32 m_parent;
    float m_max[3];
    hkUint16 m_children[2];
};

struct DynamicStorage16;

template <class STORAGE>
struct Tree
{

    struct NodeContext
    {
        hkAabb m_aabb;
        const Codec32* m_node;
        hkUint16 m_index;
    };

    template <typename QUERY>
    void processLeaf(QUERY& q, const NodeContext& leaf) const;
};
}

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

struct hknpDynamicCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpDynamicCompoundShape* m_shape;
        const void* m_unk08;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator> > QueryT;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext NodeContextT;

typedef hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<QueryT> WrapperT;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> TreeT;

// Tree-level leaf entry of 0x14152f200 (same wrapper leaf inlined one level deeper). Built on the matched out-of-line
// instance 0x141529770 (earlier contributors' H039/H050/H055/H187 work); the prelude's transpose and
// _setTransformedInversePos are private copies: inverse-pos transposes first and subtracts the translation after it,
// the first transpose reads column 2 through a local reference for the unpackhi shuffle (found by the source
// permuter), and getNumShapeKeyBits() returns int in this unit.
// src: PC_PDB_2019 0x14152bbd0
template <>
template <>
void TreeT::processLeaf<WrapperT>(WrapperT& q, const TreeT::NodeContext& leaf) const
{
    q.processLeaf(leaf);
}
}   // namespace f4m_14152bbd0

// @f4 0x14152c5c0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromAabbWrapper<hknpCompoundShapeInternals<hknpDynamicCompoundShapeIn   hkcddynamictree.inl:1682
namespace f4m_14152c5d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];
}

class hknpShape;
class hknpBody;
class hknpCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpDynamicCompoundShapeInternals;
struct hknpCollisionQueryDispatcherBase;
struct hknpClosestPointsQuery;

struct hknpShapeType {
    enum Enum {
        CONVEX = 0
    };
};

struct hknpCollisionQueryType {
    enum Enum {
        QUERY_AABB = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        CLOSEST_POINTS = 4
    };
};

struct hknpMaterialIdDiscriminant {};
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;       // 0x00
    hkUint32 m_collisionFilterInfo;    // 0x04
    hkUint64 m_userData;               // 0x08

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff)
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {}
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04

    __forceinline hknpShapeKeyPath()
    {
        m_size = 0;
        m_key = 0xffffffffu;
    }

    __forceinline void append(hkUint32 key, int numBits) {
        const hkInt32 oldSize = m_size;
        const int newSize = oldSize + numBits;
        __assume(newSize <= 32);
        m_key = (((key + 1) << static_cast<hkUint8>(32 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[oldSize]);
        m_size += numBits;
    }
};

struct hknpShapeKeyMask {
    void* m_vtable;                            // 0x00
    hkUint64 m_pad08;                          // 0x08
    hknpShapeKeyMask** m_childMasks;           // 0x10
    hkUint64 m_pad18;                          // 0x18
    const hkUint32* m_enabledBits;             // 0x20
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode {
        SCALE_MODE_0 = 0,
        SCALE_MODE_1 = 1
    };

    virtual hknpShapeType::Enum getType() const = 0;                         // 0x20
    virtual int calcSize() const = 0;                                        // 0x28

    hkUint8 m_flags;             // 0x10
    hkUint8 m_type;              // 0x11
    hkUint8 m_numShapeKeyBits;   // 0x12
    hkUint8 m_dispatchType;      // 0x13
    hkReal m_convexRadius;       // 0x14
};

class hkcdVertex;

struct hkRelArrayHdr {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape : public hknpShape {
public:
    hkUint8 m_pad18[0x18];       // 0x18
    union {
        struct {
            hkUint16 m_numVertices;      // 0x30
            hkUint16 m_verticesOffset;   // 0x32
        };
        hkRelArrayHdr m_vertices;
    };
};

struct hknpShapeUtil {
    static void calcScalingParameters(
        hknpShapeType::Enum shapeType,
        const hkcdVertex* __restrict vertices,
        int numVertices,
        hknpShape::ScaleMode scaleMode,
        hkVector4f* __restrict scaleOut,
        hkReal* __restrict convexRadiusOut,
        hkVector4f* __restrict offsetOut);
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const hknpShape* m_rootShape;             // 0x08
    const hknpShape* m_parentShape;           // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_shapeKeyMask;   // 0x28
    union {
        hkReal m_convexRadius;
        hkUint32 m_convexRadiusRaw;
    };                                        // 0x30
    hkUint32 m_isScaled;                      // 0x34
    hknpShape::ScaleMode m_scaleMode;         // 0x38
    hkUint32 m_pad3c;                         // 0x3c
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50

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
        m_isScaled = o.m_isScaled;
        m_scaleMode = o.m_scaleMode;
        m_scale = o.m_scale;
        m_offset = o.m_offset;
        m_convexRadiusRaw = o.m_convexRadiusRaw;
        return *this;
    }
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;                  // 0x20
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;      // 0x00
        const hknpBody* m_body;                // 0x10
        const hknpShape* m_rootShape;          // 0x18
        const hknpShape* m_parentShape;        // 0x20
        hkUint32 m_shapeKey;                   // 0x28
        hkUint32 m_pad2c;                      // 0x2c
        const hknpShape* m_shape;              // 0x30
    };

    virtual void vslot4() = 0;                 // 0x20
    virtual bool isCollisionEnabled(           // 0x28
        hknpCollisionQueryType::Enum queryType,
        bool queryAndTargetSwapped,
        const FilterInput& inputA,
        const FilterInput& inputB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(    // 0x20
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterData) const = 0;
    virtual void decode(                       // 0x28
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
    virtual void reset() = 0;                  // 0x10
    virtual void addHit(const void* hit) = 0;  // 0x18
    virtual void vslot4() = 0;                 // 0x20

    hkInt32 m_hints;                           // 0x08
    hkSimdFloat32 m_earlyOutThreshold;         // 0x10
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;  // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;        // 0x08
};

struct hknpCollisionQueryDispatcherBase {
    void getClosestPoints(
        hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& targetToQuery,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector) const;
};

struct hknpShapeInstance {
    hkTransformf m_transform;    // 0x00
    hkVector4f m_scale;          // 0x40
    const hknpShape* m_shape;    // 0x50
    hkUint16 m_shapeTag;         // 0x58
    hkUint16 m_destructionTag;   // 0x5a
    hkUint8 m_pad5c[0x24];       // 0x5c

    __forceinline hkUint32 getFlags() const {
        return reinterpret_cast<const hkUint32*>(&m_transform)[3];
    }
};

class hknpCompoundShape : public hknpShape {
public:
    hkUint8 m_pad18[0x48];                     // 0x18
    hknpShapeInstance* m_instances;            // 0x60
};

namespace hkcdStaticTree {
class DynamicStorage6 {
public:
    struct Node {
        hkUint8 m_aabb[3];
        hkUint8 m_dataHi;
        hkUint16 m_dataLo;

        __forceinline hkInt32 getData() const {
            return (m_dataHi << 16) | m_dataLo;
        }
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;                         // 0x00
        hkInt32 m_index;                       // 0x20
        hkUint32 m_pad24[3];                   // 0x24
        const typename STORAGE::Node* m_node;  // 0x30
    };

    struct Slot {
        hkUint32 m_index;
    };

    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

namespace hkcdDynamicTree {
struct DynamicStorage16 {
    struct Node {
        hkUint8 m_pad00[0x1e];                 // 0x00
        hkUint16 m_data;                       // 0x1e

        __forceinline hkInt32 getData() const {
            return m_data;
        }
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;                         // 0x00
        const typename STORAGE::Node* m_node;  // 0x20
        hkUint64 m_pad28;                      // 0x28
    };

    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {};
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> {};

namespace hkcdTreeQueriesStacks {
template <int STACK_SIZE, typename SLOT>
struct Dynamic {
    hkUint8 m_pad;
};
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct ClosestFromAabbWrapper {
        QUERY* m_query;                        // 0x00
        hkUint64 m_pad08;                      // 0x08
        hkAabb m_aabb0;                        // 0x10
        hkAabb m_aabb1;                        // 0x30
        hkSimdFloat32 m_maxDistSq;             // 0x50

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);
    };

    template <typename OUTER, int DUMMY>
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
    struct ClosestPointsToConvexQuery {
        const hknpCompoundShape* m_shape;                      // 0x00
        const hknpShapeKeyMask* m_shapeKeyMask;                // 0x08
        hknpCollisionQueryContext* m_queryContext;             // 0x10
        const hknpClosestPointsQuery* m_query;                 // 0x18
        const hknpShapeQueryInfo* m_queryShapeInfo;            // 0x20
        const hknpShapeQueryInfo* m_targetShapeInfo;           // 0x28
        const hknpShapeTagCodec* m_targetShapeTagCodec;        // 0x30
        const hknpQueryFilterData* m_targetShapeFilterData;    // 0x38
        hkTransformf m_queryToTarget;                          // 0x40
        bool m_queryAndTargetSwapped;                          // 0x80
        hkUint8 m_pad81[7];                                    // 0x81
        hknpCollisionQueryCollector* m_collector;              // 0x88

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf, const hkAabb& aabb, hkSimdFloat32& maxDistanceSquaredOut);
    };
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<0> StaticClosest0;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1> StaticClosest1;
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ClosestPointsToConvexQuery<0> DynamicClosest0;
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

template <bool USE_MASK>
struct ClosestMaskHelper {
    template <typename QUERY, typename NODE_CONTEXT>
    static __forceinline bool allowLeaf(QUERY*, const NODE_CONTEXT&) { return true; }
    template <typename QUERY>
    static __forceinline const hknpShapeKeyMask* getChildMask(QUERY*, hkInt32) { return nullptr; }
};

template <>
struct ClosestMaskHelper<true> {
    template <typename QUERY, typename NODE_CONTEXT>
    static __forceinline bool allowLeaf(QUERY* q, const NODE_CONTEXT& leaf) {
        if (q->m_shapeKeyMask != nullptr) {
            const hkInt32 index = leaf.m_index;
            if (((q->m_shapeKeyMask->m_enabledBits[index / 32] >> (index % 32)) & 1) == 0) {
                return false;
            }
        }
        return true;
    }
    template <typename QUERY>
    static __forceinline const hknpShapeKeyMask* getChildMask(QUERY* q, hkInt32 instanceId) {
        if (q->m_shapeKeyMask != nullptr) {
            return q->m_shapeKeyMask->m_childMasks[instanceId];
        }
        return nullptr;
    }
};

template <typename QUERY>
__forceinline bool closestFilterAllows(
    QUERY* q,
    const hknpQueryFilterData& filterData,
    hkUint32 shapeKey,
    const hknpShape* childShape)
{
    const hknpCollisionFilter* filter = q->m_query->m_filter;
    if (filter == nullptr) {
        return true;
    }
    hknpCollisionFilter::FilterInput inputA;
    inputA.m_filterData = hknpQueryFilterData();
    inputA.m_filterData.m_materialId = q->m_query->m_filterData.m_materialId;
    inputA.m_filterData.m_collisionFilterInfo = q->m_query->m_filterData.m_collisionFilterInfo;
    inputA.m_filterData.m_userData = q->m_query->m_filterData.m_userData;
    const hknpShapeQueryInfo* qInfo = q->m_queryShapeInfo;
    inputA.m_body = qInfo->m_body;
    inputA.m_rootShape = qInfo->m_rootShape;
    inputA.m_parentShape = qInfo->m_parentShape;
    inputA.m_shapeKey = qInfo->m_shapeKeyPath.m_key;
    inputA.m_shape = q->m_query->m_shape;

    hknpCollisionFilter::FilterInput inputB;
    inputB.m_filterData = filterData;
    const hknpShapeQueryInfo* tInfo = q->m_targetShapeInfo;
    inputB.m_body = tInfo->m_body;
    inputB.m_rootShape = tInfo->m_rootShape;
    inputB.m_parentShape = q->m_shape;
    inputB.m_shapeKey = shapeKey;
    inputB.m_shape = childShape;

    return filter->isCollisionEnabled(hknpCollisionQueryType::CLOSEST_POINTS, !q->m_queryAndTargetSwapped, inputA, inputB);
}

template <bool USE_MASK, typename QUERY, typename NODE_CONTEXT>
__forceinline void processClosestLeaf(
    QUERY* q,
    const NODE_CONTEXT& leaf,
    hkSimdFloat32& maxDistanceSquaredOut)
{
    if (USE_MASK && !ClosestMaskHelper<USE_MASK>::allowLeaf(q, leaf)) {
        return;
    }

    const hkInt32 instanceId = leaf.m_node->getData();
    const hknpShapeInstance& instance = q->m_shape->m_instances[static_cast<hkInt16>(instanceId)];
    if ((static_cast<hkUint8>(instance.getFlags() >> 6) & 1) == 0) {
        return;
    }

    {
    const hknpShape* childShape = instance.m_shape;
    hknpQueryFilterData filterData = *q->m_targetShapeFilterData;
    hknpShapeKeyPath path = q->m_targetShapeInfo->m_shapeKeyPath;
    path.append(static_cast<hkUint32>(instanceId), q->m_shape->m_numShapeKeyBits);

    if (q->m_queryContext->m_shapeTagCodec != nullptr) {
        q->m_targetShapeTagCodec->decode(
            instance.m_shapeTag,
            hknpCollisionQueryType::CLOSEST_POINTS,
            q->m_targetShapeInfo->m_body,
            q->m_targetShapeInfo->m_rootShape,
            q->m_shape,
            path.m_key,
            childShape,
            &filterData);

        if (!closestFilterAllows(q, filterData, path.m_key, childShape)) {
            return;
        }
    }

    hkTransformf childToWorld;
    setMulTransform(childToWorld, *q->m_targetShapeInfo->m_shapeToWorld, instance.m_transform);

    hknpShapeQueryInfo childInfo;
    childInfo = *q->m_targetShapeInfo;
    childInfo.m_parentShape = q->m_shape;
    childInfo.m_shapeKeyPath = path;
    childInfo.m_shapeToWorld = &childToWorld;
    childInfo.m_shapeKeyMask = ClosestMaskHelper<USE_MASK>::getChildMask(q, instanceId);

    const hkUint32 flags = instance.getFlags();
    childInfo.m_convexRadius = childShape->m_convexRadius;
    if ((flags & 8) != 0) {
        childInfo.m_scale = instance.m_scale;
        childInfo.m_isScaled = 1;
        const hknpShape::ScaleMode mode = static_cast<hknpShape::ScaleMode>((~(flags >> 5)) & 1);
        childInfo.m_scaleMode = mode;
        childInfo.m_offset.setZero();
        if ((childShape->m_flags & 1) != 0) {
            const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(childShape);
            hknpShapeUtil::calcScalingParameters(
                childShape->getType(),
                convex->m_vertices.begin(),
                convex->m_numVertices,
                mode,
                &childInfo.m_scale,
                &childInfo.m_convexRadius,
                &childInfo.m_offset);
        }
    }

    hkTransformf childToQuery;
    childToQuery._setMulInverseMul(instance.m_transform, q->m_queryToTarget);

    q->m_queryContext->m_dispatcher->getClosestPoints(
        q->m_queryContext,
        *q->m_query,
        *q->m_queryShapeInfo,
        childShape,
        filterData,
        childInfo,
        childToQuery,
        q->m_queryAndTargetSwapped,
        q->m_collector);
    }

    hkSimdFloat32 d = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    d.setMax(d, q->m_collector->m_earlyOutThreshold);
    d.mul(d);
    maxDistanceSquaredOut = d;
}

template <> template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromAabbWrapper<DynamicClosest0> >(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromAabbWrapper<DynamicClosest0>& wrapper,
    const DynamicNodeContext& leaf) const
{
    processClosestLeaf<false>(wrapper.m_query, leaf, wrapper.m_maxDistSq);
}
}   // namespace f4m_14152c5d0

// @f4 0x14152d080
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::VisibilityWrapper<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInterna   hkcddynamictree.inl:1682
namespace f4m_14152d090 {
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
__forceinline bool processRayCastLeafKeepGoing(RAYCAST* rc, const NODE_CONTEXT& leaf)
{
    processRayCastLeaf<USE_MASK>(rc, leaf);
    return !rc->m_collector->hasHit();
}

__forceinline hkBool selectKeepGoing(bool kg, hkBool32 fallback)
{
    return hkBool(kg ? (1 != 0) : (fallback != 0));
}

template <> template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::VisibilityWrapper<DynamicRayCast0> >(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::VisibilityWrapper<DynamicRayCast0>& wrapper,
    const DynamicNodeContext& leaf) const {
    if (wrapper.m_keepGoing) {
        DynamicRayCast0* rc = wrapper.m_query;
        hkMonitorStreamLite* ms = static_cast<hkMonitorStreamLite*>(TlsGetValue(hkMonitorStream_m_instance));
        timerMark(ms, "TtprocessLeaf");
        const bool keepGoing = processRayCastLeafKeepGoing<false>(rc, leaf);
        timerMark(ms, DAT_142c630d0);
        wrapper.m_keepGoing = selectKeepGoing(keepGoing, hkFalse32);
    }
}
}   // namespace f4m_14152d090

// @f4 0x14152f1f0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0,hkArray<unsigned int,hkContainerHeapA   hkcdtreequeriesinternals.inl:555
namespace f4m_14152f200 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline hknpShapeKey getKey() const { return m_key; }

    __forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hknpShapeKey> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void init();
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpDynamicCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    hkQuadFloat32& col2 = c2.m_quad;
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), col2, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    hkTransformedInversePosStandIn(localCenter, localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}

namespace hkcdDynamicTree
{
struct Codec32
{
    __forceinline hkUint32 getData() const { return m_children[1]; }

    float m_min[3];
    hkUint32 m_parent;
    float m_max[3];
    hkUint16 m_children[2];
};

struct DynamicStorage16;

template <class STORAGE>
struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const Codec32* m_node;
        hkUint16 m_index;
    };
};
}

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

struct hknpDynamicCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpDynamicCompoundShape* m_shape;
        const void* m_unk08;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator> > QueryT;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext NodeContextT;

// Wrapper leaf = the AabbOverlaps<0,hkArray> leaf, built on the matched out-of-line instance 0x141529770 (earlier
// contributors' H039/H050/H055/H187 work). Inlined here, the prelude's transpose and _setTransformedInversePos are
// written out as private copies: inverse-pos transposes first and subtracts the translation after it, the first
// transpose reads column 2 through a local reference for the unpackhi shuffle (found by the source permuter), and
// getNumShapeKeyBits() returns int in this unit.
// src: PC_PDB_2019 0x14152f200
template <>
template <>
template <>
void hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<QueryT>::processLeaf<NodeContextT>(const NodeContextT& leaf)
{
    this->m_query->processLeaf(leaf);
}
}   // namespace f4m_14152f200

// @f4 0x14152f690
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0,hknpCollisionQueryCollector> >::proce   hkcdtreequeriesinternals.inl:555
namespace f4m_14152f6a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline hknpShapeKey getKey() const { return m_key; }

    __forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hknpShapeKey> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void init();
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hknpShapeKey m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_queryType;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpDynamicCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    localCenter._setTransformedInversePos(localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}

namespace hkcdDynamicTree
{
struct Codec32
{
    __forceinline hkUint32 getData() const { return m_children[1]; }

    float m_min[3];
    hkUint32 m_parent;
    float m_max[3];
    hkUint16 m_children[2];
};

struct DynamicStorage16;

template <class STORAGE>
struct Tree
{

    struct NodeContext
    {
        hkAabb m_aabb;
        const Codec32* m_node;
        hkUint16 m_index;
    };

    template <typename QUERY>
    void processLeaf(QUERY& q, const NodeContext& leaf) const;
};
}

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        const hknpBody* targetBody = output->m_targetShapeInfo->m_body;
        const hknpAabbQuery& query = *output->m_query;
        hknpCollisionResult hit;
        hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
        hit.m_position.setZero();
        hit.m_normal.setZero();
        hit.m_fraction = 3.40282e38f;
        const hknpBody* queryBody = output->m_queryShapeInfo->m_body;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = keyPath.getKey();
        hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
        collector->addHit(hit);
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

struct hknpDynamicCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpDynamicCompoundShape* m_shape;
        const void* m_unk08;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0, hknpCollisionQueryCollector> QueryT;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext NodeContextT;

// Member-level NoEarlyExit wrapper leaf, collector version (0x14152c080 is its tree-level entry). Built on the matched
// out-of-line instance 0x141529770 (earlier contributors' H039/H050/H055/H187 work) and an earlier contributor's
// collector hit block.
// src: PC_PDB_2019 0x14152f6a0
template <>
template <>
template <>
void hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<QueryT>::processLeaf<NodeContextT>(const NodeContextT& leaf)
{
    this->m_query->processLeaf(leaf);
}
}   // namespace f4m_14152f6a0

// @f4 0x141535590
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0,hkArray<unsigned int,hkContainerHeap   hkcdtreequeriesinternals.inl:567
namespace f4m_1415355a0 {
// A per-lane comparison result (all bits set where true).
struct LaneMask_1415355a0 {
    __m128 mask;

    void SetLessEqual(const __m128& a_left, const __m128& a_right) { mask = _mm_cmple_ps(a_left, a_right); }
    void SetAnd(const LaneMask_1415355a0& a_left, const LaneMask_1415355a0& a_right) { mask = _mm_and_ps(a_left.mask, a_right.mask); }
    int AllXYZ() const { return (_mm_movemask_ps(mask) & 7) == 7; }
};

// A SIMD vector (x, y, z, unused).
struct Vector_1415355a0 {
    __m128 quad;

    void SetMin(const Vector_1415355a0& a_left, const Vector_1415355a0& a_right) { quad = _mm_min_ps(a_left.quad, a_right.quad); }
    void SetMax(const Vector_1415355a0& a_left, const Vector_1415355a0& a_right) { quad = _mm_max_ps(a_left.quad, a_right.quad); }
    void SetSelect(const LaneMask_1415355a0& a_mask, const Vector_1415355a0& a_true, const Vector_1415355a0& a_false)
    {
        quad = _mm_or_ps(_mm_and_ps(a_mask.mask, a_true.quad), _mm_andnot_ps(a_mask.mask, a_false.quad));
    }
};

// Two corners of a box.
struct BoxCorners_1415355a0 {
    Vector_1415355a0 lower;
    Vector_1415355a0 upper;
};

// A pair of boxes: a reference box (+0x10, +0x20) and bounds that are clipped against it (+0x30, +0x40).
struct BoxClip_1415355a0 {
    Vector_1415355a0 unk00;
    Vector_1415355a0 referenceLower;
    Vector_1415355a0 referenceUpper;
    Vector_1415355a0 clipUpper;
    Vector_1415355a0 clipLower;

    int hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode(const BoxCorners_1415355a0& a_box);
};

// Per axis: where the reference box does not reach a_box, the clip bounds are widened to a_box's corner; true when the
// boxes overlap on x, y and z.
int BoxClip_1415355a0::hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode(const BoxCorners_1415355a0& a_box)
{
    LaneMask_1415355a0 upperInside;
    upperInside.SetLessEqual(referenceLower.quad, a_box.upper.quad);
    LaneMask_1415355a0 lowerInside;
    lowerInside.SetLessEqual(a_box.lower.quad, referenceUpper.quad);
    Vector_1415355a0 widenedUpper;
    widenedUpper.SetMax(clipUpper, a_box.upper);
    Vector_1415355a0 widenedLower;
    widenedLower.SetMin(clipLower, a_box.lower);
    clipUpper.SetSelect(upperInside, clipUpper, widenedUpper);
    clipLower.SetSelect(lowerInside, clipLower, widenedLower);
    LaneMask_1415355a0 overlap;
    overlap.SetAnd(upperInside, lowerInside);
    return overlap.AllXYZ();
}
}   // namespace f4m_1415355a0

// @f4 0x141535600
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0,hknpCollisionQueryCollector> >::proc   hkcdtreequeriesinternals.inl:567
namespace f4m_141535610 {
// A per-lane comparison result (all bits set where true).
struct LaneMask_141535610 {
    __m128 mask;

    void SetLessEqual(const __m128& a_left, const __m128& a_right) { mask = _mm_cmple_ps(a_left, a_right); }
    void SetAnd(const LaneMask_141535610& a_left, const LaneMask_141535610& a_right) { mask = _mm_and_ps(a_left.mask, a_right.mask); }
    int AllXYZ() const { return (_mm_movemask_ps(mask) & 7) == 7; }
};

// A SIMD vector (x, y, z, unused).
struct Vector_141535610 {
    __m128 quad;

    void SetMin(const Vector_141535610& a_left, const Vector_141535610& a_right) { quad = _mm_min_ps(a_left.quad, a_right.quad); }
    void SetMax(const Vector_141535610& a_left, const Vector_141535610& a_right) { quad = _mm_max_ps(a_left.quad, a_right.quad); }
    void SetSelect(const LaneMask_141535610& a_mask, const Vector_141535610& a_true, const Vector_141535610& a_false)
    {
        quad = _mm_or_ps(_mm_and_ps(a_mask.mask, a_true.quad), _mm_andnot_ps(a_mask.mask, a_false.quad));
    }
};

// Two corners of a box.
struct BoxCorners_141535610 {
    Vector_141535610 lower;
    Vector_141535610 upper;
};

// A pair of boxes: a reference box (+0x10, +0x20) and bounds that are clipped against it (+0x30, +0x40).
struct BoxClip_141535610 {
    Vector_141535610 unk00;
    Vector_141535610 referenceLower;
    Vector_141535610 referenceUpper;
    Vector_141535610 clipUpper;
    Vector_141535610 clipLower;

    int hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_2(const BoxCorners_141535610& a_box);
};

// Per axis: where the reference box does not reach a_box, the clip bounds are widened to a_box's corner; true when the
// boxes overlap on x, y and z.
int BoxClip_141535610::hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_2(const BoxCorners_141535610& a_box)
{
    LaneMask_141535610 upperInside;
    upperInside.SetLessEqual(referenceLower.quad, a_box.upper.quad);
    LaneMask_141535610 lowerInside;
    lowerInside.SetLessEqual(a_box.lower.quad, referenceUpper.quad);
    Vector_141535610 widenedUpper;
    widenedUpper.SetMax(clipUpper, a_box.upper);
    Vector_141535610 widenedLower;
    widenedLower.SetMin(clipLower, a_box.lower);
    clipUpper.SetSelect(upperInside, clipUpper, widenedUpper);
    clipLower.SetSelect(lowerInside, clipLower, widenedLower);
    LaneMask_141535610 overlap;
    overlap.SetAnd(upperInside, lowerInside);
    return overlap.AllXYZ();
}
}   // namespace f4m_141535610

// @f4 0x141535bf0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::rayCastExternal<hknpDynamicCompoundShapeTree,hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> >   hkcdtreequeries.inl:342
namespace f4m_141535c00 {
struct hkMemoryAllocator_141535c00 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_5(const void* tree, void* stack, void* wrapper);
}

struct Elem_141535c00 {
    uint8_t raw[2];
};

struct hkLifoAllocator_141535c00 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141535c00 {
    Elem_141535c00* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141535c00* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141535c00(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141535c00* lifo = static_cast<hkLifoAllocator_141535c00*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141535c00))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141535c00* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141535c00*>(cur);
        } else {
            mem = static_cast<Elem_141535c00*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141535c00() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141535c00* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141535c00))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141535c00* lifo = static_cast<hkLifoAllocator_141535c00*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141535c00*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141535c00)));
        }
    }
};

struct Ray_141535c00 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_141535c00 {
    void* collector;
    uint64_t pad08;
    Ray_141535c00 ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x141535c00
void hkcdTreeQueries_rayCast_141535c00(const void* tree, const Ray_141535c00& ray, void* collector) {
    Wrapper_141535c00 w;
    w.collector = collector;
    w.ray = ray;
    w.pad40 = 0xffffffffu;
    hkLocalArray_141535c00 stack(0x40);
    hkcdTreeQueries_unary_5(tree, &stack, &w);
}
}   // namespace f4m_141535c00

// @f4 0x14153a6b0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::visible<hknpDynamicCompoundShapeTree,hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> >   hkcdtreequeries.inl:300
namespace f4m_14153a6c0 {
struct hkMemoryAllocator_14153a6c0 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_6(const void* tree, void* stack, void* wrapper);
}

struct Elem_14153a6c0 {
    uint8_t raw[2];
};

struct hkLifoAllocator_14153a6c0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_14153a6c0 {
    Elem_14153a6c0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_14153a6c0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_14153a6c0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_14153a6c0* lifo = static_cast<hkLifoAllocator_14153a6c0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_14153a6c0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_14153a6c0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_14153a6c0*>(cur);
        } else {
            mem = static_cast<Elem_14153a6c0*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_14153a6c0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_14153a6c0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_14153a6c0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_14153a6c0* lifo = static_cast<hkLifoAllocator_14153a6c0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_14153a6c0*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_14153a6c0)));
        }
    }
};

struct Ray_14153a6c0 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_14153a6c0 {
    void* collector;
    uint64_t pad08;
    Ray_14153a6c0 ray;
    bool isVisible;
};

// Allocates a LIFO-backed traversal stack and tests ray visibility against the tree.
// src: PC_PDB_2019 0x14153a6c0
bool hkcdTreeQueries_visible_14153a6c0(const void* tree, const Ray_14153a6c0& ray, void* collector) {
    Wrapper_14153a6c0 w;
    w.collector = collector;
    w.ray = ray;
    w.isVisible = true;
    {
        hkLocalArray_14153a6c0 stack(0x40);
        hkcdTreeQueries_unary_6(tree, &stack, &w);
    }
    return w.isVisible;
}
}   // namespace f4m_14153a6c0

// @f4 0x14153a8e0
// hkcdTreeQueriesStacks::Dynamic<64,unsigned short>::Dynamic<64,unsigned short>   hkcdtreequeriesstacks.inl:61
namespace f4m_14153a8f0 {
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* self, uint32_t size);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* imp_TlsGetValue;

struct Cls_14153a8f0 {
    void* data;
    uint32_t unk08;
    int32_t flags;
    void* unk10;
    uint32_t capacity;
};

extern "C" Cls_14153a8f0* hkcdTreeQueriesStacks_Dynamic_ctor(Cls_14153a8f0* self, int requested)
{
    int count = 0x40;
    self->flags = 0x80000000U;
    if (requested > count) {
        count = requested;
    }
    self->data = nullptr;
    self->unk08 = 0;
    self->capacity = static_cast<uint32_t>(count);
    void* result = nullptr;
    if (count != 0) {
        uint32_t tlsIndex = hkMemoryRouter_s_memoryRouter;
        typedef void*(__stdcall* TlsGetValueFn)(uint32_t);
        void* tls = reinterpret_cast<TlsGetValueFn>(imp_TlsGetValue)(tlsIndex);
        uint32_t r8d = static_cast<uint32_t>((count * 2 + 0x7f)) & 0xffffff80U;
        uint8_t* base = static_cast<uint8_t*>(tls);
        uint8_t* cur = *reinterpret_cast<uint8_t**>(base + 0x18);
        uint8_t* next = cur + static_cast<int64_t>(static_cast<int32_t>(r8d));
        if (static_cast<int32_t>(r8d) <= *reinterpret_cast<int32_t*>(base + 0x10) &&
            next <= *reinterpret_cast<uint8_t**>(base + 0x20)) {
            *reinterpret_cast<uint8_t**>(base + 0x18) = next;
            result = cur;
        } else {
            result = hkLifoAllocator_allocateFromNewSlab(tls, r8d);
        }
    }
    self->data = result;
    self->unk10 = result;
    self->flags = static_cast<uint32_t>(count) | 0x80000000U;
    return self;
}
}   // namespace f4m_14153a8f0

// @f4 0x14153a9d0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::Tree<hkcdDynamicTree::DynamicStorage16>   hkcddynamictree.h:109
namespace f4m_14153a9e0 {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// hkContainerHeapAllocator: the heap that Havok's containers allocate from.
struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};


	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clearAndDeallocate()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
			hkContainerHeapAllocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

// A 32-byte array element.
struct Element_14153a9e0
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
};

// An owner of such an array, a 16-bit counter and a pointer-sized value.
struct ElementArrayOwner_14153a9e0
{
	hkArray<Element_14153a9e0> m_elements;  // 00
	uint16_t m_count;                       // 10
	uint64_t m_value;                       // 18
	uint16_t m_flags;                       // 20

	ElementArrayOwner_14153a9e0* hkcdDynamicTree_Tree_ctor();
};

ElementArrayOwner_14153a9e0* ElementArrayOwner_14153a9e0::hkcdDynamicTree_Tree_ctor()
{
	m_elements.m_capacityAndFlags = hkArray<Element_14153a9e0>::DONT_DEALLOCATE_FLAG;
	m_elements.m_data = 0;
	m_count = 0;
	m_elements.clearAndDeallocate();
	m_count = 0;
	m_flags = 0;
	m_value = 0;
	return this;
}
}   // namespace f4m_14153a9e0

// @f4 0x14153abd0
// hkLocalArray<unsigned short>::hkLocalArray<unsigned short>   hklocalarray.h:35
namespace f4m_14153abe0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<uint16_t>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<uint16_t>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14153abe0

// @f4 0x14153ac70
// hkcdDynamicTree::DefaultTree32Storage::DefaultTree32Storage   hkcddynamictree.h:530
namespace f4m_14153ac80 {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// hkContainerHeapAllocator: the heap that Havok's containers allocate from.
struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};


	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clearAndDeallocate()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
			hkContainerHeapAllocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

// A 32-byte array element.
struct Element_14153ac80
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
};

// An owner of such an array, a 16-bit counter and a pointer-sized value.
struct ElementArrayOwner_14153ac80
{
	hkArray<Element_14153ac80> m_elements;  // 00
	uint16_t m_count;                       // 10
	uint64_t m_value;                       // 18
	uint16_t m_flags;                       // 20

	ElementArrayOwner_14153ac80* hkcdDynamicTree_DefaultTree32Storage_ctor();
};

ElementArrayOwner_14153ac80* ElementArrayOwner_14153ac80::hkcdDynamicTree_DefaultTree32Storage_ctor()
{
	m_elements.m_capacityAndFlags = hkArray<Element_14153ac80>::DONT_DEALLOCATE_FLAG;
	m_elements.m_data = 0;
	m_count = 0;
	m_elements.clearAndDeallocate();
	m_count = 0;
	m_flags = 0;
	m_value = 0;
	return this;
}
}   // namespace f4m_14153ac80

// @f4 0x14153ad80
// hknpDynamicCompoundShapeData::hknpDynamicCompoundShapeData   hknpcompoundshapeinternals.h:71
namespace f4m_14153ad90 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
};
extern void* DAT_142dbd7e8[];
void hkcdDynamicTree_DefaultTree32Storage_ctor(void* apThis);

Object* hknpDynamicCompoundShapeData_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142dbd7e8;
	hkcdDynamicTree_DefaultTree32Storage_ctor(&apThis->k10);
	return apThis;
}
}   // namespace f4m_14153ad90

// @f4 0x14153adb0
// hknpDynamicCompoundShapeTree::hknpDynamicCompoundShapeTree   hknpcompoundshapeinternals.h:46
namespace f4m_14153adc0 {
void hkcdDynamicTree_DefaultTree32Storage_ctor(void* apThis);

void* hknpDynamicCompoundShapeTree_ctor(void* apThis)
{
	hkcdDynamicTree_DefaultTree32Storage_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14153adc0

// @f4 0x14153add0
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::Codec32>::~DefaultDynamicStorage<hkcdDynamicTree::Codec32>
namespace f4m_14153ade0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_DefaultDynamicStorage_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153ade0

// @f4 0x14153ae30
// hkcdTreeQueriesStacks::Dynamic<64,unsigned short>::~Dynamic<64,unsigned short>   hkcdtreequeriesstacks.inl:62
namespace f4m_14153ae40 {
// The per-thread scrap heap: a bump allocator whose last block can be returned by moving the top back.
struct ScrapHeap {
    void Deallocate(void* block, int32_t size);

    void* vtable;
    void* base;
    int32_t maxBlockSize;
    uint32_t pad14;
    char* top;
    void* end;
    void* lastAllocation;
};

// The engine's memory pool object; slot 4 frees a block of a known size.
struct MemoryPoolInterface {
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Deallocate(void* block, uint32_t size);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern MemoryPoolInterface hkContainerHeapAllocator_s_alloc;
void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int32_t size);

// Returns a block; the most recent one is given back by moving the top down.
inline void ScrapHeap::Deallocate(void* block, int32_t size) {
    int32_t alignedSize = (size + 0xf) & ~0xf;
    if (size <= maxBlockSize && static_cast<char*>(block) + alignedSize == top && lastAllocation != block) {
        top = static_cast<char*>(block);
    } else {
        hkLifoAllocator_slowBlockFree(this, block, alignedSize);
    }
}

// A wide-character buffer with a scrap-heap work area.
struct ScrapWideBuffer {
    void hkcdTreeQueriesStacks_Dynamic_dtor();

    wchar_t* data;
    uint32_t length;
    uint32_t capacity;
    wchar_t* scrap;
    uint32_t scrapLength;
};

// Returns the scrap work area to the thread's scrap heap and frees the owned buffer.
void ScrapWideBuffer::hkcdTreeQueriesStacks_Dynamic_dtor() {
    wchar_t* block = scrap;
    if (block == data) {
        length = 0;
    }
    int32_t size = (scrapLength * sizeof(wchar_t) + 0x7f) & ~0x7f;
    ScrapHeap* heap = static_cast<ScrapHeap*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    heap->Deallocate(block, size);
    length = 0;
    if ((capacity & 0x80000000) == 0) {
        MemoryPoolInterface& pool = hkContainerHeapAllocator_s_alloc;
        pool.Deallocate(data, (capacity & 0x3fffffff) * sizeof(wchar_t));
    }
    data = nullptr;
    capacity = 0x80000000;
}
}   // namespace f4m_14153ae40

// @f4 0x14153aef0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::~DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>
namespace f4m_14153af00 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_DynamicStorage_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153af00

// @f4 0x14153af60
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::~Tree<hkcdDynamicTree::DynamicStorage16>
namespace f4m_14153af70 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_Tree_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153af70

// @f4 0x14153afc0
// hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14153afd0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153afd0

// @f4 0x14153b020
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext,hkContainerHeapA   hkarray.inl:533
namespace f4m_14153b030 {
// Empties an hkArray of 48-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element48
{
    unsigned char unknown000[0x30];
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_dtor_2();

    Element48* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_dtor_2()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element48));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_14153b030

// @f4 0x14153b080
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14153b090 {
// Container heap allocator singleton. Its vtable's fifth entry releases a block. // src: PDB 1.10.155
struct AllocatorVTable {
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator {
    AllocatorVTable* vtable;
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155

// One SAHBin owns a small array of 16-bit node indices. // src: PDB 1.10.155
struct SAHBin {
    void* m_data;            // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 unk30;
    __int64 unk38;
};

struct SAHBinArray {
    SAHBin* m_data;            // 0x00
    int m_size;                // 0x08
    int m_capacityAndFlags;    // 0x0c
};

// Destroys an array of SAHBin, freeing each bin's node array and then the array itself.
// src: PDB 1.10.155 (hkArray<hkcdDynamicTree::Tree<DynamicStorage16>::SAHBin,hkContainerHeapAllocator>::~hkArray)
void hkArray_dtor_3(SAHBinArray* array)
{
    SAHBin* bins = array->m_data;
    int last = array->m_size - 1;
    __int64 index = last;
    if (last >= 0)
    {
        do
        {
            SAHBin* bin = &bins[index];
            int capacity = bin->m_capacityAndFlags;
            bin->m_size = 0;
            if (capacity >= 0)
            {
                hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, bin->m_data, 2 * (capacity & 0x3fffffff));
            }
            bin->m_data = nullptr;
            bin->m_capacityAndFlags = 0x80000000;
            --index;
        } while (index >= 0);
    }

    uint32_t outerCapacity = array->m_capacityAndFlags;
    array->m_size = 0;
    if ((int)outerCapacity >= 0)
    {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, array->m_data, (outerCapacity & 0x3fffffff) * 64);
    }
    array->m_data = nullptr;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14153b090

// @f4 0x14153b140
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask,hkContainerHeapAllocator   hkarray.inl:533
namespace f4m_14153b150 {
class hkMemoryAllocator {
public:
    virtual void f0() throw();
    virtual void f1() throw();
    virtual void f2() throw();
    virtual void f3() throw();
    virtual void bufFree(void* p, int32_t numBytes) throw();
};
struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
static inline hkMemoryAllocator& ContainerHeap() throw() {
    return *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
}

template <class T>
class hkArray {
public:
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
    ~hkArray() {
        for (int32_t i = size - 1; i >= 0; --i) {
            data[i].~T();
        }
        size = 0;
        if (capacityAndFlags >= 0) {
            ContainerHeap().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
    void clear() throw() {
        for (int32_t i = size - 1; i >= 0; --i) {
            data[i].~T();
        }
        size = 0;
    }
};

struct Entry24 {
    hkArray<uint16_t> items;
    uint32_t extra0;
    uint32_t extra1;
};

void hkArray_dtor_4(hkArray<Entry24>* array) throw()
{
    Entry24* base = array->data;
    for (int32_t i = array->size - 1; i >= 0; --i) {
        base[i].~Entry24();
    }
    array->size = 0;
    if (array->capacityAndFlags >= 0) {
        ContainerHeap().bufFree(array->data, (array->capacityAndFlags & 0x3fffffff) * sizeof(Entry24));
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14153b150

// @f4 0x14153b240
// hkInplaceArray<unsigned short,64,hkContainerHeapAllocator>::~hkInplaceArray<unsigned short,64,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_14153b250 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkInplaceArray_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14153b250

// @f4 0x14153b2a0
// hkInplaceArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext,32,hkContainerHeapAllocator>::~hkInplaceArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext   hkarray.h:389
namespace f4m_14153b2b0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkInplaceArray_dtor_2(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 0x30);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14153b2b0

// @f4 0x14153b300
// hkLocalArray<unsigned short>::~hkLocalArray<unsigned short>   hklocalarray.h:54
namespace f4m_14153b310 {
// hkLocalArray_dtor: releases a temporary buffer allocated from the Havok
// per-thread stack allocator, then releases the heap block of a two-byte
// element array.  src: reasoned name (Havok allocator idioms).

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkThreadMemory thread-local index

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkThreadMemory;

void hkLifoAllocator_slowBlockFree(hkThreadMemory* memory, void* p, int numBytes);

struct hkThreadMemory
{
    void* m_allocator;    // 0x00
    void* m_allocator2;   // 0x08
    int m_stackSize;      // 0x10
    char* m_stack;        // 0x18
    void* m_unknown;      // 0x20
    char* m_stackBase;    // 0x28

    void deallocate(void* p, int numBytes)
    {
        int aligned = (numBytes + 0xf) & ~0xf;
        if (numBytes <= m_stackSize
            && (char*)p + aligned == m_stack
            && m_stackBase != p)
        {
            m_stack = (char*)p;
        }
        else
        {
            hkLifoAllocator_slowBlockFree(this, p, aligned);
        }
    }
};

struct hkMemoryAllocator
{
    virtual void blockAlloc();             // 0x00
    virtual void blockFree();              // 0x08
    virtual void bufAlloc();               // 0x10
    virtual void bufFree();                // 0x18
    virtual void freeBlock(void* p, int numBytes);  // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::Allocator

struct hkArrayBase
{
    uint16_t* m_data;            // 0x00
    int m_size;                  // 0x08
    int m_capacityAndFlags;      // 0x0c

    void deallocate()
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        if (!(m_capacityAndFlags & 0x80000000))
        {
            allocator->freeBlock(m_data, (m_capacityAndFlags & 0x3fffffff) * 2);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    void clearAndDeallocate()
    {
        m_size = 0;
        deallocate();
    }
};

struct hkTempArray
{
    hkArrayBase m_array;      // 0x00
    void* m_temp;             // 0x10
    int m_tempCount;          // 0x18
};

void hkLocalArray_dtor(hkTempArray* self)
{
    void* temp = self->m_temp;

    if (temp == self->m_array.m_data)
    {
        self->m_array.m_size = 0;
    }

    int count = self->m_tempCount;
    int numBytes = (count * 2 + 0x7f) & ~0x7f;
    hkThreadMemory* memory = (hkThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    memory->deallocate(temp, numBytes);

    self->m_array.clearAndDeallocate();
}
}   // namespace f4m_14153b310

// @f4 0x14153b3c0
// hkcdDynamicTree::DefaultTree32Storage::~DefaultTree32Storage
namespace f4m_14153b3d0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_DefaultTree32Storage_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153b3d0

// @f4 0x14153b420
// hkcdDynamicTree::DynamicStorage16::~DynamicStorage16
namespace f4m_14153b430 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_DynamicStorage16_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153b430

// @f4 0x14153b480
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin::~SAHBin
namespace f4m_14153b490 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void Tree_SAHBin_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14153b490

// @f4 0x14153b4e0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask::~SAHTask
namespace f4m_14153b4f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void Tree_SAHTask_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14153b4f0

// @f4 0x14153b5b0
// hknpDynamicCompoundShapeTree::~hknpDynamicCompoundShapeTree
namespace f4m_14153b5c0 {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct Element_14153b5c0
{
    char data[0x20];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

void hknpDynamicCompoundShapeTree_dtor(hkArray<Element_14153b5c0>* array)
{
    array->clearAndDeallocate();
}
}   // namespace f4m_14153b5c0

// @f4 0x14153b610
// hknpDynamicCompoundShapeData::operator new   hknpcompoundshapeinternals.h:68
namespace f4m_14153b620 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpDynamicCompoundShapeData_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_14153b620

// @f4 0x14153b640
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin::operator delete   hkcddynamictree.h:425
namespace f4m_14153b650 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Tree_SAHBin_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace f4m_14153b650

// @f4 0x14153b680
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask::operator delete   hkcddynamictree.h:405
namespace f4m_14153b690 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Tree_SAHTask_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_14153b690

// @f4 0x14153b6c0
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ScaleAndTransformCollector::operator delete   hknpcompoundshapeinternals.h:368
namespace f4m_14153b6d0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCompoundShapeInternals_ScaleAndTransformCollector_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x50);
    }
}
}   // namespace f4m_14153b6d0

// @f4 0x14153b700
// hknpDynamicCompoundShapeData::operator delete   hknpcompoundshapeinternals.h:68
namespace f4m_14153b710 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpDynamicCompoundShapeData_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14153b710

// @f4 0x14153b780
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask::operator=
namespace f4m_14153b790 {
struct Allocator;struct Vtable {void* slots[3];void* (*Allocate)(Allocator*,int&);void (*Free)(Allocator*,void*,int);};struct Allocator{Vtable* vtable;void* Allocate(int& n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array{unsigned short* data;int count,capacity;unsigned short tag;unsigned short unk12;unsigned value;Array& Tree_SAHTask_op_assign(const Array&);};
Array& Array::Tree_SAHTask_op_assign(const Array& other){
 int cap=capacity&0x3fffffff;
 if(cap<other.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,cap*2);int bytes=other.count*2;data=(unsigned short*)hkContainerHeapAllocator_s_alloc.Allocate(bytes);capacity=bytes/2;}
 int n=other.count;count=n;
 unsigned short* destination=data;const unsigned short* source=other.data;
 for(int i=0;i<n;++i)destination[i]=source[i];
 tag=other.tag;value=other.value;return *this;
}
}   // namespace f4m_14153b790

// @f4 0x14153b990
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin::`scalar deleting destructor'
namespace f4m_14153b9a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct FUN_14153b9a0_Struct
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" FUN_14153b9a0_Struct* Tree_SAHBin_scalar_deleting_destructor(FUN_14153b9a0_Struct* self, uint32_t flags)
{
    uint32_t unk0c = self->unk0c;
    self->unk08 = 0;
    if ((int32_t)unk0c >= 0) {
        void* data = self->unk00;
        void** vtable = *(void***)&hkContainerHeapAllocator_s_alloc;
        uint32_t count = (unk0c & 0x3fffffff) * 2;
        typedef void (*FUN_VTBL_14153b9a0)(void*, void*, uint32_t);
        FUN_VTBL_14153b9a0 func = reinterpret_cast<FUN_VTBL_14153b9a0>(vtable[4]);
        func(&hkContainerHeapAllocator_s_alloc, data, count);
    }
    self->unk00 = nullptr;
    self->unk0c = 0x80000000U;
    if (flags & 1) {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* obj = *(void**)((uint8_t*)tls + 0x58);
        void** vtable = *(void***)obj;
        typedef void (*FUN_VTBL2_14153b9a0)(void*, void*, uint32_t);
        FUN_VTBL2_14153b9a0 func = reinterpret_cast<FUN_VTBL2_14153b9a0>(vtable[2]);
        func(obj, self, 0x40);
    }
    return self;
}
}   // namespace f4m_14153b9a0

// @f4 0x14153ba10
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask::`scalar deleting destructor'
namespace f4m_14153ba20 {
extern "C" void* imp_TlsGetValue;
extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct Cls_14153ba20 {
    void* data;
    uint32_t unk08;
    uint32_t flags;
};

extern "C" Cls_14153ba20* Tree_SAHTask_scalar_deleting_destructor(Cls_14153ba20* self, uint32_t flags)
{
    uint32_t r8d = self->flags;
    self->unk08 = 0;
    if (static_cast<int32_t>(r8d) >= 0) {
        void* data = self->data;
        void** vtbl = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        r8d &= 0x3FFFFFFF;
        r8d += r8d;
        reinterpret_cast<void(__fastcall*)(void*, void*, uint32_t)>(vtbl[4])(&hkContainerHeapAllocator_s_alloc, data, r8d);
    }
    self->data = nullptr;
    self->flags = 0x80000000;
    if (flags & 1) {
        void* tls = reinterpret_cast<void*(__stdcall*)(uint32_t)>(imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(__fastcall*)(void*, Cls_14153ba20*, uint32_t)>(vtbl[2])(obj, self, 0x18);
    }
    return self;
}
}   // namespace f4m_14153ba20

// @f4 0x14153ba90
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ScaleAndTransformCollector::`scalar deleting destructor'
namespace f4m_14153baa0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HknpCompoundShapeInternalsHknpDynamicCompoundShapeInternalsScaleAndTransformCollector; REASONED destroys the object and conditionally releases its storage.
void* DeleteHknpCompoundShapeInternalsHknpDynamicCompoundShapeInternalsScaleAndTransformCollector(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        const uint32_t size = 80;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14153baa0

// @f4 0x14153bad0
// hknpDynamicCompoundShapeData::`scalar deleting destructor'
namespace f4m_14153bae0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hknpDynamicCompoundShapeData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value & 0x3fffffff) * 0x20);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    int value6 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x38;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3* result2 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, value3);
        value6 = value3;
    }
    return apArg1;
}
}   // namespace f4m_14153bae0

// @f4 0x14153bbb0
// hkArrayBase<hkcdDynamicTree::Codec32>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14153bbc0 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_14153bbc0

// @f4 0x14153bc10
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14153bc20 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_2(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate_2(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*48);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_14153bc20

// @f4 0x14153bc60
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14153bc70 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x14153bc70
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    template<typename DynamicStorage16AGE>
    struct Tree : public DynamicStorage16AGE
    {
        typedef typename DynamicStorage16AGE::Index Index;

        // A bin of the surface-area-heuristic build.
        struct SAHBin
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            hkAabb                                   m_aabb;
            uint64_t                                 unk30;
            uint64_t                                 unk38;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_14153bc70

// @f4 0x14153bd30
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14153bd40 {
// Vtable of a memory allocator; the fifth entry releases a block. // src: PDB 1.10.155
struct AllocatorVTable
{
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

// An allocator object: its first member is the vtable pointer. // src: PDB 1.10.155
struct HeapAllocator
{
    AllocatorVTable* vtable;
};

// Container heap allocator singleton. // src: PDB 1.10.155
extern HeapAllocator hkContainerHeapAllocator_s_alloc;

// One work item: an array of pending nodes followed by bookkeeping. // src: PDB 1.10.155
struct SAHTask
{
    void* m_data;                // 0x0
    int m_size;                  // 0x8
    int m_capacityAndFlags;      // 0xc
    __int64 m_unused0;           // 0x10
};

// Header of the work-item array. // src: PDB 1.10.155
struct TaskArray
{
    SAHTask* m_data;             // 0x0
    int m_size;                  // 0x8
    int m_capacityAndFlags;      // 0xc
};

// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask>::_clearAndDeallocate // src: PDB 1.10.155
void hkArrayBase_clearAndDeallocate_3(TaskArray* array, HeapAllocator* alloc)
{
    SAHTask* tasks = array->m_data;
    int remaining = array->m_size - 1;
    __int64 index = remaining;
    if (remaining >= 0)
    {
        do
        {
            SAHTask* task = &tasks[index];
            int capacity = task->m_capacityAndFlags;
            task->m_size = 0;
            if (capacity >= 0)
                hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, task->m_data, 2 * (capacity & 0x3fffffff));
            task->m_data = nullptr;
            task->m_capacityAndFlags = 0x80000000;
            --index;
        } while (index >= 0);
    }

    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
        alloc->vtable->bufFree(alloc, array->m_data, 24u * (capacityAndFlags & 0x3fffffff));
    array->m_data = nullptr;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14153bd40

// @f4 0x14153be00
// hkArrayBase<hkcdDynamicTree::Codec32>::_expandBy   hkarray.inl:351
namespace f4m_14153be10 {
// src: reasoned name
struct Element20 {
    char unknown00[0x20];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData20 {
    Element20* data;
    int size;
    int capacity;

    Element20* hkArrayBase_expandBy(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element20* ArrayData20::hkArrayBase_expandBy(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed, sizeof(Element20));
    }
    size += count;
    return data + oldSize;
}
}   // namespace f4m_14153be10

// @f4 0x14153be70
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext>::_expandBy   hkarray.inl:351
namespace f4m_14153be80 {
// src: Havok (hkArrayBase<T>::_expandBy for a 48-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element14153be80
{
    char data[0x30];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase14153be80
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase14153be80<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

template class hkArrayBase14153be80<Element14153be80>;
}   // namespace f4m_14153be80

// @f4 0x14153bee0
// hkArrayBase<unsigned short>::_expandOne   hkarray.inl:361
namespace f4m_14153bef0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Adds one item at the end (growing the block when full) and returns it.  src: modding community (Buffout 4 PDB)
template <>
uint16_t& hkArrayBase<uint16_t>::_expandOne(hkMemoryAllocator& allocator)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::hkArrayUtil_reserveMore(allocator, this, sizeof(uint16_t));
    }
    return m_data[m_size++];
}
}   // namespace f4m_14153bef0

// @f4 0x14153bf30
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext>::_expandOne   hkarray.inl:361
namespace f4m_14153bf40 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_14153bf40

// @f4 0x14153bf80
// hkArrayBase<hkcdDynamicTree::Codec32>::_reserve   hkarray.inl:76
namespace f4m_14153bf90 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_14153bf90

// @f4 0x14153bfd0
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext>::_reserve   hkarray.inl:76
namespace f4m_14153bfe0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_2(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_14153bfe0

// @f4 0x14153c020
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin>::_reserve   hkarray.inl:76
namespace f4m_14153c030 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_3(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_14153c030

// @f4 0x14153c070
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask>::_reserve   hkarray.inl:76
namespace f4m_14153c080 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_4(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_14153c080

// @f4 0x14153c0c0
// hkArrayBase<hkcdDynamicTree::Codec32>::_reserveExactly   hkarray.inl:65
namespace f4m_14153c0d0 {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t hkArrayBase_reserveExactly(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg4)))) {
        hkArrayUtil_reserve(arg2, arg3, arg1, arg4, 0x20);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_14153c0d0

// @f4 0x14153c110
// hkArrayBase<unsigned short>::_setSize   hkarray.inl:319
namespace f4m_14153c120 {
struct ArrayAllocator;

struct WordArray
{
    uint16_t* entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
                   WordArray* array, int32_t capacity, int32_t elementSize);

void hkArrayBase_setSize(WordArray* array, ArrayAllocator* allocator, int32_t size, const uint16_t& fill)
{
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int32_t doubledCapacity = capacity * 2;
        int32_t newCapacity = size < doubledCapacity ? doubledCapacity : size;
        ReserveResult result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, sizeof(*array->entries));
    }

    int32_t count = size - array->size;
    uint16_t* appended = array->entries + array->size;
    for (int32_t index = 0; index < count; ++index)
        appended[index] = fill;
    array->size = size;
}
}   // namespace f4m_14153c120

// @f4 0x14153c3f0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::allocateNode   hkcddynamictreestorages.h:190
namespace f4m_14153c400 {
// A 32-byte slot; free slots link through their first word.
struct Slot_14153c400
{
    uint16_t next;
    uint8_t  unk02[0x1E];
};

struct Pool_14153c400
{
    uint16_t hkcdDynamicTree_DynamicStorage_allocateNode();
    void     hkcdDynamicTree_DynamicStorage_reserveNodes(uint32_t* added, uint32_t count); // grows the pool

    Slot_14153c400* slots;    // 0x00
    uint64_t        unk08;
    uint16_t        freeHead; // 0x10
};

// Takes a slot off the free list, growing the pool when it is empty; returns its index.
uint16_t Pool_14153c400::hkcdDynamicTree_DynamicStorage_allocateNode()
{
    if (freeHead == 0)
    {
        uint32_t added;
        hkcdDynamicTree_DynamicStorage_reserveNodes(&added, 1);
    }
    uint16_t index = freeHead;
    freeHead = slots[index].next;
    return index;
}
}   // namespace f4m_14153c400

// @f4 0x14153c4c0
// hknpShapeUtil::calcScalingParameters   hknpshapeutil.inl:120
namespace f4m_14153c4d0 {
// src: PC_PDB_2019 0x14153c4d0
// hknpShapeUtil::calcScalingParameters(const hknpConvexShape&, ...) (Havok hknpDynamicCompoundShape.cpp): forwards the
// shape's type and vertex array to the overload that takes them explicitly.

// src: PC_PDB_2019 (hkVector4f)
class hkVector4f
{
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (hkcdVertex)
class hkcdVertex : public hkVector4f
{
};

// src: PC_PDB_2019 (hkRelArray<T>: elements stored at a 16-bit offset from the array header)
template <class T>
class hkRelArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }

    uint16_t m_size;     // +00
    uint16_t m_offset;   // +02
};

// src: PC_PDB_2019 (hknpShapeType)
struct hknpShapeType
{
    enum Enum
    {
        CONVEX = 0
    };
};

// src: PC_PDB_2019 (hknpShape, reduced)
class hknpShape
{
public:
    enum ScaleMode
    {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1
    };

    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual hknpShapeType::Enum getType() const;   // slot 4
};

// src: PC_PDB_2019 (hknpConvexShape, reduced)
class hknpConvexShape : public hknpShape
{
public:
    char unused08[0x30 - 0x08];
    hkRelArray<hkcdVertex> m_vertices;   // +30
};

// src: PC_PDB_2019 (hknpShapeUtil)
class hknpShapeUtil
{
public:
    static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices,
                                      int numVertices, hknpShape::ScaleMode mode, hkVector4f* __restrict scaleInOut,
                                      float* __restrict radiusInOut, hkVector4f* __restrict offsetOut);
    static void calcScalingParameters(const hknpConvexShape& convexShape, hknpShape::ScaleMode mode,
                                      hkVector4f* scaleInOut, float* radiusInOut, hkVector4f* offsetOut);
};

void hknpShapeUtil::calcScalingParameters(const hknpConvexShape& convexShape, hknpShape::ScaleMode mode,
                                          hkVector4f* scaleInOut, float* radiusInOut, hkVector4f* offsetOut)
{
    calcScalingParameters(convexShape.getType(), convexShape.m_vertices.begin(), convexShape.m_vertices.getSize(), mode,
                          scaleInOut, radiusInOut, offsetOut);
}
}   // namespace f4m_14153c4d0

// @f4 0x14153c540
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::clear   hkcddynamictree.h:126
namespace f4m_14153c550 {
// Resets the object: empties its array of 32-byte elements, releasing the buffer when it owns one, and clears the
// trailing state fields.
// src: reasoned name unknown; kept as the placeholder.

// Allocator interface whose fifth virtual releases a block of a given byte size.
struct Allocator14153c550 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

// Array of 32-byte elements; the top bit of the capacity marks storage it does not own.
struct Object14153c550 {
    void* data;
    uint32_t size;
    uint32_t capacity;
    uint16_t unk10;
    uint8_t unk12[6];
    void* unk18;
    uint16_t unk20;

    void FreeBuffer()
    {
        if (!(capacity & 0x80000000))
            reinterpret_cast<Allocator14153c550*>(hkContainerHeapAllocator_s_alloc)->Deallocate(data, (capacity & 0x3fffffff) * 32);
        data = 0;
        capacity = 0x80000000;
    }

    void hkcdDynamicTree_Tree_clear();
};

void Object14153c550::hkcdDynamicTree_Tree_clear()
{
    size = 0;
    FreeBuffer();
    unk10 = 0;
    unk20 = 0;
    unk18 = 0;
}
}   // namespace f4m_14153c550

// @f4 0x14153c5c0
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin>::clear   hkarray.inl:90
namespace f4m_14153c5d0 {
class MemoryAllocator_14153c5d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_14153c5d0 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

struct Entry_14153c5d0 {
    ItemList_14153c5d0 items;       
    uint8_t unk10[0x30];
};

struct EntryArray_14153c5d0 {
    Entry_14153c5d0* data;  
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_14153c5d0* Allocator_14153c5d0()
{
    return reinterpret_cast<MemoryAllocator_14153c5d0*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clear(EntryArray_14153c5d0* array)
{
    Entry_14153c5d0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        Entry_14153c5d0& entry = items[index];
        uint32_t capacity = entry.items.capacity;
        entry.items.size = 0;
        if ((int)capacity >= 0)
            Allocator_14153c5d0()->unk20(entry.items.data, (capacity & 0x3fffffff) * 2);
        entry.items.data = 0;
        entry.items.capacity = 0x80000000;
    }
    array->size = 0;
}
}   // namespace f4m_14153c5d0

// @f4 0x14153c660
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask>::clear   hkarray.inl:90
namespace f4m_14153c670 {
// The container heap allocator used by hkArray.
class hkContainerAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void bufFree(void* p, int numBytes);
};

extern hkContainerAllocator hkContainerHeapAllocator_s_alloc;

static inline hkContainerAllocator& ContainerAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct ShortArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint64_t unk10;

    void Clear() {
        size = 0;
        if (capacityAndFlags >= 0)
            ContainerAllocator().bufFree(data, (capacityAndFlags & 0x3fffffff) * 2);
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct ShortArrayList {
    ShortArray* data;
    int size;
    int capacityAndFlags;
};

void hkArrayBase_clear_2(ShortArrayList* self)
{
    ShortArray* items = self->data;
    for (int i = self->size - 1; i >= 0; --i) {
        items[i].Clear();
    }
    self->size = 0;
}
}   // namespace f4m_14153c670

// @f4 0x14153c6f0
// hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14153c700 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153c700

// @f4 0x14153c750
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14153c760 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_2(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14153c760

// @f4 0x14153c7b0
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14153c7c0 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_14153c7c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_14153c7c0 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

// One 64-byte entry holding such a list.
struct Entry_14153c7c0 {
    ItemList_14153c7c0 items;       // 0x00
    uint8_t unk10[0x30];
};

struct EntryArray_14153c7c0 {
    Entry_14153c7c0* data;  // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_14153c7c0* Allocator_14153c7c0()
{
    return reinterpret_cast<MemoryAllocator_14153c7c0*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate_3(EntryArray_14153c7c0* array)
{
    Entry_14153c7c0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        Entry_14153c7c0& entry = items[index];
        uint32_t capacity = entry.items.capacity;
        entry.items.size = 0;
        if ((int)capacity >= 0)
            Allocator_14153c7c0()->Free(entry.items.data, (capacity & 0x3fffffff) * 2);
        entry.items.data = 0;
        entry.items.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_14153c7c0()->Free(array->data, (capacity & 0x3fffffff) * 64);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_14153c7c0

// @f4 0x14153c870
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14153c880 {
// src: PC_PDB_2019 0x14153c880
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

class ArrShort_14153c880
{
public:
	short* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrShort_14153c880()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(short));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_14153c880
{
	ArrShort_14153c880 m_items;
	char m_pad[8];
};

template <typename T, typename A>
class hkArray_14153c880
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14153c880
template <typename T, typename A>
void hkArray_14153c880<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray_14153c880<Elem_14153c880, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_14153c880

// @f4 0x14153c930
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::collectLeaves   hkcddynamictree.inl:1455
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14153c940 {
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::collectLeaves: append the indices of all leaves under
// a node, found by a stackless left-to-right walk.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 32-byte node with 16-bit links: an AABB whose minimum's w holds the parent and
    // whose maximum's w holds the two children (a leaf has no first child and keeps its data in the second).
    struct Node16
    {
        hkReal m_min[3];
        hkUint16 m_parent;
        hkUint16 m_pad;
        hkReal m_max[3];
        hkUint16 m_children[2];
    };

    struct DynamicStorage16
    {
        typedef hkUint16 Index;
        typedef Node16 Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (node)
            {
                if (isInternal(node))
                {
                    return getChild(node, 0);
                }
                Index prev = node;
                Index parent = this->getNode(node).m_parent;
                while (parent != root && getChild(parent, 1) == prev)
                {
                    prev = parent;
                    parent = this->getNode(parent).m_parent;
                }
                Index next = parent ? getChild(parent, 1) : prev;
                if (parent == root && next == prev)
                {
                    return 0;
                }
                return next;
            }
            return 0;
        }

        void collectLeaves(Index node, hkArray<Index>& indices) const;
    };
};

// src: PC_PDB_2019 0x14153c940
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::collectLeaves(Index node, hkArray<Index>& indices) const
{
    if (node)
    {
        if (isInternal(node))
        {
            const Index parent = node;
            node = getChild(parent, 0);
            while (node)
            {
                if (!isInternal(node))
                {
                    indices.pushBack(node);
                }
                const Index next = nextLeftNode(parent, node);
                node = next;
            }
        }
        else
        {
            indices.pushBack(node);
        }
    }
}
}   // namespace f4m_14153c940
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14153caa0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::compactIndices   hkcddynamictree.inl:820
namespace f4m_14153cab0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned short m10;
    uint8_t pad12[0xe];
    unsigned short m20;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned int mc;
    unsigned short m10;
    uint8_t pad12[0x6];
    void* m18;
    unsigned short m20;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" void hkcdDynamicTree_Tree_copyTo(Object*, void*);
extern "C" void hkArray_swap(void*, Object*);

void hkcdDynamicTree_Tree_compactIndices(Object* apArg1)
{
    StackObj20 copy;
    if (apArg1->m20 != 0)
    {
        copy.m8 = 0;
        copy.m0 = 0;
        copy.m10 = 0;
        copy.m20 = 0;
        copy.m18 = 0;
        copy.mc = 0x80000000;
        hkcdDynamicTree_Tree_copyTo(apArg1, &copy);
        hkArray_swap(&copy, apArg1);
        unsigned short oldRoot = (&apArg1->m10)[0];
        unsigned short newRoot = copy.m10;
        unsigned int count = copy.mc;
        copy.m10 = oldRoot;
        apArg1->m10 = newRoot;
        copy.m8 = 0;
        apArg1->m20 = 1;
        if ((int)count >= 0)
        {
            ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(copy.m0, (count & 0x3fffffff) * 0x20);
        }
    }
}
}   // namespace f4m_14153cab0

// @f4 0x14153cbd0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::exchange   hkcddynamictreestorages.h:146
namespace f4m_14153cbe0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned short u10;
};

struct Arg1
{
	char pad00[0x10];
	unsigned short u10;
};

void hkArray_swap();

void hkcdDynamicTree_DynamicStorage_exchange(Object* apThis, Arg1* apArg1)
{
	hkArray_swap();
	unsigned short v0 = apArg1->u10;
	unsigned short v1 = apThis->u10;
	apThis->u10 = (unsigned short)v0;
	apArg1->u10 = (unsigned short)v1;
}
}   // namespace f4m_14153cbe0

// @f4 0x14153cc10
// hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_14153cc20 {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 32-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element14153cc20
{
    char data[0x20];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase14153cc20
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase14153cc20<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray14153cc20 : public hkArrayBase14153cc20<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(hkContainerHeapAllocator_s_alloc, n); }
};

template class hkArray14153cc20<Element14153cc20>;
}   // namespace f4m_14153cc20

// @f4 0x14153cc80
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_14153cc90 {
struct Elem {
    unsigned char bytes[0x30];
};

struct Array {
    Elem* data;
    int32_t size;
    uint32_t capacity;
};

struct AllocCtx {
    void* vtable;
};

extern AllocCtx hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserve(int* out, AllocCtx* alloc, Array* arr, int newCapacity, int itemSize);

Elem* hkArray_expandBy(Array* self, int count)
{
    int32_t oldSize = self->size;
    int32_t cap = (int32_t)(self->capacity & 0x3fffffff);
    int32_t newSize = oldSize + count;
    if (cap < newSize) {
        int32_t doubleCap = cap + cap;
        int32_t newCap = newSize;
        if (newCap < doubleCap) {
            newCap = doubleCap;
        }
        int grown;
        hkArrayUtil_reserve(&grown, &hkContainerHeapAllocator_s_alloc, self, newCap, 0x30);
    }
    self->size += count;
    return self->data + oldSize;
}
}   // namespace f4m_14153cc90

// @f4 0x14153cd60
// hkArray<unsigned short,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14153cd70 {
struct Entry
{
    uint16_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkArray_expandOne(Array* array)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_14153cd70

// @f4 0x14153cdb0
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14153cdc0 {
extern "C" {
    extern void hkArrayUtil_reserveMore(void* allocator, void* array, unsigned int itemSize);
    extern unsigned char hkContainerHeapAllocator_s_alloc;
}

// Fixed-size slot appended to the table.  src: reasoned name (opaque record).
struct SlotRecord {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
    uint64_t value3;
    uint64_t value4;
    uint64_t value5;
};

// src: reasoned name — growable slot table, append returning the new slot.
class SlotTable {
public:
    SlotRecord* append();

private:
    SlotRecord* slots;  // +0x00
    int count;          // +0x08
    uint32_t capacity;  // +0x0c
};

SlotRecord* SlotTable::append() {
    if (count == (capacity & 0x3fffffffu)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(SlotRecord));
    }
    SlotRecord* slot = slots + count;
    ++count;
    return slot;
}
}   // namespace f4m_14153cdc0

// @f4 0x14153d000
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ScaleAndTransformCollector::getHits   hknpcompoundshapeinternals.h:407
namespace f4m_14153d010 {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits: calls virtual function 6 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_14153d010 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_14153d010 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_14153d010* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits();
};

void Object_14153d010::hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits()
{
    inner->Unk06();
}
}   // namespace f4m_14153d010

// @f4 0x14153d010
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::getIndex   hkcddynamictree.h:267
namespace f4m_14153d020 {
struct Unk14153D020 {
    int unk00;
};

unsigned short hkcdDynamicTree_Tree_getIndex(Unk14153D020* table, __int64 key)
{
    __int64 d = (int)key - table->unk00;
    return (unsigned short)(d >> 5);
}
}   // namespace f4m_14153d020

// @f4 0x14153d020
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::Accessor<0>::getInstance   hknpcompoundshapeinternals.h:500
namespace f4m_14153d030 {
// src: reasoned; a 128-byte entry
struct Entry_14153d030 {
    char data[0x80];
};

// src: reasoned layout: the entry array pointer at +0x60
struct Table_14153d030 {
    char unk00[0x60];
    Entry_14153d030* entries;  // 60
};

struct Handle_14153d030 {
    Table_14153d030* table;  // 00
};

// src: reasoned; address of entry i (a 16-bit index) of the held table. Name unknown.
Entry_14153d030* hknpCompoundShapeInternals_Accessor_getInstance(const Handle_14153d030* handle, short i)
{
    return &handle->table->entries[i];
}
}   // namespace f4m_14153d030

// @f4 0x14153d030
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::Accessor<0>::getInstanceMask   hknpcompoundshapeinternals.h:529
namespace f4m_14153d040 {
int hknpCompoundShapeInternals_Accessor_getInstanceMask() { return 0; }
}   // namespace f4m_14153d040

// @f4 0x14153d040
// hknpCompoundShapeInternalsKeyMask::getInstanceMask   hknpcompoundshapeinternals.h:264
namespace f4m_14153d050 {
// src: reasoned layout: a pointer array at +0x10
struct List_14153d050 {
    void* unk00;    // 00
    void* unk08;    // 08
    void** items;   // 10
};

// src: reasoned; item i. Name unknown.
void* hknpCompoundShapeInternalsKeyMask_getInstanceMask(const List_14153d050* list, int i)
{
    return list->items[i];
}
}   // namespace f4m_14153d050

// @f4 0x14153d050
// hknpShapeInstance::getLeafIndex   hknpshapeinstance.inl:79
namespace f4m_14153d060 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt3CByC0FFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[15]) & 0xc0ffffff;
}
}   // namespace f4m_14153d060

// @f4 0x14153d060
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::getNode   hkcddynamictree.h:264
namespace f4m_14153d070 {
// One 0x20-byte slot of the table below (its contents are not known here).
struct TableSlot_14153d070
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
};

// A table whose slots start at the pointer at +0x0, indexed by a 16-bit slot number.
struct SlotTable_14153d070
{
	TableSlot_14153d070* m_slots;  // 00

	TableSlot_14153d070* hkcdDynamicTree_Tree_getNode(unsigned short a_index);
	const TableSlot_14153d070* hkcdDynamicTree_Tree_getNode_2(unsigned short a_index) const;
};

// Address of slot a_index.
TableSlot_14153d070* SlotTable_14153d070::hkcdDynamicTree_Tree_getNode(unsigned short a_index)
{
	return &m_slots[a_index];
}
}   // namespace f4m_14153d070

// @f4 0x14153d070
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::getNode   hkcddynamictree.inl:1570
namespace f4m_14153d080 {
// One 0x20-byte slot of the table below (its contents are not known here).
struct TableSlot_14153d070
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
};

// A table whose slots start at the pointer at +0x0, indexed by a 16-bit slot number.
struct SlotTable_14153d070
{
	TableSlot_14153d070* m_slots;  // 00

	TableSlot_14153d070* hkcdDynamicTree_Tree_getNode(unsigned short a_index);
	const TableSlot_14153d070* hkcdDynamicTree_Tree_getNode_2(unsigned short a_index) const;
};


// Address of slot a_index (read-only).
const TableSlot_14153d070* SlotTable_14153d070::hkcdDynamicTree_Tree_getNode_2(unsigned short a_index) const
{
	return &m_slots[a_index];
}
}   // namespace f4m_14153d080

// @f4 0x14153d080
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::getNodeCapacity   hkcddynamictreestorages.h:145
namespace f4m_14153d090 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkcdDynamicTree_DynamicStorage_getNodeCapacity(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d090

// @f4 0x14153d090
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::getNodeCapacity   hkcddynamictree.h:279
namespace f4m_14153d0a0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkcdDynamicTree_Tree_getNodeCapacity(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d0a0

// @f4 0x14153d0a0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::getNodesBuffer   hkcddynamictreestorages.h:144
namespace f4m_14153d0b0 {
__int64 hkcdDynamicTree_DynamicStorage_getNodesBuffer(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14153d0b0

// @f4 0x14153d0b0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::getNodesBuffer   hkcddynamictreestorages.h:143
namespace f4m_14153d0c0 {
__int64 hkcdDynamicTree_DynamicStorage_getNodesBuffer_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14153d0c0

// @f4 0x14153d0c0
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ScaleAndTransformCollector::getNumHits   hknpcompoundshapeinternals.h:402
namespace f4m_14153d0d0 {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits: calls virtual function 5 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_14153d0d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object_14153d0d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_14153d0d0* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits();
};

void Object_14153d0d0::hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits()
{
    inner->Unk05();
}
}   // namespace f4m_14153d0d0

// @f4 0x14153d0d0
// hkcdDynamicTree::Codec32::getParent   hkcddynamictreecodecs.h:129
namespace f4m_14153d0e0 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

unsigned int hkcdDynamicTree_Codec32_getParent(UnkObject* self) {
    return self->unk0C;
}
}   // namespace f4m_14153d0e0

// @f4 0x14153d0e0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::getRoot   hkcddynamictree.h:331
namespace f4m_14153d0f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

unsigned int hkcdDynamicTree_Tree_getRoot(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_14153d0f0

// @f4 0x14153d0f0
// hkcdTreeQueriesStacks::Dynamic<64,unsigned short>::getSize   hkcdtreequeriesstacks.inl:67
namespace f4m_14153d100 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkcdTreeQueriesStacks_Dynamic_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d100

// @f4 0x14153d100
// hkArrayBase<hkcdDynamicTree::Codec32>::getSize   hkarray.inl:41
namespace f4m_14153d110 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d110

// @f4 0x14153d110
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext>::getSize   hkarray.inl:41
namespace f4m_14153d120 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_2(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d120

// @f4 0x14153d120
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask>::getSize   hkarray.inl:41
namespace f4m_14153d130 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_3(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d130

// @f4 0x14153d130
// hknpDynamicCompoundShapeInternals::getTree   hknpdynamiccompoundshape.cpp:44
namespace f4m_14153d140 {
// hknpDynamicCompoundShapeInternals_getTree: returns the address of the part at +0x10 of the object held at +0xC0.
// src: reasoned (name unknown)
struct Part_14153d140 {
    uint64_t unk00;  // 00
};

struct Inner_14153d140 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Part_14153d140 part;  // 10
};

struct Object_14153d140 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Inner_14153d140* inner;  // C0

    Part_14153d140* hknpDynamicCompoundShapeInternals_getTree();
};

Part_14153d140* Object_14153d140::hknpDynamicCompoundShapeInternals_getTree()
{
    return &inner->part;
}
}   // namespace f4m_14153d140

// @f4 0x14153d140
// hknpDynamicCompoundShapeInternals::getTree   hknpdynamiccompoundshape.cpp:51
namespace f4m_14153d150 {
// hknpDynamicCompoundShapeInternals_getTree_2: returns the address of the part at +0x10 of the object held at +0xC0.
// src: reasoned (name unknown)
struct Part_14153d150 {
    uint64_t unk00;  // 00
};

struct Inner_14153d150 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Part_14153d150 part;  // 10
};

struct Object_14153d150 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Inner_14153d150* inner;  // C0

    Part_14153d150* hknpDynamicCompoundShapeInternals_getTree_2();
};

Part_14153d150* Object_14153d150::hknpDynamicCompoundShapeInternals_getTree_2()
{
    return &inner->part;
}
}   // namespace f4m_14153d150

// @f4 0x14153d150
// hkIntVector::getU32   hksseintvector.inl:210
namespace f4m_14153d160 {
// src: REASONED reads a 32-bit element at a signed index.
uint32_t ReadSignedIndexDword(const uint32_t* values, int32_t index) {
    return values[index];
}
}   // namespace f4m_14153d160

// @f4 0x14153d160
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ScaleAndTransformCollector::hasHit   hknpcompoundshapeinternals.h:397
namespace f4m_14153d170 {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit: calls virtual function 4 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_14153d170 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object_14153d170 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_14153d170* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit();
};

void Object_14153d170::hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit()
{
    inner->Unk04();
}
}   // namespace f4m_14153d170

// @f4 0x14153d170
// hkcdDynamicTree::Codec32::include   hkcddynamictreecodecs.h:133
namespace f4m_14153d180 {
struct hkVector4f {
    __m128 m_quad;

    void setMin(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }

    void setMax(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }

    void setXYZ_0(const hkVector4f& v) {
        m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(v.m_quad), 4), 4));
    }

    void setXYZ(const hkVector4f& v) {
        __m128 hi = _mm_unpackhi_ps(v.m_quad, m_quad);
        m_quad = _mm_shuffle_ps(v.m_quad, hi, _MM_SHUFFLE(3, 0, 1, 0));
    }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree {

struct Codec32 {
    hkAabb m_aabb;

    void setAabb(const hkAabb& aabb) {
        m_aabb.m_min.setXYZ(aabb.m_min);
        m_aabb.m_max.setXYZ(aabb.m_max);
    }

    void include(const hkAabb& x);
};

// src: PC_PDB_2019 0x14153d180
void Codec32::include(const hkAabb& x) {
    hkAabb aabb;
    aabb.m_min.setMin(x.m_min, m_aabb.m_min);
    hkVector4f maxClean;
    maxClean.setXYZ_0(m_aabb.m_max);
    aabb.m_max.setMax(x.m_max, maxClean);
    setAabb(aabb);
}

} // namespace hkcdDynamicTree
}   // namespace f4m_14153d180

// @f4 0x14153d1b0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask::init   hkcddynamictree.h:409
namespace f4m_14153d1c0 {
struct Record_14153d1c0
{
    unsigned __int64 field00, field08;
    unsigned short first;
    unsigned short field12;
    unsigned int second;
};

// src: reasoned - assigns the record's 16-bit and 32-bit values.
void SetRecordValuePair(Record_14153d1c0* record, unsigned short first, unsigned int second)
{
    record->first = first;
    record->second = second;
}
}   // namespace f4m_14153d1c0

// @f4 0x14153d1c0
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ScaleAndTransformCollector::init   hknpcompoundshapeinternals.h:378
namespace f4m_14153d1d0 {
uint32_t hknpCompoundShapeInternals_ScaleAndTransformCollector_init(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg3));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value1);
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg4));
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg5;
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = arg2;
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x30), value3);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg5 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value7;
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg5 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value9);
    return value7;
}
}   // namespace f4m_14153d1d0

// @f4 0x14153d1f0
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0,hkArray<unsigned int,hkContainerHeapAllocator> >::initialize   hknpcompoundshapeinternals.h:560
namespace f4m_14153d200 {
void hknpCompoundShapeInternals_AabbOverlaps_initialize(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,

                  uint64_t argument5,int64_t argument6,uint64_t argument7,uint64_t argument8)



{

  uint64_t value1;

  

  value1 = *(uint64_t *)(argument6 + 0x28);

  *argument1 = argument5;

  argument1[0xb] = argument7;

  argument1[1] = value1;

  argument1[8] = argument2;

  argument1[9] = argument3;

  argument1[10] = argument4;

  argument1[0xc] = argument6;

  argument1[0xd] = *(uint64_t *)(argument2 + 8);

  argument1[2] = argument8;

  return;

}
}   // namespace f4m_14153d200

// @f4 0x14153d230
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0,hknpCollisionQueryCollector>::initialize   hknpcompoundshapeinternals.h:560
namespace f4m_14153d240 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void hknpCompoundShapeInternals_AabbOverlaps_initialize_2(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::hknpCompoundShapeInternals_AabbOverlaps_initialize_2(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace f4m_14153d240

// @f4 0x14153d270
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::Accessor<0>::initialize   hknpcompoundshapeinternals.h:506
namespace f4m_14153d280 {
struct Object_14153d280
{
    void hknpCompoundShapeInternals_Accessor_initialize(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object_14153d280::hknpCompoundShapeInternals_Accessor_initialize(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace f4m_14153d280

// @f4 0x14153d280
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ClosestPointsToConvexQuery<0>::initialize   hknpcompoundshapeinternals.h:979
namespace f4m_14153d290 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;

    __forceinline void operator=(const hkTransformf& other)
    {
        m_rotation.m_col0.m_quad = other.m_rotation.m_col0.m_quad;
        m_rotation.m_col1.m_quad = other.m_rotation.m_col1.m_quad;
        m_rotation.m_col2.m_quad = other.m_rotation.m_col2.m_quad;
        m_translation.m_quad = other.m_translation.m_quad;
    }
};

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
};

class hknpBody;
class hknpShape;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpClosestPointsQuery;
struct hknpQueryFilterData;
class hknpCollisionQueryCollector;
class hknpDynamicCompoundShape;

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpDynamicCompoundShapeInternals;

template <class INTERNALS>
struct hknpCompoundShapeInternals {
    template <int FILTER>
    struct Accessor {
        const hknpDynamicCompoundShape* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const hknpDynamicCompoundShape& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER>
    struct ClosestPointsToConvexQuery : public Accessor<FILTER> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const hknpDynamicCompoundShape& targetShape,
            const hknpQueryFilterData& targetShapeFilterData,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget,
            bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector);
    };
};

// src: PC_PDB_2019 0x14153d290
template <>
template <>
void hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ClosestPointsToConvexQuery<0>::initialize(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpDynamicCompoundShape& targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    Accessor<0>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
    m_queryContext = queryContext;
    m_query = &query;
    m_queryShapeInfo = &queryShapeInfo;
    m_targetShapeInfo = &targetShapeInfo;
    m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    m_targetShapeFilterData = &targetShapeFilterData;
    m_queryToTarget = queryToTarget;
    m_queryAndTargetSwapped = queryAndTargetSwapped;
    m_collector = collector;
}
}   // namespace f4m_14153d290

// @f4 0x14153d300
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0>::initialize   hknpcompoundshapeinternals.h:671
namespace f4m_14153d310 {
void hknpCompoundShapeInternals_RayCast_initialize(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,

                  int64_t argument5,uint64_t argument6,uint64_t argument7)



{

  uint64_t value1;

  

  value1 = *(uint64_t *)(argument5 + 0x28);

  *argument1 = argument4;

  argument1[3] = argument3;

  argument1[1] = value1;

  argument1[2] = argument2;

  argument1[6] = argument6;

  argument1[5] = argument5;

  argument1[7] = argument7;

  argument1[4] = *(uint64_t *)(argument2 + 8);

  return;

}
}   // namespace f4m_14153d310

// @f4 0x14153d340
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ShapeCast<0>::initialize   hknpcompoundshapeinternals.h:823
namespace f4m_14153d350 {
struct Source
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Other
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
};

struct Destination
{
    uint64_t unknown000;
    uint64_t unknown008;
    const Source* unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    const Other* unknown030;
    uint64_t unknown038;
    uint8_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
};

void hknpCompoundShapeInternals_ShapeCast_initialize(Destination* object, const Source* source, uint64_t firstValue, uint64_t secondValue, uint64_t thirdValue, uint64_t fourthValue, const Other* other, uint8_t fifthValue, uint64_t sixthValue, uint64_t seventhValue)
{
    const Other* otherObject = other;
    uint64_t third = thirdValue;
    uint64_t otherField = otherObject->unknown028;
    object->unknown000 = third;
    object->unknown028 = fourthValue;
    object->unknown008 = otherField;
    object->unknown010 = source;
    object->unknown018 = firstValue;
    object->unknown020 = secondValue;
    uint64_t sourceField = source->unknown008;
    object->unknown038 = sourceField;
    uint8_t fifth = fifthValue;
    object->unknown030 = otherObject;
    object->unknown040 = fifth;
    object->unknown048 = sixthValue;
    object->unknown050 = seventhValue;
}
}   // namespace f4m_14153d350

// @f4 0x14153d3a0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::initializeRootContext   hkcddynamictree.inl:1641
namespace f4m_14153d3b0 {
struct __declspec(align(16)) Entry_14153d3b0
{
    __m128 first;       // 0x00
    __m128 second;      // 0x10
};

struct Cursor_14153d3b0
{
    __m128 first;               // 0x00
    __m128 second;              // 0x10
    Entry_14153d3b0* entry;     // 0x20
    uint16_t index;             // 0x28
};

struct Array_14153d3b0
{
    Entry_14153d3b0* entries;   // 0x00
    char pad[0x18];
    uint16_t current;           // 0x20

    void hkcdDynamicTree_Tree_initializeRootContext(Cursor_14153d3b0* out) const;
};

void Array_14153d3b0::hkcdDynamicTree_Tree_initializeRootContext(Cursor_14153d3b0* out) const
{
    out->index = current;
    Entry_14153d3b0* entry = out->entry = &entries[current];
    out->second = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(entry->second), 4), 4));
    out->first = entry->first;
}
}   // namespace f4m_14153d3b0

// @f4 0x14153d3e0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::internalIndex   hkcddynamictree.inl:1629
namespace f4m_14153d3f0 {
struct Entry_14153d3f0
{
    char pad[0x1e];
    uint16_t value;     // 0x1e
};

struct Table_14153d3f0
{
    Entry_14153d3f0* entries;   // 0x00

    int hkcdDynamicTree_Tree_internalIndex(uint16_t index, uint16_t expected);
};

int Table_14153d3f0::hkcdDynamicTree_Tree_internalIndex(uint16_t index, uint16_t expected)
{
    return entries[index].value == expected;
}
}   // namespace f4m_14153d3f0

// @f4 0x14153d400
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::internalInsert   hkcddynamictree.inl:1067
namespace f4m_14153d410 {
namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.m_min.setMin(a.m_min, b.m_min); m_aabb.m_max.setMax(a.m_max, b.m_max); }
		__forceinline hkBool32 isInternal() const { return hkBool32(m_children[0]); }
		__forceinline T getParent() const { return m_parent; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<hkUint32>
	{
	};

	struct CodecRawUlong : public CodecRaw<hkUlong>
	{
	};


	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_max.setXYZ_0(m_aabb.m_max); aabb.m_min = m_aabb.m_min; }
		__forceinline void include(const hkAabb& aabb)
		{
			hkVector4 mi; mi.setMin(aabb.m_min, m_aabb.m_min);
			hkVector4 ma; ma.setXYZ_0(m_aabb.m_max);
			ma.setMax(aabb.m_max, ma);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkVector4 mi; mi.setMin(a.m_min, b.m_min);
			hkVector4 ma; ma.setMax(a.m_max, b.m_max);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline hkBool32 isInternal() const { return getChild(0); }
		__forceinline Index getParent() const { return Index(m_aabb.m_min.getInt16W()); }
		__forceinline Index getChild(int i) const { return reinterpret_cast<const Index*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setParent(const Index& i) { m_aabb.m_min.setInt24W(i); }
		__forceinline void setChild(int i, const Index& c) { reinterpret_cast<Index*>(&m_aabb.m_max)[6 + i] = c; }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(MetricData& metricData, const hkAabb& aabb) const
		{
			aabb.getCenter2(metricData.m_center);
			aabb.getExtents(metricData.m_extent);
		}

		template <typename NODE>
		inline int metricSelect(const MetricData& metricData, const NODE* __restrict x, const NODE* __restrict y) const
		{
			hkAabb ax; x->getAabb(ax);
			hkAabb ay; y->getAabb(ay);
			hkVector4 cx; ax.getCenter2(cx); cx.sub(metricData.m_center);
			hkVector4 cy; ay.getCenter2(cy); cy.sub(metricData.m_center);
			hkVector4 ex; ax.getExtents(ex); ex.add(metricData.m_extent);
			hkVector4 ey; ay.getExtents(ey); ey.add(metricData.m_extent);
			return (cx.lengthSquared<3>() * ex.horizontalAdd<3>()).isGreater(cy.lengthSquared<3>() * ey.horizontalAdd<3>()) ? 1 : 0;
		}
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(const Index& i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node* n) const { return Index(n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const Index newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const Index*>(&m_nodes[m_firstFree]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

		__forceinline void replaceChild(Index parent, Index child, Index newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).getChild(1) == child, newChild);
		}
	protected:
		void internalInsert(Index leafIndex, Index insertionPoint);
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb)
		{
			if (insertionPoint)
			{
				Node* newParent = &this->getNode(this->allocateNode());
				Node* sibling = &this->getNode(insertionPoint);
				if (sibling->isInternal())
				{
					AnisotropicMetric::MetricData metric; this->metricInitialize(metric, leafAabb);
					do
					{
						Node* children[2] = { &this->getNode(sibling->getChild(0)), &this->getNode(sibling->getChild(1)) };
						sibling->include(leafAabb);
						sibling = children[this->metricSelect(metric, children[0], children[1])];
					} while (sibling->isInternal());
				}
				const Index newParentIndex = this->getIndex(newParent);
				if (sibling->getParent())
				{
					replaceChild(sibling->getParent(), this->getIndex(sibling), newParentIndex);
				}
				else
				{
					m_root = newParentIndex;
				}
				newParent->setParent(sibling->getParent());
				newParent->setChild(0, this->getIndex(sibling));
				newParent->setChild(1, leafIndex);
				sibling->setParent(newParentIndex);
				this->getNode(leafIndex).setParent(newParentIndex);
				hkAabb aabb; sibling->getAabb(aabb);
				newParent->merge(aabb, leafAabb);
			}
			else
			{
				m_root = leafIndex;
				this->getNode(leafIndex).setParent(0);
			}
		}

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x14153d410
	template <>
	void Tree<DynamicStorage16>::internalInsert(Index leafIndex, Index insertionPoint)
	{
		hkAabb leafAabb; this->getNode(leafIndex).getAabb(leafAabb);
		internalInsert(leafIndex, insertionPoint, leafAabb);
	}
}
}   // namespace f4m_14153d410

// @f4 0x14153d6f0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::internalInsert   hkcddynamictree.inl:1075
namespace f4m_14153d700 {
namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.m_min.setMin(a.m_min, b.m_min); m_aabb.m_max.setMax(a.m_max, b.m_max); }
		__forceinline hkBool32 isInternal() const { return hkBool32(m_children[0]); }
		__forceinline T getParent() const { return m_parent; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<hkUint32>
	{
	};

	struct CodecRawUlong : public CodecRaw<hkUlong>
	{
	};


	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_max.setXYZ_0(m_aabb.m_max); aabb.m_min = m_aabb.m_min; }
		__forceinline void include(const hkAabb& aabb)
		{
			hkVector4 mi; mi.setMin(aabb.m_min, m_aabb.m_min);
			hkVector4 ma; ma.setXYZ_0(m_aabb.m_max);
			ma.setMax(aabb.m_max, ma);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkVector4 mi; mi.setMin(a.m_min, b.m_min);
			hkVector4 ma; ma.setMax(a.m_max, b.m_max);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline hkBool32 isInternal() const { return getChild(0); }
		__forceinline Index getParent() const { return Index(m_aabb.m_min.getInt16W()); }
		__forceinline Index getChild(int i) const { return reinterpret_cast<const Index*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setParent(const Index& i) { m_aabb.m_min.setInt24W(i); }
		__forceinline void setChild(int i, const Index& c) { reinterpret_cast<Index*>(&m_aabb.m_max)[6 + i] = c; }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(MetricData& metricData, const hkAabb& aabb) const
		{
			aabb.getCenter2(metricData.m_center);
			aabb.getExtents(metricData.m_extent);
		}

		template <typename NODE>
		inline int metricSelect(const MetricData& metricData, const NODE* __restrict x, const NODE* __restrict y) const
		{
			hkAabb ax; x->getAabb(ax);
			hkAabb ay; y->getAabb(ay);
			hkVector4 cx; ax.getCenter2(cx); cx.sub(metricData.m_center);
			hkVector4 cy; ay.getCenter2(cy); cy.sub(metricData.m_center);
			hkVector4 ex; ax.getExtents(ex); ex.add(metricData.m_extent);
			hkVector4 ey; ay.getExtents(ey); ey.add(metricData.m_extent);
			return (cx.lengthSquared<3>() * ex.horizontalAdd<3>()).isGreater(cy.lengthSquared<3>() * ey.horizontalAdd<3>()) ? 1 : 0;
		}
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(Index i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node* n) const { return Index(n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const Index newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const Index*>(&m_nodes[m_firstFree]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

		__forceinline void replaceChild(Index parent, Index child, Index newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).getChild(1) == child, newChild);
		}
	protected:
		void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb);

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x14153d700
	template <>
	void Tree<DynamicStorage16>::internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb)
	{
		if (insertionPoint)
		{
			Node* newParent = &this->getNode(this->allocateNode());
			Node* sibling = &this->getNode(insertionPoint);
			if (sibling->isInternal())
			{
				AnisotropicMetric::MetricData metric; this->metricInitialize(metric, leafAabb);
				do
				{
					Node* children[2] = { &this->getNode(sibling->getChild(0)), &this->getNode(sibling->getChild(1)) };
					sibling->include(leafAabb);
					sibling = children[this->metricSelect(metric, children[0], children[1])];
				} while (sibling->isInternal());
			}
			const Index newParentIndex = this->getIndex(newParent);
			if (sibling->getParent())
			{
				replaceChild(sibling->getParent(), this->getIndex(sibling), newParentIndex);
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent->setParent(sibling->getParent());
			newParent->setChild(0, this->getIndex(sibling));
			newParent->setChild(1, leafIndex);
			sibling->setParent(newParentIndex);
			this->getNode(leafIndex).setParent(newParentIndex);
			hkAabb aabb; sibling->getAabb(aabb);
			newParent->merge(aabb, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			this->getNode(leafIndex).setParent(0);
		}
	}
}
}   // namespace f4m_14153d700

// @f4 0x14153d9c0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::internalRemove   hkcddynamictree.h:307
namespace f4m_14153d9d0 {
// Layouts: PC_PDB_2019 class records for hkcdDynamicTree (Tree, DynamicStorage, Codec32); hkAabb from the shared header
namespace hkcdDynamicTree
{
	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline Index getParent() const { return (Index)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(Index i) { m_aabb.m_min.setInt24W(i); }
		__forceinline Index getChild(int i) const { return (reinterpret_cast<const Index*>(&m_aabb.m_max))[6 + i]; }
		__forceinline void setChild(int i, Index c) { (reinterpret_cast<Index*>(&m_aabb.m_max))[6 + i] = c; }
		__forceinline Index getNext() const { return *reinterpret_cast<const Index*>(this); }
		__forceinline void setNext(Index i) { *reinterpret_cast<Index*>(this) = i; }
		__forceinline void getAabb(hkAabb& aabbOut) const { aabbOut.m_max.setXYZ_0(m_aabb.m_max); aabbOut.m_min = m_aabb.m_min; }
		__forceinline void setAabb(const hkAabb& aabb) { m_aabb.m_min.setXYZ(aabb.m_min); m_aabb.m_max.setXYZ(aabb.m_max); }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		__forceinline Node& getNode(Index i) { return m_nodes[i]; }
		__forceinline const Node& getNode(Index i) const { return m_nodes[i]; }
		__forceinline Index getIndex(const Node& n) const { return (Index)(&n - m_nodes.begin()); }
		__forceinline void releaseNode(Index i) { getNode(i).setNext(m_firstFree); m_firstFree = i; }

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		hkUint16 m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

	protected:
		Index internalRemove(Index leafIndex);

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x14153d9d0
	template <>
	hkUint16 Tree<DynamicStorage16>::internalRemove(hkUint16 leafIndex)
	{
		hkAabb aabb; getNode(leafIndex).getAabb(aabb);
		if (leafIndex != m_root)
		{
			Node& leaf = getNode(leafIndex);
			Node& parent = getNode(leaf.getParent());
			Node& sibling = getNode(parent.getChild(1 - (parent.getChild(1) == leafIndex)));
			if (parent.getParent())
			{
				sibling.setParent(parent.getParent());
				Index grand = parent.getParent();
				getNode(grand).setChild(getNode(grand).getChild(1) == leaf.getParent(), getIndex(sibling));
				releaseNode(leaf.getParent());
				Node* node = &getNode(sibling.getParent());
				do
				{
					Index next = node->getParent();
					Index idx = getIndex(*node);
					hkAabb a, b, merged;
					getNode(getNode(idx).getChild(0)).getAabb(a);
					getNode(getNode(idx).getChild(1)).getAabb(b);
					merged.setUnion(a, b);
					hkVector4Comparison minComp = merged.m_min.lessEqual(aabb.m_min);
					getNode(idx).setAabb(merged);
					hkVector4Comparison maxComp = aabb.m_max.lessEqual(merged.m_max);
					hkVector4Comparison both; both.setAnd(minComp, maxComp);
					if (both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
					{
						return idx;
					}
					node = next ? &getNode(next) : 0;
				} while (node);
			}
			else
			{
				releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling.setParent(0);
			}
		}
		else
		{
			m_root = 0;
		}
		return m_root;
	}
}
}   // namespace f4m_14153d9d0

// @f4 0x14153e500
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask>::popBack   hkarray.inl:266
namespace f4m_14153e510 {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

template <class T>
class hkArray;

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    void removeAtAndCopy(int, int);
    void hkArrayBase_popBack(int count);

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

struct Group_14153e510
{
    hkArray<uint16_t> items;    // 0x00
    void* extra;                // 0x10
};

template <class T>
void hkArray<T>::hkArrayBase_popBack(int numElemsToRemove)
{
    T* ptr = m_data + m_size - numElemsToRemove;
    for (int i = numElemsToRemove - 1; i >= 0; i--)
        ptr[i].items.clearAndDeallocate();
    m_size -= numElemsToRemove;
}
template void hkArray<Group_14153e510>::hkArrayBase_popBack(int);
}   // namespace f4m_14153e510

// @f4 0x14153e5b0
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0,hkArray<unsigned int,hkContainerHeapAllocator> >::processInstance   hknpcompoundshapeinternals.h:629
namespace f4m_14153e5c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline hknpShapeKey getKey() const { return m_key; }

    __forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hknpShapeKey> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void init();
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpDynamicCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);

__forceinline void _transformAabbIntoLocalSpace(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; worldToLocalRotation._setTranspose(localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    localCenter._setTransformedInversePos(localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}
}

namespace hkcdDynamicTree
{
struct Codec32
{
    __forceinline hkUint32 getData() const { return m_children[1]; }

    float m_min[3];
    hkUint32 m_parent;
    float m_max[3];
    hkUint16 m_children[2];
};

struct DynamicStorage16;

template <class STORAGE>
struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const Codec32* m_node;
        hkUint16 m_index;
    };
};
}

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkAabbUtil::_transformAabbIntoLocalSpace(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

class hknpDynamicCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpDynamicCompoundShape* m_shape;
        const void* m_unk08;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        void processInstance(const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, hkAabb* nmpAabb)
        {
            hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, model, instanceIndex, instanceValue, 0, &m_data, nmpAabb, m_collector);
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

// Port of the matched 0x141529770 body (earlier contributor, Opus) as the member processInstance of the dynamic <0,hkArray> collector wrapper.
// src: PC_PDB_2019 0x14153e5c0
template void hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator> >::processInstance(
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, hkAabb* nmpAabb);
}   // namespace f4m_14153e5c0

// @f4 0x14153f070
// hkcdTreeQueriesStacks::Dynamic<64,unsigned short>::push   hkcdtreequeriesstacks.inl:64
namespace f4m_14153f080 {
struct Entry
{
    uint16_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkcdTreeQueriesStacks_Dynamic_push(Array* array)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_14153f080

// @f4 0x1415414f0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::rebuildSAH   hkcddynamictree.inl:344
namespace f4m_141541500 {
// Stand-in for the object whose 16-bit field at +0x20 is consulted here.
struct TargetObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

void hkcdDynamicTree_Tree_rebuildBranchSAH(TargetObject* self, int* out, uint32_t field, bool flag,
                   uint32_t arg4, uint32_t arg5);
void hkcdDynamicTree_Tree_compactIndices(TargetObject* self);

// hkcdDynamicTree_Tree_rebuildSAH
int* hkcdDynamicTree_Tree_rebuildSAH(TargetObject* self, int* result, uint32_t flags,
                   uint32_t arg4, uint32_t arg5)
{
    int out;
    hkcdDynamicTree_Tree_rebuildBranchSAH(self, &out, self->unk20, (uint8_t)flags & 1, arg4, arg5);
    if (out != 0) {
        *result = 1;
    } else {
        if ((uint8_t)flags & 2)
            hkcdDynamicTree_Tree_compactIndices(self);
        *result = 0;
    }
    return result;
}
}   // namespace f4m_141541500

// @f4 0x141541580
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::releaseAll   hkcddynamictreestorages.h:147
namespace f4m_141541590 {
// A dynamic array of 32-byte records: block pointer at +0x0, size at +0x8, a capacity word
// at +0xC whose two high bits are flags (0x80000000 marks the array as holding no block),
// and a short tail field at +0x10.
struct Container {
    void* elements;         // +0x00
    unsigned int size;      // +0x08
    int capacity;           // +0x0C
    unsigned short field10; // +0x10
};

// The global memory manager, laid out as the game stores it until the shared headers define
// its class: the first field points to the dispatch table, whose fifth entry releases a block.
struct MemManager;
struct MemManagerVtbl {
    void (*slot0)(MemManager*);
    void (*slot1)(MemManager*);
    void (*slot2)(MemManager*);
    void (*slot3)(MemManager*);
    void (*Free)(MemManager* self, void* block, unsigned int byteSize); // vtable +0x20
};
struct MemManager {
    MemManagerVtbl* vfptr;
};
extern MemManager hkContainerHeapAllocator_s_alloc;

// Empties the array: releases the record block when the capacity word says one was
// allocated, then resets the array to the empty state.
void hkcdDynamicTree_DynamicStorage_releaseAll(Container* a1) {
    a1->size = 0;
    if (a1->capacity >= 0) {
        hkContainerHeapAllocator_s_alloc.vfptr->Free(&hkContainerHeapAllocator_s_alloc, a1->elements, (a1->capacity & 0x3FFFFFFF) * 32);
    }
    a1->elements = 0;
    a1->capacity = (int)0x80000000;
    a1->field10 = 0;
}
}   // namespace f4m_141541590

// @f4 0x141541600
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::remove   hkcddynamictree.inl:254
namespace f4m_141541610 {
// Source: disassembly of 0x141541610 (and of its same-unit callee 0x14153d9d0) + pdb_class hkcdDynamicTree Tree/DynamicStorage/Codec32 layouts; hkPlanarPrelude.h

// Layouts: PC_PDB_2019 class records for hkcdDynamicTree (Tree, DynamicStorage, Codec32); hkAabb from the shared header
namespace hkcdDynamicTree
{
	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline Index getParent() const { return (Index)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(Index i) { m_aabb.m_min.setInt24W(i); }
		__forceinline Index getChild(int i) const { return (reinterpret_cast<const Index*>(&m_aabb.m_max))[6 + i]; }
		__forceinline void setChild(int i, Index c) { (reinterpret_cast<Index*>(&m_aabb.m_max))[6 + i] = c; }
		__forceinline Index getNext() const { return *reinterpret_cast<const Index*>(this); }
		__forceinline void setNext(Index i) { *reinterpret_cast<Index*>(this) = i; }
		__forceinline void getAabb(hkAabb& aabbOut) const { aabbOut.m_max.setXYZ_0(m_aabb.m_max); aabbOut.m_min = m_aabb.m_min; }
		__forceinline void setAabb(const hkAabb& aabb) { m_aabb.m_min.setXYZ(aabb.m_min); m_aabb.m_max.setXYZ(aabb.m_max); }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		__forceinline Node& getNode(Index i) { return m_nodes[i]; }
		__forceinline const Node& getNode(Index i) const { return m_nodes[i]; }
		__forceinline Index getIndex(const Node& n) const { return (Index)(&n - m_nodes.begin()); }
		__forceinline void releaseNode(Index i) { getNode(i).setNext(m_firstFree); m_firstFree = i; }

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		hkUint16 m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

	protected:
		Index internalRemove(Index leafIndex);

	public:
		void remove(Index leafIndex);

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// @f4-second-body 0x14153d9d0
	template <typename STORAGE>
	__forceinline typename Tree<STORAGE>::Index Tree<STORAGE>::internalRemove(Index leafIndex)
	{
		hkAabb aabb; getNode(leafIndex).getAabb(aabb);
		if (leafIndex != m_root)
		{
			Node& leaf = getNode(leafIndex);
			Node& parent = getNode(leaf.getParent());
			Node& sibling = getNode(parent.getChild(1 - (parent.getChild(1) == leafIndex)));
			if (parent.getParent())
			{
				sibling.setParent(parent.getParent());
				Index grand = parent.getParent();
				getNode(grand).setChild(getNode(grand).getChild(1) == leaf.getParent(), getIndex(sibling));
				releaseNode(leaf.getParent());
				Node* node = &getNode(sibling.getParent());
				do
				{
					Index next = node->getParent();
					Index idx = getIndex(*node);
					Node& current = getNode(idx);
					hkAabb a, b, merged;
					getNode(current.getChild(0)).getAabb(a);
					getNode(current.getChild(1)).getAabb(b);
					merged.setUnion(a, b);
					current.setAabb(merged);
					hkVector4Comparison maxComp = aabb.m_max.lessEqual(merged.m_max);
					hkVector4Comparison minComp = merged.m_min.lessEqual(aabb.m_min);
					hkVector4Comparison both; both.setAnd(minComp, maxComp);
					if (both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
					{
						return idx;
					}
					node = next ? &getNode(next) : 0;
				} while (node);
			}
			else
			{
				releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling.setParent(0);
			}
		}
		else
		{
			m_root = 0;
		}
		return m_root;
	}

	// src: PC_PDB_2019 0x141541610
	template <>
	void Tree<DynamicStorage16>::remove(hkUint16 leafIndex)
	{
		internalRemove(leafIndex);
		releaseNode(leafIndex);
		m_numLeaves--;
	}
}
}   // namespace f4m_141541610

// @f4 0x141541860
// hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141541870 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141541870

// @f4 0x1415418c0
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1415418d0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve_2(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415418d0

// @f4 0x141541920
// hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_141541930 {
extern "C" void hkArrayUtil_reserve(void* self, const float* value, void* param_r8, uint32_t param_r9d, uint32_t param_stack);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct FUN_141541930_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void* hkArray_reserveExactly(FUN_141541930_Struct* self, void* out, int32_t count)
{
    int32_t value = (int32_t)(self->unk0c & 0x3FFFFFFF);
    if (value < count) {
        hkArrayUtil_reserve(out, &hkContainerHeapAllocator_s_alloc, self, (uint32_t)count, 0x20);
        return out;
    }
    *(uint32_t*)out = 0;
    return out;
}
}   // namespace f4m_141541930

// @f4 0x141541970
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::reserveLeaves   hkcddynamictreestorages.h:150
namespace f4m_141541980 {
void hkcdDynamicTree_DynamicStorage_reserveNodes(void* object, void* result, int count);

// src: reasoned; hkcdDynamicTree_DynamicStorage_reserveNodes with the count doubled, returning the result pointer. Name unknown.
void* hkcdDynamicTree_DynamicStorage_reserveLeaves(void* object, void* result, int count)
{
    hkcdDynamicTree_DynamicStorage_reserveNodes(object, result, count * 2);
    return result;
}
}   // namespace f4m_141541980

// @f4 0x141541990
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::reserveNodes   hkcddynamictreestorages.h:152
namespace f4m_1415419a0 {
void hkString_memSet(void* destination, int value, int byteCount); // src: reasoned hkMemUtil::memSet

namespace hkcdDynamicTree
{
    struct AnisotropicMetric;

    struct __declspec(align(16)) Codec32
    {
        typedef hkUint16 Index;
        union {
            Index m_nextFreeNode;
            float m_min[4];
        };
        float m_max[4];
    };

    template <class Codec>
    class NodeArray : public hkArray<Codec, hkContainerHeapAllocator>
    {
    public:
        __forceinline void expandAndClear(int count)
        {
            const int oldSize = this->m_size;
            const int requestedSize = this->m_size + count;
            const int capacity = this->getCapacity();
            if (capacity < requestedSize) {
                const int doubledCapacity = capacity * 2;
                const int newCapacity = requestedSize < doubledCapacity ? doubledCapacity : requestedSize;
                hkArrayUtil::_reserve(hkContainerHeapAllocator::s_alloc, this, newCapacity, sizeof(Codec));
            }
            this->m_size += count;
            hkString_memSet(this->m_data + oldSize, 0, (this->m_size - oldSize) * sizeof(Codec));
        }
    };

    template <int Mode, class Metric, class Codec>
    class DynamicStorage
    {
    public:
        hkResult reserveNodes(int additionalNodes);

    private:
        NodeArray<Codec> m_nodes;
        typename Codec::Index m_firstFreeNode;
    };

    // src: PC_PDB_2019
    template <>
    hkResult DynamicStorage<0, AnisotropicMetric, Codec32>::reserveNodes(int additionalNodes)
    {
        if (additionalNodes) {
            const int firstNewNode = hkMath::max2(1, m_nodes.getSize());
            if (m_nodes.reserve(additionalNodes + 1 + m_nodes.getSize()) != HK_SUCCESS) {
                return HK_FAILURE;
            }

            m_nodes.expandAndClear(m_nodes.getCapacity() - m_nodes.getSize());

            const int lastNewNode = m_nodes.getSize() - 1;
            for (int node = firstNewNode; node <= lastNewNode; ++node) {
                m_nodes[node].m_nextFreeNode = node < lastNewNode ? static_cast<Codec32::Index>(node + 1) : m_firstFreeNode;
            }
            m_firstFreeNode = static_cast<Codec32::Index>(firstNewNode);
        }
        return HK_SUCCESS;
    }
}
}   // namespace f4m_1415419a0

// @f4 0x141541b00
// hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ScaleAndTransformCollector::reset   hknpcompoundshapeinternals.h:392
namespace f4m_141541b10 {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_reset: calls virtual function 2 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_141541b10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_141541b10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_141541b10* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_reset();
};

void Object_141541b10::hknpCompoundShapeInternals_ScaleAndTransformCollector_reset()
{
    inner->Unk02();
}
}   // namespace f4m_141541b10

// @f4 0x141541b10
// hkcdDynamicTree::Codec32::setAabb   hkcddynamictreecodecs.h:117
namespace f4m_141541b20 {
struct hkVector4f
{
    __m128 v;

    void setXYZ(const hkVector4f& value)
    {
        __m128 hi = _mm_unpackhi_ps(value.v, v);
        v = _mm_shuffle_ps(value.v, hi, 0xc4);
    }
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct Codec32
{
    hkAabb m_aabb;
    void hkcdDynamicTree_Codec32_setAabb(const hkAabb& aabb);
};

void Codec32::hkcdDynamicTree_Codec32_setAabb(const hkAabb& aabb)
{
    m_aabb.m_min.setXYZ(aabb.m_min);
    m_aabb.m_max.setXYZ(aabb.m_max);
}
}   // namespace f4m_141541b20

// @f4 0x141541b40
// hkcdDynamicTree::Codec32::setChild   hkcddynamictreecodecs.h:122
namespace f4m_141541b50 {
// src: reasoned - writes an indexed 16-bit slot after fourteen leading slots.
void SetIndexedWord(unsigned short* values, int index, unsigned short value)
{
    values[static_cast<__int64>(index) + 14] = value;
}
}   // namespace f4m_141541b50

// @f4 0x141541b50
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::setContextFromSlot   hkcddynamictree.inl:1656
namespace f4m_141541b60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Node
{
    __m128 unknown000;
    __m128 unknown010;
};

struct NodeContext
{
    __m128 unknown000;
    __m128 unknown010;
    const Node* node;
    uint16_t slot;
};

struct Tree
{
    const Node* nodes;
};

void hkcdDynamicTree_Tree_setContextFromSlot(const Tree* tree, const uint16_t& slot, NodeContext& context, bool)
{
    context.slot = slot;
    context.node = &tree->nodes[slot];
    context.unknown010 = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(context.node->unknown010), 4), 4));
    context.unknown000 = context.node->unknown000;
}
}   // namespace f4m_141541b60

// @f4 0x141541b90
// hknpShapeInstance::setLeafIndex   hknpshapeinstance.inl:61
namespace f4m_141541ba0 {
struct Object;

struct Object
{
	char pad00[0x3c];
	unsigned int u3c;
};



void hknpShapeInstance_setLeafIndex(Object* apThis, unsigned int auiArg1)
{
	apThis->u3c = (unsigned int)auiArg1 | 0x3f000000;
}
}   // namespace f4m_141541ba0

// @f4 0x141541ba0
// hkcdDynamicTree::Codec32::setParent   hkcddynamictreecodecs.h:130
namespace f4m_141541bb0 {
// src: reasoned layout: a packed 32-bit value at +0xc
struct Packed_141541bb0 {
    void* unk00;          // 00
    unsigned int unk08;   // 08
    unsigned int packed;  // 0c
};

// src: reasoned; stores the 16-bit value with 0x3f000000 in the upper bits. Name unknown.
void hkcdDynamicTree_Codec32_setParent(Packed_141541bb0* object, unsigned short value)
{
    object->packed = value | 0x3f000000;
}
}   // namespace f4m_141541bb0

// @f4 0x141541bb0
// hkArray<unsigned short,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141541bc0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141541bc0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<unsigned short, hkContainerHeapAllocator>::setSize(int n, unsigned short const& fill);
}   // namespace f4m_141541bc0

// @f4 0x141541d50
// hkArray<unsigned short,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141541d60 {
struct Data
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
};

void hkArray_swap_2(Data* firstObject, Data* secondObject)
{
    uint64_t savedQwordFromSecond = secondObject->unknown000;
    uint64_t savedQwordFromFirst = firstObject->unknown000;
    firstObject->unknown000 = savedQwordFromSecond;
    secondObject->unknown000 = savedQwordFromFirst;

    uint32_t savedDword8FromSecond = secondObject->unknown008;
    uint32_t savedDword8FromFirst = firstObject->unknown008;
    firstObject->unknown008 = savedDword8FromSecond;
    secondObject->unknown008 = savedDword8FromFirst;

    uint32_t savedDwordCFromSecond = secondObject->unknown00c;
    uint32_t savedDwordCFromFirst = firstObject->unknown00c;
    firstObject->unknown00c = savedDwordCFromSecond;
    secondObject->unknown00c = savedDwordCFromFirst;
}
}   // namespace f4m_141541d60

// @f4 0x141541d80
// hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141541d90 {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_swap(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace f4m_141541d90

// @f4 0x141541db0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>::tryAllocateNode   hkcddynamictreestorages.h:201
namespace f4m_141541dc0 {
uint64_t hkcdDynamicTree_DynamicStorage_reserveNodes(uint64_t, uint64_t, uint64_t);

uint16_t hkcdDynamicTree_DynamicStorage_tryAllocateNode(int64_t *argument1,int *argument2)



{

  uint16_t value1;

  int value2;

  int *value3;

  uint8_t auStackX_8 [8];

  

  if ((short)argument1[2] == 0) {

    value3 = (int *)hkcdDynamicTree_DynamicStorage_reserveNodes((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(1));

    value2 = *value3;

    *argument2 = value2;

    if (value2 != 0) {

      return 0;

    }

  }

  else {

    *argument2 = 0;

  }

  value1 = *(uint16_t *)(argument1 + 2);

  *(uint16_t *)(argument1 + 2) = *(uint16_t *)((uint64_t)value1 * 0x20 + *argument1);

  return value1;

}
}   // namespace f4m_141541dc0
