#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14178ad60
// hknpHybridBroadPhase::removeBodies   hknphybridbroadphase.cpp:344
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178ad70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: reasoned (Havok hkLocalArray: an hkArray whose buffer comes from the thread's stack allocator)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    inline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    inline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

// src: PC_PDB_2019 (field names and offsets from the pdb layout; types simplified)
class hknpBody
{
public:
    hkVector4f m_transform[4];        // 00 (hkTransformf: rotation columns and translation)
    hkUint32 m_flags;                 // 40
    hkUint32 m_collisionFilterInfo;   // 44
    const void* m_shape;              // 48
    hkAabb16 m_aabb;                  // 50
    hknpBodyId m_id;                  // 60
    hknpBodyId m_nextAttachedBodyId;  // 64
    hkUint32 m_motionId;              // 68
    hkUint32 m_broadPhaseId;          // 6c
    hkUint16 m_materialId;            // 70
    hkUint8 m_qualityId;              // 72
    hkUint8 m_timAngle;               // 73
    hkUint16 m_maxTimDistance;        // 74
    hkUint16 m_maxContactDistance;    // 76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId; // 78
    hkUint16 m_radiusOfComCenteredBoundingSphere; // 7c
    hkUint8 m_spuFlags;               // 7e
    hkUint8 m_shapeSizeDiv16;         // 7f
    hkUint32 m_motionToBodyRotation[2]; // 80
    unsigned __int64 m_userData;                 // 88
};

// src: reasoned (Havok hkBitField: word array plus bit count)
class hkBitField
{
public:
    int getSize() const { return m_numBits; }
    void clear(int index) { m_words[index >> 5] &= ~(1 << (index & 31)); }

    hkArray<hkUint32> m_words;   // 00
    int m_numBits;               // 10
};

template <typename KEY, typename INDEX, typename VOLUME> class hknpHybridAabbTree;
class hknpBroadPhaseConfig;

// src: reasoned (callee names from the symbol map)
class hknpHybridBroadPhaseUtils
{
public:
    static void removeBody(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, hknpBodyId id, hknpBody* bodies);
    static void removeBodyBatch(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, const hknpBodyId* ids, int numIds, hknpBody* bodies);
};

// src: reasoned (virtual order before removeBodies not used here)
class hknpBroadPhase
{
public:
    virtual void optimize(hknpBody* bodies) = 0;
    virtual void addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) = 0;
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) = 0;
};

class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;                    // 08
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* m_trees[8];      // 10
    hkBool m_isTreeVolatile[8];                                                 // 50
    hkBool m_isTreeDirty[8];                                                    // 58
    int m_numLayers;                                                            // 60
    hkArray<int> m_collideTreePairs;                                            // 68
    hkBitField m_dirtyBodies;                                                   // 78
    hkUint32 m_minDirtyBodiesBit;                                               // 90
    hkUint32 m_maxDirtyBodiesBit;                                               // 94
    void* m_taskContext;                                                        // 98
};

// src: PC_PDB_2019 0x14178ad70
void hknpHybridBroadPhase::removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies)
{
    if (numIds == 1)
    {
        const hknpBody& body = bodies[ids[0].value()];
        if (body.m_broadPhaseId != 0xffffffff)
        {
            int treeIdx = body.m_broadPhaseId >> 29;
            hknpHybridBroadPhaseUtils::removeBody(m_trees[treeIdx], ids[0], bodies);
            m_isTreeDirty[treeIdx] = true;
            if (ids[0].value() < (hkUint32)m_dirtyBodies.getSize())
            {
                m_dirtyBodies.clear(ids[0].value());
            }
        }
    }
    else
    {
        hkLocalArray<hknpBodyId> bodyIds(numIds);
        for (hkUint8 layer = 0; layer < m_numLayers; layer++)
        {
            for (int i = 0; i < numIds; i++)
            {
                const hknpBody& body = bodies[ids[i].value()];
                if ((body.m_broadPhaseId & 0x1fffffff) != 0x1fffffff && (body.m_broadPhaseId >> 29) == layer)
                {
                    bodyIds.pushBackUnchecked(ids[i]);
                    if (ids[i].value() < (hkUint32)m_dirtyBodies.getSize())
                    {
                        m_dirtyBodies.clear(ids[i].value());
                    }
                }
            }
            if (!bodyIds.isEmpty())
            {
                hknpHybridBroadPhaseUtils::removeBodyBatch(m_trees[layer], bodyIds.begin(), bodyIds.getSize(), bodies);
                m_isTreeDirty[layer] = true;
                bodyIds.clear();
            }
        }
    }
}
}   // namespace f4m_14178ad70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178b1f0
// hknpHybridBroadPhase::optimize   hknphybridbroadphase.cpp:574
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178b200 {
// hknpHybridBroadPhase::optimize
// src: PC_PDB_2019 0x14178b200
// Written after the Havok 2014.1.0 SDK headers (the container, allocator and Aabb16 headers named at the
// stand-ins below); the broad-phase classes are private stand-ins from the PDB layouts.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkIntSpaceUtil;
class hkRotationf;
class hkTransformf;
class hkAabb;
class hknpBody;
class hknpHybridBroadPhaseTaskContext;
class hknpBroadPhaseConfig;
struct hknpBodyIdPair;
class hknpCollisionQueryCollector;
class hknpWorld;
class hknpSimulationContext;
struct hknpSimulationThreadContext;
struct hknpClosestPointsQuery;
struct hknpPointQuery;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
// src: PDB 1.10.155 (class and nested discriminant)
struct hkTaskGraph
{
    struct TaskIdDiscriminant
    {
    };
};
// src: PDB 1.10.155 (template and nested Writer)
template <typename T0>
class hkBlockStream
{
public:
    class Writer;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (its data members) and
// hkAabb16.inl (getKey); a private stand-in until include/ carries the member bodies
struct hkAabb16
{
    __declspec(align(16)) hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;

    __forceinline void getKey(hkUint32& key) const
    {
        key = static_cast<hkUint32>(m_key1 << 16) | m_key;
    }
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpBodyIdBaseDiscriminant
{
};

// src: PDB 1.10.155 (class, base and size)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId()
    {
    }
    hknpBodyId(int i) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(i)
    {
    }
};

// src: PDB 1.10.155 (class and size)
class hkBitField
{
    unsigned char unknown000[0x18];
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h; a private stand-in until include/ has it
template <typename T0>
class hkLocalArray : public hkArray<T0, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T0>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T0, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T0, hkContainerHeapAllocator>::clear();
        }
        hkDeallocateStack<T0>(m_localMemory, m_initialCapacity);
    }

    T0* m_localMemory;
    int m_initialCapacity;
};

// src: PDB 1.10.155 (template arguments, nested types, members, methods, parameter names and size)
template <typename TreeKey, typename TreeLeafIndex, typename TreeAabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        hkAabb16 m_volume;
        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };
        NodeLeafType m_leafData;
        int m_totalNumberOfLeafs;
    };

    class NodeManager
    {
    public:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;

        Node* getNode(unsigned int idx)
        {
            return &m_nodes[idx];
        }
        const Node* getNode(unsigned int idx) const
        {
            return &m_nodes[idx];
        }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        unsigned char unknown008[8];
        hkAabb16 m_aabbs[31];
    };

    static void collectLeaves(unsigned int rootIdx, const hknpHybridAabbTree* tree, hkArray<unsigned int, hkContainerHeapAllocator>& leafIdxOut);

    Node* getNode(unsigned int nodeIdx) const
    {
        return const_cast<Node*>(m_nodeManager.getNode(nodeIdx));
    }

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    unsigned char unknown02c[4];
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
    unsigned char unknown054[4];
};

// src: PDB 1.10.155 (class and static method parameter names)
class hknpHybridBroadPhaseUtils
{
public:
    static void build(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, hknpBody* bodies, hknpBodyId* ids, int numObjects);
};

