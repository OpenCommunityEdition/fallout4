#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <tmmintrin.h>
#include <nmmintrin.h>
#include "hkcdRay.h"
#include "hkAabb16.h"
#include <cstdint>
#include <new>

// @f4 0x141683be0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> > >::processNode<hkcdSta   hkcdtreequeriesinternals.inl:567
namespace f4m_141683bf0 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace f4m_141683bf0

// @f4 0x141683c50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >::processNode<hkcdStaticTree::DefaultTree   hkcdtreequeriesinternals.inl:567
namespace f4m_141683c60 {
// src: PC_PDB_2019 0x141683c60
// hkcdTreeQueries<Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<...>>
//     ::processNode<DefaultTreeStorage6, Tree<DynamicStorage6>::NodeContext>(const NodeContext& node)
// (Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Extern/hknpExternMeshShape.cpp): tests the node box against
// the query box and, on the axes where it misses, pulls the near-miss box in to the node.

// src: Havok (hkVector4fComparison)
class hkVector4fComparison
{
public:
    void setAnd(const hkVector4fComparison& a, const hkVector4fComparison& b) { m_mask = _mm_and_ps(a.m_mask, b.m_mask); }
    bool allAreSetXYZ() const { return (_mm_movemask_ps(m_mask) & 7) == 7; }

    __m128 m_mask;
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    hkVector4fComparison lessEqual(const hkVector4f& a) const
    {
        hkVector4fComparison cmp;
        cmp.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return cmp;
    }

    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }

    void setSelect(const hkVector4fComparison& comp, const hkVector4f& trueValue, const hkVector4f& falseValue)
    {
        m_quad = _mm_or_ps(_mm_and_ps(comp.m_mask, trueValue.m_quad), _mm_andnot_ps(comp.m_mask, falseValue.m_quad));
    }

    __m128 m_quad;
};

// src: Havok (hkAabb)
class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{
    class DynamicStorage6;
    class DefaultTreeStorage6;

    // src: PC_PDB_2019 (hkcdStaticTree::Tree<STORAGE>)
    template <class STORAGE>
    class Tree
    {
    public:
        // src: PC_PDB_2019 (Tree::NodeContext, the decoded node box of its Slot base)
        struct NodeContext
        {
            hkAabb m_aabb;   // 00
        };
    };
}

class hknpCollisionQueryCollector;

namespace hknpExternMeshShapeInternals
{
    // src: PC_PDB_2019 (hknpExternMeshShapeInternals::AabbOverlaps<COLLECTOR>)
    template <class COLLECTOR>
    struct AabbOverlaps;
}

namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

// src: PC_PDB_2019 (hkcdTreeQueries<STACK, STACK_SIZE, FLAGS>)
template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    // src: PC_PDB_2019 (hkcdTreeQueries::BaseWrapper<QUERY>)
    template <class QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;   // 00
    };

    // src: PC_PDB_2019 (hkcdTreeQueries::AabbOverlapsNearMissAabbWrapper<QUERY>)
    template <class QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <class TREE, class NODE>
        unsigned int processNode(const NODE& node)
        {
            hkVector4fComparison minCmp = m_aabb.m_min.lessEqual(node.m_aabb.m_max);
            hkVector4fComparison maxCmp = node.m_aabb.m_min.lessEqual(m_aabb.m_max);

            hkVector4f nearMin; nearMin.setMax(m_nearMissAabb.m_min, node.m_aabb.m_max);
            hkVector4f nearMax; nearMax.setMin(m_nearMissAabb.m_max, node.m_aabb.m_min);
            m_nearMissAabb.m_min.setSelect(minCmp, m_nearMissAabb.m_min, nearMin);
            m_nearMissAabb.m_max.setSelect(maxCmp, m_nearMissAabb.m_max, nearMax);

            hkVector4fComparison both;
            both.setAnd(maxCmp, minCmp);
            return both.allAreSetXYZ();
        }

        hkAabb m_aabb;            // 10
        hkAabb m_nearMissAabb;    // 30
    };
};

template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>
    ::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >
    ::processNode<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& node);
}   // namespace f4m_141683c60
