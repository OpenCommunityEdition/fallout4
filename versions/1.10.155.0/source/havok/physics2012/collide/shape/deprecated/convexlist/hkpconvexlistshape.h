#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSphere;
class hkTransformf;
class hkcdVertex;
class hkpCdBody;
class hkpRayHitCollector;
class hkpShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpShapeBufferStorage;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpConvexListShape : public hkpConvexShape, public hkpShapeContainer {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpConvexListShape);
    static const hkClass &staticClass();
    hkpConvexListShape(hkFinishLoadedObjectFlag);
    hkpConvexListShape(const hkpConvexShape *const *, int);
    virtual ~hkpConvexListShape();
    void setUseCachedAabb(bool);
    bool getUseCachedAabb();
    const hkpShape *getChildShapeInl(int) const;
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex &) const;
    virtual void convertVertexIdsToVertices(const unsigned short *, int, hkcdVertex *) const;
    virtual void getFirstVertex(hkVector4f &) const;
    virtual int getNumCollisionSpheres() const;
    virtual const hkSphere *getCollisionSpheres(hkSphere *) const;
    virtual int getNumChildShapes() const;
    virtual unsigned int getFirstKey() const;
    virtual unsigned int getNextKey(unsigned int) const;
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual const hkpShapeContainer *getContainer() const;
protected:
    void setShapesAndRadius(const hkpConvexShape *const *, int);
public:
    static const hkInternalClassMember Members[];
    float m_minDistanceToUseConvexHullForGetClosestPoints;
protected:
    hkVector4f m_aabbHalfExtents;
    hkVector4f m_aabbCenter;
    hkBool m_useCachedAabb;
public:
    hkArray<const hkpConvexShape *, hkContainerHeapAllocator> m_childShapes;
};
