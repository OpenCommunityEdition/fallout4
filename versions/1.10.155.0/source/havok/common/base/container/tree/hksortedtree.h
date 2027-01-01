#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkSortedTreeBase {
    struct CompareValues {
        template <class T>
        static int compare(const T &a, const T &b) {
            return a < b ? -1 : (b < a ? 1 : 0);
        }
    };
    struct ComparePointers {
        template <class T>
        static int compare(const T &a, const T &b) {
            return *a < *b ? -1 : (*b < *a ? 1 : 0);
        }
    };
    // The generator JKISS32 of George Marsaglia and David Jones.
    struct Prng {
        Prng() { reset(); }

        void reset() {
            m_x = 123456789;
            m_y = 234567891;
            m_z = 345678912;
            m_w = 456789123;
            m_c = 0;
        }

        unsigned int nextUint32();
        int nextInt32() { return static_cast<int>(nextUint32() >> 1); }
        unsigned int m_x;
        unsigned int m_y;
        unsigned int m_z;
        unsigned int m_w;
        unsigned int m_c;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSortedTreeBase);
};

// A binary tree in an array, which is kept in shape by chance alone. Index 0 is no node. In an unused node the first child is the
// node itself and the parent is the next unused node.
template <class T, class OPS = hkSortedTreeBase::CompareValues, class INDEX = int, int GROWTH = 16>
struct hkSortedTree : public hkSortedTreeBase {
    struct Node {
        T m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSortedTree);
    hkSortedTree(int preAllocateSize = 0) { clear(preAllocateSize); }
    void clear(int preAllocateSize = 0);
    int getSize() const { return m_size; }
    void preAllocateNodes(int numNodes);
    INDEX insert(const T &value);
    void update(INDEX index, const T &value);
    void update(INDEX index);
    void remove(INDEX index);
    void optimize(int, int);
    INDEX find(const T &value, INDEX &parent, int &side) const;
    INDEX find(const T &value) const;
    INDEX getRoot() const { return m_root; }
    const Node &getNode(INDEX index) const { return m_nodes[index]; }
    const T &getValue(INDEX index) const { return m_nodes[index].m_value; }
    T &getValue(INDEX index) { return m_nodes[index].m_value; }
    INDEX getMin() const;
    INDEX getMax() const;
    INDEX getFirst() const;
    INDEX getNext(INDEX index) const;
    template <class VISITOR> void traverseMinMax(VISITOR &visitor, INDEX root = 0) const;
    void insertNode(INDEX index);
    void removeNode(INDEX index);
    bool checkIntegrity() const;
    hkArray<Node, hkContainerHeapAllocator> m_nodes;
    int m_size;
    INDEX m_root;
    INDEX m_free;
    Prng m_prng;
};

#include "havok/common/base/container/tree/hksortedtree.inl"
