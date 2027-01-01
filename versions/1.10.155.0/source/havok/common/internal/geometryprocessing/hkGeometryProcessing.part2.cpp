#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x141803a40
// hkGeometryProcessing::SurfaceSampler::addElement   hkgeometryprocessing.cpp:208
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141803a50 {
// src: rebuilt from the listing and PDB layouts (hkGeometryProcessing.cpp is not in the SDK)
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkGeometryProcessing;
struct hkGeometryProcessing
{
    struct SurfaceSampler;
    struct SurfaceSampler
    {
        struct Element;
        struct Element
        {
            float m_value;   // 0x0
            int m_index;   // 0x4
        };
        void addElement(hkVector4f const & a, hkVector4f const & b, hkVector4f const & c, int index);   // the target
        hkArray<hkGeometryProcessing::SurfaceSampler::Element,hkContainerHeapAllocator> m_elements;   // 0x0
        float m_domain;   // 0x10
    };
};

void hkGeometryProcessing::SurfaceSampler::addElement(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, int index)
{
    Element& e = m_elements.expandOne();
    e.m_index = index;
    e.m_value = m_domain;
    hkVector4f ab = b; hkVector4f ac = c;
    ac.sub(a); ab.sub(a);
    hkVector4f n; n.setCross(ab, ac);    m_domain += n.length<3>().getReal();
}
}   // namespace f4m_141803a50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141803c00
// hkGeometryProcessing::SurfaceSampler::getSample   hkgeometryprocessing.cpp:247
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141803c10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkGeometryProcessing {
struct Prng {
    unsigned m_x, m_y, m_z, m_w, m_c;

    __forceinline float nextFloat() {
        m_y ^= m_y << 5;
        m_y ^= m_y >> 7;
        m_y ^= m_y << 22;
        int sum = static_cast<int>(m_z + m_w + m_c);
        m_z = m_w;
        m_c = sum < 0;
        m_w = sum & 0x7fffffff;
        m_x += 0x542023ab;
        return static_cast<float>(m_x + m_y + m_w) * 2.3283064365386963e-10f;
    }
};

struct SurfaceSampler {
    struct Element {
        float m_value;
        int m_index;
    };
    hkArray<Element> m_elements;
    float m_domain;
    int getSample(Prng& prng, hkVector4f& baryCenter) const;
};

// The search receives the sampler as its first argument and the scaled value as its second.
// @f4-second-body 0x141803b90
int hkGeometryProcessing_SurfaceSampler_searchElement(const SurfaceSampler* sampler, float value) {
    int lo = 0;
    int hi = sampler->m_elements.getSize() - 1;
    int found = -1;
    if (hi >= 0) {
        do {
            int mid = (lo + hi) >> 1;
            if (lo < hi && sampler->m_elements[mid].m_value > value)
                hi = mid;
            else if (lo < hi && sampler->m_elements[mid].m_value < value)
                lo = mid + 1;
            else
                found = mid;
        } while (found < 0);
        while (value < sampler->m_elements[found].m_value && found)
            --found;
    }
    return found;
}

// src: PC_PDB_2019 0x141803c10
int SurfaceSampler::getSample(Prng& prng, hkVector4f& baryCenter) const {
    const Element& element = m_elements[hkGeometryProcessing_SurfaceSampler_searchElement(this, prng.nextFloat() * m_domain)];
    hkSimdFloat32 r = hkSimdFloat32::fromFloat(prng.nextFloat()).sqrt<HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 s = hkSimdFloat32::fromFloat(prng.nextFloat());
    hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    baryCenter.set(one - r, (one - s) * r, r * s, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    return element.m_index;
}
}
}   // namespace f4m_141803c10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418040f0
// hkGeometryProcessing::squaredDistanceFromPointToTriangle   hkgeometryprocessing.cpp:360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141804100 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_f

class hkGeometryProcessing {
public:
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f &p,
        const hkVector4f &p0, const hkVector4f &p1, const hkVector4f &p2,
        hkVector4f &normalOut, hkVector4f *baryOut);
};

