#pragma once
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hknpTriangleShape;
struct hkDiagonalizedMassProperties;
struct hkInternalClassMember;

class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
    static hknpTriangleShape * createEmptyTriangleShape(float);
    static hknpTriangleShape * createTriangleShape(const hkVector4f & a, const hkVector4f & b, const hkVector4f & c, float radius);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    hknpTriangleShape(float);
public:
    hknpTriangleShape(hkFinishLoadedObjectFlag);
    void setVertices(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setVertices(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void _setVertices(const hkVector4f & a, const hkVector4f & b, const hkVector4f & c, const hkVector4f & d);
    void _setVertices(const hkVector4f & a, const hkVector4f & b, const hkVector4f & c);
    void convertToSingleTriangle();
    bool isQuad() const;
    int getNumVerticesOfQuad() const;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void buildMassProperties(const hknpShape::MassConfig &, hkDiagonalizedMassProperties &) const;
    static const hkInternalClassMember Members[0];
};

class hknpInplaceTriangleShape {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hknpInplaceTriangleShape(bool);
public:
    hknpInplaceTriangleShape(float);
    hknpTriangleShape * getTriangleShape() const;
protected:
    unsigned char m_buffer[240];  // 0x0
};
