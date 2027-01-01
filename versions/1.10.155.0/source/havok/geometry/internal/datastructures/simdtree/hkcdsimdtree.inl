#pragma once
#include <tmmintrin.h>
#include <nmmintrin.h>

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/system/hardware/hkhardwareinfo.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/geometry/internal/types/hkcdray.h"

#if HK_SOURCE_STATE == 2
#define HK_SIMD_TREE_FILE "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl"
#else
#define HK_SIMD_TREE_FILE "D:\\depot\\Clients\\Bethesda\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl"
#endif

// The last entry of a stack is a mark that shows whether the stack was too small.
#define HK_SIMD_TREE_STACK(NAME)                                                                       \
    unsigned int NAME[256];                                                                            \
    NAME[255] = 0xCF213844
#define HK_SIMD_TREE_CHECK_STACK(LINE, NAME)                                                           \
    if (NAME[255] != 0xCF213844) {                                                                     \
        char message[512];                                                                             \
        hkErrStream stream(message, sizeof(message));                                                  \
        stream << "Stack overflow";                                                                    \
        if (hkError::messageError(0xCA3F6C0F, message, HK_SIMD_TREE_FILE, LINE)) {                     \
            __debugbreak();                                                                            \
        }                                                                                              \
    }

namespace hkcdSimdTreeUtils {

namespace CountBitsSet {

enum _ {
    VALUE = 1,
};

}  // namespace CountBitsSet

struct Tables {
    static const int g_maskToBitCount[16];
    // The children in the order of their distances, by the mask of sortVector.
    static const signed char g_orderingTable[64][4];
};

inline int sortVector(const hkVector4f &v) {
    hkVector4f yzwx;
    yzwx.setPermutation<hkVectorPermutation::YZWX>(v);
    hkVector4f zwxy;
    zwxy.setPermutation<hkVectorPermutation::ZWXY>(v);
    hkVector4f wxyz;
    wxyz.setPermutation<hkVectorPermutation::WXYZ>(v);
    const int mask0 = v.less(yzwx).getMask<hkVector4ComparisonMask::MASK_XYZ>();
    const int mask1 = v.less(zwxy).getMask<hkVector4ComparisonMask::MASK_XY>();
    const int mask2 = v.less(wxyz).getMask<hkVector4ComparisonMask::MASK_X>();
    return (((mask2 << 2) | mask1) << 3) | mask0;
}

// The nearest child is returned, the others go to the stack, the farthest first.
template <int A, int B>
inline unsigned int sortPushTwo(const hkVector4f &distances, unsigned int *&stack, const hkcdSimdTree::Node *node) {
    if (distances(A) < distances(B)) {
        *stack++ = node->getChildData(B);
        return node->getChildData(A);
    } else {
        *stack++ = node->getChildData(A);
        return node->getChildData(B);
    }
}

template <int MASK>
inline unsigned int sortPush(const hkVector4f &distances, unsigned int *&stack, const hkcdSimdTree::Node *node) {
    switch (MASK) {
    case 1:
        return node->getChildData(0);
    case 2:
        return node->getChildData(1);
    case 3:
        return sortPushTwo<0, 1>(distances, stack, node);
    case 4:
        return node->getChildData(2);
    case 5:
        return sortPushTwo<0, 2>(distances, stack, node);
    case 6:
        return sortPushTwo<1, 2>(distances, stack, node);
    case 8:
        return node->getChildData(3);
    case 9:
        return sortPushTwo<0, 3>(distances, stack, node);
    case 10:
        return sortPushTwo<1, 3>(distances, stack, node);
    case 12:
        return sortPushTwo<2, 3>(distances, stack, node);
    default: {
        const signed char *order = Tables::g_orderingTable[sortVector(distances)];
        if (MASK == 15) {
            *stack++ = node->getChildData(order[3]);
        }
        *stack++ = node->getChildData(order[2]);
        *stack++ = node->getChildData(order[1]);
        return node->getChildData(order[0]);
    }
    }
}

inline unsigned int sortPush(const hkVector4f &distances, int mask, unsigned int *&stack, const hkcdSimdTree::Node *node) {
    switch (mask) {
    case 1:
        return sortPush<1>(distances, stack, node);
    case 2:
        return sortPush<2>(distances, stack, node);
    case 3:
        return sortPush<3>(distances, stack, node);
    case 4:
        return sortPush<4>(distances, stack, node);
    case 5:
        return sortPush<5>(distances, stack, node);
    case 6:
        return sortPush<6>(distances, stack, node);
    case 7:
        return sortPush<7>(distances, stack, node);
    case 8:
        return sortPush<8>(distances, stack, node);
    case 9:
        return sortPush<9>(distances, stack, node);
    case 10:
        return sortPush<10>(distances, stack, node);
    case 11:
        return sortPush<11>(distances, stack, node);
    case 12:
        return sortPush<12>(distances, stack, node);
    case 13:
        return sortPush<13>(distances, stack, node);
    case 14:
        return sortPush<14>(distances, stack, node);
    default:
        return sortPush<15>(distances, stack, node);
    }
}

// Cuts from the near miss volume what belongs to the children of the mask: for each of them the plane half way to it, along the axis
// of the largest distance to the query, limits the volume.
template <int MASK>
inline void updateNmp(const hkcdSimdTree::Node *node, const hkcdSimdTree::TransposedAabb *__restrict aabb,
                      hkcdSimdTree::TransposedAabb *__restrict nmp) {
    if (MASK) {
        hkVector4f ms_lo_x;
        ms_lo_x.setSub(node->m_lx, aabb->m_hx);
        hkVector4f ms_lo_y;
        ms_lo_y.setSub(node->m_ly, aabb->m_hy);
        hkVector4f ms_lo_z;
        ms_lo_z.setSub(node->m_lz, aabb->m_hz);
        hkVector4f ms_hi_x;
        ms_hi_x.setSub(node->m_hx, aabb->m_lx);
        hkVector4f ms_hi_y;
        ms_hi_y.setSub(node->m_hy, aabb->m_ly);
        hkVector4f ms_hi_z;
        ms_hi_z.setSub(node->m_hz, aabb->m_lz);

        // The signed distance along every axis.
        const hkVector4f zero = hkVector4f::getConstant<HK_QUADREAL_0>();
        hkVector4f clp_x;
        clp_x.setMin(zero, ms_hi_x);
        clp_x.setMax(clp_x, ms_lo_x);
        hkVector4f clp_y;
        clp_y.setMin(zero, ms_hi_y);
        clp_y.setMax(clp_y, ms_lo_y);
        hkVector4f clp_z;
        clp_z.setMin(zero, ms_hi_z);
        clp_z.setMax(clp_z, ms_lo_z);
        const hkVector4fComparison neg_x = clp_x.lessZero();
        const hkVector4fComparison neg_y = clp_y.lessZero();
        const hkVector4fComparison neg_z = clp_z.lessZero();
        hkVector4f sq_x;
        sq_x.setMul(clp_x, clp_x);
        hkVector4f sq_y;
        sq_y.setMul(clp_y, clp_y);
        hkVector4f sq_z;
        sq_z.setMul(clp_z, clp_z);

        hkVector4f h_bounds;
        h_bounds.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
        hkVector4f l_bounds;
        l_bounds.setAll(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
        hkVector4f bnd_x;
        bnd_x.setSelect(neg_x, l_bounds, h_bounds);
        hkVector4f bnd_y;
        bnd_y.setSelect(neg_y, l_bounds, h_bounds);
        hkVector4f bnd_z;
        bnd_z.setSelect(neg_z, l_bounds, h_bounds);
        hkVector4f prj_x;
        prj_x.setSelect(neg_x, aabb->m_lx, aabb->m_hx);
        prj_x.add(clp_x);
        hkVector4f prj_y;
        prj_y.setSelect(neg_y, aabb->m_ly, aabb->m_hy);
        prj_y.add(clp_y);
        hkVector4f prj_z;
        prj_z.setSelect(neg_z, aabb->m_lz, aabb->m_hz);
        prj_z.add(clp_z);

        // An axis counts only where the distance along it is the largest.
        hkVector4fComparison c_m;
        c_m.set<static_cast<hkVector4ComparisonMask::Mask>(~MASK & 15)>();
        hkVector4fComparison invalid_x;
        invalid_x.setOr(sq_x.less(sq_y), sq_x.less(sq_z));
        invalid_x.setOr(invalid_x, c_m);
        hkVector4fComparison invalid_y;
        invalid_y.setOr(sq_y.less(sq_x), sq_y.less(sq_z));
        invalid_y.setOr(invalid_y, c_m);
        hkVector4fComparison invalid_z;
        invalid_z.setOr(sq_z.less(sq_x), sq_z.less(sq_y));
        invalid_z.setOr(invalid_z, c_m);
        hkVector4f c_x;
        c_x.setSelect(invalid_x, bnd_x, prj_x);
        hkVector4f c_y;
        c_y.setSelect(invalid_y, bnd_y, prj_y);
        hkVector4f c_z;
        c_z.setSelect(invalid_z, bnd_z, prj_z);
        bnd_x.setSelect(neg_x, h_bounds, l_bounds);
        bnd_y.setSelect(neg_y, h_bounds, l_bounds);
        bnd_z.setSelect(neg_z, h_bounds, l_bounds);

        hkVector4f lo_x;
        lo_x.setMin(c_x, bnd_x);
        hkVector4f lo_y;
        lo_y.setMin(c_y, bnd_y);
        hkVector4f lo_z;
        lo_z.setMin(c_z, bnd_z);
        hkVector4f hi_x;
        hi_x.setMax(c_x, bnd_x);
        hkVector4f hi_y;
        hi_y.setMax(c_y, bnd_y);
        hkVector4f hi_z;
        hi_z.setMax(c_z, bnd_z);
        nmp->m_lx.setMax(lo_x, nmp->m_lx);
        nmp->m_ly.setMax(lo_y, nmp->m_ly);
        nmp->m_lz.setMax(lo_z, nmp->m_lz);
        nmp->m_hx.setMin(hi_x, nmp->m_hx);
        nmp->m_hy.setMin(hi_y, nmp->m_hy);
        nmp->m_hz.setMin(hi_z, nmp->m_hz);
    }
}

template <int MASK>
inline unsigned int updateNmpAndPush(unsigned int *&stack, const hkcdSimdTree::Node *node,
                                     const hkcdSimdTree::TransposedAabb *__restrict aabb, hkcdSimdTree::TransposedAabb *__restrict nmp) {
    updateNmp<15 ^ MASK>(node, aabb, nmp);
    if (MASK & 1) {
        *stack++ = node->getChildData(0);
    }
    if (MASK & 2) {
        *stack++ = node->getChildData(1);
    }
    if (MASK & 4) {
        *stack++ = node->getChildData(2);
    }
    if (MASK & 8) {
        *stack++ = node->getChildData(3);
    }
    return *--stack;
}

inline unsigned int updateNmpAndPush(int mask, unsigned int *&stack, const hkcdSimdTree::Node *node,
                                     const hkcdSimdTree::TransposedAabb *__restrict aabb, hkcdSimdTree::TransposedAabb *__restrict nmp) {
    switch (mask & 15) {
    case 1:
        return updateNmpAndPush<1>(stack, node, aabb, nmp);
    case 2:
        return updateNmpAndPush<2>(stack, node, aabb, nmp);
    case 3:
        return updateNmpAndPush<3>(stack, node, aabb, nmp);
    case 4:
        return updateNmpAndPush<4>(stack, node, aabb, nmp);
    case 5:
        return updateNmpAndPush<5>(stack, node, aabb, nmp);
    case 6:
        return updateNmpAndPush<6>(stack, node, aabb, nmp);
    case 7:
        return updateNmpAndPush<7>(stack, node, aabb, nmp);
    case 8:
        return updateNmpAndPush<8>(stack, node, aabb, nmp);
    case 9:
        return updateNmpAndPush<9>(stack, node, aabb, nmp);
    case 10:
        return updateNmpAndPush<10>(stack, node, aabb, nmp);
    case 11:
        return updateNmpAndPush<11>(stack, node, aabb, nmp);
    case 12:
        return updateNmpAndPush<12>(stack, node, aabb, nmp);
    case 13:
        return updateNmpAndPush<13>(stack, node, aabb, nmp);
    case 14:
        return updateNmpAndPush<14>(stack, node, aabb, nmp);
    default:
        return updateNmpAndPush<15>(stack, node, aabb, nmp);
    }
}

// The slabs of four boxes at once.
inline hkVector4fComparison rayCastFourAabbs(const hkcdRay &ray, const hkcdSimdTree::TransposedPoint &origin,
                                             const hkcdSimdTree::TransposedPoint &invDirection, const hkVector4f &maxFractions,
                                             const hkcdFourAabb *aabbs, hkVector4f *__restrict fractions) {
    hkVector4f x0;
    x0.setSub(aabbs->m_lx, origin.m_x);
    hkVector4f x1;
    x1.setSub(aabbs->m_hx, origin.m_x);
    x0.mul(invDirection.m_x);
    x1.mul(invDirection.m_x);
    hkVector4f y0;
    y0.setSub(aabbs->m_ly, origin.m_y);
    hkVector4f y1;
    y1.setSub(aabbs->m_hy, origin.m_y);
    y0.mul(invDirection.m_y);
    y1.mul(invDirection.m_y);
    hkVector4f z0;
    z0.setSub(aabbs->m_lz, origin.m_z);
    hkVector4f z1;
    z1.setSub(aabbs->m_hz, origin.m_z);
    z0.mul(invDirection.m_z);
    z1.mul(invDirection.m_z);

    hkVector4f nearX;
    nearX.setMin(x0, x1);
    hkVector4f farX;
    farX.setMax(x0, x1);
    hkVector4f nearY;
    nearY.setMin(y0, y1);
    hkVector4f farY;
    farY.setMax(y0, y1);
    hkVector4f nearZ;
    nearZ.setMin(z0, z1);
    hkVector4f farZ;
    farZ.setMax(z0, z1);

    hkVector4f nearest;
    nearest.setMax(nearX, nearY);
    nearest.setMax(nearest, nearZ);
    nearest.setMax(nearest, hkVector4f::getConstant<HK_QUADREAL_0>());
    hkVector4f farthest;
    farthest.setMin(farX, farY);
    farthest.setMin(farthest, farZ);
    farthest.setMin(farthest, maxFractions);

    // A child that is not used has an empty box.
    hkVector4fComparison hits;
    hits.setAnd(nearest.lessEqual(farthest), aabbs->m_lx.lessEqual(aabbs->m_hx));
    *fractions = nearest;
    return hits;
}

inline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb &a, const hkcdFourAabb &b) {
    hkVector4fComparison x;
    x.setAnd(b.m_lx.lessEqual(a.m_hx), a.m_lx.lessEqual(b.m_hx));
    hkVector4fComparison y;
    y.setAnd(b.m_ly.lessEqual(a.m_hy), a.m_ly.lessEqual(b.m_hy));
    hkVector4fComparison z;
    z.setAnd(b.m_lz.lessEqual(a.m_hz), a.m_lz.lessEqual(b.m_hz));
    hkVector4fComparison xy;
    xy.setAnd(x, y);
    hkVector4fComparison xyz;
    xyz.setAnd(xy, z);
    return xyz;
}

struct CompactAndCount_GenericSimd {
    static int compactAndCount(hkVector4ComparisonMask::Mask comp, const hkIntVector &vIn0, const hkIntVector &vIn1, hkIntVector *vOut0, hkIntVector *vOut1);
    static int compactAndCount(hkVector4ComparisonMask::Mask comp, const hkIntVector &vIn, hkIntVector *vOut);
    static int compactAndCount(const hkVector4fComparison &comp, const hkIntVector &vIn0, const hkIntVector &vIn1, hkIntVector *vOut0, hkIntVector *vOut1);
    static int compactAndCount(const hkVector4fComparison &comp, const hkIntVector &vIn, hkIntVector *vOut);
};

struct CompactAndCount_SSE_Base {
    static const hkIntVectorConstantU32_ g_compactVectorTable[16];
};

struct CompactAndCount_SSE31 : public hkcdSimdTreeUtils::CompactAndCount_SSE_Base {
    static int compactAndCount(const hkVector4fComparison &, const hkIntVector &, const hkIntVector &, hkIntVector *, hkIntVector *);
    static int compactAndCount(const hkVector4fComparison &, const hkIntVector &, hkIntVector *);
    static int compactAndCount(hkVector4ComparisonMask::Mask, const hkIntVector &, const hkIntVector &, hkIntVector *, hkIntVector *);
    static int compactAndCount(hkVector4ComparisonMask::Mask, const hkIntVector &, hkIntVector *);
};

struct CompactAndCount_SSE42 : public hkcdSimdTreeUtils::CompactAndCount_SSE_Base {
    static int compactAndCount(const hkVector4fComparison &comp, const hkIntVector &vIn0, const hkIntVector &vIn1, hkIntVector *vOut0, hkIntVector *vOut1);
    static int compactAndCount(const hkVector4fComparison &comp, const hkIntVector &vIn, hkIntVector *vOut) {
        return compactAndCount(comp.getMask(), vIn, vOut);
    }
    static int compactAndCount(hkVector4ComparisonMask::Mask comp, const hkIntVector &vIn0, const hkIntVector &vIn1, hkIntVector *vOut0, hkIntVector *vOut1);
    static int compactAndCount(hkVector4ComparisonMask::Mask comp, const hkIntVector &vIn, hkIntVector *vOut) {
        vOut->m_quad = _mm_shuffle_epi8(vIn.m_quad, reinterpret_cast<const __m128i &>(g_compactVectorTable[comp]));
        return _mm_popcnt_u32(comp);
    }
};

// Internal children go to the stack, leaves to the query.
template <class COMPACT>
struct processA_leaves {
    template <class QUERY>
    static void process(const hkcdSimdTree::TransposedAabb &aabb, const hkcdSimdTree::Node *nodes, const hkcdSimdTree::Node *node,
                        QUERY &query, unsigned int *__restrict &stack) {
        hkIntVector data;
        data.load<4>(node->m_data);
        hkIntVector leafBits;
        leafBits.setShiftLeft32<31>(data);
        hkIntVector indices;
        indices.setShiftRight32<1>(data);
        const hkVector4fComparison isInternal = leafBits.equalZeroS32();
        const hkVector4fComparison overlaps = overlaps_aabb_1v4(aabb, *node);
        hkVector4fComparison internalOverlaps;
        internalOverlaps.setAnd(overlaps, isInternal);
        hkVector4fComparison leafOverlaps;
        leafOverlaps.setAndNot(overlaps, isInternal);

        hkIntVector internals;
        const int numInternals = COMPACT::compactAndCount(internalOverlaps, indices, &internals);
        internals.storeNotAligned<4>(stack);
        stack += numInternals;
        hkIntVector leaves;
        const int numLeaves = COMPACT::compactAndCount(leafOverlaps, indices, &leaves);
        query.processSimdTreeLeaves(leaves, numLeaves);
    }
};

struct queryHasNoFlush {
    template <class T>
    static void flushIfNeeded(T &query) {}
};

// The stack has indices of nodes, without the bit for leaves.
template <class COMPACT, bool TWO_AT_ONCE, bool B, bool C, class QUERY>
__forceinline void aabbOverlaps_Internal(const hkcdSimdTree::TransposedAabb &aabb, const hkcdSimdTree::Node *nodes, QUERY &query,
                                         const unsigned int *stackBase, unsigned int *__restrict stack) {
    unsigned __int64 stackSize = stack - stackBase;
    while (stackSize) {
        if (TWO_AT_ONCE && stackSize >= 2) {
            const hkcdSimdTree::Node *node0 = &nodes[stack[-2]];
            const hkcdSimdTree::Node *node1 = &nodes[stack[-1]];
            stack -= 2;
            processA_leaves<COMPACT>::process(aabb, nodes, node0, query, stack);
            processA_leaves<COMPACT>::process(aabb, nodes, node1, query, stack);
        } else {
            --stack;
            processA_leaves<COMPACT>::process(aabb, nodes, &nodes[*stack], query, stack);
        }
        stackSize = stack - stackBase;
    }
}

template <bool B, class QUERY>
inline void aabbOverlaps_Trampoline(const hkcdSimdTree *tree, const hkcdSimdTree::TransposedAabb &aabb, QUERY &query, unsigned int root) {
    const hkcdSimdTree::Node *nodes = tree->m_nodes.begin();
    HK_SIMD_TREE_STACK(stack);
    unsigned int *top = stack;
    *top++ = root;
    if (hkHardwareInfo::hasFeatureSet(hkHardwareInfo::SSSE3, hkHardwareInfo::POPCNT)) {
        aabbOverlaps_Internal<CompactAndCount_SSE42, true, false, false>(aabb, nodes, query, stack, top);
    } else {
        aabbOverlaps_Internal<CompactAndCount_GenericSimd, true, false, false>(aabb, nodes, query, stack, top);
    }
    HK_SIMD_TREE_CHECK_STACK(755, stack);
}

}  // namespace hkcdSimdTreeUtils

