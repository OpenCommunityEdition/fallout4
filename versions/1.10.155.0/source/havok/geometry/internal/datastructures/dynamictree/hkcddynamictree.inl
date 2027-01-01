#pragma once

namespace hkcdDynamicTree {

template <class TREE_A, class TREE_B>
inline void cloneNode(const typename TREE_A::Node *source, typename TREE_B::Node *destination);

template <class STORAGE>
template <class DATA>
inline typename STORAGE::Index Tree<STORAGE>::insert(const typename STORAGE::PackAabb &aabb, DATA leafData) {
    const Index leaf = this->allocateNode();
    Node *node = getNode(leaf);
    node->setChild(0, 0);
    node->setData(leafData);
    node->setAabb(aabb);
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}

template <class STORAGE>
template <class AABB>
inline void Tree<STORAGE>::insert(const AABB *aabbs, int numAabbs, int firstLeafData) {
    for (int i = 0; i < numAabbs; ++i) {
        insert(aabbs[i], firstLeafData + i);
    }
}

template <class STORAGE>
inline void Tree<STORAGE>::update(typename STORAGE::Index leaf, const typename STORAGE::PackAabb &aabb) {
    internalRemove(leaf);
    getNode(leaf)->setAabb(aabb);
    internalInsert(leaf, m_root);
}

template <class STORAGE>
inline void Tree<STORAGE>::refitUpdate(typename STORAGE::Index leaf, const typename STORAGE::PackAabb &aabb) {
    getNode(leaf)->setAabb(aabb);
    Index parent = getNode(leaf)->getParent();
    while (parent) {
        Node *node = getNode(parent);
        hkAabb nodeAabb;
        node->getAabb(nodeAabb);
        if (!nodeAabb.notContains(aabb)) {
            break;
        }
        nodeAabb.includeAabb(aabb);
        node->setAabb(nodeAabb);
        parent = node->getParent();
    }
}

template <class STORAGE>
inline bool Tree<STORAGE>::shrinkRefitUpdate(typename STORAGE::Index leaf, const typename STORAGE::PackAabb &aabb) {
    getNode(leaf)->setAabb(aabb);
    Index parent = getNode(leaf)->getParent();
    while (parent) {
        if (updateAabbFromChildrenAndCheckChange(parent)) {
            return false;
        }
        parent = getNode(parent)->getParent();
    }
    return true;
}

template <class STORAGE>
inline void Tree<STORAGE>::remove(typename STORAGE::Index leaf) {
    internalRemove(leaf);
    this->releaseNode(leaf);
    --m_numLeaves;
}

template <class STORAGE>
inline hkSimdFloat32 Tree<STORAGE>::computeCost() const {
    hkSimdFloat32 cost;
    cost.setZero();
    const hkSimdFloat32 minArea = hkSimdFloat32::fromFloat(1.1920929e-7f);
    for (Index node = m_root; node; node = nextLeftNode(node, 0)) {
        if (getNode(node, false)->isInternal()) {
            const hkSimdFloat32 area = surfaceArea(node);
            if (area > minArea) {
                const Index left = getNode(node, false)->getChild(0);
                const Index right = getNode(node, false)->getChild(1);
                const hkSimdFloat32 leftArea = surfaceArea(left);
                const hkSimdFloat32 rightArea = surfaceArea(right);
                const hkSimdFloat32 numLeft = hkSimdFloat32::fromInt32(countLeaves(left));
                const hkSimdFloat32 numRight = hkSimdFloat32::fromInt32(countLeaves(right));
                cost.add(leftArea / area * numLeft + rightArea / area * numRight);
            }
        }
    }
    return cost;
}

template <class STORAGE>
inline unsigned int Tree<STORAGE>::SAHBin::Sorter::operator()(typename STORAGE::Index x, typename STORAGE::Index y) const {
    hkAabb aabbX;
    m_tree.getNode(x, false)->getAabb(aabbX);
    hkAabb aabbY;
    m_tree.getNode(y, false)->getAabb(aabbY);
    hkVector4f centerX;
    aabbX.getCenter(centerX);
    hkVector4f centerY;
    aabbY.getCenter(centerY);
    return centerX.getComponent(m_axis).isLess(centerY.getComponent(m_axis));
}

template <class STORAGE>
inline hkResult Tree<STORAGE>::rebuildSAH(int flags, int numBins, int bottomUpThreshold) {
    hkResult result = rebuildBranchSAH(m_root, (flags & RSAH_FLAG_MINIMIZE) != 0, numBins, bottomUpThreshold);
    if (result != HK_SUCCESS) {
        return HK_FAILURE;
    }
    if (flags & RSAH_FLAG_COMPACT) {
        compactIndices();
    }
    return HK_SUCCESS;
}

template <class STORAGE>
template <class TREE>
inline void Tree<STORAGE>::copyTo(TREE &other) const {
    other.clear();
    other.reserveNodes(m_numLeaves * 2);
    if (m_root) {
        hkArray<Index> parents;
        parents.setSize(this->getNodeCapacity(), 0);
        hkInplaceArray<Index, 64> stack;
        stack.pushBack(0);
        Index current = m_root;
        int side = 0;
        do {
            const Node *source = getNode(current, false);
            hkAabb aabb;
            source->getAabb(aabb);
            const Index parent = parents[static_cast<int>(current)];
            const typename TREE::Index copy = other.allocateNode();
            typename TREE::Node *node = other.getNode(copy);
            node->setParent(parent);
            node->setAabb(aabb);
            if (parent) {
                other.getNode(parent)->setChild(side, copy);
            } else {
                other.m_root = copy;
            }
            const Index left = source->getChild(0);
            const Index right = source->getChild(1);
            if (source->isInternal()) {
                parents[static_cast<int>(left)] = copy;
                parents[static_cast<int>(right)] = copy;
                stack.pushBack(right);
                current = left;
                side = 0;
            } else {
                node->setChild(0, left);
                node->setChild(1, right);
                current = stack.back();
                stack.popBack();
                side = 1;
            }
        } while (current);
    }
    other.m_numLeaves = m_numLeaves;
    other.m_path = m_path;
}

template <class STORAGE>
inline void Tree<STORAGE>::compactIndices() {
    if (m_root) {
        Tree<STORAGE> compact;
        copyTo(compact);
        this->exchange(compact);
        m_root = 1;
    }
}

template <class STORAGE>
inline void Tree<STORAGE>::internalInsert(typename STORAGE::Index leafIndex, typename STORAGE::Index insertionPoint) {
    hkAabb aabb;
    getNode(leafIndex)->getAabb(aabb);
    internalInsert(leafIndex, insertionPoint, aabb);
}

template <class STORAGE>
inline void Tree<STORAGE>::internalInsert(typename STORAGE::Index leafIndex, typename STORAGE::Index insertionPoint,
                                          const typename STORAGE::PackAabb &leafAabb) {
    if (insertionPoint) {
        Node *parent = getNode(this->allocateNode());
        Node *sibling = getNode(insertionPoint);
        if (sibling->isInternal()) {
            typename STORAGE::Metric::MetricData metricData;
            this->metricInitialize(leafAabb, metricData);
            do {
                Node *children[2] = {getNode(sibling->getChild(0)), getNode(sibling->getChild(1))};
                sibling->include(leafAabb);
                sibling = children[this->metricSelect(metricData, children[0], children[1])];
            } while (sibling->isInternal());
        }
        const Index parentIndex = getIndex(parent);
        if (sibling->getParent()) {
            replaceChild(sibling->getParent(), getIndex(sibling), parentIndex);
        } else {
            m_root = parentIndex;
        }
        parent->setParent(sibling->getParent());
        parent->setChild(0, getIndex(sibling));
        parent->setChild(1, leafIndex);
        sibling->setParent(parentIndex);
        getNode(leafIndex)->setParent(parentIndex);
        hkAabb siblingAabb;
        sibling->getAabb(siblingAabb);
        parent->merge(siblingAabb, leafAabb);
    } else {
        m_root = leafIndex;
        getNode(leafIndex)->setParent(0);
    }
}

template <class STORAGE>
inline typename STORAGE::Index Tree<STORAGE>::internalRemove(typename STORAGE::Index leafIndex, const typename STORAGE::PackAabb &aabb) {
    if (leafIndex != m_root) {
        Node *leaf = getNode(leafIndex);
        Node *parent = getNode(leaf->getParent());
        Node *sibling = getNode(parent->getChild(1 - internalIndex(leaf->getParent(), leafIndex)));
        if (parent->getParent()) {
            sibling->setParent(parent->getParent());
            replaceChild(parent->getParent(), leaf->getParent(), getIndex(sibling));
            this->releaseNode(leaf->getParent());
            Node *node = getNode(sibling->getParent());
            do {
                const Index next = node->getParent();
                const Index current = getIndex(node);
                if (updateAabbFromChildrenAndCheckContainement(current, aabb)) {
                    return current;
                }
                node = next ? getNode(next) : 0;
            } while (node);
        } else {
            this->releaseNode(m_root);
            m_root = getIndex(sibling);
            sibling->setParent(0);
        }
    } else {
        m_root = 0;
    }
    return m_root;
}

template <class STORAGE>
inline typename STORAGE::Index Tree<STORAGE>::nextOptimizationNode() {
    unsigned int path = m_path++;
    const Node *node = getNode(m_root);
    do {
        node = getNode(node->getChild(path & 1));
        path = (path >> 1) | (path << 31);
    } while (node->isInternal());
    return getIndex(node);
}

template <class STORAGE>
inline void Tree<STORAGE>::replaceChild(typename STORAGE::Index node, typename STORAGE::Index child, typename STORAGE::Index newChild) {
    getNode(node)->setChild(internalIndex(node, child), newChild);
}

template <class STORAGE>
inline void Tree<STORAGE>::updateAabbFromChildren(typename STORAGE::Index node) {
    Node *parent = getNode(node);
    const Node *leftNode = getNode(parent->getChild(0));
    const Node *rightNode = getNode(parent->getChild(1));
    hkAabb left;
    leftNode->getAabb(left);
    hkAabb right;
    rightNode->getAabb(right);
    parent->merge(left, right);
}

template <class STORAGE>
inline unsigned int Tree<STORAGE>::updateAabbFromChildrenAndCheckContainement(typename STORAGE::Index node,
                                                                              const typename STORAGE::PackAabb &aabb) {
    Node *parent = getNode(node);
    hkAabb left;
    getNode(parent->getChild(0))->getAabb(left);
    hkAabb right;
    getNode(parent->getChild(1))->getAabb(right);
    left.includeAabb(right);
    parent->setAabb(left);
    return left.contains(aabb);
}

template <class STORAGE>
inline unsigned int Tree<STORAGE>::updateAabbFromChildrenAndCheckChange(typename STORAGE::Index node) {
    Node *parent = getNode(node);
    hkAabb previous;
    parent->getAabb(previous);
    hkAabb left;
    getNode(parent->getChild(0))->getAabb(left);
    hkAabb right;
    getNode(parent->getChild(1))->getAabb(right);
    left.includeAabb(right);
    parent->setAabb(left);
    return left.equals(previous);
}

template <class STORAGE>
inline typename STORAGE::Index Tree<STORAGE>::getAnscenstor(typename STORAGE::Index node, int level) const {
    while (level) {
        const Index parent = getNode(node, false)->getParent();
        --level;
        if (!parent) {
            break;
        }
        node = parent;
    }
    return node;
}

template <class STORAGE>
inline hkSimdFloat32 Tree<STORAGE>::surfaceArea(typename STORAGE::Index node) const {
    hkAabb aabb;
    getNode(node, false)->getAabb(aabb);
    hkVector4f extents;
    aabb.getExtents(extents);
    hkVector4f shifted;
    shifted.setPermutation<hkVectorPermutation::YZXW>(extents);
    return extents.dot<3>(shifted);
}

template <class STORAGE>
inline int Tree<STORAGE>::getHeight(typename STORAGE::Index node) const {
    int height = 0;
    if (node) {
        const int level = getLevel(node);
        if (getNode(node, false)->isInternal()) {
            for (Index i = getNode(node, false)->getChild(0); i; i = nextLeftNode(i, node)) {
                if (!getNode(i, false)->isInternal()) {
                    height = hkMath::max2(height, getLevel(i) - level);
                }
            }
        } else {
            height = hkMath::max2(height, getLevel(node) - level);
        }
    }
    return height;
}

template <class STORAGE>
inline int Tree<STORAGE>::countLeaves(typename STORAGE::Index node) const {
    int count = 0;
    if (node) {
        if (getNode(node, false)->isInternal()) {
            for (Index i = getNode(node, false)->getChild(0); i; i = nextLeftNode(i, node)) {
                count += getNode(i, false)->isInternal() ? 0 : 1;
            }
        } else {
            count = 1;
        }
    }
    return count;
}

template <class STORAGE>
inline void Tree<STORAGE>::collectNodes(typename STORAGE::Index node, hkArray<typename STORAGE::Index,
                                        hkContainerHeapAllocator> &indices) const {
    if (node) {
        indices.pushBack(node);
        if (getNode(node, false)->isInternal()) {
            for (Index i = getNode(node, false)->getChild(0); i; i = nextLeftNode(i, node)) {
                indices.pushBack(i);
            }
        }
    }
}

template <class STORAGE>
inline void Tree<STORAGE>::collectLeaves(typename STORAGE::Index node, hkArray<typename STORAGE::Index,
                                         hkContainerHeapAllocator> &indices) const {
    if (node) {
        if (getNode(node, false)->isInternal()) {
            for (Index i = getNode(node, false)->getChild(0); i; i = nextLeftNode(i, node)) {
                if (!getNode(i, false)->isInternal()) {
                    indices.pushBack(i);
                }
            }
        } else {
            indices.pushBack(node);
        }
    }
}

template <class STORAGE>
template <class DATA>
inline void Tree<STORAGE>::collectLeavesData(typename STORAGE::Index node, hkArray<DATA, hkContainerHeapAllocator> &leavesData) const {
    const int first = leavesData.getSize();
    collectLeaves(node, reinterpret_cast<hkArray<Index> &>(leavesData));
    for (int i = first; i < leavesData.getSize(); ++i) {
        leavesData[i] = getNode(static_cast<Index>(leavesData[i]), false)->getData();
    }
}

template <class STORAGE>
template <class COLLECTOR>
inline void Tree<STORAGE>::collectLeavesWithCollector(typename STORAGE::Index node, COLLECTOR &collector) const {
    if (node) {
        if (getNode(node, false)->isInternal()) {
            for (Index i = getNode(node, false)->getChild(0); i; i = nextLeftNode(i, node)) {
                if (!getNode(i, false)->isInternal()) {
                    collector.append(this, i);
                }
            }
        } else {
            collector.append(this, node);
        }
    }
}

template <class STORAGE>
inline const typename STORAGE::Node * Tree<STORAGE>::getNode(typename STORAGE::Index node, bool) const {
    return this->getNodesBuffer() + node;
}

template <class STORAGE>
inline typename STORAGE::Index Tree<STORAGE>::nextLeftNode(typename STORAGE::Index node, typename STORAGE::Index root) const {
    if (node) {
        if (getNode(node, false)->isInternal()) {
            return getNode(node, false)->getChild(0);
        }
        return nextRightNode(node, root);
    }
    return 0;
}

template <class STORAGE>
inline typename STORAGE::Index Tree<STORAGE>::nextRightNode(typename STORAGE::Index node, typename STORAGE::Index root) const {
    if (node) {
        Index parent = getNode(node, false)->getParent();
        while (parent != root && getNode(parent, false)->getChild(1) == node) {
            node = parent;
            parent = getNode(parent, false)->getParent();
        }
        const Index next = parent ? getNode(parent, false)->getChild(1) : node;
        if (parent != root || next != node) {
            return next;
        }
    }
    return 0;
}

template <class STORAGE>
inline int Tree<STORAGE>::internalIndex(typename STORAGE::Index node, typename STORAGE::Index child) const {
    return getNode(node, false)->getChild(1) == child ? 1 : 0;
}

template <class STORAGE>
inline void Tree<STORAGE>::initializeRootContext(NodeContext &context, bool useCache) const {
    setContextFromSlot(m_root, context, useCache);
}

template <class STORAGE>
inline void Tree<STORAGE>::fetchChildren(const NodeContext &context, NodeContext *children, bool useCache) const {
    setContextFromSlot(context->getChild(0), children[0], useCache);
    setContextFromSlot(context->getChild(1), children[1], useCache);
}

template <class STORAGE>
inline void Tree<STORAGE>::setContextFromSlot(const typename STORAGE::Index &slot, NodeContext &context, bool useCache) const {
    context.m_index = slot;
    context.m_node = getNode(slot, useCache);
    context.m_node->getAabb(context.m_aabb);
}

template <class STORAGE>
inline void Tree<STORAGE>::setSlotFromContext(const NodeContext &context, typename STORAGE::Index &slot) const {
    slot = context.m_index;
}

template <class STORAGE>
template <class QUERY>
inline void Tree<STORAGE>::processLeaf(QUERY &query, const NodeContext &leaf) const {
    query.processLeaf(leaf);
}

template <class TREE_A, class TREE_B>
inline void cloneNode(const typename TREE_A::Node *source, typename TREE_B::Node *destination) {
    hkAabb aabb;
    source->getAabb(aabb);
    const typename TREE_A::Index parent = source->getParent();
    const typename TREE_A::Index left = source->getChild(0);
    const typename TREE_A::Index right = source->getChild(1);
    destination->setAabb(aabb);
    destination->setParent(parent);
    destination->setChild(0, left);
    destination->setChild(1, right);
}

}  // namespace hkcdDynamicTree
