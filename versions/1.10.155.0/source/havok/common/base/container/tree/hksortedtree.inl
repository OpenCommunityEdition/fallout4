#pragma once

inline unsigned int hkSortedTreeBase::Prng::nextUint32() {
    m_y ^= m_y << 5;
    m_y ^= m_y >> 7;
    m_y ^= m_y << 22;
    const int t = static_cast<int>(m_z + m_w + m_c);
    m_z = m_w;
    m_c = t < 0;
    m_w = t & 0x7fffffff;
    m_x += 1411392427;
    return m_x + m_y + m_w;
}

template <class T, class OPS, class INDEX, int GROWTH>
void hkSortedTree<T, OPS, INDEX, GROWTH>::clear(int preAllocateSize) {
    m_root = 0;
    m_free = 0;
    m_size = 0;
    m_prng.reset();
    m_nodes.clearAndDeallocate();
    m_nodes.expandOne();
    preAllocateNodes(preAllocateSize);
}

template <class T, class OPS, class INDEX, int GROWTH>
void hkSortedTree<T, OPS, INDEX, GROWTH>::preAllocateNodes(int numNodes) {
    if (numNodes) {
        const int first = m_nodes.getSize();
        const int last = first + numNodes - 1;
        m_nodes.expandBy(numNodes);
        for (int i = first; i < last; ++i) {
            m_nodes[i].m_parent = INDEX(i + 1);
            m_nodes[i].m_children[0] = INDEX(i);
        }
        m_nodes[last].m_parent = m_free;
        m_nodes[last].m_children[0] = INDEX(last);
        m_free = INDEX(first);
    }
}

template <class T, class OPS, class INDEX, int GROWTH>
INDEX hkSortedTree<T, OPS, INDEX, GROWTH>::insert(const T &value) {
    if (!m_free) {
        preAllocateNodes(GROWTH);
    }
    const INDEX index = m_free;
    m_free = m_nodes[index].m_parent;
    m_nodes[index].m_value = value;
    insertNode(index);
    m_size++;
    return index;
}

template <class T, class OPS, class INDEX, int GROWTH>
inline void hkSortedTree<T, OPS, INDEX, GROWTH>::update(INDEX index, const T &value) {
    removeNode(index);
    m_nodes[index].m_value = value;
    insertNode(index);
}

template <class T, class OPS, class INDEX, int GROWTH>
inline void hkSortedTree<T, OPS, INDEX, GROWTH>::update(INDEX index) {
    removeNode(index);
    insertNode(index);
}

template <class T, class OPS, class INDEX, int GROWTH>
void hkSortedTree<T, OPS, INDEX, GROWTH>::remove(INDEX index) {
    removeNode(index);
    m_nodes[index].m_parent = m_free;
    m_size--;
    m_free = index;
}

template <class T, class OPS, class INDEX, int GROWTH>
inline INDEX hkSortedTree<T, OPS, INDEX, GROWTH>::find(const T &value, INDEX &parent, int &side) const {
    INDEX current = m_root;
    parent = 0;
    side = 0;
    while (current) {
        const Node &node = m_nodes[current];
        const int order = OPS::compare(value, node.m_value);
        if (order == 0) {
            break;
        }
        parent = current;
        side = order < 0 ? 0 : 1;
        current = node.m_children[side];
    }
    return current;
}

template <class T, class OPS, class INDEX, int GROWTH>
inline INDEX hkSortedTree<T, OPS, INDEX, GROWTH>::find(const T &value) const {
    INDEX parent;
    int side;
    return find(value, parent, side);
}

template <class T, class OPS, class INDEX, int GROWTH>
INDEX hkSortedTree<T, OPS, INDEX, GROWTH>::getMin() const {
    INDEX index = m_root;
    if (index) {
        while (m_nodes[index].m_children[0]) {
            index = m_nodes[index].m_children[0];
        }
    }
    return index;
}

