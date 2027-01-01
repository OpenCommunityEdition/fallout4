#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x14182f110
// hkGeometry::hkGeometry   hkgeometry.cpp:26
namespace f4m_14182f120 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c68178[];

Object* hkGeometry_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142c68178;
    return apArg1;
}
}   // namespace f4m_14182f120

// @f4 0x14182f130
// hkGeometry::clear   hkgeometry.cpp:32
namespace f4m_14182f140 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0xc];
    int m28; // +0x28
};


int hkGeometry_clear(Object* apArg1)
{
    apArg1->m28 = 0;
    apArg1->m18 = 0;
    return 0;
}
}   // namespace f4m_14182f140

// @f4 0x14182f140
// hkGeometry::isValid   hkgeometry.cpp:39
namespace f4m_14182f150 {
class hkBool
{
public:
    hkBool(bool value) : m_bool(static_cast<char>(value)) {}

    char m_bool;
};

__declspec(align(16)) class hkVector4f
{
public:
    __m128 m_quad;

    // True when the first three components are ordinary numbers (no NaN).
    bool IsFinite3() const
    {
        int mask = _mm_movemask_ps(_mm_cmpord_ps(m_quad, m_quad)) & 7;
        return mask == 7;
    }
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    const T& operator[](int index) const { return m_data[index]; }
};

class hkReferencedObject
{
public:
    const void* const* vtable;
    uint32_t m_memSizeAndRefCount;
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;

    hkBool isValid() const;
};

// Checks that every vertex is a real number and every triangle index refers to an existing vertex.
// src: PC_PDB_2019 0x14182f150
hkBool hkGeometry::isValid() const
{
    uint32_t numVertices = static_cast<uint32_t>(m_vertices.getSize());
    for (uint32_t i = 0; i < numVertices; ++i)
    {
        if (!m_vertices[i].IsFinite3())
            return false;
    }

    for (int t = 0; t < m_triangles.getSize(); ++t)
    {
        const Triangle& triangle = m_triangles[t];
        if (static_cast<uint32_t>(triangle.m_a) >= numVertices || static_cast<uint32_t>(triangle.m_b) >= numVertices ||
            static_cast<uint32_t>(triangle.m_c) >= numVertices)
            return false;
    }
    return true;
}
}   // namespace f4m_14182f150

// @f4 0x14182f1e0
// hkGeometry::appendGeometry   hkgeometry.cpp:65
namespace f4m_14182f1f0 {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;

    hkResult appendGeometry(const hkGeometry& geometry, const hkMatrix4f* transform);
};

hkResult hkGeometry::appendGeometry(const hkGeometry& geometry, const hkMatrix4f* transform) {
    int numVerts = m_vertices.getSize();
    int numTris = m_triangles.getSize();
    hkResult r1 = m_vertices.reserve(numVerts + geometry.m_vertices.getSize());
    if (r1 != HK_SUCCESS) {
        return HK_FAILURE;
    }
    hkResult r2 = m_triangles.reserve(numTris + geometry.m_triangles.getSize());
    if (r2 != HK_SUCCESS) {
        return HK_FAILURE;
    }
    m_vertices.append(geometry.m_vertices);
    m_triangles.append(geometry.m_triangles);
    if (transform) {
        for (int i = numVerts; i < m_vertices.getSize(); ++i) {
            hkVector4f v;
            transform->transformPosition(m_vertices[i], v);
            m_vertices[i].setXYZ(v);
        }
    }
    if (numVerts > 0) {
        for (int i = numTris; i < m_triangles.getSize(); ++i) {
            m_triangles[i].m_a += numVerts;
            m_triangles[i].m_b += numVerts;
            m_triangles[i].m_c += numVerts;
        }
    }
    return HK_SUCCESS;
}
}   // namespace f4m_14182f1f0
