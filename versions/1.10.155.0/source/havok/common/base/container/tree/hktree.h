#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

// A tree with any number of children. Several roots are siblings of each other.
template <class T>
class hkTree {
public:
    struct Node {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Node);
        Node(const T &t) : m_firstChild(0), m_nextSibling(0), m_parent(0), m_value(t) {}
        Node *m_firstChild;
        Node *m_nextSibling;
        Node *m_parent;
        T m_value;
    };
    typedef Node *Iter;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTree);
    hkTree();
    ~hkTree();
    void clear();
    Node *appendSibling(Node *iter, const T &t);
    Node *appendChild(Node *parent, const T &t);
    void remove(Node *iter);
    void setValue(Node *iter, const T &t);
    T &getValue(Node *iter) const;
    int getDepth(Node *iter) const;
    int getNumChildren(Node *iter) const;
    Node *iterGetFirst() const;
    Node *iterNext(Node *iter) const;
    Node *iterParent(Node *iter) const;
    Node *iterChildren(Node *iter) const;
    Node *iterNextPreOrder(Node *iter) const;
    Node *iterNextPreOrderSkippingChildren(Node *iter) const;
private:
    Node *m_root;
};

#include "havok/common/base/container/tree/hktree.inl"
