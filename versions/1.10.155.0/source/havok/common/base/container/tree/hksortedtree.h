#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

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
        unsigned int m_x;  // 0x0
        unsigned int m_y;  // 0x4
        unsigned int m_z;  // 0x8
        unsigned int m_w;  // 0xc
        unsigned int m_c;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

template <class T, class U, class V, int W>
struct hkSortedTree : public hkSortedTreeBase {
    struct Node {
        T m_value;
        int m_children[2];
        int m_parent;
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    const typename hkSortedTree<T, U, int, 16>::Node & getNode(int) const;
    T & getValue(int);
    const T & getValue(int) const;
    int getMin() const;
    int getMax() const;
    int getFirst() const;
    int getNext(int) const;
    void insertNode(int);
    void removeNode(int);
    bool checkIntegrity() const;
    hkArray<typename hkSortedTree<T, U, int, 16>::Node, hkContainerHeapAllocator> m_nodes;
    int m_size;
    int m_root;
    int m_free;
    hkSortedTreeBase::Prng m_prng;
};
