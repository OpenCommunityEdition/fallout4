#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl"
#include "havok/geometry/internal/types/hkcdray.h"

namespace hkcdTreeQueriesFlags {

enum _ {
    NONE,
    ALLOW_STACKLESS,
};

}  // namespace hkcdTreeQueriesFlags

// Walks through any kind of tree. TREE provides the nodes; QUERY says which ones are of interest and receives the leaves.
// A query has processNode and processLeaf (processNodes and processLeaves for two trees). Its other functions are optional: see the structures named If...
template <template <int, class> class STACK, int STACK_SIZE, int STACKLESS_FLAGS>
struct hkcdTreeQueries {
    enum IfProcessChildrenResult {
        IPC_NONE,
        IPC_LEFT,
        IPC_RIGHT,
        IPC_BOTH,
    };

    // One tree
    template <class TREE, class STACK_TYPE, class QUERY>
    static void unary(const TREE &tree, STACK_TYPE &stackInstance, QUERY &query);
    template <class TREE, class QUERY>
    static void unary(const TREE &tree, QUERY &query);

    // Two trees, or one with itself
    template <class TREE_A, class TREE_B, class STACK_TYPE, class QUERY>
    static void binary(bool self, const TREE_A &treeA, const TREE_B &treeB, STACK_TYPE &stackInstance, QUERY &query,
                       const typename TREE_A::NodeContext *rootContextA, const typename TREE_B::NodeContext *rootContextB);
    template <class TREE_A, class TREE_B, class QUERY>
    static void binary(bool self, const TREE_A &treeA, const TREE_B &treeB, QUERY &query, const typename TREE_A::NodeContext *rootContextA,
                       const typename TREE_B::NodeContext *rootContextB);

    template <class TREE, class QUERY>
    static void aabbOverlapsWithEarlyExit(const TREE &tree, const hkAabb &aabb, QUERY &query);
    template <class TREE, class QUERY>
    static void aabbOverlapsNoEarlyExit(const TREE &tree, const hkAabb &aabb, QUERY &query);
    template <class TREE, class QUERY>
    static void aabbOverlapsNearMiss(const TREE &tree, const hkAabb &aabb, QUERY &query, hkAabb &nearMissAabb);
    template <class TREE, class QUERY>
    static unsigned int visible(const TREE &tree, const hkcdRay &ray, QUERY &query);
    template <class TREE, class QUERY>
    static void rayCastExternal(const TREE &tree, const hkcdRay &ray, QUERY &query);
    template <class TREE, class QUERY>
    static void aabbCastExternal(const TREE &tree, const hkcdRay &ray, const hkVector4f &halfExtents, QUERY &query);
    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(const TREE &tree, const hkVector4f &point, QUERY &query, const hkSimdFloat32 &initialDistanceSquared);
    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(const TREE &tree, const hkAabb &aabb, QUERY &query, const hkSimdFloat32 &initialDistanceSquared);
    template <class TREE_A, class TREE_B, class QUERY>
    static void allPairs(const TREE_A &treeA, const TREE_B &treeB, QUERY &query);

    template <class TREE_A, class TREE_B>
    struct SlotPair;
    template <int FLAGS, class TREE, class QUERY>
    struct unaryStackless;
    template <class DEFAULT, class MEMBER, int HAS_MEMBER>
    struct SelectType;

    template <class QUERY, class TREE>
    struct IfProcessChildren;
    template <class QUERY>
    struct IfProcessSelf;
    template <class QUERY>
    struct IfSelect;
    template <class QUERY>
    struct IfPopNode;
    template <class QUERY>
    struct UseTwoWayBinary;
    template <class QUERY>
    struct IfBeginFront;
    template <class QUERY>
    struct IfGetFront;
    template <class QUERY>
    struct IfPushFront;
    template <class QUERY>
    struct IfEndFront;
    template <class TREE>
    struct HasGetLeafTree;
    template <class QUERY, class NODE>
    struct IfFilterNode;

    template <class QUERIES, int HAS_LEAF_TREE>
    struct UnaryTrampoline;
    template <class QUERIES, int HAS_LEAF_TREE_A, int HAS_LEAF_TREE_B>
    struct BinaryTrampoline;

    template <class QUERY>
    struct BaseWrapper;
    template <class QUERY>
    struct AabbOverlapsWithEarlyExitWrapper;
    template <class QUERY>
    struct AabbOverlapsNoEarlyExitWrapper;
    template <class QUERY>
    struct AabbOverlapsNearMissAabbWrapper;
    template <class QUERY>
    struct VisibilityWrapper;
    template <class QUERY>
    struct RayCastWrapper;
    template <class QUERY>
    struct RayCastWrapperExternal;
    template <class QUERY>
    struct SphereCastWrapper;
    template <class QUERY>
    struct AabbCastWrapperExternal;
    template <class QUERY>
    struct ClosestFromPointWrapper;
    template <class QUERY>
    struct ClosestFromAabbWrapper;
    template <class QUERY>
    struct AllPairsWrapper;
};

#include "havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl"
#include "havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl"

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, hkcdTreeQueriesFlags::NONE> hkcdDefaultTreeQueries;
