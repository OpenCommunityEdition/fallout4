#pragma once
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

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
    static hknpSphereShape * createSphereShape(const hkVector4f &, float);
    static hknpSphereShape * createInPlace(const hkVector4f & center, float radius, unsigned char * buffer, int bufferSize);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    hknpSphereShape(const hkVector4f & center, float radius);
public:
    hknpSphereShape(hkFinishLoadedObjectFlag);
    virtual hknpShapeType::Enum getType() const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void buildMassProperties(const hknpShape::MassConfig &, hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
protected:
    void init(const hkVector4f & center);
public:
    static const hkInternalClassMember Members[0];
};