// src: PDB 1.10.155 (class, base, virtual slots, parameter names and size)
class hknpBroadPhase
{
public:
    enum UpdateMode;
    struct AabbQuery;

    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) = 0;
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) = 0;
    virtual void markBodiesDirty(hknpBodyId* ids, int numIds) = 0;
    virtual void update(hknpBody* bodies, UpdateMode mode) = 0;
    virtual void optimize(hknpBody* bodies);
    virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> buildTaskGraph(hknpWorld* world, hknpSimulationContext* simulationContext, hkBlockStream<hknpBodyIdPair>* newPairsStream, hkTaskGraph* taskGraphOut) = 0;
    virtual void getExtents(hkAabb16& extents) const = 0;
    virtual void findAllPairs(const hknpSimulationThreadContext& context, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter) = 0;
    virtual void findNewPairs(const hknpSimulationThreadContext& context, hknpBody* bodies, const hkAabb16* previousAabbs, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter) = 0;
    virtual void queryAabb(const AabbQuery& query, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const = 0;
    virtual void queryAabbNmp(const AabbQuery& query, const hkAabb16& expandedAabb, hkAabb* nmpOut, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const = 0;
    virtual void castRay(const hknpRayCastQuery& query, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const = 0;
    virtual void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const = 0;
    virtual void queryPoint(const hknpPointQuery& query, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const = 0;
    virtual void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const = 0;
};

// src: PDB 1.10.155 (class, base, virtual slots, static members, members, parameter names and size)
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual ~hknpHybridBroadPhase();
    virtual void addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);
    virtual void markBodiesDirty(hknpBodyId* ids, int numIds);
    virtual void update(hknpBody* bodies, UpdateMode mode);
    virtual void optimize(hknpBody* bodies);
    virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> buildTaskGraph(hknpWorld* world, hknpSimulationContext* simulationContext, hkBlockStream<hknpBodyIdPair>* newPairsStream, hkTaskGraph* taskGraphOut);
    virtual void getExtents(hkAabb16& extents) const;
    virtual void findAllPairs(const hknpSimulationThreadContext& context, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter);
    virtual void findNewPairs(const hknpSimulationThreadContext& context, hknpBody* bodies, const hkAabb16* previousAabbs, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter);
    virtual void queryAabb(const AabbQuery& query, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const;
    virtual void queryAabbNmp(const AabbQuery& query, const hkAabb16& expandedAabb, hkAabb* nmpOut, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const;
    virtual void castRay(const hknpRayCastQuery& query, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;
    virtual void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
    virtual void queryPoint(const hknpPointQuery& query, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;
    virtual void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;

    static const unsigned int s_treeLeafIdxMask;
    static const unsigned int s_treeIdxMask;
    static const int s_treeIdxShift;
    static const int s_maxNumTrees;

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
    unsigned char unknown064[4];
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;
    hkBitField m_dirtyBodies;
    unsigned int m_minDirtyBodiesBit;
    unsigned int m_maxDirtyBodiesBit;
    hknpHybridBroadPhaseTaskContext* m_taskContext;
};

namespace
{
// src: PDB 1.10.155 (class, base and size)
class hknpHybridBroadPhaseInternals : public hknpHybridBroadPhase
{
public:
    // @f4-second-body 0x14179c6f0
    void fullRebuild(hknpBody* bodies, unsigned char layerIndex)
    {
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree = m_trees[layerIndex];
        hkLocalArray<unsigned int> leafIndices(tree->m_numLeaves);
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::collectLeaves(tree->m_rootNodeIdx, tree, leafIndices);
        hkLocalArray<hknpBodyId> bodyIndices(tree->m_numObjPerLeaf * leafIndices.getSize());
        for (int i = 0; i < leafIndices.getSize(); ++i)
        {
            unsigned int iLeaf = tree->getNode(leafIndices[i])->m_leafData.m_leafArrayIdx;
            for (int ib = 0; ib < tree->m_leafDatas[iLeaf].m_numAabbs; ++ib)
            {
                unsigned int bIdx;
                tree->m_leafDatas[iLeaf].m_aabbs[ib].getKey(bIdx);
                bodyIndices.pushBackUnchecked(hknpBodyId(bIdx));
            }
        }
        hknpHybridBroadPhaseUtils::build(tree, bodies, bodyIndices.begin(), bodyIndices.getSize());
    }
};
}

// src: PC_PDB_2019 0x14178b200
void hknpHybridBroadPhase::optimize(hknpBody* bodies)
{
    for (unsigned char layer = 0; layer < m_numLayers; ++layer)
    {
        if (!m_isTreeVolatile[layer])
        {
            static_cast<hknpHybridBroadPhaseInternals*>(this)->fullRebuild(bodies, layer);
        }
    }
}
}   // namespace f4m_14178b200
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178b8f0
// hknpHybridBroadPhase::queryAabb   hknphybridbroadphase.cpp:617
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178b900 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14178b900 via hklayout; Havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphase.h:25; adapted from sibling 0x14178bcc0)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
    struct Block;
}
namespace hkBlockStreamBase {
    class LinkedRange;
}
namespace hkBlockStreamBase {
    class Range;
}
namespace hkBlockStreamBase {
    class Stream;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCollisionFilter;
struct hknpCollisionQueryType { enum Enum { X }; };
struct hknpCollisionFlags;
class hknpCommandGrid;
struct hknpContactSolverType;
struct hknpCsContactJacInjector;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpHBPFinishUpdateTask;
class hknpHBPTreeVsTreeTask;
class hknpHBPUpdateDirtyBodiesTask;
class hknpHBPUpdateTreeTask;
class hknpHybridBroadPhase;
class hknpHybridBroadPhaseTaskContext;
struct hknpIdxRange;
class hknpInplaceTriangleShape;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpModifierManager;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpQueryFilterData;
class hknpShape;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
struct hknpSpaceSplitterData;
class hknpTriangleShape;
class hknpWorld;

template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
    hkArray<unsigned int,hkContainerHeapAllocator> m_words;   // 0x0
    int m_numBits;   // 0x10
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
    hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;   // 0x0
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
// src: PC_PDB_2019 havok/source/common/base/types/geometry/aabb16/hkaabb16.h:19
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
    unsigned int disjoint(const hkAabb16& o) const
    {
        int z0 = m_max[2] - o.m_min[2];
        int z1 = o.m_max[2] - m_min[2];
        unsigned int maxAxy = *(const unsigned int*)&m_max[0] - *(const unsigned int*)&o.m_min[0];
        unsigned int maxBxy = *(const unsigned int*)&o.m_max[0] - *(const unsigned int*)&m_min[0];
        return (z0 | z1 | maxAxy | maxBxy) & 0x80008000;
    }
    void getKey(unsigned int& k) const { k = ((unsigned int)m_key1 << 16) | m_key; }
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
};
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;   // 0x0
    hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x4
    hkPadSpu<unsigned __int64> m_userData;   // 0x8
};
class hknpBroadPhase
{
public:
    struct AabbQuery;
    struct AabbQuery
    {
        hkAabb16 m_aabb16;   // 0x0
        const hknpCollisionFilter* m_collisionFilter;   // 0x10
        hknpQueryFilterData m_filterData;   // 0x18
        const hknpBody* m_bodies;   // 0x28
    };
    virtual ~hknpBroadPhase();   // the vptr at 0 (declared only)
};
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual void queryAabb(hknpBroadPhase::AabbQuery const & query, hkArray<hknpBodyId,hkContainerHeapAllocator> & hits) const;   // the target
    hkRefPtr<hknpBroadPhaseConfig const > m_broadPhaseConfig;   // 0x8
    hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>* m_trees[8];   // 0x10
    hkBool m_isTreeVolatile[8];   // 0x50
    hkBool m_isTreeDirty[8];   // 0x58
    int m_numLayers;   // 0x60
    hkArray<int,hkContainerHeapAllocator> m_collideTreePairs;   // 0x68
    hkBitField m_dirtyBodies;   // 0x78
    unsigned int m_minDirtyBodiesBit;   // 0x90
    unsigned int m_maxDirtyBodiesBit;   // 0x94
    hknpHybridBroadPhaseTaskContext* m_taskContext;   // 0x98
};
class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
};
class hknpHybridBroadPhaseTaskContext
{
public:
    hknpSimulationContext* m_simulationContext;   // 0x0
    hknpHybridBroadPhase* m_broadPhase;   // 0x8
    hknpBody* m_bodies;   // 0x10
    const hkAabb16* m_previousAabbs;   // 0x18
    hknpBodyManager* m_bodyManager;   // 0x20
    hknpHBPUpdateDirtyBodiesTask* m_updateDirtyBodiesTask;   // 0x28
    hknpHBPUpdateTreeTask* m_updateTreeTaskPool[8];   // 0x30
    hknpHBPTreeVsTreeTask* m_treeVsTreeTaskPool[16];   // 0x70
    hknpHBPFinishUpdateTask* m_finishUpdateTask;   // 0xf0
    hkBlockStream<hknpBodyIdPair>* m_newPairsStream;   // 0xf8
};
namespace hkBlockStreamBase {
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;   // 0x0
        int m_numTotalElements;   // 0x8
        hkBlockStreamBase::Stream* m_blockStreamPpu;   // 0x10
        hkBool m_partiallyFreed;   // 0x18
        hkBool m_zeroNewBlocks;   // 0x19
        hkBool m_isLocked;   // 0x1a
        hkBool m_spuWronglySentConsumedBlockStreamBack;   // 0x1b
        hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;   // 0x20
    };
}
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
};
class hkCommand
{
public:
    enum PrimaryType {};
    unsigned short m_sizePaddedTo16;   // 0x0
    unsigned char m_filterBits;   // 0x2
    hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;   // 0x3
    unsigned short m_secondaryType;   // 0x4
};
namespace hkBlockStreamBase {
    class Range
    {
    public:
        hkBlockStreamBase::Block* m_startBlock;   // 0x0
        unsigned short m_startByteLocation;   // 0x8
        unsigned short m_startBlockNumElements;   // 0xa
        int m_numElements;   // 0xc
    };
}
namespace hkBlockStreamBase {
    class LinkedRange : public hkBlockStreamBase::Range
    {
    public:
        hkBlockStreamBase::LinkedRange* m_next;   // 0x10
        unsigned char pad_0018[0x8];
    };
}
template<> class hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
    hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator> m_entries;   // 0x0
};
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
};
struct hknpContactSolverType
{
    enum Enum {};
};
class hknpInplaceTriangleShape
{
public:
    unsigned char m_buffer[240];   // 0x0
};
class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld *> m_world;   // 0x0
    hkPadSpu<hknpBodyQuality const *> m_qualities;   // 0x8
    hkPadSpu<unsigned int> m_numQualities;   // 0x10
    hkPadSpu<hknpMaterial const *> m_materials;   // 0x18
    hkPadSpu<unsigned int> m_numMaterials;   // 0x20
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;   // 0x28
    hkPadSpu<hknpModifierManager *> m_modifierManager;   // 0x30
    hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;   // 0x38
    hknpContactSolverType::Enum m_contactSolverType;   // 0x40
    unsigned char pad_0044[0xc];
    hknpInplaceTriangleShape m_triangleShapePrototype0;   // 0x50
    hknpInplaceTriangleShape m_triangleShapePrototype1;   // 0x140
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];   // 0x230
    hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;   // 0x240
    hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;   // 0x248
    hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;   // 0x250
    hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;   // 0x258
    hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;   // 0x260
    hkPadSpu<bool> m_useHeapMemoryForJacobians;   // 0x268
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;   // 0x270
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;   // 0x278
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;   // 0x280
    hknpCsContactJacInjector* m_jacInjectors[3];   // 0x288
    hkBlockStream<hkCommand> m_commandBlockStream;   // 0x2a0
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;   // 0x3a0
    hkPadSpu<hknpCommandGrid *> m_commandGrid;   // 0x3a8
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;   // 0x3b0
    int m_currentGridEntryDebug;   // 0x3d0
    unsigned char pad_03d4[0xc];
};
class hknpSimulationContext
{
public:
    hkTaskGraph* m_taskGraph;   // 0x0
    int m_numCpuThreads;   // 0x8
    int m_numSpuThreads;   // 0xc
    hknpSimulationThreadContext m_threadContexts[12];   // 0x10
    hknpCommandGrid m_commandGrid;   // 0x2e90
    hkBlockStream<hkCommand> m_deferredCommandStream;   // 0x2ea0
    hkThreadLocalBlockStreamAllocator* m_deferredCommandStreamAllocator;   // 0x2fa0
    unsigned char pad_2fa8[0x8];
};
// src: PC_PDB_2019 havok/source/physics/physics/dynamics/body/hknpbodyid.h:18
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
};
class hknpBody
{
public:
    enum SpuFlagsEnum {};
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
};
class hknpBodyManager
{
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange;
    hknpWorld* m_world;   // 0x0
    hknpMotionManager* m_motionManager;   // 0x8
    hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;   // 0x10
    hkBool m_bodyBufferIsUserOwned;   // 0x20
    hknpBodyId m_firstFreeBodyId;   // 0x24
    hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;   // 0x28
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;   // 0x38
    hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;   // 0x48
    unsigned int m_numAllocatedBodies;   // 0x58
    unsigned int m_numMarkedBodies;   // 0x5c
    unsigned int m_peakBodyIndex;   // 0x60
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;   // 0x68
    hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;   // 0x78
    hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;   // 0x88
    hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;   // 0x98
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;   // 0xa8
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;   // 0xb8
};
class hkTask : public hkReferencedObject
{
public:
};
class hknpHBPUpdateDirtyBodiesTask : public hkTask
{
public:
    const hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    unsigned char pad_0018[0x8];
};
class hknpHBPUpdateTreeTask : public hkTask
{
public:
    const hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    const int m_treeIndex;   // 0x18
};
template<> class hkBlockStream<hknpBodyIdPair> : public hkBlockStreamBase::Stream
{
public:
};
struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;   // 0x0
    hknpBodyId m_bodyB;   // 0x4
};
class hknpHBPTreeVsTreeTask : public hkTask
{
public:
    const hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    const int m_treePairIndex;   // 0x18
    hkBlockStream<hknpBodyIdPair> m_bodyPairsStream;   // 0x20
};
class hknpHBPFinishUpdateTask : public hkTask
{
public:
    hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    unsigned char pad_0018[0x8];
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;   // 0x10
    virtual int filterBodyPairs(hknpWorld const & world, hknpBodyIdPair* pairs, int numPairs) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layer) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpQueryFilterData const & filterData, hknpBody const & body) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId idA, hknpBodyId idB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool swapped, const void* a, const void* b) const = 0;
};
struct hknpMaterialIdBaseDiscriminant
{
};

template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
    struct LeafData;
    struct Node;
    class NodeManager;
    class NodeManager
    {
    public:
        hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;   // 0x0
        hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;   // 0x10
    };
    hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;   // 0x0
    unsigned int m_rootNodeIdx;   // 0x20
    int m_numLeaves;   // 0x24
    int m_numObjects;   // 0x28
    hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;   // 0x30
    hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;   // 0x40
    int m_numObjPerLeaf;   // 0x50
    const Node* getNode(unsigned int idx) const { return &m_nodeManager.m_nodes[(int)idx]; }
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node
{
    hkAabb16 m_volume;
    unsigned int m_children[2];   // 0x10
    int m_totalNumberOfLeafs;   // 0x18
    unsigned int pad;
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData
{
    int m_numAabbs;
    unsigned int m_age;
    unsigned char pad[8];
    hkAabb16 m_aabbs[31];
};

// src: PC_PDB_2019 Havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.inl:274
static __forceinline void queryTreeAabb(const hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>* tree, unsigned int rootIdx, const hkAabb16& aabb, hkArray<unsigned int,hkContainerHeapAllocator>& leaves)
{
    typedef hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> Tree;
    hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootIdx;
    for (;;)
    {
        const Tree::Node* node = tree->getNode(iIdx);
        if (!node->m_volume.disjoint(aabb))
        {
            iIdx = node->m_children[1];
            if (iIdx != 0x7fffffff)
            {
                unsigned int c0 = node->m_children[0];
                stack.pushBack(c0);
                continue;
            }
            leaves.pushBack(node->m_children[0]);
        }
        if (stack.isEmpty()) break;
        iIdx = stack.back();
        stack.popBack();
    }
}

void hknpHybridBroadPhase::queryAabb(hknpBroadPhase::AabbQuery const & query, hkArray<hknpBodyId,hkContainerHeapAllocator> & hits) const
{
    typedef hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> Tree;
    for (unsigned char i = 0; i < m_numLayers; i++)
    {
        if (query.m_collisionFilter)
        {
            if (!query.m_collisionFilter->isCollisionEnabled((hknpCollisionQueryType::Enum)5, i)) continue;
        }
        const Tree* tree = m_trees[i];
        {
            hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> leaves;
            if (tree->m_rootNodeIdx != 0x7fffffff)
            {
                queryTreeAabb(tree, m_trees[i]->m_rootNodeIdx, query.m_aabb16, leaves);
            }
            for (int k = 0; k < leaves.getSize(); k++)
            {
                const Tree::LeafData& leafData = tree->m_leafDatas[(int)leaves[k]];
                const __int64 n = leafData.m_numAabbs;
                for (__int64 j = 0; j < n; j++)
                {
                    const hkAabb16& aabb = leafData.m_aabbs[j];
                    if (!aabb.disjoint(query.m_aabb16))
                    {
                        unsigned int bodyId;
                        aabb.getKey(bodyId);
                        bool enabled = true;
                        if (query.m_collisionFilter)
                        {
                            enabled = query.m_collisionFilter->isCollisionEnabled((hknpCollisionQueryType::Enum)5, query.m_filterData, query.m_bodies[bodyId]);
                        }
                        if (enabled)
                        {
                            hits.pushBack(hknpBodyId(bodyId));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14178b900
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178c1c0
// hknpHybridBroadPhase::castRay   hknphybridbroadphase.cpp:656
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178c1d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Query types of hknpHybridBroadPhase.cpp that the shared headers do not declare yet.

// src: PC_PDB_2019 (hkIntSpaceUtil, 0x60 bytes: the four vectors, then m_aabb at 0x40); the two transforms are Havok's
// inline members
class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;    // +0x00
    hkVector4f m_bitOffsetHigh;   // +0x10
    hkVector4f m_bitScale;        // +0x20
    hkVector4f m_bitScaleInv;     // +0x30

    void transformPositionIntoIntSpace(const hkVector4f& vecWorldSpace, hkVector4f& vecIntSpaceOut) const
    {
        hkVector4f v;
        v.setAdd(m_bitOffsetLow, vecWorldSpace);
        v.mul(m_bitScale);
        vecIntSpaceOut = v;
    }

    void transformDirectionIntoIntSpace(const hkVector4f& vecWorldSpace, hkVector4f& vecIntSpaceOut) const
    {
        vecIntSpaceOut.setMul(m_bitScale, vecWorldSpace);
    }
};

// src: PC_PDB_2019 0x140027280 (hkcdRay_setDirection, Havok's inline ray direction setup; this body compiles to its kept copy)
inline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray)
{
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    invDirection.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray->m_direction = dir;
    ray->m_invDirection = invDirection;
}

class hknpBody;
struct hknpShapeTagCodec;

class hknpWorld;
struct hknpBodyIdPair;
struct hknpBodyId;
struct hknpQueryFilterData;

// src: reasoned (Havok's hknpCollisionQueryType::Enum: the broad phase passes 1 for a ray cast)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1
    };
};

// src: PC_PDB_2019 (hknpCollisionFilter, 0x18 bytes: hkReferencedObject, m_type at 0x10); the virtual functions in
// the order of the vtable of hknpPairCollisionFilter (0x142dd4248): filterBodyPairs, then the four isCollisionEnabled
// overloads, which VS2012 lays out in reverse declaration order (the layer overload is slot 8, +0x40)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput;

    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData,
                                    const hknpBody& body) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;

    hkUint8 m_type;   // 0x10 (hkEnum<hknpCollisionFilter::Type, unsigned char>)
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector, 0x20 bytes)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;                         // 0x08
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};

// src: PC_PDB_2019 (hknpQueryFilterData, 0x10 bytes)
struct hknpQueryFilterData
{
    hkUint16 m_materialId;                       // 0x0 (hknpMaterialId)
    hkPadSpu<unsigned int> m_collisionFilterInfo;      // 0x4
    hkPadSpu<unsigned __int64> m_userData;             // 0x8
};

// src: PC_PDB_2019 (hknpCollisionQuery: the filter, its data and the level of detail, before hknpRayCastQuery::m_ray)
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;   // 0x00
    hknpQueryFilterData m_filterData;                // 0x08
    hkUint8 m_levelOfDetail;                         // 0x18
};

