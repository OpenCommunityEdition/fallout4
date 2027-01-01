#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/geometry/internal/types/hkcdfouraabb.h"

struct hkcdRay;
class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkIntSpaceUtil;
class hkIntVector;
struct hkAabb16;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkcdSimdTree;

struct hkcdSimdTree : public hkBaseObject {
    struct Node : public hkcdFourAabb {
        enum Flags {
            HAS_INTERNALS = 1,
            HAS_LEAVES,
            HAS_NULLS = 4,
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Node);
        static const hkClass &staticClass();
        Node(hkFinishLoadedObjectFlag flag) : hkcdFourAabb(flag) {}
        Node();
        void clear();
        bool isAllocated() const;
        void getLeavesCompoundAabb(hkAabb *) const;
        void setChild(int index, const hkAabb &aabb, unsigned int data);
        void setChildData(int index, unsigned int data) { m_data[index] = data; }
        unsigned int getChildData(int index) const { return m_data[index]; }
        template <int INDEX>
        unsigned int getChildData() const {
            return m_data[INDEX];
        }
        void getLeaveClusterData(int, int, int &, int &) const;
        int getFlags() const;
        int countChildren() const;
        int countLeaves() const;
        int countInternals() const;
        static const hkInternalClassMember Members[];
        unsigned int m_data[4];
    };
    struct TransposedAabb : public hkcdFourAabb {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TransposedAabb);
        TransposedAabb(const hkAabb &aabb);
        TransposedAabb();
        void splat(const hkAabb &aabb);
        void splat(const hkcdFourAabb &, int);
        void gatherInner(hkAabb *__restrict aabb) const;
        void gatherOuter(hkAabb *) const;
    };
    struct TransposedPoint {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TransposedPoint);
        TransposedPoint(const hkVector4f &point);
        TransposedPoint();
        void splat(const hkVector4f &point);
        hkVector4f m_x;
        hkVector4f m_y;
        hkVector4f m_z;
    };
    struct LeafCollector {
        virtual ~LeafCollector() {}
        virtual void addLeaves(const unsigned int *, int) = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LeafCollector);
    };
    struct PairCollector {
        virtual ~PairCollector() {}
        virtual void addPairs(const unsigned int *, const unsigned int *, int) = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PairCollector);
    };
    struct IParallelBuild {
        struct IRunnable {
            virtual ~IRunnable() {}
            virtual void run() = 0;
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IRunnable);
        };
        virtual ~IParallelBuild() {}
        virtual void buildBranches(IParallelBuild::IRunnable *, int) = 0;
        virtual void branchCompleted(int, int, int, int) = 0;
        virtual void waitForCompletion() = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IParallelBuild);
    };
    struct BuildContext {
        virtual ~BuildContext() {}
        virtual void onBuildHierarchy(bool multithreaded, int numBranches, int reservedNodes) {}
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BuildContext);
        BuildContext() : m_parallel(0), m_numLevelToUnfold(1), m_log2ClusterSize(0), m_singlePassThreshold(32), m_refitOnly(false) {}
        IParallelBuild *m_parallel;
        int m_numLevelToUnfold;
        int m_log2ClusterSize;
        int m_singlePassThreshold;
        bool m_refitOnly;
        hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    };
    struct ICustomRefit {
        virtual ~ICustomRefit() {}
        virtual void getLeafAabb(unsigned int, hkAabb *) const = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ICustomRefit);
    };
    template <class TREE>
    void buildFromGenericTree(const TREE &tree);
    template <class QUERY>
    void rayCast(const hkcdRay &ray, QUERY &query, bool stopAtFirstHit, unsigned int root) const;
    template <class QUERY>
    void aabbCast(const hkcdRay &ray, const hkVector4f &halfExtents, QUERY &query, bool stopAtFirstHit, unsigned int root) const;
    template <class QUERY>
    void aabbOverlaps(const hkAabb &aabb, QUERY &query, unsigned int root) const;
    template <class QUERY>
    void aabbOverlaps(const TransposedAabb &aabb, QUERY &query, unsigned int root) const;
    template <class QUERY>
    void aabbOverlapsNearMiss(const hkAabb &aabb, QUERY &query, hkAabb &nmp, unsigned int root) const;
    template <class QUERY>
    void closestFromAabb(const hkAabb &aabb, const hkSimdFloat32 &maxDistanceSquared, QUERY &query, unsigned int root) const;
    virtual void checkIntegrity() const;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdSimdTree);
    static const hkClass &staticClass();
    hkcdSimdTree(hkFinishLoadedObjectFlag f);
    hkcdSimdTree() { clear(); }
    virtual ~hkcdSimdTree() {}
    void clear();
    int getMemoryFootPrint() const;
    bool isEmpty() const;
    void getDomain(hkAabb *__restrict aabb) const;
    int getDepth(unsigned int root) const;
    void buildFromAabbs(BuildContext &buildContext, const hkIntSpaceUtil &intSpace, const hkAabb16 *aabbs, int stride);
    void buildFromAabbs(BuildContext &buildContext, const hkAabb *aabbs);
    void buildFromSpheres(BuildContext &buildContext, const hkVector4f *spheres);
    void buildCustom(BuildContext &buildContext, const ICustomRefit *customRefit);
    void countLeaves(hkArray<int, hkContainerHeapAllocator> &counters) const;
    int countLeaves(int nodeIndex, bool recurse) const;
    void aabbOverlaps_OutOfLine(const hkAabb &aabb, LeafCollector *collector, unsigned int root) const;
    void aabbOverlapsNearMiss_OutOfLine(const hkAabb &aabb, LeafCollector *collector, hkAabb &nmp, unsigned int root) const;
    static void treeOverlaps(const hkcdSimdTree &treeA, const hkcdSimdTree &treeB, PairCollector *collector, unsigned int rootA, unsigned int rootB);
    static void runDiagnostics();
    static const hkInternalClassMember Members[];
    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

