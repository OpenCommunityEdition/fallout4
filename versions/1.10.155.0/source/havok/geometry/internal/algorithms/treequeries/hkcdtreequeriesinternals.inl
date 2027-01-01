#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/geometry/internal/algorithms/intersect/hkcdintersectrayaabb.inl"

// HAS_MEMBER is 1 where CLASS, or a base class of it, has a member with this name, whatever its type and its parameters are.
#define HK_TREE_QUERIES_DETECT_MEMBER(NAME)                                              \
    template <class CLASS>                                                               \
    struct hkcdHasMember_##NAME {                                                        \
        struct Name {                                                                    \
            int NAME;                                                                    \
        };                                                                               \
        struct Both : public CLASS, public Name {};                                      \
        template <class T, T>                                                            \
        struct Check;                                                                    \
        template <class T>                                                               \
        static char (&test(Check<int Name::*, &T::NAME> *))[1];                          \
        template <class T>                                                               \
        static char (&test(...))[2];                                                     \
        enum { HAS_MEMBER = sizeof(test<Both>(0)) == 2 };                                \
    };

HK_TREE_QUERIES_DETECT_MEMBER(processChildren)
HK_TREE_QUERIES_DETECT_MEMBER(processSelf)
HK_TREE_QUERIES_DETECT_MEMBER(select)
HK_TREE_QUERIES_DETECT_MEMBER(popNode)
HK_TREE_QUERIES_DETECT_MEMBER(beginFront)
HK_TREE_QUERIES_DETECT_MEMBER(getFront)
HK_TREE_QUERIES_DETECT_MEMBER(pushFront)
HK_TREE_QUERIES_DETECT_MEMBER(endFront)
HK_TREE_QUERIES_DETECT_MEMBER(filterNode)
HK_TREE_QUERIES_DETECT_MEMBER(getLeafTree)