// src: PC_PDB_2019 (hknpRayCastQuery, 0x60 bytes)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;                // 0x20
    hkUint32 m_flags;             // 0x50 (hkFlags<hkcdRayQueryFlags::Enum, unsigned int>)
};

// src: PC_PDB_2019 (hknpWorld, 0x6d0 bytes: hkReferencedObject, then m_shapeTagCodec at 0x638; the fields between are
// not used here)
class hknpWorld : public hkReferencedObject
{
public:
    hkUint8 pad_010[0x638 - 0x10];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0x638
};

// src: PC_PDB_2019 (hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>, 0x58 bytes: m_nodeManager, then m_rootNodeIdx
// at 0x20)
template <class KeyType, class IndexType, class AabbType>
class hknpHybridAabbTree
{
public:
    hkUint8 m_nodeManager[0x20];   // 0x00 (NodeManager: its layout is not used here)
    hkUint32 m_rootNodeIdx;        // 0x20
};

// src: PC_PDB_2019 (hknpTriangleShape derives from hknpConvexPolytopeShape; the Havok shape chain down to
// hkReferencedObject: only the reference count is used here)
class hknpShape : public hkReferencedObject
{
};

class hknpConvexShape : public hknpShape
{
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
};

class hknpCollisionQueryDispatcherBase;

// src: PC_PDB_2019 (hknpInplaceTriangleShape: an aligned buffer holding a hknpTriangleShape; its constructor is bound in the
// map at 0x14151ea40)
class hknpInplaceTriangleShape
{
public:
    explicit hknpInplaceTriangleShape(float radius);
    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }

    hkVector4f m_buffer[15];   // 0x00 (0xf0 bytes, 16-byte aligned)
};

// src: PC_PDB_2019 (hknpCollisionQueryContext: the dispatcher, the shape tag codec and the two triangles; the destructor
// releases the triangles unless they are external, as the kept RayCastVisitor destructor 0x141799b40 does)
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(NULL), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle),
          m_externallyAllocatedTriangles(1)
    {
    }

    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;               // 0x08
    hknpTriangleShape* m_queryTriangle;                     // 0x10
    hknpTriangleShape* m_targetTriangle;                    // 0x18
    hkUint32 m_externallyAllocatedTriangles;                // 0x20
};

namespace
{
struct RayCastVisitor;
}

struct hknpHybridBroadPhaseUtils   // src: PC_PDB_2019
{
    static void castRay(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, unsigned int rootIdx,
                        const hknpRayCastQuery& query, const hkcdRay& rayInTreeSpace,
                        const hknpWorld& world, RayCastVisitor& visitor,
                        hknpCollisionQueryCollector* collector);
};

namespace
{
struct RayCastVisitor   // src: symbol map (anonymous-namespace visitor of hknpHybridBroadPhase.cpp); fields: reasoned from the stores
{
    RayCastVisitor(const hknpRayCastQuery& query, const hkcdRay& rayInTreeSpace, const hknpBody* bodies,
                   hknpCollisionQueryCollector* collector)
        : m_triangleShape(0.0f),
          m_queryContext(NULL, m_triangleShape.getTriangleShape()),
          m_query(query),
          m_rayInTreeSpace(&rayInTreeSpace),
          m_bodies(bodies),
          m_collector(collector)
    {
        m_hitsOnlyOne = collector->m_hints & 1;
        m_rayOrigin = query.m_ray.m_origin;
        m_rayDirection = query.m_ray.m_direction;
    }

    ~RayCastVisitor()
    {
        if (!m_queryContext.m_externallyAllocatedTriangles)
        {
            m_queryContext.m_queryTriangle->removeReference();
            m_queryContext.m_targetTriangle->removeReference();
        }
    }

    hkVector4f m_rayOrigin;              // +0x00
    hkVector4f m_rayDirection;           // +0x10
    hkSimdFloat32 m_hitFraction;         // +0x20 (written by the tree walk)
    hkUint32 m_hitsOnlyOne;              // +0x30
    hknpInplaceTriangleShape m_triangleShape;   // +0x40
    hknpCollisionQueryContext m_queryContext;   // +0x130
    hknpRayCastQuery m_query;            // +0x160
    const hkcdRay* m_rayInTreeSpace;     // +0x1c0
    const hknpBody* m_bodies;            // +0x1c8
    hknpCollisionQueryCollector* m_collector;  // +0x1d0
};

}

class hknpBroadPhaseConfig;

// src: PC_PDB_2019 (hknpBroadPhase: no base class, a vtable only)
class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
};

// src: PC_PDB_2019 (hknpHybridBroadPhase, 0xa0 bytes: the fields up to m_numLayers)
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual ~hknpHybridBroadPhase();   // 0x14178a510
    virtual void castRay(const hknpRayCastQuery& query, const hknpBody* bodies, const hknpWorld& world,
                         const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;                    // 0x08
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* m_trees[8];       // 0x10
    hkBool m_isTreeVolatile[8];                                                 // 0x50
    hkBool m_isTreeDirty[8];                                                    // 0x58
    int m_numLayers;                                                            // 0x60
};

// src: PC_PDB_2019 0x14178c1d0
void hknpHybridBroadPhase::castRay(const hknpRayCastQuery& query, const hknpBody* bodies,
                                   const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil,
                                   hknpCollisionQueryCollector* collector) const
{
    hkVector4f startIntSpace;
    intSpaceUtil.transformPositionIntoIntSpace(query.m_ray.m_origin, startIntSpace);
    // Q14: the ray direction is copied into a local before the transform; the game multiplies the bit scale (held in a
    // register for both transforms) by the direction in memory, which a direct const reference does not give (10 rows)
    const hkVector4f rayDirection = query.m_ray.m_direction;
    hkVector4f dirIntSpace;
    intSpaceUtil.transformDirectionIntoIntSpace(rayDirection, dirIntSpace);

    // the body of hkcdRay::setOriginDirection (kept copy 0x14042fcf0: the direction, then the origin)
    hkcdRay rayIntSpace;
    hkcdRay_setDirection(dirIntSpace, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), &rayIntSpace);
    rayIntSpace.m_origin = startIntSpace;

    RayCastVisitor visitor(query, rayIntSpace, bodies, collector);
    visitor.m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec.val();

    for (hkUint8 layer = 0; layer < m_numLayers; ++layer)
    {
        if (query.m_filter == NULL ||
            query.m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, layer))
        {
            const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree = m_trees[layer];
            hknpHybridBroadPhaseUtils::castRay(tree, tree->m_rootNodeIdx,
                                               query, rayIntSpace, world, visitor, collector);
        }
    }
}
}   // namespace f4m_14178c1d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141793b30
// hknpHybridBroadPhaseUtils::castRay   hknphybridbroadphaseutils.cxx:1956
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141793b40 {
// src: PC_PDB_2019 0x141793b40 in hknpHybridBroadPhase.cpp
// Shared Havok type declarations and inline math follow the sibling 0x1415392d0 ray query.
// Local reconstruction of the hybrid tree and visitor fields is based on their observed offsets.
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141793b40 and 0x1415392d0 (shape query types).
class hknpWorld;
struct hknpCollisionDispatchType { enum Enum {}; };
struct hknpShapeType { enum Enum {}; };
struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        CLOSEST_POINTS = 4
    };
};
struct hkcdRayQueryFlags { enum Enum {}; };

