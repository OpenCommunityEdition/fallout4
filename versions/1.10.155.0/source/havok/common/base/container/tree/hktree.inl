#pragma once

template <class T>
inline hkTree<T>::hkTree() : m_root(0) {}

template <class T>
inline hkTree<T>::~hkTree() {
    clear();
}

template <class T>
inline void hkTree<T>::clear() {
    if (m_root) {
        remove(m_root);
        m_root = 0;
    }
}

template <class T>
typename hkTree<T>::Node *hkTree<T>::appendChild(Node *parent, const T &t) {
    Node *node = new Node(t);
    node->m_parent = parent;
    if (parent) {
        if (Node *last = parent->m_firstChild) {
            while (last->m_nextSibling) {
                last = last->m_nextSibling;
            }
            last->m_nextSibling = node;
        } else {
            parent->m_firstChild = node;
        }
    } else {
        if (Node *last = m_root) {
            while (last->m_nextSibling) {
                last = last->m_nextSibling;
            }
            last->m_nextSibling = node;
        } else {
            m_root = node;
        }
    }
    return node;
}

template <class T>
inline typename hkTree<T>::Node *hkTree<T>::appendSibling(Node *iter, const T &t) {
    return appendChild(iter->m_parent, t);
}

template <class T>
void hkTree<T>::remove(Node *iter) {
    if (iter->m_parent) {
        Node *node = iter->m_parent->m_firstChild;
        if (node == iter) {
            iter->m_parent->m_firstChild = 0;
        } else {
            while (node->m_nextSibling != iter) {
                node = node->m_nextSibling;
            }
            node->m_nextSibling = iter->m_nextSibling;
        }
        iter->m_parent = 0;
    }

    // Always the deepest first child, until nothing is left.
    Node *node = iter;
    do {
        while (node->m_firstChild) {
            node = node->m_firstChild;
        }
        Node *next = node->m_nextSibling ? node->m_nextSibling : node->m_parent;
        if (node->m_parent) {
            node->m_parent->m_firstChild = 0;
        }
        delete node;
        node = next;
    } while (node);
}

template <class T>
inline void hkTree<T>::setValue(Node *iter, const T &t) {
    iter->m_value = t;
}

template <class T>
inline T &hkTree<T>::getValue(Node *iter) const {
    return iter->m_value;
}

template <class T>
inline int hkTree<T>::getDepth(Node *iter) const {
    int depth = 0;
    while (iter->m_parent) {
        iter = iter->m_parent;
        depth++;
    }
    return depth;
}

template <class T>
inline int hkTree<T>::getNumChildren(Node *iter) const {
    int numChildren = 0;
    for (Node *child = iter->m_firstChild; child; child = child->m_nextSibling) {
        numChildren++;
    }
    return numChildren;
}

template <class T>
inline typename hkTree<T>::Node *hkTree<T>::iterGetFirst() const {
    return m_root;
}

template <class T>
inline typename hkTree<T>::Node *hkTree<T>::iterNext(Node *iter) const {
    return iter->m_nextSibling;
}

template <class T>
inline typename hkTree<T>::Node *hkTree<T>::iterParent(Node *iter) const {
    return iter->m_parent;
}

template <class T>
inline typename hkTree<T>::Node *hkTree<T>::iterChildren(Node *iter) const {
    return iter->m_firstChild;
}

template <class T>
inline typename hkTree<T>::Node *hkTree<T>::iterNextPreOrder(Node *iter) const {
    return iter->m_firstChild ? iter->m_firstChild : iterNextPreOrderSkippingChildren(iter);
}

template <class T>
inline typename hkTree<T>::Node *hkTree<T>::iterNextPreOrderSkippingChildren(Node *iter) const {
    while (iter && !iter->m_nextSibling) {
        iter = iter->m_parent;
    }
    return iter ? iter->m_nextSibling : 0;
}
