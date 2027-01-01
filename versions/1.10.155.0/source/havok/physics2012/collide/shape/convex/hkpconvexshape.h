#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/heightfield/hkpsphererepshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hkpCdBody;
class hkpRayHitCollector;
struct hkInternalClassMember;
struct hkpShapeRayCastInput;

class hkpConvexShape : public hkpSphereRepShape {
public:
    enum WeldResult {
        WELD_RESULT_REJECT_CONTACT_POINT,
        WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED,
        WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED,
    };
    typedef unsigned short VertexId;
    virtual void getFirstVertex(hkVector4f &) const = 0;
    virtual int getSize() const;
    HK_DECLARE_CLASS_ALLOCATOR(hkpConvexShape);
    static const hkClass &staticClass();
    hkpConvexShape(hkFinishLoadedObjectFlag);
protected:
    hkpConvexShape(hkcdShapeType::ShapeTypeEnum, float);
public:
    hkpConvexShape();
    virtual void getCentre(hkVector4f &) const;
    virtual int weldContactPoint(unsigned short *, unsigned char &, hkVector4f &, const hkTransformf *, const hkpConvexShape *, const hkTransformf *, hkVector4f &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual bool isConvex() const { return true; }
    virtual float getMaximumProjection(const hkVector4f &) const;
    const float &getRadius() const { return m_radius; }
    void setRadius(float radius) { m_radius = radius; }
    void setRadiusUnchecked(float);
    static const hkInternalClassMember Members[];
protected:
    float m_radius;
};

class hkpConvexTransformShapeBase : public hkpConvexShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpConvexTransformShapeBase);
    static const hkClass &staticClass();
protected:
    hkpConvexTransformShapeBase(hkcdShapeType::ShapeTypeEnum, float, const hkpConvexShape *, hkpShapeContainer::ReferencePolicy);
public:
    hkpConvexTransformShapeBase(hkFinishLoadedObjectFlag flag) : hkpConvexShape(flag), m_childShape(flag) {}
    hkpConvexTransformShapeBase();
protected:
    void getChildShapeFromPpu(int) const;
public:
    static const hkInternalClassMember Members[];
protected:
    hkpSingleShapeContainer m_childShape;
    int m_childShapeSizeForSpu;
};