#undef HK_TREE_QUERIES_DETECT_MEMBER

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class DEFAULT, class MEMBER, int HAS_MEMBER>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::SelectType {
    typedef MEMBER Type;
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class DEFAULT, class MEMBER>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::SelectType<DEFAULT, MEMBER, 0> {
    typedef DEFAULT Type;
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE_A, class TREE_B>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::SlotPair {
    SlotPair() {}
    SlotPair(const typename TREE_A::Slot &a, const typename TREE_B::Slot &b) : m_nodeA(a), m_nodeB(b) {}
    typename TREE_A::Slot m_nodeA;
    typename TREE_B::Slot m_nodeB;
};

// Only for trees whose nodes know their parent.
template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <int FLAGS, class TREE, class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::unaryStackless {
    static void evaluate(const TREE &, const typename TREE::NodeContext &, QUERY &) {}
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY, class TREE>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::IfProcessChildren {
    template <class NODE>
    static IfProcessChildrenResult call(QUERY &q, const NODE *c) {
        return static_cast<IfProcessChildrenResult>(typename SelectType<Default, Member,
                                                    hkcdHasMember_processChildren<QUERY>::HAS_MEMBER>::Type::call(q, c));
    }

    struct Default {
        template <class NODE>
        static int call(QUERY &q, const NODE *children) {
            return (q.template processNode<TREE>(children[0]) ? IPC_LEFT : 0) | (q.template processNode<TREE>(children[1]) ? IPC_RIGHT : 0);
        }
    };

    struct Member {
        template <class NODE>
        static int call(QUERY &q, const NODE *children) {
            return q.template processChildren<TREE>(children);
        }
    };
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::IfProcessSelf {
    template <class NODE>
    static unsigned int call(QUERY &q, const NODE &n) {
        return static_cast<unsigned int>(typename SelectType<Default, Member, hkcdHasMember_processSelf<QUERY>::HAS_MEMBER>::Type::call(q,
                                         n));
    }

    struct Default {
        template <class NODE>
        static int call(QUERY &, const NODE &) { return 1; }
    };

    struct Member {
        template <class NODE>
        static int call(QUERY &q, const NODE &n) { return q.processSelf(n); }
    };
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::IfSelect {
    template <class NODE>
    static int call(QUERY &q, const NODE *nodes) {
        return typename SelectType<Default, Member, hkcdHasMember_select<QUERY>::HAS_MEMBER>::Type::call(q, nodes);
    }

    struct Default {
        template <class NODE>
        static int call(QUERY &, const NODE *) { return 0; }
    };

    struct Member {
        template <class NODE>
        static int call(QUERY &q, const NODE *nodes) { return q.select(nodes); }
    };
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::IfPopNode {
    template <class NODE>
    static void call(QUERY &q, const NODE &a) {
        typename SelectType<Default, Member, hkcdHasMember_popNode<QUERY>::HAS_MEMBER>::Type::call(q, a);
    }

    struct Default {
        template <class NODE>
        static void call(QUERY &, const NODE &) {}
    };

    struct Member {
        template <class NODE>
        static void call(QUERY &q, const NODE &a) { q.popNode(a); }
    };
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::UseTwoWayBinary {
    enum { RESULT = 0 };
};

// The front: the nodes where a query starts. Without one it is the root.
template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::IfBeginFront {
    template <class TREE>
    static int call(QUERY &q, const TREE &t) {
        return typename SelectType<Default, Member, hkcdHasMember_beginFront<QUERY>::HAS_MEMBER>::Type::call(q, t);
    }

    struct Default {
        template <class TREE>
        static int call(QUERY &, const TREE &) { return 1; }
    };

    struct Member {
        template <class TREE>
        static int call(QUERY &q, const TREE &t) { return q.beginFront(t); }
    };
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::IfGetFront {
    template <class TREE, class NODE>
    static void call(QUERY &q, int i, const TREE &t, NODE &c) {
        typename SelectType<Default, Member, hkcdHasMember_getFront<QUERY>::HAS_MEMBER>::Type::call(q, i, t, c);
    }

    struct Default {
        template <class TREE, class NODE>
        static void call(QUERY &, int, const TREE &t, NODE &c) { t.initializeRootContext(c, true); }
    };

    struct Member {
        template <class TREE, class NODE>
        static void call(QUERY &q, int i, const TREE &t, NODE &c) { q.getFront(i, t, c); }
    };
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::IfPushFront {
    template <class NODE>
    static void call(QUERY &q, const NODE &c, bool l) {
        typename SelectType<Default, Member, hkcdHasMember_pushFront<QUERY>::HAS_MEMBER>::Type::call(q, c, l);
    }

    struct Default {
        template <class NODE>
        static void call(QUERY &, const NODE &, bool) {}
    };

    struct Member {
        template <class NODE>
        static void call(QUERY &q, const NODE &c, bool l) { q.pushFront(c, l); }
    };
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::IfEndFront {
    template <class TREE>
    static void call(QUERY &q, const TREE &t) {
        typename SelectType<Default, Member, hkcdHasMember_endFront<QUERY>::HAS_MEMBER>::Type::call(q, t);
    }

    struct Default {
        template <class TREE>
        static void call(QUERY &, const TREE &) {}
    };

    struct Member {
        template <class TREE>
        static void call(QUERY &q, const TREE &t) { q.endFront(t); }
    };
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY, class NODE>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::IfFilterNode {
    template <class N>
    static unsigned int call(QUERY &q, const N &c) {
        return typename SelectType<Default, Member, hkcdHasMember_filterNode<QUERY>::HAS_MEMBER>::Type::call(q, c);
    }

    struct Default {
        template <class N>
        static unsigned int call(QUERY &, const N &) { return 1; }
    };

    struct Member {
        template <class N>
        static unsigned int call(QUERY &q, const N &c) { return q.filterNode(c); }
    };
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class TREE>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::HasGetLeafTree {
    enum { RESULT = hkcdHasMember_getLeafTree<TREE>::HAS_MEMBER };
};

// The leaves of some trees are trees.
template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERIES>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::UnaryTrampoline<QUERIES, 0> {
    template <class TREE, class STACK_TYPE, class QUERY>
    static void processLeaf(const TREE &tree, STACK_TYPE &, QUERY &query, const typename TREE::NodeContext &context) {
        tree.processLeaf(query, context);
    }
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERIES>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::UnaryTrampoline<QUERIES, 1> {
    template <class TREE, int>
    struct Forwarder {
        template <class SUB_TREE, class STACK_TYPE, class QUERY>
        static void forward(const TREE &, const SUB_TREE &subTree, STACK_TYPE &stack, QUERY &query, const typename TREE::NodeContext &) {
            QUERIES::unary(subTree, stack, query);
        }
    };

    template <class TREE, class SUB_TREE, class STACK_TYPE, class QUERY>
    static void processSubTree(const TREE &tree, const SUB_TREE &subTree, STACK_TYPE &stack, QUERY &query,
                               const typename TREE::NodeContext &context) {
        const SUB_TREE *subTreeAddr = &subTree;
        if (query.enterSubTree(tree, subTreeAddr, context)) {
            Forwarder<TREE, 1>::forward(tree, *subTreeAddr, stack, query, context);
            query.leaveSubTree(*subTreeAddr, tree);
        }
    }

    template <class TREE, class STACK_TYPE, class QUERY>
    static void processLeaf(const TREE &tree, STACK_TYPE &stack, QUERY &query, const typename TREE::NodeContext &context) {
        processSubTree(tree, tree.getLeafTree(context), stack, query, context);
    }
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERIES>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::BinaryTrampoline<QUERIES, 0, 0> {
    template <class TREE_A, class TREE_B, class STACK_TYPE, class QUERY>
    static void processLeaves(bool, const TREE_A &, const TREE_B &, STACK_TYPE &, QUERY &query,
                              const typename TREE_A::NodeContext &contextA,
                              const typename TREE_B::NodeContext &contextB) {
        query.processLeaves(contextA, contextB);
    }
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERIES>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::BinaryTrampoline<QUERIES, 1, 1> {
    template <class TREE_A, class TREE_B, int>
    struct Forwarder {
        template <class SUB_TREE_A, class SUB_TREE_B, class STACK_TYPE, class QUERY>
        static void forward(bool self, const TREE_A &, const TREE_B &, const SUB_TREE_A &subTreeA, const SUB_TREE_B &subTreeB,
                            STACK_TYPE &stack,
                            QUERY &query, const typename TREE_A::NodeContext &, const typename TREE_B::NodeContext &) {
            QUERIES::binary(self, subTreeA, subTreeB, stack, query, 0, 0);
        }
    };

    template <class TREE_A, class TREE_B, class SUB_TREE_A, class SUB_TREE_B, class STACK_TYPE, class QUERY>
    static void processSubTrees(bool self, const TREE_A &treeA, const TREE_B &treeB, const SUB_TREE_A &subTreeA, const SUB_TREE_B &subTreeB,
                                STACK_TYPE &stack, QUERY &query, const typename TREE_A::NodeContext &contextA,
                                const typename TREE_B::NodeContext &contextB) {
        const SUB_TREE_A *subTreeAddrA = &subTreeA;
        const SUB_TREE_B *subTreeAddrB = &subTreeB;
        if (query.enterSubTrees(treeA, subTreeAddrA, contextA, treeB, subTreeAddrB, contextB)) {
            Forwarder<TREE_A, TREE_B, 1>::forward(self, treeA, treeB, *subTreeAddrA, *subTreeAddrB, stack, query, contextA, contextB);
            query.leaveSubTrees(*subTreeAddrA, treeA, *subTreeAddrB, treeB);
        }
    }

    template <class TREE_A, class TREE_B, class STACK_TYPE, class QUERY>
    static void processLeaves(bool self, const TREE_A &treeA, const TREE_B &treeB, STACK_TYPE &stack, QUERY &query,
                              const typename TREE_A::NodeContext &contextA, const typename TREE_B::NodeContext &contextB) {
        processSubTrees(self, treeA, treeB, treeA.getLeafTree(contextA), treeB.getLeafTree(contextB), stack, query, contextA, contextB);
    }
};

// The wrappers turn a query for a shape into a query for the nodes.
template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::BaseWrapper {
    BaseWrapper(QUERY &query) : m_query(query) {}

    template <class TREE, class SUB_TREE, class NODE>
    unsigned int enterSubTree(const TREE &parentTree, const SUB_TREE *&subTree, const NODE &context) const {
        return m_query.enterSubTree(parentTree, subTree, context);
    }

    template <class SUB_TREE, class TREE>
    void leaveSubTree(const SUB_TREE &subTree, const TREE &parentTree) const {
        m_query.leaveSubTree(subTree, parentTree);
    }

    template <class NODE>
    unsigned int filterNode(const NODE &node) const {
        return IfFilterNode<QUERY, NODE>::call(m_query, node);
    }

    template <class NODE_A, class NODE_B>
    unsigned int filterNodes(const NODE_A &nodeA, const NODE_B &nodeB) const {
        return filterNode(nodeA) && filterNode(nodeB);
    }

    QUERY &m_query;
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::AabbOverlapsWithEarlyExitWrapper : public hkcdTreeQueries<STACK, STACK_SIZE,
    STACKLESS_FLAGS>::BaseWrapper<QUERY> {
    AabbOverlapsWithEarlyExitWrapper(QUERY &query) : BaseWrapper<QUERY>(query), m_continue(1) {}

    template <class TREE, class NODE>
    unsigned int processNode(const NODE &node) const {
        return m_continue && this->filterNode(node) && m_aabb.overlaps(node.m_aabb);
    }

    template <class NODE>
    void processLeaf(const NODE &leaf) {
        m_continue = m_continue && this->m_query.processLeaf(leaf);
    }

    unsigned int m_continue;
    hkAabb m_aabb;
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::AabbOverlapsNoEarlyExitWrapper : public hkcdTreeQueries<STACK, STACK_SIZE,
    STACKLESS_FLAGS>::BaseWrapper<QUERY> {
    AabbOverlapsNoEarlyExitWrapper(QUERY &query) : BaseWrapper<QUERY>(query) {}

    template <class TREE, class NODE>
    unsigned int processNode(const NODE &node) const {
        return this->filterNode(node) ? m_aabb.overlaps(node.m_aabb) : 0;
    }

    template <class NODE>
    void processLeaf(const NODE &leaf) {
        this->m_query.processLeaf(leaf);
    }

    hkAabb m_aabb;
};

// Also finds how far the box could grow without another hit.
template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::AabbOverlapsNearMissAabbWrapper : public hkcdTreeQueries<STACK, STACK_SIZE,
    STACKLESS_FLAGS>::BaseWrapper<QUERY> {
    AabbOverlapsNearMissAabbWrapper(QUERY &query) : BaseWrapper<QUERY>(query) {}

    template <class TREE, class NODE>
    unsigned int processNode(const NODE &node) {
        return this->filterNode(node) ? m_aabb.overlapsUpdateSmallestNonExtraHitAabb(node.m_aabb, m_nearMissAabb) : 0;
    }

    template <class NODE>
    void processLeaf(const NODE &leaf) {
        this->m_query.processLeaf(leaf);
    }

    hkAabb m_aabb;
    hkAabb m_nearMissAabb;
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::VisibilityWrapper : public hkcdTreeQueries<STACK, STACK_SIZE,
    STACKLESS_FLAGS>::BaseWrapper<QUERY> {
    VisibilityWrapper(QUERY &q) : BaseWrapper<QUERY>(q), m_visible(true) {}

    template <class TREE, class NODE>
    unsigned int processNode(const NODE &node) const {
        if (m_visible && this->filterNode(node)) {
            hkSimdFloat32 fraction = this->m_query.getFraction();
            return hkcdIntersectRayAabb(m_ray, node.m_aabb, &fraction);
        }
        return 0;
    }

    template <class TREE, class SUB_TREE, class NODE>
    unsigned int enterSubTree(const TREE &parentTree, const SUB_TREE *&subTree, const NODE &context) {
        return this->m_query.enterSubTree(parentTree, subTree, context, m_ray);
    }

    template <class SUB_TREE, class TREE>
    void leaveSubTree(const SUB_TREE &subTree, const TREE &parentTree) {
        this->m_query.leaveSubTree(subTree, parentTree, m_ray);
    }

    template <class NODE>
    void processLeaf(const NODE &leaf) {
        m_visible = m_visible && !this->m_query.processLeaf(leaf, m_ray);
    }

    hkcdRay m_ray;
    bool m_visible;
};

// The fraction of the ray belongs to the query.
template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::RayCastWrapperExternal : public hkcdTreeQueries<STACK, STACK_SIZE,
    STACKLESS_FLAGS>::BaseWrapper<QUERY> {
    RayCastWrapperExternal(QUERY &q) : BaseWrapper<QUERY>(q), m_selectResult(-1) {}

    template <class TREE, class NODE>
    unsigned int processNode(const NODE &node) const {
        if (this->filterNode(node)) {
            hkSimdFloat32 fraction = this->m_query.getFraction();
            return hkcdIntersectRayAabb(m_ray, node.m_aabb, &fraction);
        }
        return 0;
    }

    template <class TREE, class NODE>
    int processChildren(const NODE *nodes) const {
        hkSimdFloat32 fractions[2];
        fractions[0] = this->m_query.getFraction();
        fractions[1] = fractions[0];
        int ret = (hkcdIntersectRayAabb(m_ray, nodes[0].m_aabb, &fractions[0]) ? IPC_LEFT : 0) |
                  (hkcdIntersectRayAabb(m_ray, nodes[1].m_aabb, &fractions[1]) ? IPC_RIGHT : 0);
        if (ret == IPC_BOTH) {
            m_selectResult = fractions[1] < fractions[0];
        }
        return ret;
    }

    template <class TREE, class SUB_TREE, class NODE>
    unsigned int enterSubTree(const TREE &parentTree, const SUB_TREE *&subTree, const NODE &context) {
        return this->m_query.enterSubTree(parentTree, subTree, context, m_ray);
    }

    template <class SUB_TREE, class TREE>
    void leaveSubTree(const SUB_TREE &subTree, const TREE &parentTree) {
        this->m_query.leaveSubTree(subTree, parentTree, m_ray);
    }

    template <class NODE>
    int select(const NODE *nodes) const {
        return m_selectResult;
    }

    template <class NODE>
    void processLeaf(const NODE &leaf) const {
        this->m_query.processLeaf(leaf, m_ray);
    }

    hkcdRay m_ray;
    mutable int m_selectResult;
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::AabbCastWrapperExternal : public hkcdTreeQueries<STACK, STACK_SIZE,
    STACKLESS_FLAGS>::BaseWrapper<QUERY> {
    AabbCastWrapperExternal(QUERY &q) : BaseWrapper<QUERY>(q) {}

    template <class TREE, class NODE>
    unsigned int processNode(const NODE &node) const {
        if (this->filterNode(node)) {
            hkSimdFloat32 fraction = this->m_query.getFraction();
            hkAabb extAabb;
            extAabb.m_min.setSub(node.m_aabb.m_min, m_halfExtent);
            extAabb.m_max.setAdd(node.m_aabb.m_max, m_halfExtent);
            return hkcdIntersectRayAabb(m_ray, extAabb, &fraction);
        }
        return 0;
    }

    template <class NODE>
    void processLeaf(const NODE &leaf) const {
        this->m_query.processLeaf(leaf, m_ray);
    }

    template <class TREE, class NODE>
    int processChildren(const NODE *nodes) const {
        hkAabb extAabbs[2];
        extAabbs[0].m_min.setSub(nodes[0].m_aabb.m_min, m_halfExtent);
        extAabbs[0].m_max.setAdd(nodes[0].m_aabb.m_max, m_halfExtent);
        extAabbs[1].m_min.setSub(nodes[1].m_aabb.m_min, m_halfExtent);
        extAabbs[1].m_max.setAdd(nodes[1].m_aabb.m_max, m_halfExtent);
        hkSimdFloat32 fractions[2];
        fractions[0] = this->m_query.getFraction();
        fractions[1] = fractions[0];
        int ret = (hkcdIntersectRayAabb(m_ray, extAabbs[0], &fractions[0]) ? IPC_LEFT : 0) |
                  (hkcdIntersectRayAabb(m_ray, extAabbs[1], &fractions[1]) ? IPC_RIGHT : 0);
        if (ret == IPC_BOTH) {
            m_selectResult = fractions[1] < fractions[0];
        }
        return ret;
    }

    template <class NODE>
    int select(const NODE *nodes) const {
        return m_selectResult;
    }

    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    mutable int m_selectResult;
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::ClosestFromPointWrapper : public hkcdTreeQueries<STACK, STACK_SIZE,
    STACKLESS_FLAGS>::BaseWrapper<QUERY> {
    ClosestFromPointWrapper(QUERY &q) : BaseWrapper<QUERY>(q) {}

    static hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f &point, const hkAabb &aabb) {
        hkVector4f mx;
        mx.setMax(aabb.m_min, point);
        hkVector4f mi;
        mi.setMin(aabb.m_max, mx);
        return point.distanceToSquared(mi);
    }

    template <class TREE, class NODE>
    int processChildren(const NODE *nodes) {
        const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, nodes[0].m_aabb);
        const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, nodes[1].m_aabb);
        int rt = (d0.isLessEqual(m_distanceSquared) ? IPC_LEFT : 0) | (d1.isLessEqual(m_distanceSquared) ? IPC_RIGHT : 0);
        if (rt == IPC_BOTH) {
            m_selectResult = d1 < d0;
        }
        return rt;
    }

    template <class TREE, class NODE>
    unsigned int processNode(const NODE &node) const {
        return this->filterNode(node) ? pointAabbDistanceSquared(m_point, node.m_aabb).isLessEqual(m_distanceSquared) : 0;
    }

    template <class NODE>
    int select(const NODE *nodes) const {
        return m_selectResult;
    }

    template <class NODE>
    void processLeaf(const NODE &leaf) {
        this->m_query.processLeaf(leaf, m_point, m_distanceSquared);
    }

    hkVector4f m_point;
    hkSimdFloat32 m_distanceSquared;
    int m_selectResult;
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::ClosestFromAabbWrapper : public hkcdTreeQueries<STACK, STACK_SIZE,
    STACKLESS_FLAGS>::BaseWrapper<QUERY> {
    ClosestFromAabbWrapper(QUERY &q) : BaseWrapper<QUERY>(q) {}

    hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb &aabb) const {
        hkVector4f a;
        a.setSub(aabb.m_min, m_extents);
        hkVector4f b;
        b.setAdd(aabb.m_max, m_extents);
        hkVector4f mx;
        mx.setMax(a, m_center);
        hkVector4f mi;
        mi.setMin(b, mx);
        return m_center.distanceToSquared(mi);
    }

    template <class TREE, class NODE>
    int processChildren(const NODE *nodes) {
        const hkSimdFloat32 d0 = AabbAabbDistanceSquared(nodes[0].m_aabb);
        const hkSimdFloat32 d1 = AabbAabbDistanceSquared(nodes[1].m_aabb);
        int rt = (d0.isLessEqual(m_distanceSquared) ? IPC_LEFT : 0) | (d1.isLessEqual(m_distanceSquared) ? IPC_RIGHT : 0);
        if (rt == IPC_BOTH) {
            m_selectResult = d1 < d0;
        }
        return rt;
    }

    template <class TREE, class NODE>
    unsigned int processNode(const NODE &node) const {
        return this->filterNode(node) ? AabbAabbDistanceSquared(node.m_aabb).isLessEqual(m_distanceSquared) : 0;
    }

    template <class NODE>
    int select(const NODE *nodes) const {
        return m_selectResult;
    }

    template <class NODE>
    void processLeaf(const NODE &leaf) {
        this->m_query.processLeaf(leaf, m_aabb, m_distanceSquared);
    }

    hkAabb m_aabb;
    hkVector4f m_center;
    hkVector4f m_extents;
    hkSimdFloat32 m_distanceSquared;
    int m_selectResult;
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::AllPairsWrapper : public hkcdTreeQueries<STACK, STACK_SIZE,
    STACKLESS_FLAGS>::BaseWrapper<QUERY> {
    AllPairsWrapper(QUERY &q) : BaseWrapper<QUERY>(q) {}

    template <class NODE_A, class NODE_B>
    unsigned int processNodes(const NODE_A &nodeA, const NODE_B &nodeB) const {
        return this->filterNodes(nodeA, nodeB) ? nodeA.m_aabb.overlaps(nodeB.m_aabb) : 0;
    }

    template <class NODE_A, class NODE_B>
    void processLeaves(const NODE_A &leafA, const NODE_B &leafB) {
        this->m_query.processLeaves(leafA, leafB);
    }
};

// Made by nobody in the game: only the types of their members are known.
template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::RayCastWrapper : public hkcdTreeQueries<STACK, STACK_SIZE,
    STACKLESS_FLAGS>::BaseWrapper<QUERY> {
    RayCastWrapper(QUERY &q) : BaseWrapper<QUERY>(q) {}

    hkcdRay m_ray;
    int m_selectResult;
};

template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
template <class QUERY>
struct hkcdTreeQueries<STACK, STACK_SIZE, STACKLESS_FLAGS>::SphereCastWrapper : public hkcdTreeQueries<STACK, STACK_SIZE,
    STACKLESS_FLAGS>::BaseWrapper<QUERY> {
    SphereCastWrapper(QUERY &q) : BaseWrapper<QUERY>(q) {}

    hkcdRay m_ray;
    hkSimdFloat32 m_radius;
    int m_selectResult;
};
