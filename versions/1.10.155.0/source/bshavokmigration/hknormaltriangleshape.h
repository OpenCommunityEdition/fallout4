#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhktriangleshape.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/shape/convex/triangle/hkptriangleshape.h"

class hkBool;
class hkClass;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

struct hkNormalTriangleShapeCinfo : public hkTriangleShapeCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkNormalTriangleShapeCinfo();
    __declspec(align(16)) bhkVector4 Normal;
};

class hkNormalTriangleShape : public hkpTriangleShape {
public:
    hkNormalTriangleShape(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    hkNormalTriangleShape(float afRadius);
    hkNormalTriangleShape(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    virtual hkBool castRay(const hkpShapeRayCastInput &arInput, hkpShapeRayCastOutput &arResults) const;
    void GetNormal() { CalcNormal(m_vertexA, m_vertexB, m_vertexC, Normal); }
    const hkVector4f &QNormal() const { return Normal; }
    void SetNormal(const hkVector4f &arNormal) { Normal = arNormal; }
    static void CalcNormal(const hkVector4f &aVertexA, const hkVector4f &aVertexB, const hkVector4f &aVertexC, hkVector4f &aNormal);
    virtual const hkClass *getClassType() const;
protected:
    hkVector4f Normal;
};
