#pragma once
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void computeContactPlanesBegin(const hclSimClothInstance *, const hkAabb &, hkVector4f *, hkLocalBuffer<hkAabb16> &, int &);
    static void computeContactPlanesAddTriangles(const hclSimClothInstance *, const hclCollisionTriangles::Triangle *, int, hkLocalBuffer<hkAabb16> &, int, hkVector4f *);
    static void computeContactPlanesAddConvex(const hclSimClothInstance *, const hclCollisionConvexes::Convex *, hkLocalBuffer<hkAabb16> &, int, hkVector4f *);
    static void computeContactPlanesEnd(const hclSimClothInstance *, hkVector4f *);
    static void releaseStuckParticles(const hclSimClothInstance *, const hclStandardLinkConstraintSetMx *, const hkSimdFloat32 &, hkVector4f *);
    static void releaseStuckParticles(const hclSimClothInstance *, const hclStandardLinkConstraintSet *, const hkSimdFloat32 &, hkVector4f *);
};
