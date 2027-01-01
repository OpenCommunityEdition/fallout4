#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkContainerHeapAllocator;

struct hkSortedTreeBase {
    struct CompareValues {
    };
    struct ComparePointers {
    };
    struct Prng {
        Prng();
        void reset();
        unsigned int nextUint32();
        int nextInt32();
        unsigned int m_x;
        unsigned int m_y;
        unsigned int m_z;
        unsigned int m_w;
        unsigned int m_c;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSortedTreeBase);
};

template <class T, class OPS, class Allocator, int GROWTH>
struct hkSortedTree : public hkSortedTreeBase {
    struct Node {
        T m_value;
        int m_children[2];
        int m_parent;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSortedTree);
    hkSortedTree(int);
    void clear(int);
    int getSize() const;
    void preAllocateNodes(int);
    int insert(const T &);
    void update(int, const T &);
    void update(int);
    void remove(int);
    void optimize(int, int);
    int find(const T &, int &, int &) const;
    int find(const T &) const;
    int getRoot() const;
    const typename hkSortedTree<T, OPS, int, 16>::Node &getNode(int) const;
    T &getValue(int);
    const T &getValue(int) const;
    int getMin() const;
    int getMax() const;
    int getFirst() const;
    int getNext(int) const;
    void insertNode(int);
    void removeNode(int);
    bool checkIntegrity() const;
    hkArray<typename hkSortedTree<T, OPS, int, 16>::Node, hkContainerHeapAllocator> m_nodes;
    int m_size;
    int m_root;
    int m_free;
    hkSortedTreeBase::Prng m_prng;
};
