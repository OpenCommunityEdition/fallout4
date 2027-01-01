#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <limits.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e254c0
// hknpExternMeshShape::hknpExternMeshShape   hknpexternmeshshape.cpp:79
namespace f4m_141e254d0 {
// src: PC_PDB_2019 0x141e254d0

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpShape();

    // +0x00 vtable, +0x08 padding, +0x10 the shape's flag word
    void* m_pad0;
    uint16_t m_flags;
    uint16_t m_pad1;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag)
        : hknpShape(flag)
    {
        if (flag.m_finishing)
            m_flags |= 4;
    }
    virtual ~hknpCompositeShape();
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    hknpExternMeshShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpExternMeshShape();
};

hknpExternMeshShape::hknpExternMeshShape(hkFinishLoadedObjectFlag flag)
    : hknpCompositeShape(flag)
{
}
}   // namespace f4m_141e254d0

// @f4 0x141e255f0
// hknpExternMeshShape::isEmpty   hknpexternmeshshape.cpp:128
namespace f4m_141e25600 {
class hkAabb {
public:
    __m128 m_min;
    __m128 m_max;
};

class hknpExternMeshShape {
protected:
    void getAabb(hkAabb* __restrict aabb) const;

public:
    bool isEmpty() const;
};

// src: PC_PDB_2019 0x141e25600
bool hknpExternMeshShape::isEmpty() const
{
    hkAabb aabb;
    getAabb(&aabb);
    __m128 cmp = _mm_cmplt_ps(aabb.m_max, aabb.m_min);
    return (_mm_movemask_ps(cmp) & 7) != 0;
}
}   // namespace f4m_141e25600

// @f4 0x141e25620
// hknpExternMeshShape::calcAabb   hknpexternmeshshape.cpp:121
namespace f4m_141e25630 {
extern void hknpExternMeshShape_getAabb(uint64_t, uint64_t);
extern void hkAabbUtil_calcAabb(uint64_t, uint64_t, uint64_t);

void hknpExternMeshShape_calcAabb(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint8_t buffer28 [32];

  hknpExternMeshShape_getAabb((uint64_t)(argument1), (uint64_t)(buffer28));
  hkAabbUtil_calcAabb((uint64_t)(argument2), (uint64_t)(buffer28), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141e25630

// @f4 0x141e25820
// hknpExternMeshShape::buildSurfaceGeometry   hknpexternmeshshape.cpp:200
namespace f4m_141e25830 {
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual int getNumTriangles() const = 0;
    virtual void getTriangleVertices(int triangleIndex, hkVector4f* vertices) const = 0;
    virtual hkUint16 getTriangleShapeTag(int triangleIndex) const = 0;
    virtual bool isMutable() const;
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;

        void set(int a, int b, int c, int material)
        {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }
    };

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

class hknpShape : public hkReferencedObject
{
public:
    struct BuildSurfaceGeometryConfig;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig& config, hkGeometry* geometry) const;

protected:
    unsigned char m_shapeData[0x20];
};

class hknpCompositeShape : public hknpShape
{
protected:
    unsigned char m_compositeData[0x30];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig& config, hkGeometry* geometry) const;

private:
    const hknpExternMeshShapeGeometry* m_geometry;
};

// src: PC_PDB_2019 0x141e25830
hkResult hknpExternMeshShape::buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry* geometry) const
{
    const int triangleCount = m_geometry->getNumTriangles();
    int vertex = geometry->m_vertices.getSize();
    hkVector4f* vertices = geometry->m_vertices.expandBy(3 * triangleCount);
    hkGeometry::Triangle* triangles = geometry->m_triangles.expandBy(triangleCount);

    for (int i = 0; i < triangleCount; ++i) {
        m_geometry->getTriangleVertices(i, vertices);
        const int material = m_geometry->getTriangleShapeTag(i);
        triangles->set(vertex, vertex + 1, vertex + 2, material);
        vertices += 3;
        vertex += 3;
        ++triangles;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141e25830
