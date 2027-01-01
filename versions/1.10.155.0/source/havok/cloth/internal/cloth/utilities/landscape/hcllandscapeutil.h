#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/cloth/cloth/collide/collisiontriangles/hclcollisionconvexes.h"
#include "havok/source/cloth/cloth/collide/collisiontriangles/hclcollisiontriangles.h"

class hclSimClothInstance;
class hclStandardLinkConstraintSet;
class hclStandardLinkConstraintSetMx;
class hkAabb;
class hkSimdFloat32;
class hkVector4f;
struct hkAabb16;
template <class T> class hkLocalBuffer;

class hclLandscapeUtil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclLandscapeUtil);
    static void computeContactPlanesBegin(const hclSimClothInstance * __restrict, const hkAabb &, hkVector4f * __restrict, hkLocalBuffer<hkAabb16> &, int &);
    static void computeContactPlanesAddTriangles(const hclSimClothInstance * __restrict, const hclCollisionTriangles::Triangle * __restrict, int, hkLocalBuffer<hkAabb16> &, int, hkVector4f * __restrict);
    static void computeContactPlanesAddConvex(const hclSimClothInstance * __restrict, const hclCollisionConvexes::Convex *, hkLocalBuffer<hkAabb16> &, int, hkVector4f * __restrict);
    static void computeContactPlanesEnd(const hclSimClothInstance * __restrict, hkVector4f * __restrict);
    static void releaseStuckParticles(const hclSimClothInstance * __restrict, const hclStandardLinkConstraintSetMx *, const hkSimdFloat32 &, hkVector4f * __restrict);
    static void releaseStuckParticles(const hclSimClothInstance * __restrict, const hclStandardLinkConstraintSet *, const hkSimdFloat32 &, hkVector4f * __restrict);
};