class hkRefCountedProperties;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpShapeKeyMask;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpMaterialIdBaseDiscriminant {};
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum { IS_CONVEX_SHAPE = 1 };

    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const; // slot 4 (+0x20)
    virtual void vfn_5();
    virtual void vfn_6();
    virtual void vfn_7();
    virtual void vfn_8();
    virtual void vfn_9();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const; // slot 22 (+0xb0)

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(handle) {}
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    __forceinline void reset()
    {
        m_key = 0xffffffff;
        m_size = 0;
    }

    __forceinline hknpShapeKeyPath() { reset(); }

};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        // Q14: use literal scale components, matching the packed ones constant.
        m_shapeScale.set(1.0f, 1.0f, 1.0f, 1.0f);
        m_shapeScaleOffset.setZero();
    }
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};

    virtual ~hknpShapeTagCodec();
    virtual void overrideInitialFilterData(
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
    virtual void decode(
        unsigned short shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        unsigned int shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;

    hkEnum<Type, unsigned char> m_type;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    virtual ~hknpCollisionFilter();
    virtual void vfn_4();
    virtual void vfn_5();
    virtual void vfn_6();
    virtual bool isCollisionEnabled(
        hknpCollisionQueryType::Enum queryType,
        const hknpQueryFilterData& filterData,
        const hknpBody& body) const; // slot 7 (+0x38)
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void vfn_2();
    virtual void vfn_3();
    virtual bool hasHit() const; // slot 4 (+0x20)

    __forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155
struct __declspec(align(16)) hknpInplaceTriangleShape
{
    unsigned char m_buffer[240];
};

class hknpBody
{
public:
    hkTransformf m_transform;   // 0x0
    unsigned int m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    unsigned int m_id;   // 0x60
    unsigned int m_nextAttachedBodyId;   // 0x64
    unsigned int m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    unsigned char m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveList;   // 0x78
    unsigned short m_radiusOfComCenteredBoundingSphere;   // 0x7c
    unsigned char m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    unsigned long long m_motionToBodyRotation;   // 0x80
    unsigned long long m_userData;   // 0x88
};

namespace {
// src: PDB 1.10.155
struct __declspec(align(16)) RayCastVisitor
{
    hkVector4f m_rayStartPoint;   // 0x0
    hkVector4f m_rayDirection;   // 0x10
    hkSimdFloat32 m_hitFraction;   // 0x20
    unsigned int m_stopAtFirstHit;   // 0x30
    hknpInplaceTriangleShape m_targetTriangle;   // 0x40
    hknpCollisionQueryContext m_queryContext;   // 0x130
    hknpRayCastQuery m_targetQuery;   // 0x160
    const hkcdRay* m_rayInTreeSpace;   // 0x1c0
    const hknpBody* m_bodies;   // 0x1c8
    hknpCollisionQueryCollector* m_collector;   // 0x1d0
};
}

// src: PDB 1.10.155
template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
    enum { INVALID_IDX = 0x7fffffff };

    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };
        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        __declspec(align(16)) AabbType m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;

        bool isLeaf() const { return m_nodeData.m_childIdx[1] == INVALID_IDX; }
        unsigned int getChildIdx(int i) const { return m_nodeData.m_childIdx[i]; }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        __declspec(align(16)) AabbType m_aabbs[31];
    };

    struct NodeManager
    {
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

// src: PDB 1.10.155
class hknpHybridBroadPhaseUtils
{
public:
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;
    static void castRay(const Tree* tree, unsigned int rootIdx, const hknpRayCastQuery& query,
        const hkcdRay& rayInTreeSpace, const hknpWorld& world, RayCastVisitor& visitor,
        hknpCollisionQueryCollector* collector);

    // One vector per spatial component, with one AABB in each SIMD lane.
    struct Coordinates4 { hkVector4f x, y, z; };

    static __forceinline hkBool32 visitLeaf(const Tree::LeafData* leaf, RayCastVisitor& visitor);
    static __forceinline void traverse(const Tree* tree, unsigned int rootIdx,
        const hkcdRay& rayInTreeSpace, RayCastVisitor& visitor);
    static __forceinline void castShape(const hknpShape* shape, hknpCollisionQueryContext* context,
        const hknpRayCastQuery& query, const hknpQueryFilterData& filterData,
        const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* hitCollector);

    static __forceinline void loadFourAabbs(const hkAabb16* box,
        hkIntVector& aabb0, hkIntVector& aabb1, hkIntVector& aabb2, hkIntVector& aabb3)
    {
        aabb0.load<4>(reinterpret_cast<const hkUint32*>(&box[0]));
        aabb1.load<4>(reinterpret_cast<const hkUint32*>(&box[1]));
        aabb2.load<4>(reinterpret_cast<const hkUint32*>(&box[2]));
        aabb3.load<4>(reinterpret_cast<const hkUint32*>(&box[3]));
    }

    // Q14: nearest enters as a cutoff and returns the entry fraction for ordering the children.
    static __forceinline hkBool32 intersectAabb(const hkcdRay& rayInTreeSpace,
        const hkAabb& bounds, hkSimdFloat32& nearest)
    {
        const hkSimdFloat32 limit = nearest;
        hkAabb relative;
        relative.m_min.setSub(bounds.m_min, rayInTreeSpace.m_origin);
        relative.m_max.setSub(bounds.m_max, rayInTreeSpace.m_origin);
        hkVector4f ta; ta.setMul(relative.m_min, rayInTreeSpace.m_invDirection);
        hkVector4f tb; tb.setMul(relative.m_max, rayInTreeSpace.m_invDirection);
        hkVector4f low; low.setMin(ta, tb);
        hkVector4f high; high.setMax(ta, tb);
        nearest = low.horizontalMax<3>();
        hkSimdFloat32 farthest = high.horizontalMin<3>();
        nearest.setMax(nearest, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        farthest.setMin(farthest, limit);
        return nearest.isLessEqual(farthest);
    }
};

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK Common/Base/Monitor/hkMonitorStream.h:59-167
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    static __forceinline hkMonitorStream* getInstancePtr()
    {
        return hkMonitorStream__m_instance.getData();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline char* getCapacityMinus16() const { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() const { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }
};

static __forceinline void monitorEvent(hkMonitorStream* stream, const char* name)
{
    if (stream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* __restrict event =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->getEnd());
        event->m_commandAndMonitor = name;
        event->setTime();
        stream->setEnd(reinterpret_cast<char*>(event + 1));
    }
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdRay.inl:10-36
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

static __forceinline void hkcdRay_setOriginDirection(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, &ray);
    ray.m_origin = origin;
}

// The 16-bit limits are unsigned. The fourth word in each limit is a key, not a spatial coordinate.
static __forceinline void unpackAabb(const hkAabb16& volume, hkAabb& bounds)
{
    hkIntVector packed, lo, hi;
    packed.load<4>(reinterpret_cast<const hkUint32*>(&volume));
    lo.setConvertHeadU16ToU32(packed);
    hi.setConvertTailU16ToU32(packed);
    lo.convertS32ToF32(bounds.m_min);
    hi.convertS32ToF32(bounds.m_max);
}

__forceinline void hknpHybridBroadPhaseUtils::castShape(const hknpShape* shape, hknpCollisionQueryContext* context,
        const hknpRayCastQuery& query, const hknpQueryFilterData& filterData,
        const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* hitCollector)
{
    hkMonitorStream* stream = hkMonitorStream::getInstancePtr();
    monitorEvent(stream, "TtCastRay");
    hitCollector->m_earlyOutThreshold.setMin(hitCollector->m_earlyOutThreshold,
        query.m_ray.m_direction.getComponent<3>());

    shape->castRayImpl(context, query, filterData, targetInfo, hitCollector);

    monitorEvent(stream, "Et");
}

__forceinline hkBool32 hknpHybridBroadPhaseUtils::visitLeaf(const Tree::LeafData* leaf, RayCastVisitor& visitor)
{
    hknpShapeQueryInfo targetInfo;
    hknpQueryFilterData filterData;

    const int numAabbs = leaf->m_numAabbs;
    const int last = numAabbs - 4;

    // Start with the final four boxes, then scan full groups from the start.
    // The lane check skips boxes already visited when the count is not a multiple of four.
    int group = last > 0 ? last : 0;
    for (int scanned = 0; scanned < numAabbs; scanned += 4)
    {
        // Q14: pass the first packed box to the four-load helper before transposing the lanes.
        hkIntVector aabb0, aabb1, aabb2, aabb3;
        loadFourAabbs(&leaf->m_aabbs[group], aabb0, aabb1, aabb2, aabb3);
        hkIntVector min01; min01.setMergeHead16(aabb0, aabb1);
        hkIntVector min23; min23.setMergeHead16(aabb2, aabb3);
        hkIntVector minXY; minXY.setMergeHead32(min01, min23);
        hkIntVector minZK; minZK.setMergeTail32(min01, min23);
        hkIntVector iminX; iminX.setConvertHeadU16ToU32(minXY);
        Coordinates4 min; iminX.convertS32ToF32(min.x);
        hkIntVector iminY; iminY.setConvertTailU16ToU32(minXY);
        iminY.convertS32ToF32(min.y);
        hkIntVector iminZ; iminZ.setConvertHeadU16ToU32(minZK);
        iminZ.convertS32ToF32(min.z);

        hkIntVector max01; max01.setMergeTail16(aabb0, aabb1);
        hkIntVector max23; max23.setMergeTail16(aabb2, aabb3);
        hkIntVector maxXY; maxXY.setMergeHead32(max01, max23);
        hkIntVector maxZK; maxZK.setMergeTail32(max01, max23);
        hkIntVector imaxX; imaxX.setConvertHeadU16ToU32(maxXY);
        Coordinates4 max; imaxX.convertS32ToF32(max.x);
        hkIntVector imaxY; imaxY.setConvertTailU16ToU32(maxXY);
        imaxY.convertS32ToF32(max.y);
        hkIntVector imaxZ; imaxZ.setConvertHeadU16ToU32(maxZK);
        imaxZ.convertS32ToF32(max.z);

        const hkcdRay& treeRay = *visitor.m_rayInTreeSpace;
        Coordinates4 origin, tmin, tmax;
        origin.x.setBroadcast<0>(treeRay.m_origin);
        origin.y.setBroadcast<1>(treeRay.m_origin);
        origin.z.setBroadcast<2>(treeRay.m_origin);

        // Q14: subtract Y, X, Z in pairs, then scale minima and maxima separately.
        min.y.setSub(min.y, origin.y);
        max.y.setSub(max.y, origin.y);
        min.x.setSub(min.x, origin.x);
        max.x.setSub(max.x, origin.x);
        min.z.setSub(min.z, origin.z);
        max.z.setSub(max.z, origin.z);
        tmin.x.setMul(min.x, treeRay.m_invDirection.getComponent<0>());
        tmin.y.setMul(min.y, treeRay.m_invDirection.getComponent<1>());
        tmin.z.setMul(min.z, treeRay.m_invDirection.getComponent<2>());
        tmax.x.setMul(max.x, treeRay.m_invDirection.getComponent<0>());
        tmax.y.setMul(max.y, treeRay.m_invDirection.getComponent<1>());
        tmax.z.setMul(max.z, treeRay.m_invDirection.getComponent<2>());

        Coordinates4 lo; lo.x.setMin(tmin.x, tmax.x);
        lo.y.setMin(tmin.y, tmax.y);
        lo.z.setMin(tmin.z, tmax.z);
        Coordinates4 hi; hi.x.setMax(tmin.x, tmax.x);
        hi.y.setMax(tmin.y, tmax.y);
        hi.z.setMax(tmin.z, tmax.z);

        hkVector4f nearX, nearYZ, farX, farYZ, nearPlane, farPlane;
        nearX.setMax(lo.x, hkVector4f::getConstant<HK_QUADREAL_0>());
        nearYZ.setMax(lo.y, lo.z);
        hkVector4f limit;
        limit.setAll(visitor.m_hitFraction);
        farX.setMin(hi.x, limit);
        farYZ.setMin(hi.y, hi.z);
        nearPlane.setMax(nearX, nearYZ);
        farPlane.setMin(farX, farYZ);
        int mask = nearPlane.lessEqual(farPlane).getMask();

        if (mask != 0)
        {
            for (int lane = 0; lane < 4; mask >>= 1, ++lane)
            {
                if ((mask & 1) != 0 && lane < numAabbs - scanned)
                {
                    const hkAabb16* laneBox = &leaf->m_aabbs[group + lane];
                    const hknpBody* body = &visitor.m_bodies[
                        hkUlong(laneBox->m_key) | (unsigned(laneBox->m_key1) << 16)];

                    // Q14: the invalid broadphase ID is the unsigned value that wraps to zero.
                    if (body->m_broadPhaseId + 1u != 0 &&
                        (visitor.m_targetQuery.m_filter == 0 ||
                            visitor.m_targetQuery.m_filter->isCollisionEnabled(
                                hknpCollisionQueryType::RAY_CAST,
                                visitor.m_targetQuery.m_filterData, *body)))
                    {
                        hkVector4f origin;
                        origin._setTransformedInversePos(body->m_transform, visitor.m_rayStartPoint);
                        hkVector4f direction;
                        direction._setRotatedInverseDir(body->m_transform.getRotation(), visitor.m_rayDirection);
                        hkcdRay_setOriginDirection(visitor.m_targetQuery.m_ray, origin, direction, visitor.m_hitFraction);

                        // Q14: keep the shape and filter inputs local until the virtual codec call.
                        const hknpShape* shape = body->m_shape;
                        targetInfo.m_body = body;
                        targetInfo.m_rootShape = shape;
                        targetInfo.m_shapeToWorld = &body->m_transform;
                        targetInfo.m_shapeConvexRadius = shape->m_convexRadius;

                        filterData.m_materialId = body->m_materialId;
                        filterData.m_collisionFilterInfo = body->m_collisionFilterInfo;
                        filterData.m_userData = body->m_userData;
                        visitor.m_queryContext.m_shapeTagCodec->overrideInitialFilterData(
                            hknpCollisionQueryType::RAY_CAST, body, shape, &filterData);

                        castShape(shape, &visitor.m_queryContext, visitor.m_targetQuery,
                            filterData, targetInfo, visitor.m_collector);

                        visitor.m_hitFraction = visitor.m_collector->m_earlyOutThreshold;
                        if (visitor.m_stopAtFirstHit != 0 && visitor.m_collector->hasHit())
                            return true;
                    }
                }
            }
        }

        group = scanned;
    }
    return false;
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75 (slab test)
__forceinline void hknpHybridBroadPhaseUtils::traverse(const Tree* tree, unsigned int rootIdx,
    const hkcdRay& rayInTreeSpace, RayCastVisitor& visitor)
{
    if (tree->m_rootNodeIdx != Tree::INVALID_IDX)
    {
        hkInplaceArray<unsigned int, 128> stack;
        unsigned int nodeIdx = rootIdx;

        for (;;)
        {
            const Tree::Node* node = &tree->m_nodeManager.m_nodes[nodeIdx];
            if (!node->isLeaf())
            {
                const unsigned int child0 = node->getChildIdx(0);
                const unsigned int child1 = node->getChildIdx(1);
                const Tree::Node* node0 = &tree->m_nodeManager.m_nodes[child0];
                const Tree::Node* node1 = &tree->m_nodeManager.m_nodes[child1];

                hkAabb bounds0; unpackAabb(node0->m_volume, bounds0);
                hkAabb bounds1; unpackAabb(node1->m_volume, bounds1);
                hkSimdFloat32 near0 = visitor.m_hitFraction;
                const hkBool32 hit0 = intersectAabb(rayInTreeSpace, bounds0, near0);
                hkSimdFloat32 near1 = visitor.m_hitFraction;
                const hkBool32 hit1 = intersectAabb(rayInTreeSpace, bounds1, near1);

                if (hit0 & hit1)
                {
                    if (near0.isLess(near1))
                    {
                        nodeIdx = child0;
                        stack.pushBack(child1);
                    }
                    else
                    {
                        nodeIdx = child1;
                        stack.pushBack(child0);
                    }
                    continue;
                }
                if (hit0)
                {
                    nodeIdx = child0;
                    continue;
                }
                if (hit1)
                {
                    nodeIdx = child1;
                    continue;
                }
            }
            else
            {
                const Tree::LeafData* leaf = &tree->m_leafDatas[node->m_leafData.m_leafArrayIdx];
                if (visitLeaf(leaf, visitor))
                    return;
            }

            if (stack.getSize() == 0)
                break;
            nodeIdx = stack.back();
            stack.popBack();
        }
    }
}

// Walks the hybrid tree from rootIdx, queues the children whose 16-bit AABBs the ray can reach,
// and for a leaf tests its AABBs four at a time before handing each candidate body to its shape.
// src: PC_PDB_2019 0x141793b40
void hknpHybridBroadPhaseUtils::castRay(const Tree* tree, unsigned int rootIdx, const hknpRayCastQuery& query,
    const hkcdRay& rayInTreeSpace, const hknpWorld& world, RayCastVisitor& visitor,
    hknpCollisionQueryCollector* collector)
{
    visitor.m_hitFraction.setMin(query.m_ray.m_direction.getComponent<3>(), collector->m_earlyOutThreshold);

    traverse(tree, rootIdx, rayInTreeSpace, visitor);
}
}   // namespace f4m_141793b40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141795140
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::aabbCast<`anonymous namespace'::ShapeCastVisitor>   hknphybridaabbtree.inl:177
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141795150 {
// src: PC_PDB_2019 0x141795150; Havok 2014.1.0 SDK (hkcdIntersectRayAabb.inl, hkIntSpaceUtil.inl, hkcdRay.inl, hkMonitorStream.h, hkMonitorStream.inl, hkAabb16.inl, hkTransformf.inl)
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMonitorStream_m_instance; // hkMonitorStream__m_instance

struct hknpMaterialIdBaseDiscriminant {};
typedef hkHandle<hkUint16, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialId; // src: PC_PDB_2019

// Havok 2014.1.0 SDK: Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.inl:98-148
class hkIntSpaceUtil
{
public:
    static __forceinline void convertIntToFloatAabbIntSpace(const hkAabb16& aabbI, hkAabb& aabbOut) // hkIntSpaceUtil.inl:98
    {
        hkIntVector iZero; iZero.setZero();
        hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);

        hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);

        hkVector4f mi; iMi.convertS32ToF32(mi);
        hkVector4f ma; iMa.convertS32ToF32(ma);

        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }
};

// Havok 2014.1.0 SDK: Common/Base/Types/Geometry/Aabb16/hkAabb16.inl:28-31
static __forceinline void hkAabb16_getKey(const hkAabb16& aabb, hkUint32& key) // hkAabb16.inl:28
{
    key = (aabb.m_key1 << 16) | aabb.m_key;
}

// Havok 2014.1.0 SDK: Geometry/Internal/Types/hkcdRay.h:47, hkcdRay.inl:10-36
static __forceinline hkSimdFloat32 hkcdRay_getFraction(const hkcdRay& ray) // hkcdRay.h:47
{
    return ray.m_direction.getComponent<3>();
}

static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray) // hkcdRay.inl:10
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection; invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

static __forceinline void hkcdRay_setOriginDirection(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction) // hkcdRay.inl:32
{
    hkcdRay_setDirection(direction, fraction, &ray);
    ray.m_origin = origin;
}

// Havok 2014.1.0 SDK: Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-76,179-207
static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4fParameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut) // hkcdIntersectRayAabb.inl:14
{
    hkVector4f dNearTemp; dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;  dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;  dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdFloat32 fraction = *fractionInOut;

    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut) // hkcdIntersectRayAabb.inl:59
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

// Havok 2014.1.0 SDK: Common/Base/Monitor/hkMonitorStream.h + hkMonitorStream.inl
class hkMonitorStream
{
public:
    static inline hkMonitorStream* getInstancePtr() // hkMonitorStream.h:59
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    __forceinline char* getEnd() { return m_end.val(); } // hkMonitorStream.h:89
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); } // hkMonitorStream.h:92
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); } // hkMonitorStream.h:98
    __forceinline void setEnd(char* ptr) { m_end = ptr; } // hkMonitorStream.h:112

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime() // hkMonitorStream.inl:36,88
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };
};

class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {} // hkMonitorStream.inl:259
    __forceinline ~hkTimeFunctionHelper() // hkMonitorStream.inl:265
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};


// src: PC_PDB_2019 types for hknpPhysics
struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST = 1,
        SHAPE_CAST = 2
    };
};

class hknpWorld;
class hknpShape;
class hknpTriangleShape;
class hknpCollisionQueryDispatcherBase;
class hknpShapeKeyMask;
class hkRefCountedProperties;
struct hknpBodyIdBaseDiscriminant {};
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyId; // src: PC_PDB_2019
struct hknpBodyIdPair;
struct hknpCollisionResult;

struct hknpShapeKeyPath // src: PC_PDB_2019 (0x8)
{
    hkUint32 m_key;
    int m_size;

    // @f4-second-body 0x140069650
    inline void reset() // physics/hknptypes.inl:14
    {
        m_key = 0xffffffff;
        m_size = 0;
    }

    // @f4-second-body 0x1400650c0
    inline hknpShapeKeyPath() // physics/hknptypes.inl:20
    {
        reset();
    }
};

struct hknpQueryFilterData // src: PC_PDB_2019 (0x10)
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;

    // @f4-second-body 0x14001fa30
    inline hknpQueryFilterData() // query/hknpcollisionquery.inl:41
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    inline void setFromBody(const class hknpBody& body); // query/hknpcollisionquery.inl:53
};

__declspec(align(16)) class hknpBody // src: PC_PDB_2019 (0x90)
{
public:
    hkTransformf m_transform;                                // 0x00
    hkUint32 m_flags;                                        // 0x40
    hkUint32 m_collisionFilterInfo;                          // 0x44
    const hknpShape* m_shape;                                // 0x48
    hkAabb16 m_aabb;                                         // 0x50
    hknpBodyId m_id;                                         // 0x60
    hknpBodyId m_nextAttachedBodyId;                         // 0x64
    hkUint32 m_motionId;                                     // 0x68
    hkUint32 m_broadPhaseId;                                 // 0x6c
    hknpMaterialId m_materialId;                             // 0x70
    hkUint8 m_qualityId;                                     // 0x72
    hkUint8 m_timAngle;                                      // 0x73
    hkUint16 m_maxTimDistance;                               // 0x74
    hkUint16 m_maxContactDistance;                           // 0x76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;     // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;              // 0x7c
    hkUint8 m_spuFlags;                                      // 0x7e
    hkUint8 m_shapeSizeDiv16;                                // 0x7f
    hkUint64 m_motionToBodyRotation;                         // 0x80
    hkUint64 m_userData;                                     // 0x88
};

// @f4-second-body 0x140644730
inline void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
}

__declspec(align(16)) struct hknpShapeQueryInfo // src: PC_PDB_2019 (0x60)
{
    hkPadSpu<const hknpBody*> m_body;                 // 0x00
    hkPadSpu<const hknpShape*> m_rootShape;           // 0x08
    hkPadSpu<const hknpShape*> m_parentShape;         // 0x10
    hknpShapeKeyPath m_shapeKeyPath;                  // 0x18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;     // 0x20
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask; // 0x28
    hkPadSpu<float> m_shapeConvexRadius;              // 0x30
    hkPadSpu<hkBool32> m_shapeIsScaled;               // 0x34
    hkPadSpu<hkUint32> m_shapeScaleMode;              // 0x38
    hkVector4f m_shapeScale;                          // 0x40
    hkVector4f m_shapeScaleOffset;                    // 0x50

    // @f4-second-body 0x140237b10
    inline hknpShapeQueryInfo() // query/hknpcollisionquery.inl:64-74
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
        m_shapeConvexRadius = 0.0f;
    }

    // @f4-second-body 0x1400650e0
    inline hknpShapeQueryInfo(const hknpShapeQueryInfo* other) // query/hknpcollisionquery.inl:79
    {
        setFromInfo(*other);
    }

    // @f4-second-body 0x140069810
    inline void setFromInfo(const hknpShapeQueryInfo& other) // query/hknpcollisionquery.inl:85-95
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
};

class hknpCollisionFilter : public hkReferencedObject // src: PC_PDB_2019 (0x18)
{
public:
    enum Type {};
    struct FilterInput;

    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const = 0; // slot 4
    // MSVC places overloaded virtuals in reverse declaration order:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hkUint8) const = 0; // slot 8
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const = 0; // slot 7
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const = 0; // slot 6
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0; // slot 5

    hkEnum<Type, hkUint8> m_type;
};

class hknpShapeTagCodec : public hkReferencedObject // src: PC_PDB_2019 (0x18)
{
public:
    enum Type {};

    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, hknpQueryFilterData*) const; // slot 4

    hkEnum<Type, hkUint8> m_type;
};

struct hknpCollisionQuery // src: PC_PDB_2019 (0x20)
{
    hkPadSpu<hknpCollisionFilter*> m_filter; // 0x00
    hknpQueryFilterData m_filterData;        // 0x08
    hkUint8 m_levelOfDetail;                 // 0x18
};

__declspec(align(16)) struct hknpShapeCastQuery : public hknpCollisionQuery // src: PC_PDB_2019 (0x80 in the game)
{
    hkPadSpu<const hknpShape*> m_shape;      // 0x20
    hkcdRay m_ray;                           // 0x30
    hkPadSpu<float> m_accuracy;              // 0x60
    hkPadSpu<float> m_startTolerance;        // 0x64
    hkUint8 m_unknown68[8];                  // 0x68: the game's layout has m_body at 0x70 (this listing and 0x14179b0b0 copy 0x80 bytes; PC_PDB_2019 says 0x68)
    hkPadSpu<const hknpBody*> m_body;        // 0x70
};

struct hknpCollisionQueryContext // src: PC_PDB_2019 (0x28)
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkBool32 m_externallyAllocatedTriangles;
};

__declspec(align(16)) class hknpCollisionQueryCollector : public hkBaseObject // src: PC_PDB_2019 (0x20)
{
public:
    virtual void reset() = 0;                                        // slot 2
    virtual void addHit(const hknpCollisionResult&) = 0;             // slot 3
    virtual bool hasHit() const = 0;                                 // slot 4
    virtual int getNumHits() const = 0;                              // slot 5
    virtual const hknpCollisionResult* getHits() const = 0;          // slot 6

    int m_hints;                       // 0x08
    hkSimdFloat32 m_earlyOutThreshold; // 0x10
};

class hknpShape : public hkReferencedObject // src: PC_PDB_2019 (0x30)
{
public:
    hkUint16 m_flags;                                              // 0x10
    hkUint8 m_numShapeKeyBits;                                     // 0x12
    hkUint8 m_dispatchType;                                        // 0x13
    float m_convexRadius;                                          // 0x14
    hkUint64 m_userData;                                           // 0x18
    hkRefCountedProperties* m_properties;                          // 0x20
};

class hknpCollisionQueryDispatcherBase // src: PC_PDB_2019
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryShapeIsScaled, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startPointCollector) const;
};

// @f4-second-body 0x140254430
static inline void hknpShapeQueryInterface_setEOT(hkSimdFloat32Parameter fraction, hkSimdFloat32* eot) // shape/hknpshapequeryinterface.inl:16
{
    eot->setMin(*eot, fraction);
}

struct hknpShapeQueryInterface
{
    // @f4-second-body 0x14179bb90
    static __forceinline void castShape(
        hknpCollisionQueryContext* queryContext,
        const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape& targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startPointCollector) // shape/hknpshapequeryinterface.inl:129-162
    {
        hkMonitorStream* _timerStreamPtr129 = hkMonitorStream::getInstancePtr();
        if (_timerStreamPtr129->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr129->getEnd());
            h->m_commandAndMonitor = "TtCastShape";
            h->setTime();
            _timerStreamPtr129->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper _timerHelper129(_timerStreamPtr129);

        // Q14: the game copy-constructs this transform with the compiler's member-wise copy (its build has no user copy
        // constructor under HK_DISABLE_MATH_CONSTRUCTORS); the kit keeps the SDK's explicit one unless
        // HK_DISABLE_ALL_MATH_CONSTRUCTORS, which also strips hkVector4f(). Copy-assignment gives the game's member-wise copy.
        hkTransformf queryShapeToWorldFullTransform;
        queryShapeToWorldFullTransform = *queryShapeInfo.m_shapeToWorld;
        queryShapeToWorldFullTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld, query.m_ray.m_origin);

        hknpShapeQueryInfo queryShapeInfoWithFullTransform(&queryShapeInfo);
        queryShapeInfoWithFullTransform.m_shapeToWorld = &queryShapeToWorldFullTransform;

        hknpShapeQueryInterface_setEOT(hkcdRay_getFraction(query.m_ray), &collector->m_earlyOutThreshold);

        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);

        queryContext->m_dispatcher->castShape(queryContext, query, queryShapeInfoWithFullTransform, &targetShape, targetShapeFilterData,
            targetShapeInfo, queryToTarget, false, collector, startPointCollector);
    }
};

__declspec(align(16)) class hknpInplaceTriangleShape // src: PC_PDB_2019 (0xf0)
{
public:
    hkUint8 m_buffer[240];
};

template <typename NODE_IDX, typename LEAF_IDX, typename AABB_TYPE>
class hknpHybridAabbTree;

template <>
class hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> // src: PC_PDB_2019 (0x58)
{
public:
    enum { INVALID_NODE_IDX = 0x7fffffff };

    __declspec(align(16)) struct Node // 0x20
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };
        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        hkAabb16 m_volume;          // 0x00
        union
        {
            NodeDataType m_nodeData; // 0x10
            NodeLeafType m_leafData; // 0x10
        };
        int m_totalNumberOfLeafs;   // 0x18

        // @f4-second-body 0x14179db00
        inline bool isLeaf() const // hybrid/hknphybridaabbtree.h:63
        {
            return m_leafData.m_leafFlg == INVALID_NODE_IDX;
        }
    };

    __declspec(align(16)) struct LeafData // 0x200
    {
        int m_numAabbs;                          // 0x00
        unsigned int m_age;                      // 0x04
        __declspec(align(16)) hkAabb16 m_aabbs[31]; // 0x10
    };

    class NodeManager // 0x20
    {
    public:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;

        // @f4-second-body 0x14179d530
        inline const Node* getNode(unsigned int idx) const // hybrid/hknphybridaabbtree.inl:416
        {
            return &m_nodes[idx];
        }
    };

    // @f4-second-body 0x14179d520
    inline const Node* getNode(unsigned int idx) const // hybrid/hknphybridaabbtree.h:70
    {
        return m_nodeManager.getNode(idx);
    }

    template <typename VISITOR>
    static void aabbCast(
        const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
        unsigned int rootNodeIdx,
        const hkcdRay& rayInTreeSpace,
        const hkVector4f& halfExtentInTreeSpace,
        VISITOR& visitor);

    NodeManager m_nodeManager;                                       // 0x00
    unsigned int m_rootNodeIdx;                                      // 0x20
    int m_numLeaves;                                                 // 0x24
    int m_numObjects;                                                // 0x28
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;         // 0x30
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx; // 0x40
    int m_numObjPerLeaf;                                             // 0x50
};

namespace {

__declspec(align(16)) struct ShapeCastVisitor // src: PC_PDB_2019 (0x350)
{
    hkVector4f m_queryStartPoint;                  // 0x000
    hkVector4f m_queryDirection;                   // 0x010
    hkVector4f m_halfExtentInTreeSpace;            // 0x020
    hkSimdFloat32 m_hitFraction;                   // 0x030
    hknpInplaceTriangleShape m_queryTriangle;      // 0x040
    hknpInplaceTriangleShape m_targetTriangle;     // 0x130
    hknpCollisionQueryContext m_queryContext;      // 0x220
    hknpShapeCastQuery m_localQuery;               // 0x250
    const hkcdRay& m_rayInTreeSpace;               // 0x2d0
    const hknpBody* m_bodies;                      // 0x2d8
    hknpCollisionQueryCollector* m_collector;      // 0x2e0
    hknpCollisionQueryCollector* m_startCollector; // 0x2e8
    hknpShapeQueryInfo m_queryShapeInfo;           // 0x2f0

    // @f4-second-body 0x1417a06e0
    __forceinline void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leaf) // hybrid/hknphybridbroadphaseutils.cxx:2251
    {
        hknpShapeQueryInfo targetShapeInfo;
        hknpQueryFilterData targetShapeFilterData;

        int numAabbs = leaf.m_numAabbs;
        for (int i = 0; i < numAabbs; i++)
        {
            const hkAabb16& aabb = leaf.m_aabbs[i];
            hkAabb nodeAabbInTreeSpace;
            hkIntSpaceUtil::convertIntToFloatAabbIntSpace(aabb, nodeAabbInTreeSpace);
            nodeAabbInTreeSpace.m_min.sub(m_halfExtentInTreeSpace);
            nodeAabbInTreeSpace.m_max.add(m_halfExtentInTreeSpace);

            hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
            if (!hkcdIntersectRayAabb(m_rayInTreeSpace, nodeAabbInTreeSpace, &fraction))
            {
                continue;
            }

            unsigned int targetBodyId;
            hkAabb16_getKey(aabb, targetBodyId);
            const hknpBody* body = &m_bodies[targetBodyId];

            const hknpBody* queryBody = m_localQuery.m_body;
            if (queryBody && body->m_id == queryBody->m_id)
            {
                continue;
            }

            if (m_localQuery.m_filter)
            {
                if (queryBody && !m_localQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, queryBody->m_id, body->m_id))
                {
                    continue;
                }
                if (!m_localQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, m_localQuery.m_filterData, *body))
                {
                    continue;
                }
            }

            hkVector4f queryStartTargetSpace;
            queryStartTargetSpace._setTransformedInversePos(body->m_transform, m_queryStartPoint);
            hkVector4f queryDirTargetSpace;
            queryDirTargetSpace._setRotatedInverseDir(body->m_transform.getRotation(), m_queryDirection);
            hkcdRay_setOriginDirection(m_localQuery.m_ray, queryStartTargetSpace, queryDirTargetSpace, m_hitFraction);

            const hknpShape* targetShape = body->m_shape;
            targetShapeFilterData.setFromBody(*body);
            m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST, body, targetShape, &targetShapeFilterData);

            targetShapeInfo.m_rootShape = targetShape;
            targetShapeInfo.m_body = body;
            targetShapeInfo.m_shapeToWorld = &body->m_transform;
            targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

            hknpShapeQueryInterface::castShape(&m_queryContext, m_localQuery, m_queryShapeInfo, *targetShape, targetShapeFilterData, targetShapeInfo, m_collector, m_startCollector);

            m_hitFraction = m_collector->m_earlyOutThreshold;
        }
    }
};

} // anonymous namespace

// src: PC_PDB_2019 0x141795150
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::aabbCast<ShapeCastVisitor>(
    const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
    unsigned int rootNodeIdx,
    const hkcdRay& rayInTreeSpace,
    const hkVector4f& halfExtentInTreeSpace,
    ShapeCastVisitor& visitor)
{
    if (tree->m_rootNodeIdx == INVALID_NODE_IDX)
    {
        return;
    }

    hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootNodeIdx;

    while (true)
    {
        const Node* node = tree->getNode(iIdx);
        if (!node->isLeaf())
        {
            unsigned int iIdx0 = node->m_nodeData.m_childIdx[0];
            unsigned int iIdx1 = node->m_nodeData.m_childIdx[1];

            const Node* node0 = tree->getNode(iIdx0);
            const Node* node1 = tree->getNode(iIdx1);

            hkAabb nodeVolume0;
            hkAabb nodeVolume1;
            hkIntSpaceUtil::convertIntToFloatAabbIntSpace(node0->m_volume, nodeVolume0);
            hkIntSpaceUtil::convertIntToFloatAabbIntSpace(node1->m_volume, nodeVolume1);
            nodeVolume0.m_min.sub(halfExtentInTreeSpace);
            nodeVolume0.m_max.add(halfExtentInTreeSpace);
            nodeVolume1.m_min.sub(halfExtentInTreeSpace);
            nodeVolume1.m_max.add(halfExtentInTreeSpace);

            hkSimdFloat32 fraction0 = visitor.m_hitFraction;
            hkSimdFloat32 fraction1 = visitor.m_hitFraction;
            hkBool32 intersect0 = hkcdIntersectRayAabb(rayInTreeSpace, nodeVolume0, &fraction0);
            hkBool32 intersect1 = hkcdIntersectRayAabb(rayInTreeSpace, nodeVolume1, &fraction1);

            if (intersect0 & intersect1)
            {
                if (fraction0 < fraction1)
                {
                    iIdx = iIdx0;
                    stack.pushBack(iIdx1);
                }
                else
                {
                    iIdx = iIdx1;
                    stack.pushBack(iIdx0);
                }
                continue;
            }
            else if (intersect0)
            {
                iIdx = iIdx0;
                continue;
            }
            else if (intersect1)
            {
                iIdx = iIdx1;
                continue;
            }
        }
        else
        {
            const LeafData* leaf = &tree->m_leafDatas[node->m_leafData.m_leafArrayIdx];
            visitor.visit(*leaf);
        }

        if (stack.isEmpty())
        {
            break;
        }
        iIdx = stack.back();
        stack.popBack();
    }
}
}   // namespace f4m_141795150
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141795a80
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::castRay<`anonymous namespace'::RayCastVisitor>   hknphybridaabbtree.inl:79
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141795a90 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141795a90, hknpHybridBroadPhase.cpp.
// Query and body declarations follow the related casts at 0x141793b40 and 0x1415392d0.
// Only the virtual slots reached by this query are named below.
struct hknpCollisionDispatchType { enum Enum {}; };
struct hknpShapeType { enum Enum {}; };
struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        CLOSEST_POINTS = 4
    };
};
struct hkcdRayQueryFlags { enum Enum {}; };

