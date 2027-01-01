#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hknpTriangleShape;
struct hkDiagonalizedMassProperties;
struct hkInternalClassMember;

class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
    static hknpTriangleShape *createEmptyTriangleShape(float);
    static hknpTriangleShape *createTriangleShape(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c, float radius);
    HK_DECLARE_CLASS_ALLOCATOR(hknpTriangleShape);
    static const hkClass &staticClass();
protected:
    hknpTriangleShape(float);
public:
    hknpTriangleShape(hkFinishLoadedObjectFlag);
    void setVertices(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setVertices(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void _setVertices(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c, const hkVector4f &d);
    void _setVertices(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c);
    void convertToSingleTriangle();
    bool isQuad() const;
    int getNumVerticesOfQuad() const;
    virtual hknpShapeType::Enum getType() const { return hknpShapeType::TRIANGLE; }
    virtual int calcSize() const;
    virtual void buildMassProperties(const hknpShape::MassConfig &, hkDiagonalizedMassProperties &) const;
    static const hkInternalClassMember Members[];
};

class hknpInplaceTriangleShape {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpInplaceTriangleShape);
private:
    hknpInplaceTriangleShape(bool);
public:
    hknpInplaceTriangleShape(float);
    hknpTriangleShape *getTriangleShape() const;
protected:
    __declspec(align(16)) unsigned char m_buffer[240];
};

#include "havok/physics/physics/collide/shape/convex/triangle/hknptriangleshape.inl"
