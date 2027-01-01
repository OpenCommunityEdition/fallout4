#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
namespace hkTrait { template <bool B> struct TraitBool; }
namespace hkcdDynamicTree { struct AnisotropicMetric; struct DynamicStorage16; struct DynamicStorage32; struct DynamicStorageInt16; struct DynamicStoragePtr; template <class STORAGE> struct Tree; }

namespace hkcdDynamicTree {

enum RebuildSAH_Flags {
    RSAH_FLAG_MINIMIZE = 1,
    RSAH_FLAG_COMPACT,
    RSAH_FLAG_DEFAULT,
};

template <class STORAGE>
struct Tree : public STORAGE {
    struct NodeContext {
        char operator==(const hkTrait::TraitBool<1> &) const;
        void updateFromIndex(const hkcdDynamicTree::Tree<STORAGE> &);
        const typename STORAGE::Node *operator->() const { return m_node; }
        hkAabb m_aabb;
        const typename STORAGE::Node *m_node;
        typename STORAGE::Index m_index;
    };
    struct SAHTask {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SAHTask);
    private:
        SAHTask(const SAHTask &);
    public:
        SAHTask(typename STORAGE::Index parent, int side) : m_parent(parent), m_side(side) {}
        void init(typename STORAGE::Index parent, int side) {
            m_parent = parent;
            m_side = side;
        }
        hkArray<typename STORAGE::Index, hkContainerHeapAllocator> m_nodes;
        typename STORAGE::Index m_parent;
        int m_side;
    };
    struct SAHBin {
        struct Sorter {
            Sorter(int axis, const hkcdDynamicTree::Tree<STORAGE> &tree) : m_axis(axis), m_tree(tree) {}
            unsigned int operator()(typename STORAGE::Index x, typename STORAGE::Index y) const;
            int m_axis;
            const hkcdDynamicTree::Tree<STORAGE> &m_tree;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SAHBin);
        void reset() {
            m_nodes.clear();
            m_aabb.setEmpty();
            m_cost = 0.0f;
        }
        hkArray<typename STORAGE::Index, hkContainerHeapAllocator> m_nodes;
        hkAabb m_aabb;
        float m_cost;
    };
    typedef hkcdDynamicTree::AnisotropicMetric Metric;
    typedef typename STORAGE::Node Node;
    typedef typename STORAGE::Index Index;
    typedef typename STORAGE::PackAabb PackAabb;
    typedef typename STORAGE::PackAabb RawAabb;
    typedef typename STORAGE::Index Slot;
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Tree);
    Tree(hkFinishLoadedObjectFlag f) : STORAGE(f) {}
    Tree() : m_numLeaves(0), m_path(0), m_root(0) {}
    void clear() {
        this->releaseAll();
        m_numLeaves = 0;
        m_path = 0;
        m_root = 0;
    }
    template <class DATA>
    typename STORAGE::Index insert(const typename STORAGE::PackAabb &aabb, DATA leafData);
    template <class AABB>
    void insert(const AABB *aabbs, int numAabbs, int firstLeafData);
    void update(typename STORAGE::Index leaf, const typename STORAGE::PackAabb &aabb);
    void kineticUpdate(typename STORAGE::Index, const typename STORAGE::PackAabb &);
    void refitUpdate(typename STORAGE::Index leaf, const typename STORAGE::PackAabb &aabb);
    bool shrinkRefitUpdate(typename STORAGE::Index leaf, const typename STORAGE::PackAabb &aabb);
    void remove(typename STORAGE::Index leaf);
    typename STORAGE::Index locateInsertionPoint(const typename STORAGE::PackAabb &, typename STORAGE::Index) const;
    int getMemoryFootPrint() const;
    void getDomain(typename STORAGE::PackAabb &aabbOut) const {
        if (m_root) {
            getNode(m_root)->getAabb(aabbOut);
        } else {
            aabbOut.setEmpty();
        }
    }
    hkSimdFloat32 computeCost() const;
    void optimizeIncremental(int passes, int lookahead);
    hkResult rebuildSAH(int flags, int numBins, int bottomUpThreshold);
    hkResult rebuildBranchSAH(typename STORAGE::Index branch, hkBool minimize, int numBins, int bottomUpThreshold);
    void rebuildGlobalSAH(int minBins, int maxBins, int step);
    void rebuildFast(int passes);
    int rebuildFastAuto(float, int, hkBool);
    template <class TREE>
    void copyTo(TREE &other) const;
    void compactIndices();
    void detachBranch(typename STORAGE::Index node, typename STORAGE::Index leafData, hkcdDynamicTree::Tree<STORAGE> &branchOut);
    void attachBranch(const hkcdDynamicTree::Tree<STORAGE> &branch, typename STORAGE::Index leaf);
    typename STORAGE::Index rotateLeft(typename STORAGE::Index node);
    typename STORAGE::Index rotateRight(typename STORAGE::Index node);
    void balance(int maxDelta, typename STORAGE::Index node);
    void rebuildAabbsFromLeaves();
    typename STORAGE::Index getAnscenstor(typename STORAGE::Index node, int level) const;
    hkSimdFloat32 surfaceArea(typename STORAGE::Index node) const;
    typename STORAGE::Index nextLeafNode(typename STORAGE::Index, typename STORAGE::Index) const;
    const typename STORAGE::Node *getNode(typename STORAGE::Index node, bool useCache) const;
    typename STORAGE::Node *getNode(typename STORAGE::Index node) { return this->getNodesBuffer() + node; }
    typename STORAGE::Index getIndex(const typename STORAGE::Node *node) const {
        return static_cast<Index>(node - this->getNodesBuffer());
    }
    int getLevel(typename STORAGE::Index node) const {
        int level = 0;
        for (Index parent = getNode(node, false)->getParent(); parent; parent = getNode(parent, false)->getParent()) {
            ++level;
        }
        return level;
    }
    int getHeight(typename STORAGE::Index node) const;
    int countLeaves(typename STORAGE::Index node) const;
    int getNodeCapacity() const { return STORAGE::getNodeCapacity(); }
    void collectNodes(typename STORAGE::Index node, hkArray<typename STORAGE::Index, hkContainerHeapAllocator> &indices) const;
    void collectLeaves(typename STORAGE::Index node, hkArray<typename STORAGE::Index, hkContainerHeapAllocator> &indices) const;
    template <class DATA>
    void collectLeavesData(typename STORAGE::Index node, hkArray<DATA, hkContainerHeapAllocator> &leavesData) const;
    template <class COLLECTOR>
    void collectLeavesWithCollector(typename STORAGE::Index node, COLLECTOR &collector) const;
    hkBool checkIntegrity(typename STORAGE::Index) const;