class hkRefCountedProperties;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpMaterialIdBaseDiscriminant {};
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum { IS_CONVEX_SHAPE = 1 };

    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const; // slot 4 (+0x20)
    virtual void vfn_5();
    virtual void vfn_6();
    virtual void vfn_7();
    virtual void vfn_8();
    virtual void vfn_9();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const; // slot 22 (+0xb0)

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(handle) {}
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    __forceinline void reset()
    {
        m_key = 0xffffffff;
        m_size = 0;
    }

    __forceinline hknpShapeKeyPath() { reset(); }
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        // Q14: Four literal ones use the packed unit constant for the unscaled query.
        m_shapeScale.set(1.0f, 1.0f, 1.0f, 1.0f);
        m_shapeScaleOffset.setZero();
    }
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};

    virtual ~hknpShapeTagCodec();
    virtual void overrideInitialFilterData(
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
    virtual void decode(
        unsigned short shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        unsigned int shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;

    hkEnum<Type, unsigned char> m_type;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    virtual ~hknpCollisionFilter();
    virtual void vfn_4();
    virtual void vfn_5();
    virtual void vfn_6();
    virtual bool isCollisionEnabled(
        hknpCollisionQueryType::Enum queryType,
        const hknpQueryFilterData& filterData,
        const hknpBody& body) const; // slot 7 (+0x38)
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void vfn_2();
    virtual void vfn_3();
    virtual bool hasHit() const; // slot 4 (+0x20)

    __forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 1.10.155
struct __declspec(align(16)) hknpInplaceTriangleShape
{
    unsigned char m_buffer[240];
};

class hknpBody
{
public:
    hkTransformf m_transform;   // 0x0
    unsigned int m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    unsigned int m_id;   // 0x60
    unsigned int m_nextAttachedBodyId;   // 0x64
    unsigned int m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    unsigned char m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveList;   // 0x78
    unsigned short m_radiusOfComCenteredBoundingSphere;   // 0x7c
    unsigned char m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    unsigned long long m_motionToBodyRotation;   // 0x80
    unsigned long long m_userData;   // 0x88
};

namespace {
// src: PC_PDB_2019 1.10.155
struct __declspec(align(16)) RayCastVisitor
{
    hkVector4f m_rayStartPoint;   // 0x0
    hkVector4f m_rayDirection;   // 0x10
    hkSimdFloat32 m_hitFraction;   // 0x20
    unsigned int m_stopAtFirstHit;   // 0x30
    hknpInplaceTriangleShape m_targetTriangle;   // 0x40
    hknpCollisionQueryContext m_queryContext;   // 0x130
    hknpRayCastQuery m_targetQuery;   // 0x160
    const hkcdRay* m_rayInTreeSpace;   // 0x1c0
    const hknpBody* m_bodies;   // 0x1c8
    hknpCollisionQueryCollector* m_collector;   // 0x1d0
};
}

// src: PC_PDB_2019 1.10.155
template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
    enum { INVALID_IDX = 0x7fffffff };

    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };
        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        __declspec(align(16)) AabbType m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;

        bool isLeaf() const { return m_nodeData.m_childIdx[1] == INVALID_IDX; }
        unsigned int getChildIdx(int i) const { return m_nodeData.m_childIdx[i]; }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        __declspec(align(16)) AabbType m_aabbs[31];
    };

    struct NodeManager
    {
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;

    template <typename Visitor>
    static void castRay(const hknpHybridAabbTree* tree, KeyType rootNodeIdx,
        const hkcdRay& rayInTreeSpace, Visitor& visitor);
};

