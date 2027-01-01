#pragma once
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;
namespace hkTrait { template <int T> struct TraitBool; }
namespace hkcdStaticTree { class DynamicStorage32; class DynamicStorage4; class DynamicStorage5; class DynamicStorage6; template <class T> class Tree; }

namespace hkcdStaticTree {

template <class T>
class Tree : public T {
public:
    struct LeafIndexCollector {
        // TODO LeafIndexCollector: DEPENDENT LeafIndexCollector(hkArray<DEPENDENT, hkContainerHeapAllocator> &)
        // TODO append: DEPENDENT append(const hkcdStaticTree::Tree<T> *, DEPENDENT)
        // TODO m_indicesArray: its type differs between instantiations, such as ?
    };
    struct Slot {
        char operator==(const hkTrait::TraitBool<1> &) const;
        Slot();
        const typename hkcdStaticTree::Tree<T>::Slot & operator=(const typename hkcdStaticTree::Tree<T>::Slot & s);
        hkAabb m_aabb;
        hkPadSpu<int> m_index;
    };
    struct NodeContext : public hkcdStaticTree::Tree<T>::Slot {
        char operator==(const hkTrait::TraitBool<1> &) const;
        NodeContext();
        const typename hkcdStaticTree::Tree<T>::NodeContext & operator=(const typename hkcdStaticTree::Tree<T>::NodeContext & s);
        const typename T::Node * operator->() const;
        const typename T::Node * m_node;
    };
    typedef typename T::Node Node;
    typedef int Index;
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    static const hkClass & staticClass();
    Tree(hkFinishLoadedObjectFlag flag);
    Tree();
    ~Tree();
    bool isEmpty() const;
    int getRoot() const;
    void clear();
    int getMemoryFootPrint() const;
    void getDomain(hkAabb & aabbOut) const;
    int findLeafByValue(int value) const;
    void getNodeAabb(int node, hkAabb & aabb) const;
    void shallowCopy(const hkcdStaticTree::Tree<T> &);
    void collectLeaves(int node, hkArray<int, hkContainerHeapAllocator> & indices) const;
    int countLeaves(int) const;
    int getAnscenstor(int, int) const;
    int getParent(int) const;
    int getLevel(int) const;
    void initializeRootContext(typename hkcdStaticTree::Tree<T>::NodeContext & context, bool useCache) const;
    void fetchChildren(const typename hkcdStaticTree::Tree<T>::NodeContext & context, typename hkcdStaticTree::Tree<T>::NodeContext * children, bool useCache) const;
    void setContextFromSlot(const typename hkcdStaticTree::Tree<T>::Slot & slot, typename hkcdStaticTree::Tree<T>::NodeContext & context, bool useCache) const;
    void setContextFromNode(int, typename hkcdStaticTree::Tree<T>::NodeContext &, bool) const;
    void setSlotFromContext(const typename hkcdStaticTree::Tree<T>::NodeContext & context, typename hkcdStaticTree::Tree<T>::Slot & slot) const;
    static const hkInternalClassMember Members[0];
    hkAabb m_domain;
};

template <int T>
struct Filtering {
    static int get(const unsigned int * clusters, int node);
    static void set(unsigned int * clusters, int node, int value);
    static int computeSizeInClusters(int numNodes);
};

class DefaultTreeStorage4 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DefaultTreeStorage4(hkFinishLoadedObjectFlag flag);
    DefaultTreeStorage4();
    static const hkInternalClassMember Members[0];
};

class DefaultTreeStorage5 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DefaultTreeStorage5(hkFinishLoadedObjectFlag flag);
    DefaultTreeStorage5();
    static const hkInternalClassMember Members[0];
};

class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DefaultTreeStorage6(hkFinishLoadedObjectFlag flag);
    DefaultTreeStorage6();
    ~DefaultTreeStorage6();
    static const hkInternalClassMember Members[0];
};

class DefaultTreeStorage32 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage32> {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DefaultTreeStorage32(hkFinishLoadedObjectFlag flag);
    DefaultTreeStorage32();
    static const hkInternalClassMember Members[0];
};

}  // namespace hkcdStaticTree
