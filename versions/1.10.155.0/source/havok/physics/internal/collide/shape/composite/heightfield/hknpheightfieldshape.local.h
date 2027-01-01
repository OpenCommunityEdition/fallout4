#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.h"

class hkAabb;
class hkSimdFloat32;
class hkTransformf;
class hkVector4fComparison;
class hknpCollisionQueryCollector;
class hknpHeightFieldShape;
struct hkcdRay;
namespace hknpHeightFieldShapeUtils { struct NoCacheT; }

namespace `anonymous-namespace' {

template <int T, int U>
struct QuadTreeWalker {
    QuadTreeWalker(const hknpHeightFieldShape *, const hkVector4f &, const hkVector4f &);
    hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement * getNextLeafAabb(const hkAabb &, hkAabb *);
    hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement * getNextLeafRay(const hkcdRay &, int, const hkSimdFloat32 &, const hkVector4fComparison &, const hkVector4fComparison &, const hkVector4fComparison &, const hkVector4fComparison &);
    hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement * getNextLeafExtendedRay(const hkcdRay &, const hkVector4f &, const hkSimdFloat32 &, const hkVector4f &, const hkTransformf &);
    hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement * getNextLeafClosestPoint(const hknpCollisionQueryCollector &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkTransformf &);
    bool calcClosestDistanceSquaredLowerEstimate(const hkVector4f &, const hkTransformf &, int, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, hkSimdFloat32 *);
    hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement & top();
    void calcNextMinMax(int, hkVector4f *, hkVector4f *);
    `anonymous-namespace'::ENodeEval evalTop();
    hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape * m_hfShape;
    hkVector4f m_cornerLeafHeights;
    unsigned short m_shapeTag;
    unsigned int m_triangleFlip;
    hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::NoCacheT> m_eval;
};

}  // namespace `anonymous-namespace'