inline hkcdSimdTree::Node::Node() {}

inline void hkcdSimdTree::Node::clear() {
    setEmpty();
    m_data[2] = m_data[3] = 0;
    m_data[0] = m_data[1] = 0;
}

inline bool hkcdSimdTree::Node::isAllocated() const {
    return m_lx.lessEqual(m_hx).anyIsSet() ? true : false;
}

inline void hkcdSimdTree::Node::setChild(int index, const hkAabb &aabb, unsigned int data) {
    setAabb(index, aabb);
    m_data[index] = data;
}

inline hkcdSimdTree::TransposedAabb::TransposedAabb() {}

inline hkcdSimdTree::TransposedAabb::TransposedAabb(const hkAabb &aabb) {
    splat(aabb);
}

inline void hkcdSimdTree::TransposedAabb::splat(const hkAabb &aabb) {
    m_lx.setBroadcast<0>(aabb.m_min);
    m_ly.setBroadcast<1>(aabb.m_min);
    m_lz.setBroadcast<2>(aabb.m_min);
    m_hx.setBroadcast<0>(aabb.m_max);
    m_hy.setBroadcast<1>(aabb.m_max);
    m_hz.setBroadcast<2>(aabb.m_max);
}

// The part that the four boxes have in common.
inline void hkcdSimdTree::TransposedAabb::gatherInner(hkAabb *__restrict aabb) const {
    aabb->m_min.set(m_lx.horizontalMax<4>(), m_ly.horizontalMax<4>(), m_lz.horizontalMax<4>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    aabb->m_max.set(m_hx.horizontalMin<4>(), m_hy.horizontalMin<4>(), m_hz.horizontalMin<4>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
}

inline hkcdSimdTree::TransposedPoint::TransposedPoint() {}

inline hkcdSimdTree::TransposedPoint::TransposedPoint(const hkVector4f &point) {
    splat(point);
}

inline void hkcdSimdTree::TransposedPoint::splat(const hkVector4f &point) {
    m_x.setBroadcast<0>(point);
    m_y.setBroadcast<1>(point);
    m_z.setBroadcast<2>(point);
}

// Node 0 is not used, and node 1 is the root.
inline void hkcdSimdTree::clear() {
    m_nodes.setSize(2);
    m_nodes[0].clear();
    m_nodes[1].clear();
}

inline bool hkcdSimdTree::isEmpty() const {
    return !m_nodes[1].isAllocated();
}

inline void hkcdSimdTree::getDomain(hkAabb *__restrict aabb) const {
    m_nodes[1].getCompoundAabb(aabb);
}

// Every node of this tree takes up to four nodes of the binary one. Leaves come before internal nodes.
template <class TREE>
inline void hkcdSimdTree::buildFromGenericTree(const TREE &tree) {
    typedef typename TREE::NodeContext NodeContext;
    clear();
    if (!tree.isEmpty()) {
        hkInplaceArray<NodeContext, 32> contexts;
        hkInplaceArray<int, 32> parents;
        tree.initializeRootContext(contexts.expandOne(), false);
        parents.pushBack(-1);
        if (!contexts.back()->isInternal()) {
            m_nodes[1].setChild(0, contexts.back().m_aabb, (static_cast<unsigned int>(contexts.back()->getData()) << 1) | 1);
        } else {
            m_nodes.popBack();
            do {
                // The index of the parent, and in the lower 8 bits that of the child.
                const int parent = parents.back();
                parents.popBack();
                const NodeContext context = contexts.back();
                contexts.popBack();

                const int nodeIndex = m_nodes.getSize();
                Node *node = &m_nodes.expandOne();
                node->clear();
                if (parent != -1) {
                    m_nodes[parent >> 8].setChildData(parent & 255, nodeIndex << 1);
                }

                NodeContext children[4];
                tree.fetchChildren(context, children, false);
                int numChildren = 2;
                bool isExpanded = true;
                while (isExpanded && numChildren * 2 <= 4) {
                    NodeContext newChildren[4];
                    int numNewChildren = 0;
                    isExpanded = false;
                    for (int i = 0; i < numChildren; ++i) {
                        if (children[i]->isInternal()) {
                            tree.fetchChildren(children[i], &newChildren[numNewChildren], false);
                            numNewChildren += 2;
                            isExpanded = true;
                        } else {
                            newChildren[numNewChildren++] = children[i];
                        }
                    }
                    for (int i = 0; i < numNewChildren; ++i) {
                        children[i] = newChildren[i];
                    }
                    numChildren = numNewChildren;
                }

                bool isSwapped;
                do {
                    isSwapped = false;
                    for (int i = 1; i < numChildren; ++i) {
                        if (children[i - 1]->isInternal() && !children[i]->isInternal()) {
                            hkMath::swap(children[i - 1], children[i]);
                            isSwapped = true;
                        }
                    }
                } while (isSwapped);

                for (int i = 0; i < numChildren; ++i) {
                    if (children[i]->isInternal()) {
                        node->setChild(i, children[i].m_aabb, 0);
                        contexts.pushBack(children[i]);
                        parents.pushBack((nodeIndex << 8) | i);
                    } else {
                        node->setChild(i, children[i].m_aabb, (static_cast<unsigned int>(children[i]->getData()) << 1) | 1);
                    }
                }
            } while (contexts.getSize());
        }
    }
}

template <class QUERY>
inline void hkcdSimdTree::rayCast(const hkcdRay &ray, QUERY &query, bool stopAtFirstHit, unsigned int root) const {
    const TransposedPoint origin(ray.m_origin);
    const TransposedPoint invDirection(ray.m_invDirection);
    const hkVector4f noHit = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    HK_SIMD_TREE_STACK(stack);
    unsigned int *top = stack;
    *top++ = root << 1;
    hkVector4f maxFractions;
    maxFractions.setAll(query.getFraction());
    do {
        unsigned int data = *--top;
        while (true) {
            if (!(data & 1)) {
                const Node &node = m_nodes[data >> 1];
                hkVector4f fractions;
                const hkVector4fComparison hits = hkcdSimdTreeUtils::rayCastFourAabbs(ray, origin, invDirection, maxFractions, &node, &fractions);
                if (!hits.anyIsSet()) {
                    break;
                }
                fractions.setSelect(hits, fractions, noHit);
                data = hkcdSimdTreeUtils::sortPush(fractions, hits.getMask(), top, &node);
            } else {
                query.processSimdTreeLeaf(data >> 1, ray);
                hkVector4f newFractions;
                newFractions.setAll(query.getFraction());
                if (stopAtFirstHit && newFractions.less(maxFractions).anyIsSet()) {
                    return;
                }
                maxFractions = newFractions;
                break;
            }
        }
    } while (top != stack);
    HK_SIMD_TREE_CHECK_STACK(1113, stack);
}

template <class QUERY>
inline void hkcdSimdTree::aabbCast(const hkcdRay &ray, const hkVector4f &halfExtents, QUERY &query, bool stopAtFirstHit,
                                   unsigned int root) const {
    const hkVector4f noHit = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    const TransposedPoint extents(halfExtents);
    const TransposedPoint origin(ray.m_origin);
    const TransposedPoint invDirection(ray.m_invDirection);
    HK_SIMD_TREE_STACK(stack);
    unsigned int *top = stack;
    *top++ = root << 1;
    hkVector4f maxFractions;
    maxFractions.setAll(query.getFraction());
    do {
        unsigned int data = *--top;
        while (true) {
            if (!(data & 1)) {
                const Node &node = m_nodes[data >> 1];
                hkcdFourAabb aabbs;
                aabbs.m_lx.setSub(node.m_lx, extents.m_x);
                aabbs.m_hx.setAdd(node.m_hx, extents.m_x);
                aabbs.m_ly.setSub(node.m_ly, extents.m_y);
                aabbs.m_hy.setAdd(node.m_hy, extents.m_y);
                aabbs.m_lz.setSub(node.m_lz, extents.m_z);
                aabbs.m_hz.setAdd(node.m_hz, extents.m_z);
                hkVector4f fractions;
                const hkVector4fComparison hits = hkcdSimdTreeUtils::rayCastFourAabbs(ray, origin, invDirection, maxFractions, &aabbs, &fractions);
                if (!hits.anyIsSet()) {
                    break;
                }
                fractions.setSelect(hits, fractions, noHit);
                data = hkcdSimdTreeUtils::sortPush(fractions, hits.getMask(), top, &node);
            } else {
                query.processSimdTreeLeaf(data >> 1, ray, halfExtents);
                hkVector4f newFractions;
                newFractions.setAll(query.getFraction());
                if (stopAtFirstHit && newFractions.less(maxFractions).anyIsSet()) {
                    return;
                }
                maxFractions = newFractions;
                break;
            }
        }
    } while (top != stack);
    HK_SIMD_TREE_CHECK_STACK(1171, stack);
}

template <class QUERY>
inline void hkcdSimdTree::aabbOverlaps(const hkAabb &aabb, QUERY &query, unsigned int root) const {
    const TransposedAabb transposedAabb(aabb);
    aabbOverlaps(transposedAabb, query, root);
}

template <class QUERY>
inline void hkcdSimdTree::aabbOverlaps(const TransposedAabb &aabb, QUERY &query, unsigned int root) const {
    hkcdSimdTreeUtils::aabbOverlaps_Trampoline<false>(this, aabb, query, root);
}

// The near miss volume becomes smaller wherever a box is within it without a hit.
template <class QUERY>
inline void hkcdSimdTree::aabbOverlapsNearMiss(const hkAabb &aabb, QUERY &query, hkAabb &nmp, unsigned int root) const {
    const TransposedAabb transposedAabb(aabb);
    TransposedAabb transposedNmp(nmp);
    HK_SIMD_TREE_STACK(stack);
    unsigned int *top = stack;
    *top++ = root << 1;
    do {
        unsigned int data = *--top;
        while (true) {
            if (!(data & 1)) {
                const Node &node = m_nodes[data >> 1];
                hkVector4fComparison x;
                x.setOr(transposedAabb.m_lx.greater(node.m_hx), transposedAabb.m_hx.less(node.m_lx));
                hkVector4fComparison y;
                y.setOr(transposedAabb.m_ly.greater(node.m_hy), transposedAabb.m_hy.less(node.m_ly));
                hkVector4fComparison z;
                z.setOr(transposedAabb.m_lz.greater(node.m_hz), transposedAabb.m_hz.less(node.m_lz));
                hkVector4fComparison isApart;
                isApart.setOr(x, y);
                isApart.setOr(isApart, z);
                hkVector4fComparison overlaps;
                overlaps.setNot(isApart);
                if (overlaps.anyIsSet()) {
                    data = hkcdSimdTreeUtils::updateNmpAndPush(overlaps.getMask(), top, &node, &transposedAabb, &transposedNmp);
                } else {
                    hkcdSimdTreeUtils::updateNmp<15>(&node, &transposedAabb, &transposedNmp);
                    break;
                }
            } else {
                query.processSimdTreeLeaf(data >> 1);
                break;
            }
        }
    } while (top != stack);
    transposedNmp.gatherInner(&nmp);
    HK_SIMD_TREE_CHECK_STACK(1253, stack);
}

template <class QUERY>
inline void hkcdSimdTree::closestFromAabb(const hkAabb &aabb, const hkSimdFloat32 &maxDistanceSquared, QUERY &query, unsigned int root) const {
    const hkVector4f zero = hkVector4f::getConstant<HK_QUADREAL_0>();
    const TransposedAabb transposedAabb(aabb);
    hkVector4f maxDistances;
    maxDistances.setAll(maxDistanceSquared);
    HK_SIMD_TREE_STACK(stack);
    unsigned int *top = stack;
    *top++ = root << 1;
    do {
        unsigned int data = *--top;
        while (true) {
            if (!(data & 1)) {
                const Node &node = m_nodes[data >> 1];
                hkVector4f belowX;
                belowX.setSub(transposedAabb.m_lx, node.m_hx);
                hkVector4f belowY;
                belowY.setSub(transposedAabb.m_ly, node.m_hy);
                hkVector4f belowZ;
                belowZ.setSub(transposedAabb.m_lz, node.m_hz);
                hkVector4f aboveX;
                aboveX.setSub(transposedAabb.m_hx, node.m_lx);
                hkVector4f aboveY;
                aboveY.setSub(transposedAabb.m_hy, node.m_ly);
                hkVector4f aboveZ;
                aboveZ.setSub(transposedAabb.m_hz, node.m_lz);
                hkVector4f x;
                x.setMax(zero, belowX);
                x.setMin(x, aboveX);
                x.mul(x);
                hkVector4f y;
                y.setMax(zero, belowY);
                y.setMin(y, aboveY);
                y.mul(y);
                hkVector4f z;
                z.setMax(zero, belowZ);
                z.setMin(z, aboveZ);
                z.mul(z);
                hkVector4f distances;
                distances.setAdd(x, y);
                distances.add(z);
                hkVector4fComparison isNear;
                isNear.setAnd(distances.lessEqual(maxDistances), node.m_lx.lessEqual(node.m_hx));
                if (!isNear.anyIsSet()) {
                    break;
                }
                data = hkcdSimdTreeUtils::sortPush(distances, isNear.getMask(), top, &node);
            } else {
                hkSimdFloat32 distanceSquared = maxDistances.getComponent<0>();
                query.processSimdTreeLeaf(data >> 1, aabb, distanceSquared);
                maxDistances.setAll(distanceSquared);
                break;
            }
        }
    } while (top != stack);
    HK_SIMD_TREE_CHECK_STACK(1449, stack);
}

#undef HK_SIMD_TREE_STACK
#undef HK_SIMD_TREE_CHECK_STACK
#undef HK_SIMD_TREE_FILE