// Inline helpers for the broad-phase visitor shared with 0x141793b40.
class hknpHybridBroadPhaseUtils
{
public:
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;

    // Each vector holds one axis for four adjacent boxes.
    struct Coordinates4 { hkVector4f x, y, z; };

    static __forceinline hkBool32 visitLeaf(const Tree::LeafData* leaf, RayCastVisitor& visitor);
    static __forceinline void castShape(const hknpShape* shape, hknpCollisionQueryContext* context,
        const hknpRayCastQuery& query, const hknpQueryFilterData& filterData,
        const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* hitCollector);
    static __forceinline hkBool32 visitBody(RayCastVisitor& visitor, const hkAabb16* laneBox,
        hknpShapeQueryInfo& targetInfo, hknpQueryFilterData& filterData);
    static __forceinline void fillInfo(hknpShapeQueryInfo& targetInfo, const hknpBody* body, const hknpShape* shape);

    // Q14: Load one contiguous group before transposing its packed limits.
    static __forceinline void loadFourAabbs(const hkAabb16* box,
        hkIntVector& aabb0, hkIntVector& aabb1, hkIntVector& aabb2, hkIntVector& aabb3)
    {
        aabb0.load<4>(reinterpret_cast<const hkUint32*>(&box[0]));
        aabb1.load<4>(reinterpret_cast<const hkUint32*>(&box[1]));
        aabb2.load<4>(reinterpret_cast<const hkUint32*>(&box[2]));
        aabb3.load<4>(reinterpret_cast<const hkUint32*>(&box[3]));
    }
};

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK Common/Base/Monitor/hkMonitorStream.h:59-167
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    static __forceinline hkMonitorStream* getInstancePtr()
    {
        return hkMonitorStream__m_instance.getData();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline char* getCapacityMinus16() const { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() const { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }
};

static __forceinline void monitorEvent(hkMonitorStream* stream, const char* name)
{
    if (stream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* __restrict event =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->getEnd());
        event->m_commandAndMonitor = name;
        event->setTime();
        stream->setEnd(reinterpret_cast<char*>(event + 1));
    }
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdRay.inl:10-36
static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction,
    hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

static __forceinline void hkcdRay_setOriginDirection(hkcdRay& ray,
    hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, &ray);
    ray.m_origin = origin;
}

// The fourth lane of each packed endpoint contains part of the body key.
static __forceinline void unpackAabb(const hkAabb16& volume, hkAabb& bounds)
{
    hkIntVector packed, lo, hi;
    packed.load<4>(reinterpret_cast<const hkUint32*>(&volume));
    lo.setConvertHeadU16ToU32(packed);
    hi.setConvertTailU16ToU32(packed);
    lo.convertS32ToF32(bounds.m_min);
    hi.convertS32ToF32(bounds.m_max);
}

__forceinline void hknpHybridBroadPhaseUtils::castShape(const hknpShape* shape, hknpCollisionQueryContext* context,
    const hknpRayCastQuery& query, const hknpQueryFilterData& filterData,
    const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* hitCollector)
{
    hkMonitorStream* stream = hkMonitorStream::getInstancePtr();
    monitorEvent(stream, "TtCastRay");
    hitCollector->m_earlyOutThreshold.setMin(hitCollector->m_earlyOutThreshold,
        query.m_ray.m_direction.getComponent<3>());

    shape->castRayImpl(context, query, filterData, targetInfo, hitCollector);

    monitorEvent(stream, "Et");
}

__forceinline hkBool32 hknpHybridBroadPhaseUtils::visitBody(RayCastVisitor& visitor, const hkAabb16* laneBox,
    hknpShapeQueryInfo& targetInfo, hknpQueryFilterData& filterData)
{
    // The low and high halves of the body index are in the two W lanes.
    const hknpBody* body = &visitor.m_bodies[
        hkUlong(laneBox->m_key) | (unsigned(laneBox->m_key1) << 16)];

    if (body->m_broadPhaseId + 1u != 0 &&
        (visitor.m_targetQuery.m_filter == 0 ||
            visitor.m_targetQuery.m_filter->isCollisionEnabled(
                hknpCollisionQueryType::RAY_CAST,
                visitor.m_targetQuery.m_filterData, *body)))
    {
        hkVector4f origin;
        origin._setTransformedInversePos(body->m_transform, visitor.m_rayStartPoint);
        hkVector4f direction;
        direction._setRotatedInverseDir(body->m_transform.getRotation(), visitor.m_rayDirection);
        hkcdRay_setOriginDirection(visitor.m_targetQuery.m_ray, origin, direction, visitor.m_hitFraction);

        const hknpShape* shape = body->m_shape;
        fillInfo(targetInfo, body, shape);
        filterData.m_materialId = body->m_materialId;
        filterData.m_collisionFilterInfo = body->m_collisionFilterInfo;
        filterData.m_userData = body->m_userData;
        visitor.m_queryContext.m_shapeTagCodec->overrideInitialFilterData(
            hknpCollisionQueryType::RAY_CAST, body, shape, &filterData);

        castShape(shape, &visitor.m_queryContext, visitor.m_targetQuery,
            filterData, targetInfo, visitor.m_collector);

        visitor.m_hitFraction = visitor.m_collector->m_earlyOutThreshold;
        if (visitor.m_stopAtFirstHit != 0 && visitor.m_collector->hasHit())
            return true;
    }

    return false;
}

__forceinline void hknpHybridBroadPhaseUtils::fillInfo(hknpShapeQueryInfo& targetInfo, const hknpBody* body, const hknpShape* shape)
{
    targetInfo.m_body = body;
    targetInfo.m_rootShape = shape;
    targetInfo.m_shapeToWorld = &body->m_transform;
    targetInfo.m_shapeConvexRadius = shape->m_convexRadius;
}

