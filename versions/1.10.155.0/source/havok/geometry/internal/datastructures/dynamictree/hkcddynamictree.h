#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
namespace hkTrait { template <int T> struct TraitBool; }
namespace hkcdDynamicTree { struct AnisotropicMetric; struct DynamicStorage16; struct DynamicStorage32; struct DynamicStorageInt16; struct DynamicStoragePtr; template <class T> struct Tree; }

namespace hkcdDynamicTree {

enum RebuildSAH_Flags {
    RSAH_FLAG_MINIMIZE = 1,
    RSAH_FLAG_COMPACT,
    RSAH_FLAG_DEFAULT,
};

template <class T>
struct Tree : public T {
    struct NodeContext {
        char operator==(const hkTrait::TraitBool<1> &) const;
        void updateFromIndex(const hkcdDynamicTree::Tree<T> &);
        const typename T::Node * operator->() const;
        hkAabb m_aabb;
        const typename T::Node * m_node;
        typename T::Index m_index;
    };
    struct SAHTask {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void * p, void * nbytes);
        static void operator delete(void * p, unsigned __int64 nbytes);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    private:
        SAHTask(const typename hkcdDynamicTree::Tree<T>::SAHTask &);
    public:
        SAHTask(typename T::Index parent, int side);
        void init(typename T::Index parent, int side);
        hkArray<typename T::Index, hkContainerHeapAllocator> m_nodes;
        typename T::Index m_parent;
        int m_side;
    };
    struct SAHBin {
        struct Sorter {
            Sorter(int axis, const hkcdDynamicTree::Tree<T> & tree);
            unsigned int operator()(typename T::Index x, typename T::Index y) const;
            int m_axis;
            const hkcdDynamicTree::Tree<T> & m_tree;
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void * p, void * nbytes);
        static void operator delete(void * p, unsigned __int64 nbytes);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void reset();
        hkArray<typename T::Index, hkContainerHeapAllocator> m_nodes;
        hkAabb m_aabb;
        float m_cost;
    };
    typedef hkcdDynamicTree::AnisotropicMetric Metric;
    typedef typename T::Node Node;
    typedef typename T::Index Index;
    typedef typename T::PackAabb PackAabb;
    typedef typename T::PackAabb RawAabb;
    typedef typename T::Index Slot;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    Tree(hkFinishLoadedObjectFlag f);
    Tree();
    void clear();
    void update(typename T::Index leaf, const typename T::PackAabb & aabb);
    void kineticUpdate(typename T::Index, const typename T::PackAabb &);
    void refitUpdate(typename T::Index leaf, const typename T::PackAabb & aabb);
    bool shrinkRefitUpdate(typename T::Index leaf, const typename T::PackAabb & aabb);
    void remove(typename T::Index leaf);
    typename T::Index locateInsertionPoint(const typename T::PackAabb &, typename T::Index) const;
    int getMemoryFootPrint() const;
    void getDomain(typename T::PackAabb & aabbOut) const;
    hkSimdFloat32 computeCost() const;
    void optimizeIncremental(int passes, int lookahead);
    hkResult rebuildSAH(int flags, int numBins, int bottomUpThreshold);
    hkResult rebuildBranchSAH(typename T::Index branch, hkBool minimize, int numBins, int bottomUpThreshold);
    void rebuildGlobalSAH(int minBins, int maxBins, int step);
    void rebuildFast(int passes);
    int rebuildFastAuto(float, int, hkBool);
    void compactIndices();
    void detachBranch(typename T::Index node, typename T::Index leafData, hkcdDynamicTree::Tree<T> & branchOut);
    void attachBranch(const hkcdDynamicTree::Tree<T> & branch, typename T::Index leaf);
    typename T::Index rotateLeft(typename T::Index node);
    typename T::Index rotateRight(typename T::Index node);
    void balance(int maxDelta, typename T::Index node);
    void rebuildAabbsFromLeaves();
    typename T::Index getAnscenstor(typename T::Index node, int level) const;
    hkSimdFloat32 surfaceArea(typename T::Index node) const;
    typename T::Index nextLeafNode(typename T::Index, typename T::Index) const;
    const typename T::Node * getNode(typename T::Index node, bool useCache) const;
    typename T::Node * getNode(typename T::Index node);
    typename T::Index getIndex(const typename T::Node * node) const;
    int getLevel(typename T::Index node) const;
    int getHeight(typename T::Index node) const;
    int countLeaves(typename T::Index node) const;
    int getNodeCapacity() const;
    void collectNodes(typename T::Index node, hkArray<typename T::Index, hkContainerHeapAllocator> & indices) const;
    void collectLeaves(typename T::Index node, hkArray<typename T::Index, hkContainerHeapAllocator> & indices) const;
    hkBool checkIntegrity(typename T::Index) const;
protected:
    void internalInsert(typename T::Index leafIndex, typename T::Index insertionPoint, const typename T::PackAabb & leafAabb);
    void internalInsert(typename T::Index leafIndex, typename T::Index insertionPoint);
    typename T::Index internalRemove(typename T::Index leafIndex);
    typename T::Index internalRemove(typename T::Index leafIndex, const typename T::PackAabb & aabb);
    typename T::Index nextOptimizationNode();
    void replaceChild(typename T::Index node, typename T::Index child, typename T::Index newChild);
    void updateAabbFromChildren(typename T::Index node);
    unsigned int updateAabbFromChildrenAndCheckContainement(typename T::Index node, const typename T::PackAabb & aabb);
    unsigned int updateAabbFromChildrenAndCheckChange(typename T::Index node);
public:
    bool isEmpty() const;
    typename T::Index getRoot() const;
    typename T::Index nextLeftNode(typename T::Index node, typename T::Index root) const;
    typename T::Index nextRightNode(typename T::Index node, typename T::Index root) const;
    int internalIndex(typename T::Index node, typename T::Index child) const;
    void initializeRootContext(typename hkcdDynamicTree::Tree<T>::NodeContext & context, bool useCache) const;
    void fetchChildren(const typename hkcdDynamicTree::Tree<T>::NodeContext & context, typename hkcdDynamicTree::Tree<T>::NodeContext * children, bool useCache) const;
    void setContextFromSlot(const typename T::Index & slot, typename hkcdDynamicTree::Tree<T>::NodeContext & context, bool useCache) const;
    void setContextFromNode(typename T::Index, typename hkcdDynamicTree::Tree<T>::NodeContext &, bool) const;
    void setSlotFromContext(const typename hkcdDynamicTree::Tree<T>::NodeContext & context, typename T::Index & slot) const;
    static const hkInternalClassMember Members[0];
    unsigned int m_numLeaves;
    unsigned int m_path;
    typename T::Index m_root;
};

class DefaultTreePtrStorage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DefaultTreePtrStorage(hkFinishLoadedObjectFlag flag);
    DefaultTreePtrStorage();
    static const hkInternalClassMember Members[0];
};

class DefaultTree48Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DefaultTree48Storage(hkFinishLoadedObjectFlag flag);
    DefaultTree48Storage();
    static const hkInternalClassMember Members[0];
};

class DefaultTree32Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DefaultTree32Storage(hkFinishLoadedObjectFlag flag);
    DefaultTree32Storage();
    static const hkInternalClassMember Members[0];
};

class DefaultTreeInt16Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorageInt16> {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DefaultTreeInt16Storage(hkFinishLoadedObjectFlag flag);
    DefaultTreeInt16Storage();
    static const hkInternalClassMember Members[0];
};

}  // namespace hkcdDynamicTree