// src: PC_PDB_2019 0x141804100
hkSimdFloat32 hkGeometryProcessing::squaredDistanceFromPointToTriangle(
    const hkVector4f &p, const hkVector4f &p0, const hkVector4f &p1, const hkVector4f &p2,
    hkVector4f &normalOut, hkVector4f *baryOut) {
    const hkVector4f &one = hkVector4f::getConstant<HK_QUADREAL_1>();
    hkSimdFloat32 distance;
    hkVector4f point;
    point.setXYZ_W(p, one);
    hkVector4f edge01, edge02, plane;
    edge01.setSub(p1, p0);
    edge02.setSub(p2, p0);
    hkVector4f face;
    face.setCross(edge01, edge02);
    plane.setMul(face, face.lengthInverse<3>());
    hkVector4f facePoint = p0;
    facePoint.mul(plane);
    plane.setW(-facePoint.horizontalAdd<3>());
    distance = plane.dot<4>(point);
    hkVector4f projected, orientedNormal;
    projected.setSubMul(point, plane, distance);
    orientedNormal.setFlipSign(plane, distance);
    hkVector4f areaTolerance;
    areaTolerance.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
    hkVector4f offset0, offset1, offset2;
    offset0.setSub(p0, projected);
    offset1.setSub(p1, projected);
    offset2.setSub(p2, projected);
    hkVector4f cross0, cross1, cross2, areas;
    hkVector4UtilImpl<float>::cross_3vs1(offset0, offset1, offset2, plane, cross0, cross1, cross2);
    hkVector4UtilImpl<float>::dot3_3vs3(cross2, offset1, cross0, offset2, cross1, offset0, areas);
    if (baryOut) {
        baryOut->setMul(areas, areas.horizontalAdd<3>().reciprocal());
    }
    const hkVector4f &epsilon = hkVector4f::getConstant<HK_QUADREAL_EPS>();
    if (areas.greater(areaTolerance).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        normalOut = orientedNormal;
        return distance * distance;
    }
    hkVector4f edge12, edge20;
    edge01.setSub(p1, p0);
    edge12.setSub(p2, p1);
    edge20.setSub(p0, p2);
    hkVector4f from0, from1, from2;
    from0.setSub(point, p0);
    from1.setSub(point, p1);
    from2.setSub(point, p2);
    hkVector4f projections, lengths, fractions;
    hkVector4UtilImpl<float>::dot3_3vs3(from0, edge01, from1, edge12, from2, edge20, projections);
    hkVector4UtilImpl<float>::dot3_3vs3(edge01, edge01, edge12, edge12, edge20, edge20, lengths);
    lengths.setMax(lengths, epsilon);
    hkVector4f invLengths;
    invLengths.setReciprocal(lengths);
    fractions.setMul(invLengths, projections);
    fractions.setClampedZeroOne(fractions);
    hkVector4f squared;
    hkVector4f residual[3] = {from0, from1, from2};
    residual[0].subMul(edge01, fractions.getComponent<0>());
    residual[1].subMul(edge12, fractions.getComponent<1>());
    residual[2].subMul(edge20, fractions.getComponent<2>());

    hkVector4UtilImpl<float>::dot3_3vs3(residual[0], residual[0], residual[1], residual[1], residual[2], residual[2], squared);
    hkSimdFloat32 closest = squared.horizontalMin<3>();
    int edge = squared.findComponent<3>(closest);
    hkVector4f direction = residual[edge];
    if (baryOut) {
        hkVector4f complement, zero;
        complement.setSub(one, fractions);
        zero.setZero();
        hkMatrix3f weights;
        weights.setRows(complement, fractions, zero);
        hkVector4f edge1Weights, edge2Weights;
        edge1Weights.setPermutation<hkVectorPermutation::ZXYZ>(weights.getColumn<1>());
        edge2Weights.setPermutation<hkVectorPermutation::YZXZ>(weights.getColumn<2>());
        const hkVector4f result[3] = {weights.getColumn<0>(), edge1Weights, edge2Weights};
        *baryOut = result[edge];
    }
    normalOut = direction;
    return closest;
}
}   // namespace f4m_141804100
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141804580
// hkGeometryProcessing::nearestDistanceBetweenLines   hkgeometryprocessing.cpp:368
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141804590 {
// rebuilt from the listing and PDB layouts (hkGeometryProcessing::nearestDistanceBetweenLines)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// src: PC_PDB_2019 0x141804590
hkSimdFloat32 hkGeometryProcessing_nearestDistanceBetweenLines(hkVector4f const & a0, hkVector4f const & a1, hkVector4f const & b0, hkVector4f const & b1, hkSimdFloat32 & u, hkSimdFloat32 & v)
{
	hkVector4f d2; d2.setSub(b1, b0);
	hkVector4f d1; d1.setSub(a1, a0);
	hkVector4f r = b0; r.sub(a0);
	const hkSimdFloat32 b = d2.dot<3>(d1);
	const hkSimdFloat32 d = r.dot<3>(d1);
	const hkSimdFloat32 e = r.dot<3>(d2);
	const hkSimdFloat32 a = d1.dot<3>(d1);
	const hkSimdFloat32 c = d2.dot<3>(d2);
	hkSimdFloat32 det = c * a + (-(b * b));
	hkSimdFloat32 absDet; absDet.setAbs(det);
	hkSimdFloat32 res;
	const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
	if (absDet.isGreater(eps))
	{
		hkSimdFloat32 num = d * (-b) + e * a;
		hkSimdFloat32 vv; vv.setDiv(-num, det);
		vv.setClampedZeroOne(vv);
		v = vv;
		hkVector4f pB; pB.setAddMul(b0, d2, vv);
		hkVector4f t; t.setSub(a0, pB);
		hkSimdFloat32 q; q.setDiv(t.dot<3>(d1), d1.dot<3>(d1));
		hkSimdFloat32 uu; uu.setZero(); uu.setMax(uu, uu); uu = -q;
		uu.setClampedZeroOne(uu);
		u = uu;
		hkVector4f pA; pA.setAddMul(a0, d1, uu);
		hkVector4f dd; dd.setSub(pA, pB);
		res = dd.lengthSquared<3>().sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	}
	else
	{
		u.setZero();
		v.setZero();
		res = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	}
	return res;
}
}   // namespace f4m_141804590
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180b910
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>,hkcdTreeQueries<hkcdTreeQuerie   hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14180b920 {
// src: PC_PDB_2019 0x14180b920 (names/layouts); control flow written from the game's listing
#define HK_DISABLE_MATH_CONSTRUCTORS

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
template<class T0> class hkLocalArray : public hkArray<T0,hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic
    {
        hkLocalArray<T1> m_stack;
    };
};
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw
    {
        hkAabb m_aabb;
        T0 m_parent;
        T0 m_children[2];
    };
    struct CodecRawUlong : public CodecRaw<unsigned __int64> {};
    struct DynamicStoragePtr
    {
        hkArray<CodecRawUlong,hkContainerHeapAllocator> m_nodes;
        unsigned __int64 m_firstFree;
    };
    template<class T0> struct Tree : public T0
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const hkcdDynamicTree::CodecRawUlong* m_node;
            unsigned __int64 m_index;
        };
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;
    };
}
namespace hkGeometryProcessingInternals
{
    struct NearestFeaturePolicy
    {
        const hkcdDynamicTree::CodecRawUlong* m_leaf;
        template<class NodeContext> inline void processLeaf(const hkVector4f& point, const NodeContext& leaf, hkSimdFloat32& distanceSquared)
        {
            hkVector4f center;
            leaf.m_aabb.getCenter(center);
            hkVector4f d;
            d.setSub(point, center);
            const hkSimdFloat32 distance = d.lengthSquared<3>();
            if (distance < distanceSquared)
            {
                distanceSquared = distance;
                m_leaf = leaf.m_node;
            }
        }
    };
}

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries
{
    template<class T0> struct BaseWrapper
    {
        T0& m_query;
    };
    template<class T0> struct ClosestFromPointWrapper : public BaseWrapper<T0>
    {
        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;

        hkSimdFloat32 distanceSquared(const hkAabb& box) const
        {
            hkVector4f closest;
            closest.setMax(box.m_min, m_point);
            closest.setMin(box.m_max, closest);
            hkVector4f d;
            d.setSub(m_point, closest);
            return d.lengthSquared<3>();
        }
        template<class NodeContext> inline void processLeaf(const NodeContext& leaf)
        {
            this->m_query.processLeaf(m_point, leaf, m_distanceSquared);
        }
    };

    template<class Tree, class Stack, class Query> static void unary(Tree const & tree, Stack & stackInstance, Query & query)
    {
        typedef typename Tree::NodeContext NodeContext;
        if (tree.m_root)
        {
            const int base = stackInstance.m_stack.getSize();
            NodeContext current;
            current.m_index = tree.m_root;
            current.m_node = tree.m_nodes.begin() + current.m_index;
            current.m_aabb = current.m_node->m_aabb;
            if (query.distanceSquared(current.m_aabb) <= query.m_distanceSquared)
            {
                for (;;)
                {
                    if ((unsigned int)current.m_node->m_children[0] != 0)
                    {
                        NodeContext children[2];
                        children[0].m_index = current.m_node->m_children[0];
                        children[1].m_index = current.m_node->m_children[1];
                        children[0].m_node = tree.m_nodes.begin() + children[0].m_index;
                        children[1].m_node = tree.m_nodes.begin() + children[1].m_index;
                        children[0].m_aabb = children[0].m_node->m_aabb;
                        children[1].m_aabb = children[1].m_node->m_aabb;
                        const hkSimdFloat32 d0 = query.distanceSquared(children[0].m_aabb);
                        int h0 = (d0 <= query.m_distanceSquared) ? 1 : 0;
                        const hkSimdFloat32 d1 = query.distanceSquared(children[1].m_aabb);
                        int hit = 0;
                        if (d1 <= query.m_distanceSquared) hit = 2;
                        hit |= h0;
                        if (hit == 3)
                        {
                            query.m_selectResult = d1 < d0 ? 1 : 0;
                        }
                        switch (hit)
                        {
                        case 0:
                            if (stackInstance.m_stack.getSize() <= base)
                            {
                                return;
                            }
                            {
                                const unsigned __int64& top = stackInstance.m_stack.back();
                                stackInstance.m_stack.popBack();
                                current.m_index = top;
                                current.m_node = tree.m_nodes.begin() + current.m_index;
                                current.m_aabb = current.m_node->m_aabb;
                            }
                            continue;
                        case 1:
                            current = children[0];
                            continue;
                        case 2:
                            current = children[1];
                            continue;
                        case 3:
                            {
                                const hkLong first = query.m_selectResult;
                                stackInstance.m_stack.expandOne() = children[1 - (int)first].m_index;
                                current = children[first];
                            }
                            continue;
                        }
                    }
                    else
                    {
                        query.processLeaf(current);
                    }
                    if (stackInstance.m_stack.getSize() <= base)
                    {
                        break;
                    }
                    const unsigned __int64& top = stackInstance.m_stack.back();
                    stackInstance.m_stack.popBack();
                    current.m_index = top;
                    current.m_node = tree.m_nodes.begin() + current.m_index;
                    current.m_aabb = current.m_node->m_aabb;
                }
            }
        }
    }
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> >(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&, hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>&, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>&);
}   // namespace f4m_14180b920
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180dfc0
// hkcdTriangleUtil::calcUnitPlaneEquation   hkcdtriangleutil.inl:48
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14180dfd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdTriangleUtil
{
// src: PC_PDB_2019 0x14180dfd0
void calcUnitPlaneEquation(hkVector4f const& vA, hkVector4f const& vB, hkVector4f const& vC, hkVector4f& planeOut)
{
    hkVector4f ba;
    ba.setSub(vB, vA);
    hkVector4f ca;
    ca.setSub(vC, vA);
    hkVector4f cross;
    cross.setCross(ba, ca);
    hkSimdFloat32 lenSq = cross.lengthSquared<3>();
    hkVector4f normal;
    normal.setMul(lenSq.sqrtInverse(), cross);
    hkSimdFloat32 negD = -normal.dot<3>(vA);
    planeOut.setXYZ_W(normal, negD);
}
}
}   // namespace f4m_14180dfd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180fab0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::internalRemove   hkcddynamictree.h:307
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14180fac0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: rebuilt from the listing and PDB layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUlong;
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr;
}
namespace hkcdDynamicTree {
    template<> struct CodecRaw<unsigned __int64>
    {
        hkAabb m_aabb;   // 0x0
        unsigned __int64 m_parent;   // 0x20
        unsigned __int64 m_children[2];   // 0x28
    };
}
namespace hkcdDynamicTree {
    struct CodecRawUlong : public hkcdDynamicTree::CodecRaw<unsigned __int64>
    {
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned __int64 m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStoragePtr> : public hkcdDynamicTree::DynamicStoragePtr
    {
    protected:
        unsigned __int64 internalRemove(unsigned __int64 leafIndex);   // the target
    public:
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned __int64 m_root;   // 0x20
    };
}


namespace hkcdDynamicTree {
typedef Tree<DynamicStoragePtr> PtrTree;
typedef CodecRawUlong Node;

static inline Node* getNode(PtrTree* t, unsigned __int64 i) { return t->m_nodes.begin() + i; }
static inline unsigned __int64 getIndex(PtrTree* t, const Node* n) { return n - t->m_nodes.begin(); }
static inline void releaseNode(PtrTree* t, unsigned __int64 i) {
    *reinterpret_cast<unsigned __int64*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned __int64 parent, unsigned __int64 child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned __int64 parent, unsigned __int64 oldChild, unsigned __int64 newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateContain(PtrTree* t, unsigned __int64 index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    return u.contains(aabb);
}

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl internalRemove)
unsigned __int64 Tree<DynamicStoragePtr>::internalRemove(unsigned __int64 leafIndex) {
    PtrTree* t = this;
    hkAabb aabb;
    aabb = getNode(t, leafIndex)->m_aabb;
    Node* leaf = getNode(t, leafIndex);
    if (leafIndex != m_root) {
        Node* parent = getNode(t, leaf->m_parent);
        Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, leaf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(t, parent->m_parent, leaf->m_parent, getIndex(t, sibling));
            releaseNode(t, leaf->m_parent);
            parent = getNode(t, sibling->m_parent);
            do {
                unsigned __int64 newParent = parent->m_parent;
                unsigned __int64 index = getIndex(t, parent);
                if (updateContain(t, index, aabb))
                    return index;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, m_root);
            m_root = getIndex(t, sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    return m_root;
}
}
}   // namespace f4m_14180fac0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180fc50
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::internalRemove   hkcddynamictree.inl:1118
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14180fc60 {
// src: rebuilt from the listing and PDB layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUlong;
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr;
}
namespace hkcdDynamicTree {
    template<> struct CodecRaw<unsigned __int64>
    {
        hkAabb m_aabb;   // 0x0
        unsigned __int64 m_parent;   // 0x20
        unsigned __int64 m_children[2];   // 0x28
    };
}
namespace hkcdDynamicTree {
    struct CodecRawUlong : public hkcdDynamicTree::CodecRaw<unsigned __int64>
    {
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned __int64 m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStoragePtr> : public hkcdDynamicTree::DynamicStoragePtr
    {
    protected:
        unsigned __int64 internalRemove(unsigned __int64 leafIndex, hkAabb const & aabb);   // the target
    public:
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned __int64 m_root;   // 0x20
    };
}


namespace hkcdDynamicTree {
typedef Tree<DynamicStoragePtr> PtrTree;
typedef CodecRawUlong Node;

static inline Node* getNode(PtrTree* t, unsigned __int64 i) { return t->m_nodes.begin() + i; }
static inline unsigned __int64 getIndex(PtrTree* t, const Node* n) { return n - t->m_nodes.begin(); }
static inline void releaseNode(PtrTree* t, unsigned __int64 i) {
    *reinterpret_cast<unsigned __int64*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned __int64 parent, unsigned __int64 child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned __int64 parent, unsigned __int64 oldChild, unsigned __int64 newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateContain(PtrTree* t, unsigned __int64 index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    return u.contains(aabb);
}

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl internalRemove)
unsigned __int64 Tree<DynamicStoragePtr>::internalRemove(unsigned __int64 leafIndex, const hkAabb& aabb) {
    PtrTree* t = this;
    if (leafIndex != m_root) {
        Node* leaf = getNode(t, leafIndex);
        Node* parent = getNode(t, leaf->m_parent);
        Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, leaf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(t, parent->m_parent, leaf->m_parent, getIndex(t, sibling));
            releaseNode(t, leaf->m_parent);
            parent = getNode(t, sibling->m_parent);
            do {
                unsigned __int64 newParent = parent->m_parent;
                unsigned __int64 index = getIndex(t, parent);
                if (updateContain(t, index, aabb))
                    return index;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, m_root);
            m_root = getIndex(t, sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    return m_root;
}
}
}   // namespace f4m_14180fc60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

