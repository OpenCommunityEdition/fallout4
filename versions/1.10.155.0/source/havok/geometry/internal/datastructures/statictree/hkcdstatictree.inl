#pragma once

namespace hkcdStaticTree {

template <class STORAGE>
template <class TREE>
inline void Tree<STORAGE>::convertFromDynamicTree(const TREE &tree) {
    clear();
    if (tree.m_numLeaves) {
        // In the copy the nodes are in the order of a walk through the tree: the first child follows its parent.
        TREE compact;
        tree.copyTo(compact);
        const int numNodes = compact.m_numLeaves * 2 - 1;
        hkArray<hkAabb> aabbs(numNodes + 1);
        compact.getNode(1)->getAabb(aabbs[0]);
        this->reserveNodes(numNodes);
        m_domain = aabbs[0];
        for (int i = 0; i < numNodes; ++i) {
            const typename TREE::Node *source = compact.getNode(i + 1);
            typename STORAGE::Node *node = this->getNode(i);
            const hkAabb &parentAabb = aabbs[static_cast<int>(source->getParent())];
            hkAabb aabb;
            source->getAabb(aabb);
            STORAGE::Node::pack(parentAabb, aabb, *node);
            STORAGE::Node::unpack(parentAabb, *node, aabbs[i + 1]);
            if (source->isInternal()) {
                node->setDelta(static_cast<int>(source->getChild(1)) - i - 1);
            } else {
                node->setData(static_cast<int>(source->getData()));
            }
        }
    }
}

template <class STORAGE>
inline int Tree<STORAGE>::findLeafByValue(int value) const {
    for (int i = 0, n = this->getNumNodes(); i < n; ++i) {
        const typename STORAGE::Node *node = this->getNode(i, false);
        if (!node->isInternal() && node->getData() == value) {
            return i;
        }
    }
    return -1;
}

template <class STORAGE>
inline void Tree<STORAGE>::getNodeAabb(int node, hkAabb &aabb) const {
    int current = 0;
    hkAabb currentAabb = m_domain;
    while (current != node) {
        const int children[2] = {current + 1, current + this->getNode(current, false)->getDelta()};
        current = children[node >= children[1] ? 1 : 0];
        hkAabb childAabb;
        STORAGE::Node::unpack(currentAabb, *this->getNode(current, false), childAabb);
        currentAabb = childAabb;
    }
    aabb = currentAabb;
}

template <class STORAGE>
template <class COLLECTOR>
inline void Tree<STORAGE>::collectLeavesWithCollector(int node, COLLECTOR &collector) const {
    for (int i = node, last = node; i <= last; ++i) {
        const typename STORAGE::Node *current = this->getNode(i, false);
        if (current->isInternal()) {
            last = hkMath::max2(last, i + current->getDelta());
        } else {
            collector.append(this, i);
        }
    }
}

template <class STORAGE>
inline void Tree<STORAGE>::collectLeaves(int node, hkArray<int, hkContainerHeapAllocator> &indices) const {
    LeafIndexCollector collector(indices);
    collectLeavesWithCollector(node, collector);
}

template <class STORAGE>
inline void Tree<STORAGE>::initializeRootContext(NodeContext &context, bool useCache) const {
    context.m_aabb = m_domain;
    context.m_node = this->getNode(0, useCache);
    context.m_index = 0;
}

template <class STORAGE>
inline void Tree<STORAGE>::fetchChildren(const NodeContext &context, NodeContext *children, bool useCache) const {
    children[0].m_index = context.m_index + 1;
    children[1].m_index = context.m_index + context->getDelta();
    children[0].m_node = this->getNode(children[0].m_index, useCache);
    children[1].m_node = this->getNode(children[1].m_index, useCache);
    STORAGE::Node::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
}

template <class STORAGE>
inline void Tree<STORAGE>::setContextFromSlot(const Slot &slot, NodeContext &context, bool useCache) const {
    context.m_index = slot.m_index;
    context.m_node = this->getNode(slot.m_index, useCache);
    context.m_aabb = slot.m_aabb;
}

template <class STORAGE>
inline void Tree<STORAGE>::setSlotFromContext(const NodeContext &context, Slot &slot) const {
    slot = context;
}

template <class STORAGE>
template <class QUERY>
inline void Tree<STORAGE>::processLeaf(QUERY &query, const NodeContext &leaf) const {
    query.processLeaf(leaf);
}

template <int BITS>
inline int Filtering<BITS>::get(const unsigned int *clusters, int node) {
    const int bit = node * BITS;
    return (clusters[bit / 32] >> (bit % 32)) & ((1 << BITS) - 1);
}

template <int BITS>
inline void Filtering<BITS>::set(unsigned int *clusters, int node, int value) {
    const int bit = node * BITS;
    unsigned int &cluster = clusters[bit / 32];
    const int shift = bit % 32;
    cluster = (cluster & ~(((1 << BITS) - 1) << shift)) | (value << shift);
}

template <int BITS>
template <class TREE>
inline bool Filtering<BITS>::computeFilter(const TREE &tree, unsigned int *clusters) {
    if (!tree.isEmpty()) {
        typename TREE::NodeContext root;
        tree.initializeRootContext(root, false);
        return computeFilter(tree, root, clusters);
    }
    return false;
}

template <int BITS>
template <class TREE>
inline bool Filtering<BITS>::computeFilter(const TREE &tree, const typename TREE::NodeContext &node, unsigned int *clusters) {
    if (node->isInternal()) {
        typename TREE::NodeContext children[2];
        tree.fetchChildren(node, children, false);
        const bool any = computeFilter(tree, children[0], clusters) | computeFilter(tree, children[1], clusters);
        set(clusters, node.m_index, any);
        return any;
    }
    return get(clusters, node.m_index) != 0;
}

}  // namespace hkcdStaticTree
