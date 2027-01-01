#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSphere;
class hkTransformf;
class hkcdVertex;
class hkpCdBody;
class hkpConvexShape;
class hkpRayHitCollector;
struct hkInternalClassMember;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpConvexTransformShape : public hkpConvexTransformShapeBase {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpConvexTransformShape);
    static const hkClass &staticClass();
    hkpConvexTransformShape(hkFinishLoadedObjectFlag);
    hkpConvexTransformShape(const hkpConvexShape *, const hkQsTransformf &, hkpShapeContainer::ReferencePolicy);
    hkpConvexTransformShape(const hkpConvexShape *, const hkTransformf &, hkpShapeContainer::ReferencePolicy = hkpShapeContainer::REFERENCE_POLICY_INCREMENT);
    hkpConvexTransformShape();
    void setTransform(const hkTransformf &);
    void setTransform(const hkQsTransformf &);
    void getTransform(hkTransformf *transform) const { m_transform.copyToTransformNoScale(*transform); }
    const hkQsTransformf &getQsTransform() const { return m_transform; }
    const hkVector4f &getExtraScale() const;
    const hkpConvexShape *getChildShape() const { return static_cast<const hkpConvexShape *>(m_childShape.getChild()); }
    void transformVertex(const hkVector4f &, hkVector4f *) const;
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex &) const;
    virtual void convertVertexIdsToVertices(const unsigned short *, int, hkcdVertex *) const;
    virtual void getCentre(hkVector4f &) const;
    virtual int getNumCollisionSpheres() const;
    virtual const hkSphere *getCollisionSpheres(hkSphere *) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual const hkpShapeContainer *getContainer() const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    virtual void getFirstVertex(hkVector4f &) const;
    static const hkInternalClassMember Members[];
protected:
    hkQsTransformf m_transform;
    hkVector4f m_extraScale;
};