template <class T, class OPS, class INDEX, int GROWTH>
INDEX hkSortedTree<T, OPS, INDEX, GROWTH>::getMax() const {
    INDEX index = m_root;
    if (index) {
        while (m_nodes[index].m_children[1]) {
            index = m_nodes[index].m_children[1];
        }
    }
    return index;
}

template <class T, class OPS, class INDEX, int GROWTH>
INDEX hkSortedTree<T, OPS, INDEX, GROWTH>::getFirst() const {
    for (int i = 1; i < m_nodes.getSize(); ++i) {
        if (m_nodes[i].m_children[0] != INDEX(i)) {
            return INDEX(i);
        }
    }
    return 0;
}

template <class T, class OPS, class INDEX, int GROWTH>
INDEX hkSortedTree<T, OPS, INDEX, GROWTH>::getNext(INDEX index) const {
    if (index) {
        for (int i = index + 1; i < m_nodes.getSize(); ++i) {
            if (m_nodes[i].m_children[0] != INDEX(i)) {
                return INDEX(i);
            }
        }
    }
    return 0;
}

// Visits the values from the smallest to the largest.
template <class T, class OPS, class INDEX, int GROWTH>
template <class VISITOR>
void hkSortedTree<T, OPS, INDEX, GROWTH>::traverseMinMax(VISITOR &visitor, INDEX root) const {
    if (!root) {
        root = m_root;
    }
    if (root) {
        const Node &node = m_nodes[root];
        if (node.m_children[0]) {
            traverseMinMax(visitor, node.m_children[0]);
        }
        visitor(node.m_value);
        if (node.m_children[1]) {
            traverseMinMax(visitor, node.m_children[1]);
        }
    }
}

template <class T, class OPS, class INDEX, int GROWTH>
void hkSortedTree<T, OPS, INDEX, GROWTH>::insertNode(INDEX index) {
    Node &newNode = m_nodes[index];
    INDEX current = m_root;
    if (current) {
        for (;;) {
            Node &node = m_nodes[current];
            const int side = OPS::compare(newNode.m_value, node.m_value) < 0 ? 0 : 1;
            if (node.m_children[side]) {
                current = node.m_children[side];
            } else {
                node.m_children[side] = index;
                newNode.m_parent = current;
                break;
            }
        }
    } else {
        m_root = index;
        newNode.m_parent = 0;
    }
    newNode.m_children[0] = 0;
    newNode.m_children[1] = 0;
}

// A node with two children is replaced by one of them, chosen by chance, and the other one goes to the near end of that subtree.
template <class T, class OPS, class INDEX, int GROWTH>
void hkSortedTree<T, OPS, INDEX, GROWTH>::removeNode(INDEX index) {
    Node &node = m_nodes[index];
    const INDEX parent = node.m_parent;
    INDEX &link = parent ? (m_nodes[parent].m_children[0] == index ? m_nodes[parent].m_children[0] : m_nodes[parent].m_children[1]) : m_root;
    if (node.m_children[0]) {
        if (node.m_children[1]) {
            const int side = m_prng.nextInt32() & 1;
            const int other = 1 - side;
            INDEX leaf = node.m_children[side];
            while (m_nodes[leaf].m_children[other]) {
                leaf = m_nodes[leaf].m_children[other];
            }
            m_nodes[leaf].m_children[other] = node.m_children[other];
            m_nodes[node.m_children[other]].m_parent = leaf;
            link = node.m_children[side];
            m_nodes[node.m_children[side]].m_parent = parent;
        } else {
            link = node.m_children[0];
            m_nodes[node.m_children[0]].m_parent = parent;
        }
    } else if (node.m_children[1]) {
        link = node.m_children[1];
        m_nodes[node.m_children[1]].m_parent = parent;
    } else {
        link = 0;
    }
    node.m_parent = 0;
    node.m_children[0] = index;
}