protected:
    void internalInsert(typename STORAGE::Index leafIndex, typename STORAGE::Index insertionPoint,
                        const typename STORAGE::PackAabb &leafAabb);
    void internalInsert(typename STORAGE::Index leafIndex, typename STORAGE::Index insertionPoint);
    typename STORAGE::Index internalRemove(typename STORAGE::Index leafIndex) {
        hkAabb aabb;
        getNode(leafIndex)->getAabb(aabb);
        return internalRemove(leafIndex, aabb);
    }
    typename STORAGE::Index internalRemove(typename STORAGE::Index leafIndex, const typename STORAGE::PackAabb &aabb);
    typename STORAGE::Index nextOptimizationNode();
    void replaceChild(typename STORAGE::Index node, typename STORAGE::Index child, typename STORAGE::Index newChild);
    void updateAabbFromChildren(typename STORAGE::Index node);
    unsigned int updateAabbFromChildrenAndCheckContainement(typename STORAGE::Index node, const typename STORAGE::PackAabb &aabb);
    unsigned int updateAabbFromChildrenAndCheckChange(typename STORAGE::Index node);
public:
    bool isEmpty() const { return m_root == 0; }
    typename STORAGE::Index getRoot() const { return m_root; }
    typename STORAGE::Index nextLeftNode(typename STORAGE::Index node, typename STORAGE::Index root) const;
    typename STORAGE::Index nextRightNode(typename STORAGE::Index node, typename STORAGE::Index root) const;
    int internalIndex(typename STORAGE::Index node, typename STORAGE::Index child) const;
    void initializeRootContext(NodeContext &context, bool useCache) const;
    void fetchChildren(const NodeContext &context, NodeContext *children, bool useCache) const;
    void setContextFromSlot(const typename STORAGE::Index &slot, NodeContext &context, bool useCache) const;
    void setContextFromNode(typename STORAGE::Index, NodeContext &, bool) const;
    void setSlotFromContext(const NodeContext &context, typename STORAGE::Index &slot) const;
    template <class QUERY>
    void processLeaf(QUERY &query, const NodeContext &leaf) const;
    static const hkInternalClassMember Members[];
    unsigned int m_numLeaves;
    unsigned int m_path;
    typename STORAGE::Index m_root;
};

class DefaultTreePtrStorage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DefaultTreePtrStorage);
    DefaultTreePtrStorage(hkFinishLoadedObjectFlag flag) : Tree<DynamicStoragePtr>(flag) {}
    DefaultTreePtrStorage() {}
    static const hkInternalClassMember Members[];
};

class DefaultTree48Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DefaultTree48Storage);
    DefaultTree48Storage(hkFinishLoadedObjectFlag flag) : Tree<DynamicStorage32>(flag) {}
    DefaultTree48Storage() {}
    static const hkInternalClassMember Members[];
};

class DefaultTree32Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DefaultTree32Storage);
    DefaultTree32Storage(hkFinishLoadedObjectFlag flag) : Tree<DynamicStorage16>(flag) {}
    DefaultTree32Storage() {}
    static const hkInternalClassMember Members[];
};

class DefaultTreeInt16Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorageInt16> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DefaultTreeInt16Storage);
    DefaultTreeInt16Storage(hkFinishLoadedObjectFlag flag) : Tree<DynamicStorageInt16>(flag) {}
    DefaultTreeInt16Storage() {}
    static const hkInternalClassMember Members[];
};

}  // namespace hkcdDynamicTree

#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl"
