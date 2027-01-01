#pragma once
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/internal/math/hkvector4utilinternal.h"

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
    Node *leafNode = getNode(leaf);
    leafNode->setAabb(aabb);
    Index parent = leafNode->getParent();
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
inline void Tree<STORAGE>::optimizeIncremental(int passes, int lookahead) {
    if (passes > 0 && m_root && getNode(m_root)->isInternal()) {
        do {
            const Index leaf = nextOptimizationNode();
            Index insertionPoint = internalRemove(leaf);
            if (insertionPoint) {
                if (lookahead < 0) {
                    insertionPoint = m_root;
                } else {
                    insertionPoint = getAnscenstor(insertionPoint, lookahead);
                }
            }
            internalInsert(leaf, insertionPoint);
        } while (--passes);
    }
}

template <class STORAGE>
inline unsigned int Tree<STORAGE>::SAHBin::Sorter::operator()(typename STORAGE::Index x, typename STORAGE::Index y) const {
    const Node *nodeX = m_tree.getNode(x, false);
    const Node *nodeY = m_tree.getNode(y, false);
    hkAabb aabbX;
    nodeX->getAabb(aabbX);
    hkAabb aabbY;
    nodeY->getAabb(aabbY);
    hkVector4f centerX;
    aabbX.getCenter(centerX);
    hkVector4f centerY;
    aabbY.getCenter(centerY);
    return centerX.getComponent(m_axis) < centerY.getComponent(m_axis);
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

// The leaves of the branch are divided again and again where the sum of area times number of leaves is the lowest. Branches of up to
// bottomUpThreshold leaves are made from the leaves up.
template <class STORAGE>
inline hkResult Tree<STORAGE>::rebuildBranchSAH(typename STORAGE::Index branch, hkBool minimize, int numBins, int bottomUpThreshold) {
    if (branch && m_numLeaves > 2 && getNode(branch)->isInternal()) {
        hkArray<SAHTask> tasks;
        hkResult tasksResult = tasks.reserve(16);
        if (tasksResult != HK_SUCCESS) {
            return HK_FAILURE;
        }
        tasks.expandByUnchecked(1);

        hkAabb emptyAabb;
        emptyAabb.setEmpty();
        const Index oldParent = getNode(branch)->getParent();
        const int oldSide = oldParent ? internalIndex(oldParent, branch) : 0;
        Index newBranch = 0;

        // Take the branch apart.
        {
            hkInplaceArray<Index, 64> stack;
            while (true) {
                Node *node = getNode(branch);
                if (node->isInternal()) {
                    hkResult stackResult = stack.reserve(stack.getSize() + 1);
                    if (stackResult != HK_SUCCESS) {
                        return HK_FAILURE;
                    }
                    stack.pushBack(node->getChild(1));
                    branch = node->getChild(0);
                    this->releaseNode(getIndex(node));
                } else {
                    hkResult nodesResult = tasks[0].m_nodes.reserve(tasks[0].m_nodes.getSize() + 1);
                    if (nodesResult != HK_SUCCESS) {
                        return HK_FAILURE;
                    }
                    tasks[0].m_nodes.pushBack(branch);
                    if (!stack.getSize()) {
                        break;
                    }
                    branch = stack.back();
                    stack.popBack();
                }
            }
        }

        hkVector4f numBinsV;
        numBinsV.setAll(static_cast<float>(numBins));
        hkVector4f lastBinV;
        lastBinV.setAll(static_cast<float>(numBins - 1));
        hkArray<SAHBin> bins[3];
        hkResult binsResult = bins[0].trySetSize(numBins);
        if (binsResult != HK_SUCCESS) {
            return HK_FAILURE;
        }
        binsResult = bins[1].trySetSize(numBins);
        if (binsResult != HK_SUCCESS) {
            return HK_FAILURE;
        }
        binsResult = bins[2].trySetSize(numBins);
        if (binsResult != HK_SUCCESS) {
            return HK_FAILURE;
        }

        do {
            SAHTask task;
            task.m_nodes.swap(tasks.back().m_nodes);
            task.m_parent = tasks.back().m_parent;
            task.m_side = tasks.back().m_side;
            tasks.popBack();

            if (task.m_nodes.getSize() > bottomUpThreshold || task.m_side == -1) {
                hkAabb aabb;
                aabb.setEmpty();
                for (int i = 0; i < task.m_nodes.getSize(); ++i) {
                    hkAabb nodeAabb;
                    getNode(task.m_nodes[i])->getAabb(nodeAabb);
                    aabb.includeAabb(nodeAabb);
                }

                const hkVector4f origin = aabb.m_min;
                hkVector4f extents;
                extents.setSub(aabb.m_max, aabb.m_min);
                hkVector4f scale;
                scale.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(extents);
                scale.zeroComponent<3>();
                scale.mul(numBinsV);

                hkResult nodeResult = HK_FAILURE;
                const Index parent = this->tryAllocateNode(nodeResult);
                if (nodeResult != HK_SUCCESS) {
                    return HK_FAILURE;
                }
                getNode(parent)->setAabb(aabb);
                getNode(parent)->setParent(task.m_parent);
                if (task.m_side == -1) {
                    newBranch = parent;
                } else {
                    getNode(task.m_parent)->setChild(task.m_side, parent);
                }

                hkResult expandResult = tasks.reserve(tasks.getSize() + 2);
                if (expandResult != HK_SUCCESS) {
                    return HK_FAILURE;
                }
                SAHTask *childTasks = tasks.expandByUnchecked(2);
                childTasks[0].init(parent, 0);
                childTasks[1].init(parent, 1);
                hkResult childResult = childTasks[0].m_nodes.reserve(task.m_nodes.getSize());
                if (childResult != HK_SUCCESS) {
                    return HK_FAILURE;
                }
                childResult = childTasks[1].m_nodes.reserve(task.m_nodes.getSize());
                if (childResult != HK_SUCCESS) {
                    return HK_FAILURE;
                }

                for (int i = 0; i < numBins; ++i) {
                    bins[0][i].reset();
                    bins[1][i].reset();
                    bins[2][i].reset();
                }

                // Every leaf goes into the bin of its center, once for every axis.
                hkVector4f maxBins;
                maxBins.setZero();
                hkVector4f minBins = numBinsV;
                for (int i = 0; i < task.m_nodes.getSize(); ++i) {
                    hkAabb nodeAabb;
                    getNode(task.m_nodes[i])->getAabb(nodeAabb);
                    hkVector4f center;
                    nodeAabb.getCenter(center);
                    center.sub(origin);
                    center.mul(scale);
                    center.add(hkVector4f::getConstant<HK_QUADREAL_INV_2>());
                    center.setMax(center, hkVector4f::getConstant<HK_QUADREAL_0>());
                    center.setMin(center, lastBinV);
                    maxBins.setMax(center, maxBins);
                    minBins.setMin(center, minBins);

                    hkIntVector binIndices;
                    binIndices.setConvertF32toS32(center);
                    for (int axis = 0; axis < 3; ++axis) {
                        SAHBin &bin = bins[axis][binIndices.getU32(axis)];
                        bin.m_aabb.includeAabb(nodeAabb);
                        hkResult binResult = bin.m_nodes.reserve(bin.m_nodes.getSize() + 1);
                        if (binResult != HK_SUCCESS) {
                            return HK_FAILURE;
                        }
                        bin.m_nodes.pushBackUnchecked(task.m_nodes[i]);
                    }
                }

                // The cost of a bin is that of both sides when they are divided there.
                int bestAxis = 0;
                int bestBin = -1;
                float bestCost = 3.40282e+38f;
                for (int axis = 0; axis < 3; ++axis) {
                    SAHBin *axisBins = bins[axis].begin();
                    const int firstBin = static_cast<int>(minBins(axis));
                    const int lastBin = static_cast<int>(maxBins(axis));
                    hkAabb sideAabbs[2] = { emptyAabb, emptyAabb };
                    int numNodes[2] = { 0, 0 };
                    for (int i = firstBin, j = lastBin; i <= lastBin; ++i, --j) {
                        sideAabbs[0].includeAabb(axisBins[i].m_aabb);
                        sideAabbs[1].includeAabb(axisBins[j].m_aabb);
                        numNodes[0] += axisBins[i].m_nodes.getSize();
                        numNodes[1] += axisBins[j].m_nodes.getSize();
                        axisBins[i].m_cost += numNodes[0] * hkVector4UtilInternal::surfaceArea(sideAabbs[0]).getReal();
                        axisBins[j].m_cost += numNodes[1] * hkVector4UtilInternal::surfaceArea(sideAabbs[1]).getReal();
                    }
                    for (int i = firstBin; i <= lastBin; ++i) {
                        if (axisBins[i].m_nodes.getSize() && axisBins[i].m_cost < bestCost) {
                            bestAxis = axis;
                            bestCost = axisBins[i].m_cost;
                            bestBin = i;
                        }
                    }
                }

                hkArray<SAHBin> &bestBins = bins[bestAxis];
                for (int i = 0; i < bestBin; ++i) {
                    childTasks[0].m_nodes.append(bestBins[i].m_nodes.begin(), bestBins[i].m_nodes.getSize());
                }
                for (int i = bestBin + 1; i < numBins; ++i) {
                    childTasks[1].m_nodes.append(bestBins[i].m_nodes.begin(), bestBins[i].m_nodes.getSize());
                }

                // The best bin itself goes to the side that is empty. If none is, or both are, it is halved.
                const int numLeft = childTasks[0].m_nodes.getSize();
                const int numRight = childTasks[1].m_nodes.getSize();
                if ((numLeft && numRight) || !(numLeft | numRight)) {
                    const Index *nodes = bestBins[bestBin].m_nodes.begin();
                    const int numNodes = bestBins[bestBin].m_nodes.getSize();
                    const int half = numNodes >> 1;
                    hkAlgorithm::explicitStackQuickSort(bestBins[bestBin].m_nodes.begin(), bestBins[bestBin].m_nodes.getSize(),
                                                        typename SAHBin::Sorter(bestAxis, *this));
                    childTasks[0].m_nodes.append(nodes, half);
                    childTasks[1].m_nodes.append(nodes + half, numNodes - half);
                } else {
                    childTasks[numRight ? 0 : 1].m_nodes.append(bestBins[bestBin].m_nodes.begin(), bestBins[bestBin].m_nodes.getSize());
                }
            } else {
                // Join the two nodes with the smallest box around them until there is only one.
                while (task.m_nodes.getSize() > 1) {
                    hkSimdFloat32 minArea = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
                    hkAabb pairAabb;
                    pairAabb.setEmpty();
                    int pair[2] = { -1, -1 };
                    for (int i = 0, n = task.m_nodes.getSize(); i < n; ++i) {
                        hkAabb aabbI;
                        getNode(task.m_nodes[i])->getAabb(aabbI);
                        for (int j = i + 1; j < n; ++j) {
                            hkAabb aabbJ;
                            getNode(task.m_nodes[j])->getAabb(aabbJ);
                            aabbJ.includeAabb(aabbI);
                            const hkSimdFloat32 area = hkVector4UtilInternal::surfaceArea(aabbJ);
                            if (area < minArea) {
                                minArea = area;
                                pairAabb = aabbJ;
                                pair[0] = i;
                                pair[1] = j;
                            }
                        }
                    }

                    const Index children[2] = { task.m_nodes[pair[0]], task.m_nodes[pair[1]] };
                    hkResult nodeResult = HK_FAILURE;
                    const Index parent = this->tryAllocateNode(nodeResult);
                    if (nodeResult != HK_SUCCESS) {
                        return HK_FAILURE;
                    }
                    getNode(parent)->setAabb(pairAabb);
                    getNode(parent)->setChild(0, children[0]);
                    getNode(parent)->setChild(1, children[1]);
                    getNode(children[0])->setParent(parent);
                    getNode(children[1])->setParent(parent);
                    task.m_nodes.removeAt(pair[1]);
                    task.m_nodes[pair[0]] = parent;
                }

                const Index root = task.m_nodes[0];
                getNode(root)->setParent(task.m_parent);
                getNode(task.m_parent)->setChild(task.m_side, root);
            }
        } while (tasks.getSize());

        if (minimize) {
            // Two internal siblings exchange children as long as that makes them smaller.
            bool isChanged;
            do {
                isChanged = false;
                for (Index i = getNode(newBranch)->getChild(0); i; i = nextLeftNode(i, newBranch)) {
                    Node *node = getNode(i);
                    if (node->isInternal()) {
                        Node *left = getNode(node->getChild(0));
                        Node *right = getNode(node->getChild(1));
                        hkAabb leftAabb;
                        left->getAabb(leftAabb);
                        hkAabb rightAabb;
                        right->getAabb(rightAabb);
                        const hkSimdFloat32 area = hkVector4UtilInternal::surfaceArea(leftAabb) + hkVector4UtilInternal::surfaceArea(rightAabb);
                        if (left->isInternal() && right->isInternal()) {
                            Node *nodes[4];
                            hkAabb aabbs[4];
                            for (int j = 0; j < 2; ++j) {
                                nodes[j] = getNode(left->getChild(j));
                                nodes[j + 2] = getNode(right->getChild(j));
                                nodes[j]->getAabb(aabbs[j]);
                                nodes[j + 2]->getAabb(aabbs[j + 2]);
                            }

                            hkAabb pairs[4];
                            pairs[0] = aabbs[0];
                            pairs[0].includeAabb(aabbs[2]);
                            pairs[1] = aabbs[1];
                            pairs[1].includeAabb(aabbs[3]);
                            pairs[2] = aabbs[0];
                            pairs[2].includeAabb(aabbs[3]);
                            pairs[3] = aabbs[1];
                            pairs[3].includeAabb(aabbs[2]);
                            const hkSimdFloat32 areas[2] = {
                                hkVector4UtilInternal::surfaceArea(pairs[0]) + hkVector4UtilInternal::surfaceArea(pairs[1]),
                                hkVector4UtilInternal::surfaceArea(pairs[2]) + hkVector4UtilInternal::surfaceArea(pairs[3]),
                            };
                            const int best = areas[0] < areas[1] ? 0 : 1;
                            if (areas[best] < area) {
                                // Which nodes become the second child of the left one and both children of the right one.
                                static const int s_exchanges[2][3] = { { 2, 1, 3 }, { 3, 1, 2 } };
                                const int *exchange = s_exchanges[best];
                                left->setChild(1, getIndex(nodes[exchange[0]]));
                                right->setChild(0, getIndex(nodes[exchange[1]]));
                                right->setChild(1, getIndex(nodes[exchange[2]]));
                                nodes[exchange[0]]->setParent(getIndex(left));
                                nodes[exchange[1]]->setParent(getIndex(right));
                                nodes[exchange[2]]->setParent(getIndex(right));
                                left->setAabb(pairs[best * 2]);
                                right->setAabb(pairs[best * 2 + 1]);
                                isChanged = true;
                            }
                        }
                    }
                }
            } while (isChanged);

            // The larger child comes first.
            for (Index i = getNode(newBranch)->getChild(0); i; i = nextLeftNode(i, newBranch)) {
                Node *node = getNode(i);
                if (node->isInternal()) {
                    const Index children[2] = { node->getChild(0), node->getChild(1) };
                    hkAabb leftAabb;
                    getNode(children[0])->getAabb(leftAabb);
                    hkAabb rightAabb;
                    getNode(children[1])->getAabb(rightAabb);
                    if (hkVector4UtilInternal::surfaceArea(rightAabb) > hkVector4UtilInternal::surfaceArea(leftAabb)) {
                        node->setChild(0, children[1]);
                        node->setChild(1, children[0]);
                    }
                }
            }
        }

        getNode(newBranch)->setParent(oldParent);
        if (oldParent) {
            getNode(oldParent)->setChild(oldSide, newBranch);
            Index parent = oldParent;
            do {
                updateAabbFromChildren(parent);
                parent = getNode(parent)->getParent();
            } while (parent);
        } else {
            m_root = newBranch;
        }
    }
    return HK_SUCCESS;
}

// Tries several numbers of bins and keeps the best tree.
template <class STORAGE>
inline void Tree<STORAGE>::rebuildGlobalSAH(int minBins, int maxBins, int step) {
    Tree<STORAGE> bestTree;
    copyTo(bestTree);
    hkSimdFloat32 bestCost = bestTree.computeCost();
    for (int i = minBins; i <= maxBins; i += step) {
        rebuildBranchSAH(m_root, true, i, 16);
        const hkSimdFloat32 cost = computeCost();
        if (cost < bestCost) {
            char report[512];
            hkErrStream stream(report, sizeof(report));
            stream << "#" << i << ": " << cost.getReal();
            hkError::messageReport(-1, report, __FILE__, __LINE__);
            copyTo(bestTree);
            bestCost = cost;
        }
    }
    bestTree.copyTo(*this);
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

// A leaf with the given data takes the place of the branch, which moves to a tree of its own.
template <class STORAGE>
inline void Tree<STORAGE>::detachBranch(typename STORAGE::Index node, typename STORAGE::Index leafData,
                                        hkcdDynamicTree::Tree<STORAGE> &branchOut) {
    branchOut.clear();
    hkArray<Index> nodes;
    collectNodes(node, nodes);
    hkPointerMap<int, int> newIndices;
    newIndices.reserve(nodes.getSize());
    for (int i = 0; i < nodes.getSize(); ++i) {
        const Index oldIndex = nodes[i];
        const Index newIndex = branchOut.allocateNode();
        Node *oldNode = getNode(oldIndex);
        const int isLeaf = oldNode->isInternal() ? 0 : 1;
        newIndices.insert(static_cast<int>(oldIndex), static_cast<int>(newIndex));
        cloneNode<Tree<STORAGE>, Tree<STORAGE> >(oldNode, branchOut.getNode(newIndex));
        branchOut.m_numLeaves += isLeaf;
        m_numLeaves -= isLeaf;
        if (i) {
            this->releaseNode(oldIndex);
        } else {
            ++m_numLeaves;
            oldNode->setChild(0, 0);
            oldNode->setData(leafData);
            branchOut.m_root = newIndex;
        }
    }

    for (int i = 0; i < nodes.getSize(); ++i) {
        Node *newNode = branchOut.getNode(newIndices.getValue(newIndices.findKey(static_cast<int>(nodes[i]))));
        newNode->setParent(newIndices.getWithDefault(static_cast<int>(newNode->getParent()), 0));
        if (newNode->isInternal()) {
            newNode->setChild(0, newIndices.getValue(newIndices.findKey(static_cast<int>(newNode->getChild(0)))));
            newNode->setChild(1, newIndices.getValue(newIndices.findKey(static_cast<int>(newNode->getChild(1)))));
        }
    }
}

// A copy of the other tree takes the place of the leaf.
template <class STORAGE>
inline void Tree<STORAGE>::attachBranch(const hkcdDynamicTree::Tree<STORAGE> &branch, typename STORAGE::Index leaf) {
    hkArray<Index> nodes;
    branch.collectNodes(branch.m_root, nodes);
    hkArray<Index> newNodes;
    newNodes.setSize(nodes.getSize());
    hkPointerMap<Index, Index> newIndices;
    newIndices.reserve(nodes.getSize() + 1);
    newIndices.insert(0, getNode(leaf)->getParent());
    this->releaseNode(leaf);
    m_numLeaves += branch.m_numLeaves - 1;
    for (int i = 0; i < newNodes.getSize(); ++i) {
        newNodes[i] = this->allocateNode();
        cloneNode<Tree<STORAGE>, Tree<STORAGE> >(branch.getNode(nodes[i], false), getNode(newNodes[i]));
        newIndices.insert(nodes[i], newNodes[i]);
    }

    for (int i = 0; i < newNodes.getSize(); ++i) {
        Node *node = getNode(newNodes[i]);
        node->setParent(newIndices.getValue(newIndices.findKey(static_cast<int>(node->getParent()))));
        if (node->isInternal()) {
            node->setChild(0, newIndices.getValue(newIndices.findKey(static_cast<int>(node->getChild(0)))));
            node->setChild(1, newIndices.getValue(newIndices.findKey(static_cast<int>(node->getChild(1)))));
        }
    }
}

// The right child takes the place of the node, which becomes its left child. Returns the one on top, or 0 if it cannot be done.
template <class STORAGE>
inline typename STORAGE::Index Tree<STORAGE>::rotateLeft(typename STORAGE::Index node) {
    Node *lower = getNode(node);
    if (lower->isInternal()) {
        Node *upper = getNode(lower->getChild(1));
        if (upper->isInternal()) {
            const Index parent = lower->getParent();
            Node *moved = getNode(upper->getChild(0));
            moved->setParent(getIndex(lower));
            lower->setChild(1, getIndex(moved));
            lower->setParent(getIndex(upper));
            upper->setChild(0, getIndex(lower));
            upper->setParent(parent);
            updateAabbFromChildren(getIndex(lower));
            updateAabbFromChildren(getIndex(upper));
            if (parent) {
                replaceChild(parent, node, getIndex(upper));
            } else {
                m_root = getIndex(upper);
            }
            return getIndex(upper);
        }
    }
    return 0;
}

template <class STORAGE>
inline typename STORAGE::Index Tree<STORAGE>::rotateRight(typename STORAGE::Index node) {
    Node *lower = getNode(node);
    if (lower->isInternal()) {
        Node *upper = getNode(lower->getChild(0));
        if (upper->isInternal()) {
            const Index parent = lower->getParent();
            Node *moved = getNode(upper->getChild(1));
            moved->setParent(getIndex(lower));
            lower->setChild(0, getIndex(moved));
            lower->setParent(getIndex(upper));
            upper->setChild(1, getIndex(lower));
            upper->setParent(parent);
            updateAabbFromChildren(getIndex(lower));
            updateAabbFromChildren(getIndex(upper));
            if (parent) {
                replaceChild(parent, node, getIndex(upper));
            } else {
                m_root = getIndex(upper);
            }
            return getIndex(upper);
        }
    }
    return 0;
}

// Rotates until the heights of the two children differ by no more than maxDelta, or by no less than before.
template <class STORAGE>
inline void Tree<STORAGE>::balance(int maxDelta, typename STORAGE::Index node) {
    if (!node) {
        node = m_root;
    }
    if (node && getNode(node)->isInternal()) {
        balance(maxDelta, getNode(node)->getChild(0));
        balance(maxDelta, getNode(node)->getChild(1));
        int previousDelta = 0;
        while (node) {
            const int delta = getHeight(getNode(node)->getChild(0)) - getHeight(getNode(node)->getChild(1));
            if (hkMath::abs(delta) <= previousDelta || hkMath::abs(delta) <= maxDelta) {
                break;
            }
            previousDelta = hkMath::abs(delta);
            node = delta < 0 ? rotateLeft(node) : rotateRight(node);
        }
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
    const Index children[2] = { parent->getChild(0), parent->getChild(1) };
    hkAabb aabbs[2];
    getNode(children[0])->getAabb(aabbs[0]);
    getNode(children[1])->getAabb(aabbs[1]);
    parent->merge(aabbs[0], aabbs[1]);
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
