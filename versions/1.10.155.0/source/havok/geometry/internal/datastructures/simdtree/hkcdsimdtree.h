#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/geometry/internal/types/hkcdfouraabb.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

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
        static void * operator new(unsigned __int64 n, void * p);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Node(hkFinishLoadedObjectFlag f);
        Node();
        void clear();
        bool isAllocated() const;
        void getLeavesCompoundAabb(hkAabb *) const;
        void setChild(int index, const hkAabb & aabb, unsigned int data);
        void setChildData(int index, unsigned int data);
        unsigned int getChildData(int index) const;
        void getLeaveClusterData(int, int, int &, int &) const;
        int getFlags() const;
        int countChildren() const;
        int countLeaves() const;
        int countInternals() const;
        static const hkInternalClassMember Members[0];
        unsigned int m_data[4];  // 0x60
    };
    struct TransposedAabb : public hkcdFourAabb {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        TransposedAabb(const hkAabb & aabb);
        TransposedAabb();
        void splat(const hkAabb & aabb);
        void splat(const hkcdFourAabb &, int);
        void gatherInner(hkAabb * aabb) const;
        void gatherOuter(hkAabb *) const;
    };
    struct TransposedPoint {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        TransposedPoint(const hkVector4f & point);
        TransposedPoint();
        void splat(const hkVector4f & point);
        hkVector4f m_x;  // 0x0
        hkVector4f m_y;  // 0x10
        hkVector4f m_z;  // 0x20
    };
    struct LeafCollector {
        virtual ~LeafCollector();
        virtual void addLeaves(const unsigned int *, int) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void * p, void * nbytes);
        static void operator delete(void * p, unsigned __int64 nbytes);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct PairCollector {
        virtual ~PairCollector();
        virtual void addPairs(const unsigned int *, const unsigned int *, int) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct IParallelBuild {
        struct IRunnable {
            virtual ~IRunnable();
            virtual void run() = 0;
            static void * operator new(unsigned __int64, void *);
            static void * operator new(unsigned __int64);
            static void operator delete(void * p, void * nbytes);
            static void operator delete(void * p, unsigned __int64 nbytes);
            static void * operator new[](unsigned __int64, void *);
            static void operator delete[](void *, void *);
        };
        virtual ~IParallelBuild();
        virtual void buildBranches(hkcdSimdTree::IParallelBuild::IRunnable *, int) = 0;
        virtual void branchCompleted(int, int, int, int) = 0;
        virtual void waitForCompletion() = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct BuildContext {
        virtual ~BuildContext();
        virtual void onBuildHierarchy(bool multithreaded, int numBranches, int reservedNodes);
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void * p, void * nbytes);
        static void operator delete(void * p, unsigned __int64 nbytes);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BuildContext();
        hkcdSimdTree::IParallelBuild * m_parallel;  // 0x8
        int m_numLevelToUnfold;  // 0x10
        int m_log2ClusterSize;  // 0x14
        int m_singlePassThreshold;  // 0x18
        bool m_refitOnly;  // 0x1c
        hkArray<hkVector4f, hkContainerHeapAllocator> m_points;  // 0x20
    };
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(unsigned int, hkAabb *) const = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    virtual void checkIntegrity() const;
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkcdSimdTree(hkFinishLoadedObjectFlag f);
    hkcdSimdTree();
    virtual ~hkcdSimdTree();
    void clear();
    int getMemoryFootPrint() const;
    bool isEmpty() const;
    void getDomain(hkAabb * aabb) const;
    int getDepth(unsigned int root) const;
    void buildFromAabbs(hkcdSimdTree::BuildContext & buildContext, const hkIntSpaceUtil & intSpace, const hkAabb16 * aabbs, int stride);
    void buildFromAabbs(hkcdSimdTree::BuildContext & buildContext, const hkAabb * aabbs);
    void buildFromSpheres(hkcdSimdTree::BuildContext & buildContext, const hkVector4f * spheres);
    void buildCustom(hkcdSimdTree::BuildContext & buildContext, const hkcdSimdTree::ICustomRefit * customRefit);
    void countLeaves(hkArray<int, hkContainerHeapAllocator> & counters) const;
    int countLeaves(int nodeIndex, bool recurse) const;
    void aabbOverlaps_OutOfLine(const hkAabb & aabb, hkcdSimdTree::LeafCollector * collector, unsigned int root) const;
    void aabbOverlapsNearMiss_OutOfLine(const hkAabb & aabb, hkcdSimdTree::LeafCollector * collector, hkAabb & nmp, unsigned int root) const;
    static void treeOverlaps(const hkcdSimdTree & treeA, const hkcdSimdTree & treeB, hkcdSimdTree::PairCollector * collector, unsigned int rootA, unsigned int rootB);
    static void runDiagnostics();
    static const hkInternalClassMember Members[0];
    hkArray<hkcdSimdTree::Node, hkContainerHeapAllocator> m_nodes;  // 0x8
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
        bool operator<(const hkcdDynamicSimdTree::Location &) const;
        unsigned int m_node : 30;  // 0x0
        unsigned int m_child : 2;  // 0x0
    };
    struct AabbProvider {
        virtual ~AabbProvider();
        virtual void getAabbs(const hkIntVector &, int, hkAabb *) const = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct ThreadContext : public hkInplaceArray<int, 64, hkContainerHeapAllocator> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkcdDynamicSimdTree();
    void clear(bool keepLeaves);
    void reserveLeaves(int count, bool preAllocateLeaves);
    int allocateLeaf();
    void releaseLeaf(int leaf);
    virtual void checkIntegrity() const;
    void getLeafAabb(int leaf, hkAabb * aabb) const;
    int insertLeaf(int leaf, const hkAabb & aabb, int root, hkcdDynamicSimdTree::ThreadContext * threadContext);
    bool updateLeaf(int leaf, const hkAabb & aabb, bool reinsertFromTheRoot, hkcdDynamicSimdTree::ThreadContext * threadContext);
    int refitLeaf(int leaf, const hkAabb & aabb);
    int refitAllLeaves(int nodeIndex, const hkcdDynamicSimdTree::AabbProvider * aabbProvider, int * refitNodeOut);
    int removeLeaf(int leaf, hkcdDynamicSimdTree::ThreadContext * threadContext);
    void initializeThreadContexts(hkcdDynamicSimdTree::ThreadContext * contexts, int numContexts, int reserve);
    void releaseThreadContexts(hkcdDynamicSimdTree::ThreadContext * contexts, int numContexts);
    int refitBranch(int nodeIndex);
    int findInsertionPoint(const hkAabb & aabb, int nodeIndex) const;
    static void clearChild(int index, hkcdSimdTree::Node * node);
    void refitParentFromChild(hkcdDynamicSimdTree::Location);
    int allocateNodeAndSetParent(hkcdDynamicSimdTree::Location parent, hkcdDynamicSimdTree::ThreadContext * threadContext);
    int allocateNode(bool hasThreadContext);
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;  // 0x18
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;  // 0x128
    hkArray<hkcdDynamicSimdTree::Location, hkContainerHeapAllocator> m_nodesParents;  // 0x238
    hkArray<hkcdDynamicSimdTree::Location, hkContainerHeapAllocator> m_leavesLocations;  // 0x248
    hkCriticalSection m_allocationLock;  // 0x258
    int m_numAllocations;  // 0x280
};