__forceinline hkBool32 hknpHybridBroadPhaseUtils::visitLeaf(const Tree::LeafData* leaf, RayCastVisitor& visitor)
{
    hknpShapeQueryInfo targetInfo;
    hknpQueryFilterData filterData;

    const int numAabbs = leaf->m_numAabbs;
    // Start with the final group. Then scan from zero, masking the overlap
    // on the last iteration so that each active box is visited exactly once.
    const int last = numAabbs - 4;
    int group = last > 0 ? last : 0;
    for (int scanned = 0; scanned < numAabbs; scanned += 4)
    {
        hkIntVector aabb0, aabb1, aabb2, aabb3;
        loadFourAabbs(&leaf->m_aabbs[group], aabb0, aabb1, aabb2, aabb3);

        // Transpose packed 16-bit lower and upper corners into XYZ vectors.
        hkIntVector min01;
        min01.setMergeHead16(aabb0, aabb1);
        hkIntVector min23;
        min23.setMergeHead16(aabb2, aabb3);
        hkIntVector minXY;
        minXY.setMergeHead32(min01, min23);
        hkIntVector minZK;
        minZK.setMergeTail32(min01, min23);
        hkIntVector iminX;
        iminX.setConvertHeadU16ToU32(minXY);
        Coordinates4 min;
        iminX.convertS32ToF32(min.x);
        hkIntVector iminY;
        iminY.setConvertTailU16ToU32(minXY);
        iminY.convertS32ToF32(min.y);
        hkIntVector iminZ;
        iminZ.setConvertHeadU16ToU32(minZK);
        iminZ.convertS32ToF32(min.z);

        hkIntVector max01;
        max01.setMergeTail16(aabb0, aabb1);
        hkIntVector max23;
        max23.setMergeTail16(aabb2, aabb3);
        hkIntVector maxXY;
        maxXY.setMergeHead32(max01, max23);
        hkIntVector maxZK;
        maxZK.setMergeTail32(max01, max23);
        hkIntVector imaxX;
        imaxX.setConvertHeadU16ToU32(maxXY);
        Coordinates4 max;
        imaxX.convertS32ToF32(max.x);
        hkIntVector imaxY;
        imaxY.setConvertTailU16ToU32(maxXY);
        imaxY.convertS32ToF32(max.y);
        hkIntVector imaxZ;
        imaxZ.setConvertHeadU16ToU32(maxZK);
        imaxZ.convertS32ToF32(max.z);

        const hkcdRay& treeRay = *visitor.m_rayInTreeSpace;
        Coordinates4 origin, tmin, tmax;
        origin.x.setBroadcast<0>(treeRay.m_origin);
        origin.y.setBroadcast<1>(treeRay.m_origin);
        origin.z.setBroadcast<2>(treeRay.m_origin);

        // Q14: Subtract in Y, X, Z pairs. Scale in XYZ order using the ray components.
        min.y.setSub(min.y, origin.y);
        max.y.setSub(max.y, origin.y);
        min.x.setSub(min.x, origin.x);
        max.x.setSub(max.x, origin.x);
        min.z.setSub(min.z, origin.z);
        max.z.setSub(max.z, origin.z);

        tmin.x.setMul(min.x, treeRay.m_invDirection.getComponent<0>());
        tmin.y.setMul(min.y, treeRay.m_invDirection.getComponent<1>());
        tmin.z.setMul(min.z, treeRay.m_invDirection.getComponent<2>());
        tmax.x.setMul(max.x, treeRay.m_invDirection.getComponent<0>());
        tmax.y.setMul(max.y, treeRay.m_invDirection.getComponent<1>());
        tmax.z.setMul(max.z, treeRay.m_invDirection.getComponent<2>());

        Coordinates4 lo;
        lo.x.setMin(tmin.x, tmax.x);
        lo.y.setMin(tmin.y, tmax.y);
        lo.z.setMin(tmin.z, tmax.z);
        Coordinates4 hi;
        hi.x.setMax(tmin.x, tmax.x);
        hi.y.setMax(tmin.y, tmax.y);
        hi.z.setMax(tmin.z, tmax.z);

        // Intersect all three slab intervals with [0, hitFraction].
        hkVector4f nearX, nearYZ, farX, farYZ, nearPlane, farPlane;
        nearX.setMax(lo.x, hkVector4f::getConstant<HK_QUADREAL_0>());
        nearYZ.setMax(lo.y, lo.z);
        hkVector4f limit;
        limit.setAll(visitor.m_hitFraction);
        farX.setMin(hi.x, limit);
        farYZ.setMin(hi.y, hi.z);
        nearPlane.setMax(nearX, nearYZ);
        farPlane.setMin(farX, farYZ);
        int mask = nearPlane.lessEqual(farPlane).getMask();

        if (mask != 0)
        {
            for (int lane = 0; lane < 4; mask >>= 1, ++lane)
            {
                if ((mask & 1) != 0 && lane < numAabbs - scanned)
                {
                    const hkAabb16* laneBox = &leaf->m_aabbs[group + lane];
                    if (visitBody(visitor, laneBox, targetInfo, filterData))
                        return true;
                }
            }
        }

        group = scanned;
    }
    return false;
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75
// Q14: Pass the current limit by value and keep the entry fraction as the output.
// The two child tests share a limit until one of the leaves updates the visitor.
static __forceinline hkBool32 intersectAabb(const hkcdRay& rayInTreeSpace, const hkAabb& bounds,
    hkSimdFloat32 limit, hkSimdFloat32& nearest)
{
    hkAabb relative;
    relative.m_min.setSub(bounds.m_min, rayInTreeSpace.m_origin);
    relative.m_max.setSub(bounds.m_max, rayInTreeSpace.m_origin);
    hkVector4f ta;
    ta.setMul(relative.m_min, rayInTreeSpace.m_invDirection);
    hkVector4f tb;
    tb.setMul(relative.m_max, rayInTreeSpace.m_invDirection);
    hkVector4f low;
    low.setMin(ta, tb);
    hkVector4f high;
    high.setMax(ta, tb);
    nearest = low.horizontalMax<3>();
    hkSimdFloat32 farthest = high.horizontalMin<3>();
    nearest.setMax(nearest, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farthest.setMin(farthest, limit);
    return nearest.isLessEqual(farthest);
}

// src: PC_PDB_2019 0x141795a90
// Visit the nearer child first. The explicit stack holds deferred nodes while
// the visitor tightens the ray interval or asks to stop after the first hit.
template <>
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::castRay<RayCastVisitor>(
    const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
    unsigned int rootNodeIdx, const hkcdRay& rayInTreeSpace, RayCastVisitor& visitor)
{
    if (tree->m_rootNodeIdx != INVALID_IDX)
    {
        hkInplaceArray<unsigned int, 128> stack;
        unsigned int nodeIdx = rootNodeIdx;

        for (;;)
        {
            const Node* node = &tree->m_nodeManager.m_nodes[nodeIdx];
            if (!node->isLeaf())
            {
                const unsigned int child0 = node->getChildIdx(0);
                const unsigned int child1 = node->getChildIdx(1);
                const Node* node0 = &tree->m_nodeManager.m_nodes[child0];
                const Node* node1 = &tree->m_nodeManager.m_nodes[child1];

                hkAabb bounds0;
                unpackAabb(node0->m_volume, bounds0);
                hkAabb bounds1;
                unpackAabb(node1->m_volume, bounds1);
                hkSimdFloat32 near0;
                const hkBool32 hit0 = intersectAabb(rayInTreeSpace, bounds0, visitor.m_hitFraction, near0);
                hkSimdFloat32 near1;
                const hkBool32 hit1 = intersectAabb(rayInTreeSpace, bounds1, visitor.m_hitFraction, near1);

                if (hit0 & hit1)
                {
                    if (near0.isLess(near1))
                    {
                        nodeIdx = child0;
                        stack.pushBack(child1);
                    }
                    else
                    {
                        nodeIdx = child1;
                        stack.pushBack(child0);
                    }
                    continue;
                }
                if (hit0)
                {
                    nodeIdx = child0;
                    continue;
                }
                if (hit1)
                {
                    nodeIdx = child1;
                    continue;
                }
            }
            else
            {
                const LeafData* leaf = &tree->m_leafDatas[node->m_leafData.m_leafArrayIdx];
                if (hknpHybridBroadPhaseUtils::visitLeaf(leaf, visitor))
                    break;
            }

            if (stack.getSize() == 0)
                break;
            nodeIdx = stack.back();
            stack.popBack();
        }
    }
}
}   // namespace f4m_141795a90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14179b0a0
// hknpHybridBroadPhaseUtils::castShape   hknphybridbroadphaseutils.cxx:2349
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14179b0b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    // Each timestamp advances the stream by one complete timer command.
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct Node {
        Bounds m_volume;
        int m_children[2];
        int m_totalNumberOfLeafs, m_parent;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        __declspec(align(16)) Bounds m_aabbs[31];
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    template <class Visitor>
    static void aabbCast(const hknpHybridAabbTree *, unsigned, const hkcdRay &, const hkVector4f &,
                         Visitor &);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    hknpMaterialId m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    void setFromBody(const hknpBody &body) {
        m_materialId = body.m_materialId;
        m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_userData = body.m_userData;
    }
    hknpQueryFilterData()
        : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQueryType {
    enum Enum { CAST_SHAPE = 2 };
};
class hknpWorld;
struct hknpBodyIdPair;
class hknpCollisionFilter : public hkReferencedObject {
  public:
    struct FilterInput;
    virtual int filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &,
                                    const hknpBody &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput &,
                                    const FilterInput &) const;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
extern const __m128 DAT_142c4b200;
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
    hkPadSpu<const hknpBody *> m_body;
    static __forceinline void setOriginDirection(hkcdRay &m_ray, const hkVector4f &start,
                                                 const hkVector4f &direction, const hkSimdFloat32 &fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction, fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        const hkVector4Comparison zero = dir.equalZero();
        hkVector4f reciprocal, limit;
        reciprocal.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(dir);
        limit.m_quad = DAT_142c4b200;
        limit.setFlipSign(limit, dir);
        inv.setSelect(zero, limit, reciprocal);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_ray.m_direction = dir;
        m_ray.m_invDirection = inv;
        m_ray.m_origin = start;
    }
};
class hknpShapeTagCodec : public hkReferencedObject {
  public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *,
                                           hknpQueryFilterData *) const;
};
class hknpCollisionQueryDispatcherBase;
class hknpWorld {
  public:
    char m_worldState[0x200];
    const hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
    char m_simulationState[0x638 - 0x208];
    const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpInplaceTriangleShape {
    __declspec(align(16)) unsigned char m_buffer[240];

  public:
    hknpInplaceTriangleShape(float radius);
    hkReferencedObject *getTriangle() { return reinterpret_cast<hkReferencedObject *>(m_buffer); }
};
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hkReferencedObject *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
    hknpCollisionQueryContext(hkReferencedObject *query, hkReferencedObject *target)
        : m_queryTriangle(query), m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    // The query copies each pointer at native width and loads the radius separately.
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape, m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
    }
    hknpShapeQueryInfo() {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape : public hkReferencedObject {
  public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
};
extern void hknpCollisionQueryDispatcherBase_castShape(const hknpCollisionQueryDispatcherBase *, hknpCollisionQueryContext *,
                          const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *,
                          const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool,
                          hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
class hknpShapeQueryInterface {
  public:
    static __forceinline void
    castShape(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
              const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
              const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
              hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector) {
        hkMonitorStream &monitor = hkMonitorStream::getInstance();
        monitor.timer("TtCastShape");
        hkTransformf queryShapeToWorldFullTransform;
        queryShapeToWorldFullTransform = *queryShapeInfo.m_shapeToWorld;
        queryShapeToWorldFullTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld,
                                                                           query.m_ray.m_origin);
        hknpShapeQueryInfo queryShapeInfoWithFullTransform(queryShapeInfo);
        queryShapeInfoWithFullTransform.m_shapeToWorld = &queryShapeToWorldFullTransform;
        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
                                              query.m_ray.m_direction.getComponent<3>());
        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
        hknpCollisionQueryDispatcherBase_castShape(queryContext->m_dispatcher, queryContext, query, queryShapeInfoWithFullTransform,
                      &targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, false, collector,
                      startCollector);
        monitor.timer(DAT_142c630d0);
    }
};

static __forceinline void convertIntToFloatAabbIntSpace(const hkAabb16 &box, hkAabb &bounds) {
    hkIntVector packed, lo, hi;
    packed.load<4>(reinterpret_cast<const unsigned *>(&box));
    lo.setConvertLowerU16ToU32(packed);
    hi.setConvertUpperU16ToU32(packed);
    lo.convertS32ToF32(bounds.m_min);
    hi.convertS32ToF32(bounds.m_max);
}

static __forceinline hkBool32 clipSlabs(const hkVector4f &inv, const hkAabb &offsets,
                                        const hkSimdFloat32 &limit, hkSimdFloat32 &fraction) {
    hkVector4f low, high, nearT, farT;
    low.setMul(offsets.m_min, inv);
    high.setMul(offsets.m_max, inv);
    nearT.setMin(low, high);
    farT.setMax(low, high);
    hkSimdFloat32 start = nearT.horizontalMax<3>();
    hkSimdFloat32 end = farT.horizontalMin<3>();
    start.setMax(start, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    end.setMin(end, limit);
    fraction = start;
    return start.isLessEqual(end);
}

static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay &ray, const hkAabb &bounds,
                                                   const hkSimdFloat32 &limit, hkSimdFloat32 &fraction) {
    hkAabb offsets;
    offsets.m_min.setSub(bounds.m_min, ray.m_origin);
    offsets.m_max.setSub(bounds.m_max, ray.m_origin);
    return clipSlabs(ray.m_invDirection, offsets, limit, fraction);
}

namespace {
struct ShapeCastVisitor {
    hkVector4f m_start, m_direction, m_halfExtents;
    hkSimdFloat32 m_hitFraction;
    hknpInplaceTriangleShape m_queryTriangle, m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    hknpShapeCastQuery m_query;
    const hkcdRay &m_rayInTreeSpace;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector, *m_startCollector;
    hknpShapeQueryInfo m_queryShapeInfo;

  public:
    __forceinline ShapeCastVisitor(const hkcdRay &ray, const hkVector4f &halfExtent,
                                   const hknpShapeCastQuery &query, const hkTransformf &queryToWorld,
                                   const hknpBody *bodies, const hknpWorld &world,
                                   hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector)
        : m_halfExtents(halfExtent), m_queryTriangle(0.0f), m_targetTriangle(0.0f),
          m_queryContext(m_queryTriangle.getTriangle(), m_targetTriangle.getTriangle()),
          m_query(query), m_rayInTreeSpace(ray), m_bodies(bodies),
          m_collector(collector), m_startCollector(startCollector) {
        m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
        m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
        m_queryShapeInfo.m_body = query.m_body;
        m_queryShapeInfo.m_rootShape = query.m_shape;
        m_queryShapeInfo.m_shapeToWorld = &queryToWorld;
        m_start = query.m_ray.m_origin;
        m_direction = query.m_ray.m_direction;
    }
    ~ShapeCastVisitor();
    void visit(const BroadPhaseTree::LeafData &leafData);
};

__forceinline void ShapeCastVisitor::visit(const BroadPhaseTree::LeafData &leafData) {
    hknpShapeQueryInfo targetInfo;
    hknpQueryFilterData targetFilter;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16 &box = leafData.m_aabbs[i];
        hkAabb bounds;
        convertIntToFloatAabbIntSpace(box, bounds);
        bounds.m_min.sub(m_halfExtents);
        bounds.m_max.add(m_halfExtents);
        hkSimdFloat32 fraction;
        if (!hkcdIntersectRayAabb(m_rayInTreeSpace, bounds, m_collector->m_earlyOutThreshold, fraction))
            continue;
        const hknpBody &body = m_bodies[(unsigned(box.m_key1) << 16) | box.m_key];
        const hknpBody *queryBody = m_query.m_body;
        if (queryBody && body.m_id == queryBody->m_id)
            continue;
        if (m_query.m_filter) {
            if (queryBody && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::CAST_SHAPE,
                                                                        queryBody->m_id, body.m_id))
                continue;
            if (!m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::CAST_SHAPE,
                                                      m_query.m_filterData, body))
                continue;
        }
        hkVector4f origin, direction;
        origin._setTransformedInversePos(body.m_transform, m_start);
        direction._setRotatedInverseDir(body.m_transform.getRotation(), m_direction);
        hknpShapeCastQuery::setOriginDirection(m_query.m_ray, origin, direction, m_hitFraction);
        const hknpShape *shape = body.m_shape;
        targetFilter.setFromBody(body);
        m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::CAST_SHAPE, &body,
                                                                  shape, &targetFilter);
        targetInfo.m_body = &body;
        targetInfo.m_rootShape = shape;
        targetInfo.m_shapeToWorld = &body.m_transform;
        targetInfo.m_shapeConvexRadius = shape->m_convexRadius;
        hknpShapeQueryInterface::castShape(&m_queryContext, m_query, m_queryShapeInfo, *shape, targetFilter,
                                           targetInfo, m_collector, m_startCollector);
        m_hitFraction = m_collector->m_earlyOutThreshold;
    }
}
} // namespace