struct hkcdDynamicSimdTree : public hkcdSimdTree {
    struct Location {
        Location(unsigned int node, unsigned int child);
        Location();
        void clear();
        bool isValid() const;
        bool isDirty() const;
        bool isValidAndClean() const;
        bool isInvalidOrDirty() const;
        void setDirty();
        unsigned int getRawLocation() const;
        bool operator<(const Location &) const;
        unsigned int m_node : 30;
        unsigned int m_child : 2;
    };
    struct AabbProvider {
        virtual ~AabbProvider() {}
        virtual void getAabbs(const hkIntVector &, int, hkAabb *) const = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AabbProvider);
    };
    struct ThreadContext : public hkInplaceArray<int, 64, hkContainerHeapAllocator> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ThreadContext);
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdDynamicSimdTree);
    hkcdDynamicSimdTree();
    void clear(bool keepLeaves);
    void reserveLeaves(int count, bool preAllocateLeaves);
    int allocateLeaf();
    void releaseLeaf(int leaf);
    virtual void checkIntegrity() const;
    void getLeafAabb(int leaf, hkAabb *aabb) const;
    int insertLeaf(int leaf, const hkAabb &aabb, int root, ThreadContext *threadContext);
    bool updateLeaf(int leaf, const hkAabb &aabb, bool reinsertFromTheRoot, ThreadContext *threadContext);
    int refitLeaf(int leaf, const hkAabb &aabb);
    int refitAllLeaves(int nodeIndex, const AabbProvider *aabbProvider, int *refitNodeOut);
    int removeLeaf(int leaf, ThreadContext *threadContext);
    void initializeThreadContexts(ThreadContext *contexts, int numContexts, int reserve);
    void releaseThreadContexts(ThreadContext *contexts, int numContexts);
    int refitBranch(int nodeIndex);
    int findInsertionPoint(const hkAabb &aabb, int nodeIndex) const;
    static void clearChild(int index, hkcdSimdTree::Node *node);
    void refitParentFromChild(Location);
    int allocateNodeAndSetParent(Location parent, ThreadContext *threadContext);
    int allocateNode(bool hasThreadContext);
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;
    hkCriticalSection m_allocationLock;
    int m_numAllocations;
};

#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.inl"
