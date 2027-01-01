#pragma once

// The trees in the leaves use the stack of the tree around them: its items hold the slots of any tree.
template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE, class STACK_TYPE, class QUERY>
inline void hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::unary(const TREE &tree, STACK_TYPE &stackInstance, QUERY &query) {
    if (!tree.isEmpty()) {
        typename TREE::NodeContext context;
        const int stackBase = stackInstance.getSize();
        const int numFronts = IfBeginFront<QUERY>::call(query, tree);
        for (int front = 0; front < numFronts; ++front) {
            IfGetFront<QUERY>::call(query, front, tree, context);
            if (query.template processNode<TREE>(context)) {
                for (;;) {
                    if (context->isInternal()) {
                        typename TREE::NodeContext children[2];
                        tree.fetchChildren(context, children, true);
                        switch (IfProcessChildren<QUERY, TREE>::call(query, children)) {
                        case IPC_LEFT:
                            context = children[0];
                            continue;
                        case IPC_RIGHT:
                            context = children[1];
                            continue;
                        case IPC_BOTH: {
                            const int first = IfSelect<QUERY>::call(query, children);
                            tree.setSlotFromContext(children[1 - first], reinterpret_cast<typename TREE::Slot &>(stackInstance.push()));
                            IfPushFront<QUERY>::call(query, children[1 - first], false);
                            context = children[first];
                            continue;
                        }
                        }
                    } else {
                        UnaryTrampoline<hkcdTreeQueries, HasGetLeafTree<TREE>::RESULT>::processLeaf(tree, stackInstance, query, context);
                    }
                    if (stackInstance.getSize() > stackBase) {
                        tree.setContextFromSlot(reinterpret_cast<const typename TREE::Slot &>(stackInstance.pop()), context, true);
                        IfPopNode<QUERY>::call(query, context);
                    } else {
                        break;
                    }
                }
            }
        }
        IfEndFront<QUERY>::call(query, tree);
    }
}

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE, class QUERY>
inline void hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::unary(const TREE &tree, QUERY &query) {
    STACK<STACK_SIZE, typename TREE::Slot> stack(STACK_SIZE);
    unary(tree, stack, query);
}

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE_A, class TREE_B, class STACK_TYPE, class QUERY>
inline void hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::binary(
    bool self, const TREE_A &treeA, const TREE_B &treeB, STACK_TYPE &stackInstance, QUERY &query,
    const typename TREE_A::NodeContext *rootContextA, const typename TREE_B::NodeContext *rootContextB) {
    typedef SlotPair<TREE_A, TREE_B> Pair;
    if (!treeA.isEmpty() && !treeB.isEmpty()) {
        typename TREE_A::NodeContext contextA;
        typename TREE_B::NodeContext contextB;
        typename TREE_A::Slot slotA;
        typename TREE_B::Slot slotB;
        const int stackBase = stackInstance.getSize();
        if (rootContextA) {
            contextA = *rootContextA;
        } else {
            treeA.initializeRootContext(contextA, true);
        }
        if (rootContextB) {
            contextB = *rootContextB;
        } else {
            treeB.initializeRootContext(contextB, true);
        }
        treeA.setSlotFromContext(contextA, slotA);
        treeB.setSlotFromContext(contextB, slotB);
        if (self || query.processNodes(contextA, contextB)) {
            for (;;) {
                if (self && contextA.m_node == contextB.m_node) {
                    if (contextA->isInternal() && IfProcessSelf<QUERY>::call(query, contextA)) {
                        typename TREE_A::NodeContext children[2];
                        treeA.fetchChildren(contextA, children, true);
                        typename TREE_A::Slot slots[2];
                        treeA.setSlotFromContext(children[0], slots[0]);
                        treeA.setSlotFromContext(children[1], slots[1]);
                        reinterpret_cast<Pair &>(stackInstance.push()) = Pair(slots[1], slots[1]);
                        if (query.processNodes(children[0], children[1])) {
                            reinterpret_cast<Pair &>(stackInstance.push()) = Pair(slots[0], slots[1]);
                        }
                        slotA = slots[0];
                        slotB = slots[0];
                        contextA = children[0];
                        contextB = children[0];
                        continue;
                    }
                } else if (contextA->isInternal()) {
                    typename TREE_A::NodeContext childrenA[2];
                    treeA.fetchChildren(contextA, childrenA, true);
                    typename TREE_A::Slot slotsA[2];
                    treeA.setSlotFromContext(childrenA[0], slotsA[0]);
                    treeA.setSlotFromContext(childrenA[1], slotsA[1]);
                    if (contextB->isInternal()) {
                        typename TREE_B::NodeContext childrenB[2];
                        treeB.fetchChildren(contextB, childrenB, true);
                        const unsigned int c00 = query.processNodes(childrenA[0], childrenB[0]);
                        const unsigned int c01 = query.processNodes(childrenA[0], childrenB[1]);
                        const unsigned int c10 = query.processNodes(childrenA[1], childrenB[0]);
                        const unsigned int c11 = query.processNodes(childrenA[1], childrenB[1]);
                        typename TREE_B::Slot slotsB0, slotsB1;
                        treeB.setSlotFromContext(childrenB[0], slotsB0);
                        treeB.setSlotFromContext(childrenB[1], slotsB1);
                        if (c11) {
                            reinterpret_cast<Pair &>(stackInstance.push()) = Pair(slotsA[1], slotsB1);
                        }
                        if (c10) {
                            reinterpret_cast<Pair &>(stackInstance.push()) = Pair(slotsA[1], slotsB0);
                        }
                        if (c01) {
                            reinterpret_cast<Pair &>(stackInstance.push()) = Pair(slotsA[0], slotsB1);
                        }
                        if (c00) {
                            reinterpret_cast<Pair &>(stackInstance.push()) = Pair(slotsA[0], slotsB0);
                        }
                    } else {
                        const unsigned int c0 = query.processNodes(childrenA[0], contextB);
                        const unsigned int c1 = query.processNodes(childrenA[1], contextB);
                        if (c1) {
                            reinterpret_cast<Pair &>(stackInstance.push()) = Pair(slotsA[1], slotB);
                        }
                        if (c0) {
                            reinterpret_cast<Pair &>(stackInstance.push()) = Pair(slotsA[0], slotB);
                        }
                    }
                } else if (contextB->isInternal()) {
                    typename TREE_B::NodeContext childrenB[2];
                    treeB.fetchChildren(contextB, childrenB, true);
                    const unsigned int c0 = query.processNodes(contextA, childrenB[0]);
                    const unsigned int c1 = query.processNodes(contextA, childrenB[1]);
                    typename TREE_B::Slot slotsB0, slotsB1;
                    treeB.setSlotFromContext(childrenB[0], slotsB0);
                    treeB.setSlotFromContext(childrenB[1], slotsB1);
                    if (c1) {
                        reinterpret_cast<Pair &>(stackInstance.push()) = Pair(slotA, slotsB1);
                    }
                    if (c0) {
                        reinterpret_cast<Pair &>(stackInstance.push()) = Pair(slotA, slotsB0);
                    }
                } else {
                    BinaryTrampoline<hkcdTreeQueries, HasGetLeafTree<TREE_A>::RESULT, HasGetLeafTree<TREE_B>::RESULT>::processLeaves(
                        self, treeA, treeB, stackInstance, query, contextA, contextB);
                }
                if (stackInstance.getSize() > stackBase) {
                    const Pair &pair = reinterpret_cast<const Pair &>(stackInstance.pop());
                    slotA = pair.m_nodeA;
                    slotB = pair.m_nodeB;
                    treeA.setContextFromSlot(slotA, contextA, true);
                    treeB.setContextFromSlot(slotB, contextB, true);
                } else {
                    break;
                }
            }
        }
    }
}

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE_A, class TREE_B, class QUERY>
inline void hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::binary(bool self, const TREE_A &treeA, const TREE_B &treeB, QUERY &query,
                                                                                const typename TREE_A::NodeContext *rootContextA,
                                                                                const typename TREE_B::NodeContext *rootContextB) {
    STACK<STACK_SIZE, SlotPair<TREE_A, TREE_B> > stack(STACK_SIZE);
    binary(self, treeA, treeB, stack, query, rootContextA, rootContextB);
}

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE, class QUERY>
inline void hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::aabbOverlapsWithEarlyExit(const TREE &tree, const hkAabb &aabb,
                                                                                           QUERY &query) {
    AabbOverlapsWithEarlyExitWrapper<QUERY> masterQuery(query);
    masterQuery.m_aabb = aabb;
    unary(tree, masterQuery);
}

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE, class QUERY>
inline void hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::aabbOverlapsNoEarlyExit(const TREE &tree, const hkAabb &aabb,
                                                                                         QUERY &query) {
    AabbOverlapsNoEarlyExitWrapper<QUERY> masterQuery(query);
    masterQuery.m_aabb = aabb;
    unary(tree, masterQuery);
}

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE, class QUERY>
inline void hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::aabbOverlapsNearMiss(const TREE &tree, const hkAabb &aabb, QUERY &query,
                                                                                      hkAabb &nearMissAabb) {
    AabbOverlapsNearMissAabbWrapper<QUERY> masterQuery(query);
    masterQuery.m_aabb = aabb;
    masterQuery.m_nearMissAabb = nearMissAabb;
    unary(tree, masterQuery);
    nearMissAabb = masterQuery.m_nearMissAabb;
}

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE, class QUERY>
inline unsigned int hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::visible(const TREE &tree, const hkcdRay &ray, QUERY &query) {
    VisibilityWrapper<QUERY> masterQuery(query);
    masterQuery.m_ray = ray;
    unary(tree, masterQuery);
    return masterQuery.m_visible;
}

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE, class QUERY>
inline void hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::rayCastExternal(const TREE &tree, const hkcdRay &ray, QUERY &query) {
    RayCastWrapperExternal<QUERY> masterQuery(query);
    masterQuery.m_ray = ray;
    unary(tree, masterQuery);
}

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE, class QUERY>
inline void hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::aabbCastExternal(const TREE &tree, const hkcdRay &ray,
                                                                                  const hkVector4f &halfExtents, QUERY &query) {
    AabbCastWrapperExternal<QUERY> masterQuery(query);
    masterQuery.m_ray = ray;
    masterQuery.m_halfExtent = halfExtents;
    unary(tree, masterQuery);
}

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE, class QUERY>
inline hkSimdFloat32 hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::closest(const TREE &tree, const hkVector4f &point, QUERY &query,
                                                                                  const hkSimdFloat32 &initialDistanceSquared) {
    ClosestFromPointWrapper<QUERY> masterQuery(query);
    masterQuery.m_point = point;
    masterQuery.m_distanceSquared = initialDistanceSquared;
    masterQuery.m_selectResult = 0;
    unary(tree, masterQuery);
    return masterQuery.m_distanceSquared;
}

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE, class QUERY>
inline hkSimdFloat32 hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::closest(const TREE &tree, const hkAabb &aabb, QUERY &query,
                                                                                  const hkSimdFloat32 &initialDistanceSquared) {
    ClosestFromAabbWrapper<QUERY> masterQuery(query);
    aabb.getCenter(masterQuery.m_center);
    aabb.getHalfExtents(masterQuery.m_extents);
    masterQuery.m_aabb = aabb;
    masterQuery.m_distanceSquared = initialDistanceSquared;
    masterQuery.m_selectResult = 0;
    unary(tree, masterQuery);
    return masterQuery.m_distanceSquared;
}

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE_A, class TREE_B, class QUERY>
inline void hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::allPairs(const TREE_A &treeA, const TREE_B &treeB, QUERY &query) {
    AllPairsWrapper<QUERY> masterQuery(query);
    binary(false, treeA, treeB, masterQuery, 0, 0);
}