template <>
template <>
__forceinline void BroadPhaseTree::aabbCast<ShapeCastVisitor>(const BroadPhaseTree *tree, unsigned rootNodeIdx,
                                                const hkcdRay &rayInTreeSpace,
                                                const hkVector4f &halfExtentInTreeSpace,
                                                ShapeCastVisitor &visitor) {
    if (tree->m_rootNodeIdx == 0x7fffffff)
        return;
    hkInplaceArray<int, 128> stack;
    int iIdx = rootNodeIdx;
    for (;;) {
        const Node &node = tree->m_nodeManager.m_nodes[iIdx];
        const int iIdx1 = node.m_children[1];
        if (iIdx1 != 0x7fffffff) {
            const int iIdx0 = node.m_children[0];
            const Node &left = tree->m_nodeManager.m_nodes[iIdx0];
            const Node &right = tree->m_nodeManager.m_nodes[iIdx1];
            hkAabb nodeVolume0, nodeVolume1;
            convertIntToFloatAabbIntSpace(left.m_volume, nodeVolume0);
            convertIntToFloatAabbIntSpace(right.m_volume, nodeVolume1);
            nodeVolume0.m_min.sub(halfExtentInTreeSpace);
            nodeVolume0.m_max.add(halfExtentInTreeSpace);
            nodeVolume1.m_min.sub(halfExtentInTreeSpace);
            nodeVolume1.m_max.add(halfExtentInTreeSpace);
            hkSimdFloat32 entry0, entry1;
            hkBool32 intersect0 = hkcdIntersectRayAabb(rayInTreeSpace, nodeVolume0, visitor.m_hitFraction, entry0);
            hkBool32 intersect1 = hkcdIntersectRayAabb(rayInTreeSpace, nodeVolume1, visitor.m_hitFraction, entry1);
            if (intersect0 & intersect1) {
                if (entry0 < entry1) {
                    iIdx = iIdx0;
                    stack.pushBack(iIdx1);
                } else {
                    iIdx = iIdx1;
                    stack.pushBack(iIdx0);
                }
                continue;
            }
            if (intersect0) {
                iIdx = iIdx0;
                continue;
            }
            if (intersect1) {
                iIdx = iIdx1;
                continue;
            }
        } else {
            const LeafData &leaf = tree->m_leafDatas[node.m_children[0]];
            visitor.visit(leaf);
        }
        if (stack.isEmpty())
            break;
        iIdx = stack.back();
        stack.popBack();
    }
}


class hknpHybridBroadPhaseUtils {
  public:
    static void castShape(const BroadPhaseTree *, unsigned, const hkcdRay &, const hkVector4f &,
                          const hknpShapeCastQuery &, const hkTransformf &, const hknpBody *,
                          const hknpWorld &, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
};

// src: PC_PDB_2019 0x14179b0b0
void hknpHybridBroadPhaseUtils::castShape(const BroadPhaseTree *tree, unsigned rootIdx,
                                         const hkcdRay &rayInTreeSpace, const hkVector4f &halfExtentInTreeSpace,
                                         const hknpShapeCastQuery &query, const hkTransformf &queryToWorld,
                                         const hknpBody *bodies, const hknpWorld &world,
                                         hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector) {
    ShapeCastVisitor visitor(rayInTreeSpace, halfExtentInTreeSpace, query, queryToWorld,
                             bodies, world, collector, startCollector);
    visitor.m_hitFraction.setMin(query.m_ray.m_direction.getComponent<3>(), collector->m_earlyOutThreshold);
    BroadPhaseTree::aabbCast(tree, rootIdx, rayInTreeSpace, halfExtentInTreeSpace, visitor);
}
}   // namespace f4m_14179b0b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14179cb10
// hknpHybridBroadPhaseUtils::getClosestPoints   hknphybridbroadphaseutils.cxx:2194
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14179cb20 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
extern const char DAT_142cbf210[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct Node {
        Bounds m_volume;
        int m_children[2];
        int m_totalNumberOfLeafs;
        int m_parent;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        unsigned m_reserved[2];
        Bounds m_aabbs[31];
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
class hkIntSpaceUtil {
  public:
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;

    __forceinline void unpackAndScale(const hkAabb16 &aabbI, hkVector4f &loOut, hkVector4f &hiOut) const {
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabbI));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        lo.convertS32ToF32(loOut);
        hi.convertS32ToF32(hiOut);
        loOut.mul(m_bitScaleInv);
        hiOut.mul(m_bitScaleInv);
    }
    __forceinline void restoreAabb(const hkAabb16 &packed, hkAabb &box) const {
        hkVector4f mi, ma;
        unpackAndScale(packed, mi, ma);
        box.m_min.setSub(mi, m_bitOffsetLow);
        box.m_max.setSub(ma, m_bitOffsetLow);
    }
    __forceinline void restoreNode(const BroadPhaseTree::Node &node, hkAabb &box) const {
        unpackAndScale(node.m_volume, box.m_min, box.m_max);
        box.m_min.sub(m_bitOffsetLow);
        box.m_max.sub(m_bitOffsetLow);
    }
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    hknpMaterialId m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    void setFromBody(const hknpBody& body) {
        m_materialId = body.m_materialId;
        m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_userData = body.m_userData;
    }
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQueryType {
    enum Enum { GET_CLOSEST_POINTS = 4 };
};
class hknpWorld;
struct hknpBodyIdPair;
class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput;
    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpClosestPointsQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody *> m_body;
};
class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, hknpQueryFilterData*) const;
};
class hknpCollisionQueryDispatcherBase;
class hknpWorld {
  public:
    char m_worldState[0x200];
    const hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
    char m_simulationState[0x638 - 0x208];
    const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpInplaceTriangleShape {
    __declspec(align(16)) unsigned char m_buffer[240];

  public:
    hknpInplaceTriangleShape(float radius);
    hkReferencedObject *getTriangle() { return reinterpret_cast<hkReferencedObject *>(m_buffer); }
};
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hkReferencedObject *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
    hknpCollisionQueryContext(hkReferencedObject *query, hkReferencedObject *target)
        : m_queryTriangle(query), m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}
    __forceinline ~hknpCollisionQueryContext() {
        if (!m_externallyAllocatedTriangles) {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    // The query copies each pointer at native width and loads the radius separately.
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape, m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
    }
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_shapeToWorld(0) {
        m_parentShape = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape : public hkReferencedObject {
  public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
};
class hknpCollisionQueryDispatcherBase {
public:
    void getClosestPoints(hknpCollisionQueryContext*, const hknpClosestPointsQuery&,
        const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
        const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*) const;
};

class hknpShapeQueryInterface {
public:
    static __forceinline void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) {
        hkMonitorStream& monitor = hkMonitorStream::getInstance();
        monitor.timer(DAT_142cbf210);
        hknpShapeQueryInfo queryInfo(queryShapeInfo);
        queryInfo.m_shapeConvexRadius = query.m_shape->m_convexRadius;
        hknpShapeQueryInfo targetInfo(targetShapeInfo);
        targetInfo.m_shapeConvexRadius = targetShape.m_convexRadius;
        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetInfo.m_shapeToWorld, *queryInfo.m_shapeToWorld);
        const hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, maxDist);
        context->m_dispatcher->getClosestPoints(context, query, queryInfo, &targetShape,
            targetShapeFilterData, targetInfo, queryToTarget, false, collector);
        monitor.timer(DAT_142c630d0);
    }
};

static __forceinline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkVector4f& center, const hkVector4f& halfExtents, const hkAabb& box) {
    hkVector4f low, high, closest;
    low.setSub(box.m_min, halfExtents);
    high.setAdd(box.m_max, halfExtents);
    closest.setMin(high, center);
    closest.setMax(low, closest);
    closest.sub(center);
    return closest.lengthSquared<3>();
}

class ClosestPointVisitor {
    char m_traversalHeader[0x10];
    hkVector4f m_center, m_halfExtents;
    hkSimdFloat32 m_maxDistSquared;
    hknpInplaceTriangleShape m_queryTriangle, m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    hkPadSpu<const hknpClosestPointsQuery*> m_query;
    hkPadSpu<const hknpBody*> m_bodies;
    hkPadSpu<hknpCollisionQueryCollector*> m_collector;
    hknpShapeQueryInfo m_queryShapeInfo;
    const hkIntSpaceUtil *m_intSpaceUtil;

  public:
    __forceinline ClosestPointVisitor(const hkVector4f &center, const hkVector4f &halfExtents,
                        const hknpClosestPointsQuery &query, const hkTransformf &queryShapeTransform,
                        const hknpBody *bodies, const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil,
                        hknpCollisionQueryCollector *collector)
        : m_center(center), m_halfExtents(halfExtents), m_queryTriangle(0.0f), m_targetTriangle(0.0f),
          m_queryContext(m_queryTriangle.getTriangle(), m_targetTriangle.getTriangle()), m_query(&query), m_bodies(bodies), m_collector(collector) {
        m_intSpaceUtil = &intSpaceUtil;
        m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
        m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
        m_queryShapeInfo.m_body = query.m_body;
        m_queryShapeInfo.m_rootShape = query.m_shape;
        m_queryShapeInfo.m_shapeToWorld = &queryShapeTransform;
    }
    void setMaxDistance(hkSimdFloat32Parameter dist) { m_maxDistSquared = dist * dist; }
    __forceinline void visit(const BroadPhaseTree::LeafData &leafData);
    __forceinline void traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                const hkIntSpaceUtil &space, const hkVector4f &point, const hkVector4f &radius);
};
__forceinline void ClosestPointVisitor::visit(const BroadPhaseTree::LeafData& leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16& packed = leafData.m_aabbs[i];
        hkAabb box;
        m_intSpaceUtil->restoreAabb(packed, box);
        if (!hkcdAabbAabbDistanceSquared(m_center, m_halfExtents, box).isLessEqual(m_maxDistSquared))
            continue;
        const unsigned targetBodyId = packed.m_key | (unsigned(packed.m_key1) << 16);
        const hknpBody& body = m_bodies[targetBodyId];
        if (m_query->m_body && body.m_id == m_query->m_body->m_id)
            continue;
        if (m_query->m_filter) {
            if (m_query->m_body && !m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query->m_body->m_id, body.m_id))
                continue;
            if (!m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query->m_filterData, body))
                continue;
        }
        const hknpShape* targetShape = body.m_shape;
        targetShapeFilterData.setFromBody(body);
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec* codec = m_queryContext.m_shapeTagCodec;
        codec->overrideInitialFilterData(hknpCollisionQueryType::GET_CLOSEST_POINTS, &body, targetShape, &targetShapeFilterData);

        hknpShapeQueryInterface::getClosestPoints(&m_queryContext, *m_query, m_queryShapeInfo,
            *targetShape, targetShapeFilterData, targetShapeInfo, m_collector);
        const hkSimdFloat32 maxDist = m_collector->m_earlyOutThreshold;
        m_maxDistSquared = maxDist * maxDist;
    }
}

__forceinline void ClosestPointVisitor::traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                               const hkIntSpaceUtil &space, const hkVector4f &point, const hkVector4f &radius) {
    if (tree->m_rootNodeIdx == 0x7fffffff)
        return;
    int index = rootIdx;
    hkInplaceArray<int, 128> stack;
    for (;;) {
        const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
        const int right = node.m_children[1];
        if (right != 0x7fffffff) {
            const int left = node.m_children[0];
            const BroadPhaseTree::Node &leftNode = tree->m_nodeManager.m_nodes[left];
            const BroadPhaseTree::Node &rightNode = tree->m_nodeManager.m_nodes[right];
            hkAabb leftBox, rightBox;
            space.restoreNode(leftNode, leftBox);
            space.restoreNode(rightNode, rightBox);
            const hkSimdFloat32 leftDist = hkcdAabbAabbDistanceSquared(point, radius, leftBox);
            const hkSimdFloat32 rightDist = hkcdAabbAabbDistanceSquared(point, radius, rightBox);
            const hkBool32 visitLeft = leftDist.isLessEqual(m_maxDistSquared);
            const hkBool32 visitRight = rightDist.isLessEqual(m_maxDistSquared);
            if (visitLeft & visitRight) {
                if (leftDist.isLess(rightDist)) {
                    index = left;
                    stack.pushBack(right);
                } else {
                    index = right;
                    stack.pushBack(left);
                }
                continue;
            }
            if (visitLeft) {
                index = left;
                continue;
            }
            if (visitRight) {
                index = right;
                continue;
            }
        } else {
            visit(tree->m_leafDatas[node.m_children[0]]);
        }
        if (stack.getSize() == 0)
            break;
        index = stack.back();
        stack.popBack();
    }
}

class hknpHybridBroadPhaseUtils {
  public:
    static void getClosestPoints(const BroadPhaseTree *, unsigned, const hkVector4f &, const hkVector4f &,
                                 const hknpClosestPointsQuery &, const hkTransformf &, const hknpBody *,
                                 const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
};

// src: PC_PDB_2019 0x14179cb20
void hknpHybridBroadPhaseUtils::getClosestPoints(
    const BroadPhaseTree *tree, unsigned rootIdx, const hkVector4f &pointInWorldSpace,
    const hkVector4f &halfExtentInWorldSpace, const hknpClosestPointsQuery &query,
    const hkTransformf &queryShapeTransform, const hknpBody *bodies, const hknpWorld &world,
    const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector) {
    ClosestPointVisitor visitor(pointInWorldSpace, halfExtentInWorldSpace, query, queryShapeTransform,
                                bodies, world, intSpaceUtil, collector);
    hkSimdFloat32 maxDist;
    maxDist.setMin(hkSimdFloat32::fromFloat(query.m_maxDistance), collector->m_earlyOutThreshold);
    visitor.setMaxDistance(maxDist);
    visitor.traverse(tree, rootIdx, intSpaceUtil, pointInWorldSpace, halfExtentInWorldSpace);
}
}   // namespace f4m_14179cb20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
