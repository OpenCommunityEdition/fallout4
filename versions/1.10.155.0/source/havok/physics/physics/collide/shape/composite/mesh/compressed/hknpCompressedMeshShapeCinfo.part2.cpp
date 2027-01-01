#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141e13b90
// hknpCompressedMeshShapeCinfo::hknpCompressedMeshShapeCinfo   hknpcompressedmeshshapecinfo.cpp:26
namespace f4m_141e13ba0 {
// src: PC_PDB_2019 0x141e13ba0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

struct hkBool_14
{
    hkBool_14() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

struct hkBool_20
{
    hkBool_20() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_21
{
    hkBool_21() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x6];
};

class hknpCompressedMeshShapeCinfo
{
public:
    hknpCompressedMeshShapeCinfo();
    virtual ~hknpCompressedMeshShapeCinfo();

    float m_convexRadius;   // 08
    hkBool m_mergeCoplanarTriangles;   // 0C hkBool
    float m_mergeCoplanarTrianglesTolerance;   // 10
    hkBool_14 m_flagInteriorTriangles;   // 14 hkBool
    float m_triangleDegeneracyTolerance;   // 18
    float m_maxConvexShapeError;   // 1C
    hkBool_20 m_preserveVertexOrder;   // 20 hkBool
    hkBool_21 m_optimizeForSpeed;   // 21 hkBool
    void* m_triangleIndexToShapeKeyMap;   // 28 hkArray<unsigned int,hkContainerHeapAllocator>*
    void* m_triangleIndexToVertexOrderMap;   // 30 hkArray<unsigned char,hkContainerHeapAllocator>*
};

hknpCompressedMeshShapeCinfo::hknpCompressedMeshShapeCinfo()
    : m_convexRadius(0.0f), m_mergeCoplanarTriangles(), m_mergeCoplanarTrianglesTolerance(0.00999999978f), m_flagInteriorTriangles(), m_triangleDegeneracyTolerance(1.00000001e-07f), m_maxConvexShapeError(340282001837565597733306976381245063168.0f), m_preserveVertexOrder(), m_optimizeForSpeed(), m_triangleIndexToShapeKeyMap(0), m_triangleIndexToVertexOrderMap(0)
{
}
}   // namespace f4m_141e13ba0

// @f4 0x141e13c20
// hknpDefaultCompressedMeshShapeCinfo::getVertex   hknpcompressedmeshshapecinfo.cpp:41
namespace f4m_141e13c30 {
// Havok geometry and shape-cinfo types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141e13c30

class hkVector4f
{
public:
    __m128 m_quad; // 0x00
};

template <typename T>
class hkArray
{
public:
    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c

    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount; // 0x08
};

class hkGeometry : public hkReferencedObject
{
public:
    hkArray<hkVector4f> m_vertices; // 0x10
};

class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();

private:
    unsigned long long m_reserved[6]; // 0x08
};

class hknpDefaultCompressedMeshShapeCinfo : public hknpCompressedMeshShapeCinfo
{
public:
    virtual void getVertex(int vi, hkVector4f& vertexOut) const;

private:
    const hkGeometry* m_geometry; // 0x38
};

void hknpDefaultCompressedMeshShapeCinfo::getVertex(int vi, hkVector4f& vertexOut) const
{
    vertexOut.m_quad = m_geometry->m_vertices[vi].m_quad;
}
}   // namespace f4m_141e13c30

// @f4 0x141e13c40
// hknpDefaultCompressedMeshShapeCinfo::getIndices   hknpcompressedmeshshapecinfo.cpp:46
namespace f4m_141e13c50 {
void hknpDefaultCompressedMeshShapeCinfo_getIndices(int64_t argument1,int argument2,uint32_t *argument3)
{
  uint32_t *value1;

  value1 = (uint32_t *)
           ((int64_t)argument2 * 0x10 + *(int64_t *)(*(int64_t *)(argument1 + 0x38) + 0x20));
  *argument3 = *value1;
  argument3[1] = value1[1];
  argument3[2] = value1[2];
  return;
}
}   // namespace f4m_141e13c50

// @f4 0x141e13c70
// hknpDefaultCompressedMeshShapeCinfo::getTriangleShapeTag   hknpcompressedmeshshapecinfo.cpp:52
namespace f4m_141e13c80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TriangleShapeTagEntry
{
    uint8_t unknown000[0xc];
    uint16_t triangleShapeTag;
    uint8_t unknown00e[2];
};

struct hknpDefaultCompressedMeshShapeCinfo_Data
{
    uint8_t unknown000[0x20];
    TriangleShapeTagEntry* triangleShapeTags;
};

struct hknpDefaultCompressedMeshShapeCinfo
{
    uint8_t unknown000[0x38];
    hknpDefaultCompressedMeshShapeCinfo_Data* data;
};

unsigned short hknpDefaultCompressedMeshShapeCinfo_getTriangleShapeTag(const hknpDefaultCompressedMeshShapeCinfo* object, int index)
{
    return object->data->triangleShapeTags[index].triangleShapeTag;
}
}   // namespace f4m_141e13c80
