#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkcdVertex;
class hknpCapsuleShape;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;
struct hknpCdBody;

class hknpCapsuleShape : public hknpConvexPolytopeShape {
public:
    static hknpCapsuleShape * createCapsuleShape(const hkVector4f &, const hkVector4f &, float);
    static hknpCapsuleShape * createInPlace(const hkVector4f & posA, const hkVector4f & posB, float radius, unsigned char * buffer, int bufferSize);
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
protected:
    hknpCapsuleShape(const hkVector4f & posA, const hkVector4f & posB, float radius);
public:
    hknpCapsuleShape(hkFinishLoadedObjectFlag);
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex * getSupportVertices(hkcdVertex *, int) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const hknpShape::SdfQuery &, hknpShape::SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(const hknpCdBody &, float, int, hkBlockStream<hknpShape::SdfContactPoint>::Writer &) const;
    virtual void buildMassProperties(const hknpShape::MassConfig &, hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
protected:
    void init(const hkVector4f &, const hkVector4f &);
public:
    static const hkInternalClassMember Members[0];
    hkVector4f m_a;  // 0x50
    hkVector4f m_b;  // 0x60
};
