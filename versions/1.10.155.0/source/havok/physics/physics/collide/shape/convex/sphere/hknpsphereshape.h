#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hknpSphereShape;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;

class hknpSphereShape : public hknpConvexShape {
public:
    static hknpSphereShape *createSphereShape(const hkVector4f &, float);
    static hknpSphereShape *createInPlace(const hkVector4f &center, float radius, unsigned char *buffer, int bufferSize);
    HK_DECLARE_CLASS_ALLOCATOR(hknpSphereShape);
    static const hkClass &staticClass();
protected:
    hknpSphereShape(const hkVector4f &center, float radius);
public:
    hknpSphereShape(hkFinishLoadedObjectFlag);
    virtual hknpShapeType::Enum getType() const { return hknpShapeType::SPHERE; }
    virtual float calcMinAngleBetweenFaces() const;
    virtual void buildMassProperties(const hknpShape::MassConfig &, hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
protected:
    void init(const hkVector4f &center);
public:
    static const hkInternalClassMember Members[];
};
