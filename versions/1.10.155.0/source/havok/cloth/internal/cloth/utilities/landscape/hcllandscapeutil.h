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
    static void computeContactPlanesBegin(const hclSimClothInstance *, const hkAabb &, hkVector4f *, hkLocalBuffer<hkAabb16> &, int &);
    static void computeContactPlanesAddTriangles(const hclSimClothInstance *, const hclCollisionTriangles::Triangle *, int, hkLocalBuffer<hkAabb16> &, int, hkVector4f *);
    static void computeContactPlanesAddConvex(const hclSimClothInstance *, const hclCollisionConvexes::Convex *, hkLocalBuffer<hkAabb16> &, int, hkVector4f *);
    static void computeContactPlanesEnd(const hclSimClothInstance *, hkVector4f *);
    static void releaseStuckParticles(const hclSimClothInstance *, const hclStandardLinkConstraintSetMx *, const hkSimdFloat32 &, hkVector4f *);
    static void releaseStuckParticles(const hclSimClothInstance *, const hclStandardLinkConstraintSet *, const hkSimdFloat32 &, hkVector4f *);
};
