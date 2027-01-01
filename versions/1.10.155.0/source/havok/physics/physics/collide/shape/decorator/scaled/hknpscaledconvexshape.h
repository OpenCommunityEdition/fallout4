#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/shape/decorator/hknpdecoratorshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapesignals.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hkcdVertex;
class hknpCollisionQueryCollector;
class hknpConvexShape;
class hknpScaledConvexShapeBase;
struct hkContainerHeapAllocator;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;
struct hknpAabbQuery;
struct hknpCollisionQueryContext;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
template <class T, class U> class hkArray;
namespace hkcdGsk { struct Cache; }

class hknpScaledConvexShapeBase : public hknpDecoratorShape {
public:
    static hknpScaledConvexShapeBase *createInPlace(const hknpConvexShape *, const hkVector4f &, hknpShape::ScaleMode, unsigned char *, int);
    HK_DECLARE_CLASS_ALLOCATOR(hknpScaledConvexShapeBase);
    static const hkClass &staticClass();
    hknpScaledConvexShapeBase(hkFinishLoadedObjectFlag);
    hknpScaledConvexShapeBase(const hknpConvexShape *, const hkVector4f &, hknpShape::ScaleMode);
    void setScale(const hkVector4f &, hknpShape::ScaleMode);
    const hkVector4f &getScale() const;
    const hkVector4f &getTranslation() const;
    void scaleVertex(const hkVector4f &vertex, hkVector4f &scaledVertexOut) const;
    unsigned int isScaleUniform() const;
    virtual hknpShapeType::Enum getType() const { return hknpShapeType::SCALED_CONVEX; }
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex *getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(const unsigned char *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces() const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *) const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getSupportingFace(const hkVector4f &, const hkVector4f &, const hkcdGsk::Cache *, bool, unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual hknpShapeKeyMask *createShapeKeyMask() const { return 0; }
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual void castRayImpl(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned int, hkContainerHeapAllocator> *, hkAabb *) const;
    virtual void buildMassProperties(const hknpShape::MassConfig &, hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
protected:
    void init(const hknpConvexShape *, const hkVector4f &, hknpShape::ScaleMode);
public:
    static const hkInternalClassMember Members[];
protected:
    hkVector4f m_scale;
    hkVector4f m_translation;
};

class hknpScaledConvexShape : public hknpScaledConvexShapeBase {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpScaledConvexShape);
    static const hkClass &staticClass();
    hknpScaledConvexShape(hkFinishLoadedObjectFlag);
    hknpScaledConvexShape(const hknpConvexShape *, const hkVector4f &, hknpShape::ScaleMode);
    virtual hknpShapeSignals *getMutationSignals();
    virtual ~hknpScaledConvexShape();
    static const hkInternalClassMember Members[];
protected:
    hknpShapeSignals m_mutationSignals;
};

#include "havok/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.inl"
