#pragma once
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

class hkpConvexTranslateShape : public hkpConvexTransformShapeBase {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpConvexTranslateShape);
    static const hkClass &staticClass();
    hkpConvexTranslateShape(hkFinishLoadedObjectFlag);
    hkpConvexTranslateShape(const hkpConvexShape *childShape, const hkVector4f &translation, hkpShapeContainer::ReferencePolicy ref = hkpShapeContainer::REFERENCE_POLICY_INCREMENT) :
        hkpConvexTransformShapeBase(hkcdShapeType::CONVEX_TRANSLATE, childShape->getRadius(), childShape, ref) {
        m_translation.setXYZ_0(translation);
        m_childShapeSizeForSpu = 0;
    }
    hkpConvexTranslateShape();
    const hkpConvexShape *getChildShape() const { return static_cast<const hkpConvexShape *>(m_childShape.getChild()); }
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex &) const;
    virtual void convertVertexIdsToVertices(const unsigned short *, int, hkcdVertex *) const;
    virtual void getCentre(hkVector4f &) const;
    virtual int getNumCollisionSpheres() const;
    virtual const hkSphere *getCollisionSpheres(hkSphere *) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    const hkVector4f &getTranslation() const { return m_translation; }
    hkVector4f &getTranslation() { return m_translation; }
    virtual void getFirstVertex(hkVector4f &) const;
    virtual float getMaximumProjection(const hkVector4f &) const;
    virtual const hkpShapeContainer *getContainer() const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    static const hkInternalClassMember Members[];
protected:
    hkVector4f m_translation;
};
