#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e05dd0
// hknpDefaultExternMeshShapeGeometry::getNumTriangles   hknpdefaultexternmeshshapegeometry.h:42
namespace f4m_141e05de0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


int hknpDefaultExternMeshShapeGeometry_getNumTriangles(Object* apArg1)
{
    return apArg1->m10->m28;
}
}   // namespace f4m_141e05de0

// @f4 0x141e05de0
// hknpDefaultExternMeshShapeGeometry::getTriangleShapeTag   hknpdefaultexternmeshshapegeometry.h:52
namespace f4m_141e05df0 {
struct hkGeometryTriangle { int m_a, m_b, m_c; uint16_t m_material; uint16_t pad; };
template <class T> struct hkArrayBase { T* m_data; int m_size; int m_capacityAndFlags; };
class hkGeometry {
public:
    uint64_t vtbl, refs;
    hkArrayBase<float[4]> m_vertices;              // 10
    hkArrayBase<hkGeometryTriangle> m_triangles;   // 20
};
template <class T> class hkRefPtr { public: T* operator->() const { return m_pntr; } T* m_pntr; };
class hknpExternMeshShapeGeometry {
public:
    virtual ~hknpExternMeshShapeGeometry();
    virtual uint16_t getTriangleShapeTag(int index) const;
    uint64_t refs;
};
class hknpDefaultExternMeshShapeGeometry : public hknpExternMeshShapeGeometry {
public:
    virtual uint16_t getTriangleShapeTag(int index) const;
    hkRefPtr<hkGeometry> m_geometry;   // 10
};

// src: PC_PDB_2019 0x141e05df0
uint16_t hknpDefaultExternMeshShapeGeometry::getTriangleShapeTag(int index) const {
    return m_geometry->m_triangles.m_data[index].m_material;
}
}   // namespace f4m_141e05df0

// @f4 0x141e05e00
// hknpDefaultExternMeshShapeGeometry::getTriangleVertices   hknpdefaultexternmeshshapegeometry.h:47
namespace f4m_141e05e10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

typedef __m128 hkVector4f;

struct Triangle
{
    int32_t vertex0;
    int32_t vertex1;
    int32_t vertex2;
    uint8_t unknown00c[0x4];
};

struct hkGeometry
{
    uint8_t unknown000[0x10];
    hkVector4f* vertices;
    uint8_t unknown018[0x8];
    Triangle* triangles;
};

struct hknpExternMeshShapeGeometry
{
    uint8_t unknown000[0x10];
};

struct hknpDefaultExternMeshShapeGeometry : hknpExternMeshShapeGeometry
{
    hkGeometry* geometry;
};

void hknpDefaultExternMeshShapeGeometry_getTriangleVertices(const hknpDefaultExternMeshShapeGeometry* object, int index, hkVector4f* verticesOut)
{
    const hkGeometry* geometry = object->geometry;
    verticesOut[0] = geometry->vertices[geometry->triangles[index].vertex0];
    verticesOut[1] = geometry->vertices[geometry->triangles[index].vertex1];
    verticesOut[2] = geometry->vertices[geometry->triangles[index].vertex2];
}
}   // namespace f4m_141e05e10
