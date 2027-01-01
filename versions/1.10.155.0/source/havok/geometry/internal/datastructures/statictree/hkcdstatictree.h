#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;
namespace hkTrait { template <bool B> struct TraitBool; }
namespace hkcdStaticTree { class DynamicStorage32; class DynamicStorage4; class DynamicStorage5; class DynamicStorage6; template <class STORAGE> class Tree; }

namespace hkcdStaticTree {

template <class STORAGE>
class Tree : public STORAGE {
public:
    struct LeafIndexCollector {
        LeafIndexCollector(hkArray<int, hkContainerHeapAllocator> &indicesArray) : m_indicesArray(indicesArray) {}
        void append(const hkcdStaticTree::Tree<STORAGE> *tree, int leaf) { m_indicesArray.pushBack(leaf); }
        hkArray<int, hkContainerHeapAllocator> &m_indicesArray;
    };
    struct Slot {
        char operator==(const hkTrait::TraitBool<1> &) const;
        Slot() {}
        const Slot &operator=(const Slot &s) {
            m_aabb = s.m_aabb;
            m_index = s.m_index;
            return *this;
        }
        hkAabb m_aabb;
        hkPadSpu<int> m_index;
    };
    struct NodeContext : public Slot {
        char operator==(const hkTrait::TraitBool<1> &) const;
        NodeContext() {}
        const NodeContext &operator=(const NodeContext &s) {
            Slot::operator=(s);
            m_node = s.m_node;
            return *this;
        }
        const typename STORAGE::Node *operator->() const { return m_node; }
        const typename STORAGE::Node *m_node;
    };
    typedef typename STORAGE::Node Node;
    typedef int Index;
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    static const hkClass &staticClass();
    Tree(hkFinishLoadedObjectFlag flag) : STORAGE(flag) {}
    Tree() { m_domain.setEmpty(); }
    ~Tree() {}
    bool isEmpty() const { return this->getNumNodes() == 0; }
    int getRoot() const { return 0; }
    void clear() {
        STORAGE::clear();
        m_domain.setEmpty();
    }
    template <class TREE>
    void convertFromDynamicTree(const TREE &tree);
    int getMemoryFootPrint() const;
    void getDomain(hkAabb &aabbOut) const { aabbOut = m_domain; }
    int findLeafByValue(int value) const;
    void getNodeAabb(int node, hkAabb &aabb) const;
    void shallowCopy(const hkcdStaticTree::Tree<STORAGE> &);
    template <class COLLECTOR>
    void collectLeavesWithCollector(int node, COLLECTOR &collector) const;
    void collectLeaves(int node, hkArray<int, hkContainerHeapAllocator> &indices) const;
    int countLeaves(int) const;
    int getAnscenstor(int, int) const;
    int getParent(int) const;
    int getLevel(int) const;
    void initializeRootContext(NodeContext &context, bool useCache) const;
    void fetchChildren(const NodeContext &context, NodeContext *children, bool useCache) const;
    void setContextFromSlot(const Slot &slot, NodeContext &context, bool useCache) const;
    void setContextFromNode(int, NodeContext &, bool) const;
    void setSlotFromContext(const NodeContext &context, Slot &slot) const;
    template <class QUERY>
    void processLeaf(QUERY &query, const NodeContext &leaf) const;
    static const hkInternalClassMember Members[];
    hkAabb m_domain;
};

template <int BITS>
struct Filtering {
    static int get(const unsigned int *clusters, int node);
    static void set(unsigned int *clusters, int node, int value);
    static int computeSizeInClusters(int numNodes) { return (numNodes * BITS + 31) / 32; }
    template <class TREE>
    static bool computeFilter(const TREE &tree, unsigned int *clusters);
    template <class TREE>
    static bool computeFilter(const TREE &tree, const typename TREE::NodeContext &node, unsigned int *clusters);
};

class DefaultTreeStorage4 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DefaultTreeStorage4);
    DefaultTreeStorage4(hkFinishLoadedObjectFlag flag) : Tree<DynamicStorage4>(flag) {}
    DefaultTreeStorage4() {}
    static const hkInternalClassMember Members[];
};

class DefaultTreeStorage5 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DefaultTreeStorage5);
    DefaultTreeStorage5(hkFinishLoadedObjectFlag flag) : Tree<DynamicStorage5>(flag) {}
    DefaultTreeStorage5() {}
    static const hkInternalClassMember Members[];
};

class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DefaultTreeStorage6);
    DefaultTreeStorage6(hkFinishLoadedObjectFlag flag) : Tree<DynamicStorage6>(flag) {}
    DefaultTreeStorage6() {}
    ~DefaultTreeStorage6() {}
    static const hkInternalClassMember Members[];
};

class DefaultTreeStorage32 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage32> {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DefaultTreeStorage32);
    DefaultTreeStorage32(hkFinishLoadedObjectFlag flag) : Tree<DynamicStorage32>(flag) {}
    DefaultTreeStorage32() {}
    static const hkInternalClassMember Members[];
};

}  // namespace hkcdStaticTree

#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.inl"
