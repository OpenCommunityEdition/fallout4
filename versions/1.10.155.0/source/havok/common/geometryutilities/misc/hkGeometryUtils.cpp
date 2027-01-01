#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <cstdint>

// @f4 0x14182f820
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_14182f830 {
// src: hkMath_quadAsin (248 B, weak-key family 6068755f4a10a7ec, 5 open members; members differ only in the
// six polynomial constants, which sit in one 96-byte table per function).
//
// A four-lane evaluation: clamp the input against a shared limit, pick between the delta and the squared
// term with two comparison masks, evaluate a degree-six polynomial in Horner form, blend against sqrt, and
// put the sign lanes back.

extern "C"
{
    extern const __m128 hkMath_hkSse_signMask;   // sign mask
    extern const __m128 hkMath_hkSse_piOver2;   // offset added after the polynomial
    extern const __m128 hkMath_hkSse_floatOne;   // clamp limit
    extern const __m128 hkMath_hkSse_floatHalf;   // delta scale

    extern const __m128 linearLimit_f;   // c0, the first threshold
    extern const __m128 coeff4_f;   // c1
    extern const __m128 coeff3_f;   // c2
    extern const __m128 coeff2_f;   // c3
    extern const __m128 coeff1_f;   // c4
    extern const __m128 coeff0_f;   // c5
}

extern "C" __m128 hkMath_quadAsin(const __m128* apIn)
{
    const __m128 vSign = _mm_and_ps(*apIn, hkMath_hkSse_signMask);
    const __m128 vClamped = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, *apIn));
    const __m128 vBelow = _mm_cmplt_ps(vClamped, linearLimit_f);
    const __m128 vDelta = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, vClamped), hkMath_hkSse_floatHalf);
    const __m128 vOver = _mm_cmplt_ps(hkMath_hkSse_floatHalf, vClamped);
    const __m128 vRoot = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(vDelta), vOver),
                                   _mm_andnot_ps(vOver, vClamped));
    const __m128 vTerm = _mm_or_ps(_mm_and_ps(vOver, vDelta),
                                   _mm_andnot_ps(vOver, _mm_mul_ps(vClamped, vClamped)));

    __m128 vPoly = _mm_mul_ps(coeff4_f, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff3_f);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff2_f);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff1_f);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff0_f);
    vPoly = _mm_mul_ps(vPoly, vTerm);

    vPoly = _mm_mul_ps(vPoly, vRoot);
    vPoly = _mm_add_ps(vPoly, vRoot);

    const __m128 vBlended = _mm_or_ps(_mm_and_ps(vOver, _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(vPoly, vPoly))),
                                      _mm_andnot_ps(vOver, vPoly));
    const __m128 vResult = _mm_or_ps(_mm_and_ps(vBelow, vClamped),
                                     _mm_andnot_ps(vBelow, vBlended));

    return _mm_xor_ps(vResult, vSign);
}
}   // namespace f4m_14182f830

// @f4 0x141831800
// hkGeometryUtils::quantize   hkgeometryutils.cpp:1509
namespace f4m_141831810 {
struct hkGeometry : hkReferencedObject
{
    hkArray<hkVector4f> m_vertices;
};

class hkGeometryUtils
{
public:
    static void quantize(hkGeometry& mesh, int resolution);
};

// src: PC_PDB_2019 0x141831810
void hkGeometryUtils::quantize(hkGeometry& mesh, int resolution)
{
    hkAabb bounds;
    bounds.setEmpty();
    for (int i = 0; i < mesh.m_vertices.getSize(); ++i)
        bounds.includePoint(mesh.m_vertices[i]);
    bounds.expandBy(hkSimdFloat32::fromFloat(0.01f));

    hkVector4f extent, lastIndex, cellSize, scale;
    bounds.getExtents(extent);
    lastIndex.setAll(hkSimdFloat32::fromInt32(resolution - 1));
    cellSize.setDiv(extent, lastIndex);
    scale.setDiv(lastIndex, extent);

    for (int i = 0; i < mesh.m_vertices.getSize(); ++i)
    {
        hkVector4f position;
        position.setSub(mesh.m_vertices[i], bounds.m_min);
        position.mul(scale);
        hkIntVector index;
        index.setConvertF32toU32(position);
        index.convertU32ToF32(position);
        position.setClamped(position, hkVector4f::getZero(), lastIndex);
        mesh.m_vertices[i].setAddMul(bounds.m_min, position, cellSize);
    }
}
}   // namespace f4m_141831810

// @f4 0x1418335b0
// hkGeometryUtils::createCylinderGeometry   hkgeometryutils.cpp:1253
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418335c0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        int m_a;
        int m_b;
        int m_c;
        int m_material;

        void set(int a, int b, int c, int material = -1)
        {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkGeometryUtils
{
public:
    static void createCylinderGeometry(const hkVector4f& end, const hkVector4f& start, float radius,
                                       int radialSegments, int heightSegments, hkGeometry& geometry);
};

// src: PC_PDB_2019
void hkGeometryUtils::createCylinderGeometry(const hkVector4f& end, const hkVector4f& start, float radius,
                                             int radialSegments, int heightSegments, hkGeometry& geometry)
{
    {
        hkVector4f step;
        step.setSub(end, start);
        step.mul(hkSimdFloat32::fromFloat(1.0f / float(heightSegments)));

        hkQuaternionf radialRotation;
        hkVector4f radialOffset;
        hkVector4f offset;
        hkQuaternionf radialStep;
        {
            hkVector4f axis = step;
            axis.normalize<3>();
            hkVector4f basis;
            if (hkMath::fabs(axis(0)) > 0.5f) {
                basis.setConstant<HK_QUADREAL_0100>();
            } else if (hkMath::fabs(axis(1)) > 0.5f) {
                basis.setConstant<HK_QUADREAL_0010>();
            } else {
                basis.setConstant<HK_QUADREAL_1000>();
            }

            radialOffset.setCross(axis, basis);
            radialOffset.normalize<3>();
            radialOffset.mul(hkSimdFloat32::fromFloat(radius));

            radialStep.setAxisAngle(axis, 6.28318530717958647692f / float(radialSegments));
            radialRotation.setAxisAngle(axis, 0.0f);
        }

        *geometry.m_vertices.expandBy(1) = start;
        hkVector4f endCenter;
        endCenter.setAddMul(start, step, hkSimdFloat32::fromFloat(float(heightSegments)));
        *geometry.m_vertices.expandBy(1) = endCenter;

        for (int radial = 0; radial < radialSegments; ++radial) {
            offset.setRotatedDir(radialRotation, radialOffset);
            hkVector4f vertex;
            vertex.setAdd(offset, start);
            for (int height = 0; height < heightSegments; ++height) {
                *geometry.m_vertices.expandBy(1) = vertex;
                vertex.add(step);
            }
            *geometry.m_vertices.expandBy(1) = vertex;
            hkQuaternionf turned;
            turned.setMul(radialRotation, radialStep);
            radialRotation = turned;
        }
    }

    const int stride = heightSegments + 1;
    const int firstRim = 2;
    const int rimEnd = firstRim + stride * radialSegments;
    int a = firstRim;
    int b = firstRim + stride;
    int c = firstRim + 1;
    int d = firstRim + stride + 1;
    for (int radial = 0; radial < radialSegments; ++radial) {
        for (int height = 0; height < heightSegments; ++height) {
            geometry.m_triangles.expandBy(1)->set(a, b, c);
            geometry.m_triangles.expandBy(1)->set(c, b, d);
            ++a;
            ++b;
            ++c;
            ++d;
        }
        ++d;
        ++a;
        ++b;
        ++c;
        if (d >= rimEnd) {
            b += firstRim - rimEnd;
            d += firstRim - rimEnd;
        }
    }

    for (int cap = 0; cap < 2; ++cap) {
        int rim = firstRim + (cap ? heightSegments : 0);
        for (int radial = 0; radial < radialSegments; ++radial) {
            int next = rim + stride;
            if (next >= rimEnd) {
                next += firstRim - rimEnd;
            }
            if (cap) {
                geometry.m_triangles.expandBy(1)->set(cap, rim, next);
            } else {
                geometry.m_triangles.expandBy(1)->set(cap, next, rim);
            }
            rim = next;
        }
    }
}
}   // namespace f4m_1418335c0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141833c60
// hkGeometryUtils::createPlaneGeometry   hkgeometryutils.cpp:1393
namespace f4m_141833c70 {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;

        __forceinline void set(int a, int b, int c, int m = -1) {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = m;
        }
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

void createPlaneGeometry(const hkVector4f& normal, const hkVector4f& dir, const hkVector4f& center, const hkVector4f& halfExtents, hkGeometry& geomOut) {
    geomOut.m_vertices.setSize(5);
    geomOut.m_triangles.setSize(4);

    hkVector4f side;
    side.setCross(normal, dir);
    side.mul(halfExtents);

    hkVector4f fwd;
    fwd.setMul(halfExtents, dir);

    geomOut.m_vertices[0].setAdd(center, side);
    geomOut.m_vertices[0].add(fwd);
    geomOut.m_vertices[1].setAdd(center, side);
    geomOut.m_vertices[1].sub(fwd);
    geomOut.m_vertices[2].setSub(center, side);
    geomOut.m_vertices[2].setAdd(geomOut.m_vertices[2], fwd);
    geomOut.m_vertices[3].setSub(center, side);
    geomOut.m_vertices[3].sub(fwd);
    geomOut.m_vertices[4] = center;

    geomOut.m_triangles[0].set(2, 4, 3);
    geomOut.m_triangles[1].set(0, 4, 2);
    geomOut.m_triangles[2].set(1, 4, 0);
    geomOut.m_triangles[3].set(3, 4, 1);
}
}   // namespace f4m_141833c70

// @f4 0x141833eb0
// hkGeometryUtils::appendGeometry   hkgeometryutils.cpp:1492
namespace f4m_141833ec0 {
// Appending one geometry to another: the vertices are appended, then the triangles, with their vertex indices
// shifted past the vertices that were already there.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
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

    hkArray<hkVector4f, ContainerHeap> m_vertices;
    hkArray<Triangle, ContainerHeap> m_triangles;
};

class hkGeometryUtils
{
public:
    static void appendGeometry(const hkGeometry& input, hkGeometry& geomInOut);
};

// src: PC_PDB_2019 0x141833ec0
void hkGeometryUtils::appendGeometry(const hkGeometry& input, hkGeometry& geomInOut)
{
    const int vertexOffset = geomInOut.m_vertices.getSize();
    geomInOut.m_vertices.append(input.m_vertices.begin(), input.m_vertices.getSize());

    hkGeometry::Triangle* tris = geomInOut.m_triangles.expandBy(input.m_triangles.getSize());
    const int numTriangles = input.m_triangles.getSize();
    for (int i = 0; i < numTriangles; i++)
    {
        hkGeometry::Triangle& t = tris[i];
        t = input.m_triangles[i];
        t.m_a += vertexOffset;
        t.m_b += vertexOffset;
        t.m_c += vertexOffset;
    }
}
}   // namespace f4m_141833ec0

// @f4 0x141833fa0
// hkGeometryUtils::getGeometryInsideAabb   hkgeometryutils.cpp:1553
namespace f4m_141833fb0 {
class Allocator;
extern uint8_t hkContainerHeapAllocator_s_alloc[];

class Allocator_141833fb0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct ValueBuffer_141833fb0 {
    void* data;             
    uint32_t unk08;         
    int32_t count;          
};

void hkGeometryUtils_getGeometryInsideAabb(void* obj, void* arg2, void* arg3, void* arg4, ValueBuffer_141833fb0* buffer, uint32_t value);

void* hkGeometryUtils_getGeometryInsideAabb_2(void* obj, void* arg2, void* arg3, void* arg4, uint32_t value)
{
    ValueBuffer_141833fb0 buffer;
    buffer.data = 0;
    buffer.unk08 = 0;
    buffer.count = static_cast<int32_t>(0x80000000u);

    hkGeometryUtils_getGeometryInsideAabb(obj, arg2, arg3, arg4, &buffer, value);

    int32_t count = buffer.count;
    buffer.unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator_141833fb0* allocator = reinterpret_cast<Allocator_141833fb0*>(reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc));
        allocator->unk20(buffer.data, bytes);
    }
    return obj;
}
}   // namespace f4m_141833fb0

// @f4 0x141834020
// hkGeometryUtils::getGeometryInsideAabb   hkgeometryutils.cpp:1559
namespace f4m_141834030 {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        int m_indices[3];
        int m_material;
    };

    hkArray<hkVector4> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkGeometryUtils
{
public:
    enum GetGeometryInsideAabbMode
    {
        RESERVE_OUTPUT,
        WRITE_OUTPUT
    };

    static hkResult getGeometryInsideAabb(const hkGeometry& input, hkGeometry& output, const hkAabb& aabb,
                                         hkArray<int>& vertexRemap, GetGeometryInsideAabbMode mode);
};

// src: PC_PDB_2019 0x141834030
hkResult hkGeometryUtils::getGeometryInsideAabb(const hkGeometry& input, hkGeometry& output, const hkAabb& aabb,
                                              hkArray<int>& vertexRemap, GetGeometryInsideAabbMode mode)
{
    const int unmappedVertex = -1;
    vertexRemap.clear();
    const hkResult reserveRemap = vertexRemap.reserve(input.m_vertices.getSize());
    if (reserveRemap != HK_SUCCESS) {
        return HK_FAILURE;
    }
    vertexRemap.setSize(input.m_vertices.getSize(), unmappedVertex);

    int numVertices = 0;
    int numTriangles = 0;
    for (int i = 0; i < input.m_triangles.getSize(); ++i) {
        const hkGeometry::Triangle& triangle = input.m_triangles[i];
        const hkVector4 vertices[3] = {
            input.m_vertices[triangle.m_indices[0]],
            input.m_vertices[triangle.m_indices[1]],
            input.m_vertices[triangle.m_indices[2]],
        };
        hkAabb triangleBounds;
        triangleBounds.setFromTriangle(vertices[0], vertices[1], vertices[2]);
        if (!triangleBounds.overlaps(aabb)) {
            continue;
        }

        ++numTriangles;
        for (int corner = 0; corner < 3; ++corner) {
            const int index = triangle.m_indices[corner];
            if (vertexRemap[index] != unmappedVertex) {
                continue;
            }
            vertexRemap[index] = numVertices;
            ++numVertices;
            if (mode == WRITE_OUTPUT) {
                output.m_vertices.pushBack(vertices[corner]);
            }
        }
        if (mode == WRITE_OUTPUT) {
            hkGeometry::Triangle& remapped = output.m_triangles.expandOne();
            remapped.m_indices[0] = vertexRemap[triangle.m_indices[0]];
            remapped.m_indices[1] = vertexRemap[triangle.m_indices[1]];
            remapped.m_indices[2] = vertexRemap[triangle.m_indices[2]];
            remapped.m_material = triangle.m_material;
        }
    }

    if (mode == RESERVE_OUTPUT) {
        const hkResult reserveTriangles = output.m_triangles.reserve(numTriangles);
        if (reserveTriangles != HK_SUCCESS) {
            return HK_FAILURE;
        }
        if (output.m_vertices.reserve(numVertices) != HK_SUCCESS) {
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141834030

// @f4 0x1418343b0
// hkGeometryUtils::computeVolume   hkgeometryutils.cpp:1434
namespace f4m_1418343c0 {
struct hkGeometryTriangle
{
    int m_a;
    int m_b;
    int m_c;
    int m_padding;
};

struct hkGeometry
{
    void* m_vtable;
    unsigned __int64 m_referenceCount;
    hkVector4f* m_vertices;
    int m_vertexCount;
    int m_vertexCapacity;
    hkGeometryTriangle* m_triangles;
    int m_triangleCount;
    int m_triangleCapacity;
};

extern const hkQuadFloat32 DAT_1438285b0;

struct hkGeometryUtils
{
    static void computeVolume(const hkGeometry& geometry, hkSimdFloat32& volume);
};

void hkGeometryUtils::computeVolume(const hkGeometry& geometry, hkSimdFloat32& volume) // src: PC_PDB_2019 0x1418343c0
{
    int triangleIndex = 0;
    volume.m_real = _mm_setzero_ps();
    if (geometry.m_triangleCount > 0)
    {
        do
        {
            const hkGeometryTriangle& triangle = geometry.m_triangles[triangleIndex];
            const __int64 c = triangle.m_c;
            const __int64 b = triangle.m_b;
            __m128 cross = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(geometry.m_vertices[c].m_quad, geometry.m_vertices[c].m_quad, 0xC9),
                                                 geometry.m_vertices[b].m_quad),
                                      _mm_mul_ps(_mm_shuffle_ps(geometry.m_vertices[b].m_quad, geometry.m_vertices[b].m_quad, 0xC9),
                                                 geometry.m_vertices[c].m_quad));
            cross = _mm_shuffle_ps(cross, cross, 0xC9);
            const __int64 a = triangle.m_a;
            const __m128 scaled = _mm_mul_ps(cross, geometry.m_vertices[a].m_quad);
            const __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(scaled, scaled, 0x55),
                                                                _mm_shuffle_ps(scaled, scaled, 0x00)),
                                                    _mm_shuffle_ps(scaled, scaled, 0xAA)),
                                          volume.m_real);
            volume.m_real = sum;
            ++triangleIndex;
        } while (triangleIndex < geometry.m_triangleCount);
    }
    const hkQuadFloat32 total = volume.m_real;
    volume.m_real = _mm_mul_ps(total, DAT_1438285b0);
}
}   // namespace f4m_1418343c0

// @f4 0x141834550
// hkGeometryUtils::Node::Node   hkgeometryutils.cpp:118
namespace f4m_141834560 {
// src: PC_PDB_2019 0x141834560 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkArray_hkGeometryUtils_Node_Edge_hkContainerHea_d564
{
    hkArray_hkGeometryUtils_Node_Edge_hkContainerHea_d564() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

namespace hkGeometryUtils {
class Node
{
public:
    Node(unsigned int);

    unsigned int m_vertexIndex;   // 00
    hkArray_hkGeometryUtils_Node_Edge_hkContainerHea_d564 m_edges;   // 08 hkArray<hkGeometryUtils::Node::Edge,hkContainerHeapAllocator>
};
}


hkGeometryUtils::Node::Node(unsigned int vertexIndex)
    : m_vertexIndex((unsigned int)vertexIndex), m_edges()
{
}
}   // namespace f4m_141834560

// @f4 0x1418348e0
// hkGeometryUtils::Node::Triangle::Triangle   hkgeometryutils.cpp:111
namespace f4m_1418348f0 {
struct SortTriple_1418348f0
{
    uint32_t unk00;                 
    uint32_t unk04;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;                 
    uint32_t unk14;                 
};

SortTriple_1418348f0* Node_Triangle_ctor(SortTriple_1418348f0* state, uint32_t a, uint32_t b, uint32_t c)
{
    state->unk00 = a;
    state->unk0c = a;
    state->unk04 = b;
    state->unk10 = b;
    state->unk08 = c;
    state->unk14 = c;

    if (b < a)
    {
        state->unk10 = a;
        state->unk0c = b;
    }

    uint32_t middle = state->unk10;
    if (c < middle)
    {
        state->unk14 = middle;
        state->unk10 = c;
    }

    if (state->unk10 < state->unk0c)
    {
        uint32_t temp = state->unk10;
        state->unk10 = state->unk0c;
        state->unk0c = temp;
    }

    return state;
}
}   // namespace f4m_1418348f0

// @f4 0x141834930
// hkGeometryUtils::Node::Edge::Edge   hkgeometryutils.cpp:142
namespace f4m_141834940 {
// src: PC_PDB_2019 0x141834940

extern char hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(char* allocator, void* arrayBase, int elementSize);

template <class T>
class LocalArray {
public:
    LocalArray() : m_capacityAndFlags(0x80000000), m_data(0), m_size(0) {}

    __forceinline void pushBack(T const& value) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int>(sizeof(T)));
        T* destination = m_data + m_size;
        if (destination != 0)
            *destination = value;
        ++m_size;
    }

private:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class IntArray {
public:
    IntArray() : m_capacityAndFlags(0x80000000), m_data(0), m_size(0) {}

    __forceinline void pushBack(unsigned int value) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int>(sizeof(unsigned int)));
        m_data[m_size] = value;
        ++m_size;
    }

private:
    unsigned int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryUtils {
    class Node {
    public:
        struct Triangle {
            unsigned int m_indices[3];
            unsigned int m_sortedIndices[3];
        };

        class Edge {
        public:
            Edge(unsigned int endpointIndex, Triangle const& triangle, unsigned int triangleIndex);

        private:
            unsigned int m_endpointIndex;
            LocalArray<Triangle> m_triangles;
            IntArray m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
}

hkGeometryUtils::Node::Edge::Edge(unsigned int endpointIndex,
    hkGeometryUtils::Node::Triangle const& triangle, unsigned int triangleIndex)
    : m_endpointIndex(endpointIndex), m_triangles(), m_triangleIndices(), m_numIncoming(0),
      m_numOutgoing(0), m_nonManifold(false), m_inconsistentWinding(false), m_processed(false) {
    m_triangles.pushBack(triangle);
    m_triangleIndices.pushBack(triangleIndex);
}
}   // namespace f4m_141834940

// @f4 0x141834a40
// hkGeometryUtils::Node::Edge::operator=   hkgeometryutils.cpp:160
namespace f4m_141834a50 {
// An edge of a geometry node graph: its endpoint, the triangles that use it, their indices, the in/out counts and
// the manifold/winding flags. Assignment copies every member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            Edge& operator=(const Edge& other);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, ContainerHeap> m_triangles;
            hkArray<hkUint32, ContainerHeap> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
};

// src: PC_PDB_2019 0x141834a50
hkGeometryUtils::Node::Edge& hkGeometryUtils::Node::Edge::operator=(const Edge& other)
{
    m_endpointIndex = other.m_endpointIndex;
    m_triangles = other.m_triangles;
    m_triangleIndices = other.m_triangleIndices;
    m_numIncoming = other.m_numIncoming;
    m_numOutgoing = other.m_numOutgoing;
    m_nonManifold = other.m_nonManifold;
    m_inconsistentWinding = other.m_inconsistentWinding;
    m_processed = other.m_processed;
    return *this;
}
}   // namespace f4m_141834a50

// @f4 0x141834c20
// hkGeometryUtils::Node::Edge::Edge   hkgeometryutils.cpp:148
namespace f4m_141834c30 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkResult
{
    hkResult() {}
    int m_enum;
};

template <typename T>
T* hkMemHeapBufAlloc(hkMemoryAllocator& alloc, int& numElemsInOut)
{
    int numBytes = numElemsInOut * int(sizeof(T));
    T* p = static_cast<T*>(alloc.bufAlloc(numBytes));
    numElemsInOut = numBytes / int(sizeof(T));
    return p;
}

template <typename T>
void hkMemHeapBufFree(hkMemoryAllocator& alloc, T* p, int numElems)
{
    alloc.bufFree(p, numElems * int(sizeof(T)));
}

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElems, int sizeElem);

    template <typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    template <typename T>
    static void constructWithArray(T* dst, int n, const T* src)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
};

struct hkTypeIsPod {};
struct hkTypeIsClass {};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    __forceinline void _copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTypeIsPod)
    {
        if (getCapacity() < a.getSize())
        {
            if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
                hkMemHeapBufFree<T>(alloc, m_data, getCapacity());
            int n = a.getSize();
            m_data = hkMemHeapBufAlloc<T>(alloc, n);
            m_capacityAndFlags = n;
        }
        m_size = a.getSize();
        hkArrayUtil::copy<T>(m_data, a.m_data, m_size);
    }

    __forceinline void _copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTypeIsClass)
    {
        const int size = a.m_size;
        const int n = (size > m_size) ? m_size : size;
        _reserve(alloc, size);
        hkArrayUtil::copy<T>(m_data, a.m_data, n);
        hkArrayUtil::constructWithArray<T>(m_data + n, size - n, a.m_data + n);
        m_size = size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator, typename Kind>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray& operator=(const hkArray& a)
    {
        this->_copyFromArray(Allocator::get(), a, Kind());
        return *this;
    }
};

// src: PC_PDB_2019 0x141834c30
struct hkGeometryUtils
{
    struct Node
    {
        struct Triangle
        {
            unsigned int m_indices[3];
            unsigned int m_edgeIndices[3];
        };

        struct Edge
        {
            Edge(const Edge& other);

            unsigned int m_endpointIndex;
            hkArray<Triangle, hkContainerHeapAllocator, hkTypeIsClass> m_triangles;
            hkArray<unsigned int, hkContainerHeapAllocator, hkTypeIsPod> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
};

hkGeometryUtils::Node::Edge::Edge(const Edge& other)
{
    m_endpointIndex = other.m_endpointIndex;
    m_triangles = other.m_triangles;
    m_triangleIndices = other.m_triangleIndices;
    m_numIncoming = other.m_numIncoming;
    m_numOutgoing = other.m_numOutgoing;
    m_nonManifold = other.m_nonManifold;
    m_inconsistentWinding = other.m_inconsistentWinding;
    m_processed = other.m_processed;
}
}   // namespace f4m_141834c30

// @f4 0x141834e40
// hkGeometryUtils::Node::Edge::hasTriangleSameWinding   hkgeometryutils.cpp:173
namespace f4m_141834e50 {
template <class T>
class hkArray {
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
namespace hkGeometryUtils {
struct Node {
    struct Triangle { int m_a, m_b, m_c, m_d, m_e, m_f; };
    struct Edge {
        bool hasTriangleSameWinding(const Triangle& triangle, int& triIndex);
        uint64_t m_key;                     // 00
        hkArray<Triangle> m_triangles;      // 08
        hkArray<int> m_triangleIndices;     // 18
    };
};
}

// src: PC_PDB_2019 0x141834e50
bool hkGeometryUtils::Node::Edge::hasTriangleSameWinding(const Triangle& triangle, int& triIndex) {
    triIndex = -1;
    for (int i = 0; i < m_triangles.getSize(); i++) {
        const Triangle& t = m_triangles[i];
        if (triangle.m_a == t.m_a && triangle.m_b == t.m_b && triangle.m_c == t.m_c) {
            triIndex = m_triangleIndices[i];
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141834e50

// @f4 0x141834ec0
// hkGeometryUtils::Node::Edge::hasTriangleIgnoreWinding   hkgeometryutils.cpp:189
namespace f4m_141834ed0 {
typedef uint32_t hkUint32;

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryUtils
{
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            bool hasTriangleIgnoreWinding(const Triangle& triangle, int& triIndex);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
            hkArray<hkUint32, hkContainerHeapAllocator> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
}

// Finds a triangle on this edge with the same vertices in any winding; triIndex gets its index (or -1).
// src: PC_PDB_2019 0x141834ed0
bool hkGeometryUtils::Node::Edge::hasTriangleIgnoreWinding(const Triangle& triangle, int& triIndex)
{
    triIndex = -1;
    for (int i = 0; i < m_triangles.getSize(); i++)
    {
        const Triangle& t = m_triangles[i];
        if (triangle.m_sortedIndices[0] == t.m_sortedIndices[0] && triangle.m_sortedIndices[1] == t.m_sortedIndices[1] &&
            triangle.m_sortedIndices[2] == t.m_sortedIndices[2])
        {
            triIndex = m_triangleIndices[i];
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141834ed0

// @f4 0x141835130
// hkGeometryUtils::Node::findEdge   hkgeometryutils.cpp:205
namespace f4m_141835140 {
struct Item_141835140 {
    int32_t key;
    uint8_t unk04[0x34];
};

struct ItemTable_141835140 {
    uint8_t unk00[8];
    Item_141835140* items;
    int32_t count;
};

Item_141835140* hkGeometryUtils_Node_findEdge(ItemTable_141835140* table, int32_t key)
{
    int64_t count = table->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        Item_141835140* item = table->items;
        do {
            if (item->key == key)
                return &table->items[index];
            ++i;
            ++index;
            item = (Item_141835140*)((uint8_t*)item + 0x38);
        } while (i < count);
    }
    return 0;
}
}   // namespace f4m_141835140

// @f4 0x141835170
// hkGeometryUtils::Node::checkForNonManifoldGeometry   hkgeometryutils.cpp:240
namespace f4m_141835180 {
struct Object_141835180
{
    char unk00[0x30];
    uint8_t flag;        
    char unk31[7];
};

struct Container_141835180
{
    char unk00[8];
    Object_141835180* entries;   
    int count;                  
};

bool hkGeometryUtils_Node_checkForNonManifoldGeometry(Container_141835180* container)
{
    int64_t count = container->count;
    int64_t index = 0;
    if (count > 0) {
        Object_141835180* entry = container->entries;
        do {
            if (entry->flag != 0)
                return false;
            ++index;
            ++entry;
        } while (index < count);
    }
    return true;
}
}   // namespace f4m_141835180

// @f4 0x1418351a0
// hkGeometryUtils::Node::warnAboutInconsistentWinding   hkgeometryutils.cpp:250
namespace f4m_1418351b0 {
extern uint8_t DAT_142c4bb84[];
extern uint8_t DAT_142c5aa80[];
extern uint8_t DAT_142dcb664[];
extern void hkError_messageWarning(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkErrStream_ctor(uint64_t, uint64_t, uint64_t);
extern void hkErrStream_dtor(uint64_t);
extern uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);
extern uint64_t hkOstream_op_shift_left_2(uint64_t, uint64_t);

void hkGeometryUtils_Node_warnAboutInconsistentWinding(uint32_t *argument1,int argument2)
{
  uint32_t *value1;
  uint64_t value2;
  uint32_t *value3;
  uint8_t buffer228 [32];
  uint8_t buffer208 [512];

  value3 = (uint32_t *)((int64_t)argument2 * 0x38 + *(int64_t *)(argument1 + 2));
  if ((*(char *)((int64_t)value3 + 0x31) != '\0') && (1 < (int)value3[4])) {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = *(uint32_t **)(value3 + 6);
    value2 = hkOstream_op_shift_left((uint64_t)(buffer228), (uint64_t)("Edge ("));
    value2 = hkOstream_op_shift_left_2((uint64_t)(value2), (uint64_t)(*value3));
    value2 = hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(DAT_142c5aa80));
    value2 = hkOstream_op_shift_left_2((uint64_t)(value2), (uint64_t)(*argument1));
    value2 = hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(") has inconsistent winding in triangles "));
    value2 = hkOstream_op_shift_left_2((uint64_t)(value2), (uint64_t)(*value1));
    value2 = hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(DAT_142dcb664));
    value2 = hkOstream_op_shift_left_2((uint64_t)(value2), (uint64_t)(value1[1]));
    hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(DAT_142c4bb84));
    hkError_messageWarning((uint64_t)(0xabba1daf), (uint64_t)(buffer208), (uint64_t)("Misc\\hkGeometryUtils.cpp"), (uint64_t)(0xfe));
    hkErrStream_dtor((uint64_t)(buffer228));
  }
  return;
}
}   // namespace f4m_1418351b0

// @f4 0x141835560
// `anonymous namespace'::hkTriangle_isDegenerate   hkgeometryutils.cpp:415
namespace f4m_141835570 {
class hkGeometry
{
public:
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
};

namespace
{
    // A triangle is degenerate when any two of its vertex indices are the same.
    // src: PC_PDB_2019 0x141835570
    bool hkTriangle_isDegenerate(const hkGeometry::Triangle& a)
    {
        return a.m_a == a.m_b || a.m_a == a.m_c || a.m_b == a.m_c;
    }
}
}   // namespace f4m_141835570

// @f4 0x141835590
// _sameTriangleConsideringWinding   hkgeometryutils.cpp:447
namespace f4m_1418355a0 {
struct Object_1418355a0 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

bool sameTriangleConsideringWinding(const Object_1418355a0* lhs, const Object_1418355a0* rhs)
{
    uint32_t lhsA = lhs->a;
    uint32_t rhsA = rhs->a;
    bool result;

    if (lhsA == rhsA
        && lhs->b == rhs->b
        && lhs->c == rhs->c)
    {
        result = true;
    }
    else
    {
        uint32_t rhsB = rhs->b;
        if (lhsA == rhsB
            && lhs->b == rhs->c
            && lhs->c == rhsA)
        {
            result = true;
        }
        else if (lhsA == rhs->c
            && lhs->b == rhsA
            && lhs->c == rhsB)
        {
            result = true;
        }
        else
        {
            result = false;
        }
    }

    return result;
}
}   // namespace f4m_1418355a0

// @f4 0x1418355e0
// hashTriangle   hkgeometryutils.cpp:469
namespace f4m_1418355f0 {
namespace hkGeometry {
struct Triangle {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};
}

// src: PC_PDB_2019 0x1418355f0
unsigned __int64 hashTriangle(const hkGeometry::Triangle& t1)
{
    return (((unsigned __int64)(t1.a & 0x1fffff) << 21) | (t1.b & 0x1fffff)) << 21 | (t1.c & 0x1fffff);
}
}   // namespace f4m_1418355f0

// @f4 0x141835610
// _determinant3x3   hkgeometryutils.cpp:1427
namespace f4m_141835620 {
struct Object_141835620
{
    __m128 v;
};

__m128* determinant3x3(__m128* output, const Object_141835620* factor, const Object_141835620* a, const Object_141835620* b)
{
    __m128* result = output;
    __m128 x = a->v;
    __m128 y = b->v;
    __m128 s = _mm_mul_ps(_mm_shuffle_ps(x, x, 0xc9), y);
    y = _mm_mul_ps(_mm_shuffle_ps(y, y, 0xc9), x);
    __m128 d = _mm_shuffle_ps(_mm_sub_ps(y, s), _mm_sub_ps(y, s), 0xc9);
    d = _mm_mul_ps(d, factor->v);
    __m128 r = _mm_shuffle_ps(d, d, 0x55);
    r = _mm_add_ps(r, _mm_shuffle_ps(d, d, 0));
    r = _mm_add_ps(r, _mm_shuffle_ps(d, d, 0xaa));
    *result = r;
    return result;
}
}   // namespace f4m_141835620

// @f4 0x141835660
// hkMemoryAllocator::_bufAlloc<hk1AxisSweep::AabbInt>   hkmemoryallocator.h:187
namespace f4m_141835670 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace f4m_141835670

// @f4 0x1418356a0
// hkMemoryAllocator::_bufAlloc<hkRadixSort::SortData32>   hkmemoryallocator.h:187
namespace f4m_1418356b0 {
struct Allocator_1418356b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_2(Allocator_1418356b0* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_1418356b0

// @f4 0x1418356e0
// hkMemoryAllocator::_bufAlloc<weldVerticesVirtualNs::VertexRef>   hkmemoryallocator.h:187
namespace f4m_1418356f0 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_3(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace f4m_1418356f0

// @f4 0x141835720
// hkMemoryAllocator::_bufAlloc<triInfo>   hkmemoryallocator.h:187
namespace f4m_141835730 {
// src: PC_PDB_2019 0x141835730
// The 2019 PDB name for this address is hkMemoryAllocator::_bufAlloc<hkSphere>.

// The sphere the allocation is made for.
struct hkSphere
{
    float m_values[4]; // 0x00
};

// The engine's allocator, whose vtable entry takes a size request.
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Alloc(int* pBytes); // slot 3
};

// Allocates room for count spheres and corrects count to the number of
// spheres the allocator actually granted.
hkSphere* hkMemoryAllocator_bufAlloc_4(hkMemoryAllocator& alloc, int& count)
{
    int bytes = count * static_cast<int>(sizeof(hkSphere));
    void* pBuffer = alloc.Alloc(&bytes);
    count = bytes / static_cast<int>(sizeof(hkSphere));
    return static_cast<hkSphere*>(pBuffer);
}
}   // namespace f4m_141835730

// @f4 0x141835860
// hkArrayUtil::constructWithCopy<hkGeometryUtils::Node::Edge>   hkarrayutil.inl:33
namespace f4m_141835870 {
void Node_Edge_ctor(void* item, void* arg);

struct Item56_141835870
{
    uint8_t unk00[0x38];                  
};

void hkArrayUtil_constructWithCopy(Item56_141835870* items, int count, void* arg)
{
    Item56_141835870* item = items;
    for (int i = 0; i < count; ++i) {
        if (item != 0) {
            Node_Edge_ctor(item, arg);
        }
        ++item;
    }
}
}   // namespace f4m_141835870

// @f4 0x1418358b0
// hkArrayUtil::constructWithCopy<hkGeometryUtils::Node>   hkarrayutil.inl:33
namespace f4m_1418358c0 {
extern void hkGeometryUtils_Node_ctor(uint64_t, uint64_t);

void hkArrayUtil_constructWithCopy_2(int64_t argument1,uint32_t argument2,uint64_t argument3)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        hkGeometryUtils_Node_ctor((uint64_t)(argument1), (uint64_t)(argument3));
      }
      argument1 = argument1 + 0x18;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_1418358c0

// @f4 0x141835990
// hkArrayUtil::destruct<hkGeometryUtils::Node::Edge>   hkarrayutil.inl:66
namespace f4m_1418359a0 {
// src: PC_PDB_2019 0x1418359a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Inner24_1418359a0
{
	char m_pad[24];
};

class ArrInner_1418359a0
{
public:
	Inner24_1418359a0* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInner_1418359a0() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Inner24_1418359a0));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

class ArrInt_1418359a0
{
public:
	int* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInt_1418359a0() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(int));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_1418359a0
{
	char m_pad0[8];
	ArrInner_1418359a0 m_inner;
	ArrInt_1418359a0 m_ints;
	char m_pad1[0x10];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x1418359a0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<Elem_1418359a0>(Elem_1418359a0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_1418359a0

// @f4 0x141835a50
// hkArrayUtil::destruct<hkGeometryUtils::Node>   hkarrayutil.inl:66
namespace f4m_141835a60 {
void hkGeometryUtils_Node_dtor(void* entry);

struct Object_141835a60 {
    char unk00[0x18];
};

struct Table_141835a60 {
    Object_141835a60 entries[1];
};

void hkArrayUtil_destruct(Table_141835a60* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkGeometryUtils_Node_dtor(&table->entries[index]);
    }
}
}   // namespace f4m_141835a60

// @f4 0x141835b20
// hkAlgorithm::quickSort<weldVerticesVirtualNs::VertexRef,hkAlgorithm::less<weldVerticesVirtualNs::VertexRef> >   hksort.inl:143
namespace f4m_141835b30 {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x141835b30
void hkAlgorithm_quickSort(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive(apData, 0, count - 1, less);
}
}   // namespace f4m_141835b30

// @f4 0x141835b40
// hkAlgorithm::quickSort<triInfo,sortByIndex>   hksort.inl:143
namespace f4m_141835b50 {
// src: PC_PDB_2019 0x141835b50

struct triInfo
{
};

struct sortByIndex
{
};

namespace hkAlgorithm
{

template<class T, class Cmp>
void quickSortRecursive(T *pArr, int iLow, int iHigh, Cmp cmpLess);

template<class T, class Cmp>
void quickSort(T *pArr, int iSize, Cmp cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

template void quickSort<triInfo, sortByIndex>(triInfo *pArr, int iSize, sortByIndex cmpLess);

}   // namespace hkAlgorithm
}   // namespace f4m_141835b50

// @f4 0x141835b60
// hkAlgorithm::quickSort<triInfo,sortByKey>   hksort.inl:143
namespace f4m_141835b70 {
// src: PC_PDB_2019 0x141835b70
// hkAlgorithm::quickSort<triInfo, sortByKey>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

struct triInfo
{
};

struct sortByKey
{
};

template void hkAlgorithm::quickSort<triInfo, sortByKey>(triInfo* pArr, int iSize, sortByKey cmpLess);
}   // namespace f4m_141835b70

// @f4 0x141835b80
// hkAlgorithm::quickSortRecursive<weldVerticesVirtualNs::VertexRef,hkAlgorithm::less<weldVerticesVirtualNs::VertexRef> >   hksort.inl:92
namespace f4m_141835b90 {
// src: PDB 1.10.155

struct __declspec(align(16)) VertexRef_141835b90 {
    __m128 pos;
    uint32_t idx;
    __forceinline VertexRef_141835b90() {}
    __forceinline VertexRef_141835b90(const VertexRef_141835b90& o) : pos(o.pos), idx(o.idx) {}
    __forceinline VertexRef_141835b90& operator=(const VertexRef_141835b90& o) { pos = o.pos; idx = o.idx; return *this; }
};
struct LessVRef_141835b90 {
    __forceinline bool operator()(const VertexRef_141835b90& a, const VertexRef_141835b90& b) const {
        return _mm_ucomilt_ss(a.pos, b.pos) != 0;
    }
};

void quickSortRecursive_141835b90(
    VertexRef_141835b90* pArr,
    int d,
    int h,
    LessVRef_141835b90 cmpLess)
{
    int i, j;
    __declspec(align(16)) VertexRef_141835b90 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                VertexRef_141835b90& a = pArr[i];
                VertexRef_141835b90& b = pArr[j];
                __declspec(align(16)) VertexRef_141835b90 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141835b90(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141835b90

// @f4 0x141835cb0
// hkAlgorithm::quickSortRecursive<triInfo,sortByIndex>   hksort.inl:92
namespace f4m_141835cc0 {
// src: PDB 1.10.155

struct TriInfo_141835cc0 {
    uint64_t key;
    int32_t index;
    uint32_t pad;
};
struct SortByIndex_141835cc0 {
    __forceinline bool operator()(const TriInfo_141835cc0& a, const TriInfo_141835cc0& b) const {
        return a.index < b.index;
    }
};

void quickSortRecursive_141835cc0(
    TriInfo_141835cc0* pArr,
    int d,
    int h,
    SortByIndex_141835cc0 cmpLess)
{
    int i, j;
    __declspec(align(16)) TriInfo_141835cc0 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                TriInfo_141835cc0& a = pArr[i];
                TriInfo_141835cc0& b = pArr[j];
                __declspec(align(16)) TriInfo_141835cc0 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141835cc0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141835cc0

// @f4 0x141835dd0
// hkAlgorithm::quickSortRecursive<triInfo,sortByKey>   hksort.inl:92
namespace f4m_141835de0 {
// src: PDB 1.10.155

struct TriInfo_141835de0 {
    uint64_t key;
    int32_t index;
    uint32_t pad;
};
struct SortByKey_141835de0 {
    __forceinline bool operator()(const TriInfo_141835de0& a, const TriInfo_141835de0& b) const {
        return (a.key < b.key) || (a.key == b.key && a.index < b.index);
    }
};

void quickSortRecursive_141835de0(
    TriInfo_141835de0* pArr,
    int d,
    int h,
    SortByKey_141835de0 cmpLess)
{
    int i, j;
    __declspec(align(16)) TriInfo_141835de0 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                TriInfo_141835de0& a = pArr[i];
                TriInfo_141835de0& b = pArr[j];
                __declspec(align(16)) TriInfo_141835de0 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141835de0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141835de0

// @f4 0x141835f00
// hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>::hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>   hkarray.inl:540
namespace f4m_141835f10 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_141835f10()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element_141835f10 {
    char bytes[0x20];
};

struct Array_141835f10 {
    Element_141835f10* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141835f10 (hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>::hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_141835f10* hkArray_ctor(Array_141835f10* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_141835f10* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_141835f10);
        data = (Element_141835f10*)getAllocator_141835f10().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_141835f10);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_141835f10

// @f4 0x141836060
// hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>::hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>   hkarray.inl:540
namespace f4m_141836070 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_141836070()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element_141836070 {
    char bytes[0x20];
};

struct Array_141836070 {
    Element_141836070* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141836070 (hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>::hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_141836070* hkArray_ctor_2(Array_141836070* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_141836070* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_141836070);
        data = (Element_141836070*)getAllocator_141836070().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_141836070);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_141836070

// @f4 0x1418360e0
// hkArray<triInfo,hkContainerTempAllocator>::hkArray<triInfo,hkContainerTempAllocator>   hkarray.inl:540
namespace f4m_1418360f0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_1418360f0()
{
    return hkContainerTempAllocator_s_alloc;
}

struct Element_1418360f0 {
    char bytes[0x10];
};

struct Array_1418360f0 {
    Element_1418360f0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1418360f0 (hkArray<triInfo,hkContainerTempAllocator>::hkArray<triInfo,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_1418360f0* hkArray_ctor_3(Array_1418360f0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_1418360f0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_1418360f0);
        data = (Element_1418360f0*)getAllocator_1418360f0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_1418360f0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_1418360f0

// @f4 0x141836220
// hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>::~hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141836230 {
// src: PC_PDB_2019 0x140060630 (twin 0x141836230)

struct hkMemoryAllocator_141836230 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141836230 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141836230 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141836230*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141836230<Elem_141836230>;
}   // namespace f4m_141836230

// @f4 0x141836280
// hkArray<hkGeometryUtils::Node::Edge,hkContainerHeapAllocator>::~hkArray<hkGeometryUtils::Node::Edge,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141836290 {
// src: PC_PDB_2019 0x141836290
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Inner24_1418359a0
{
	char m_pad[24];
};

class ArrInner_1418359a0
{
public:
	Inner24_1418359a0* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInner_1418359a0() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Inner24_1418359a0));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

class ArrInt_1418359a0
{
public:
	int* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInt_1418359a0() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(int));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_1418359a0
{
	char m_pad0[8];
	ArrInner_1418359a0 m_inner;
	ArrInt_1418359a0 m_ints;
	char m_pad1[0x10];
};


template <typename T, typename A>
class hkArray_141836290
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray_141836290();
};

// src: PC_PDB_2019 0x141836290
template <typename T, typename A>
hkArray_141836290<T, A>::~hkArray_141836290()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray_141836290<Elem_1418359a0, hkContainerHeapAllocator>::~hkArray_141836290();
}   // namespace f4m_141836290

// @f4 0x141836380
// hkArray<hkGeometryUtils::Node,hkContainerTempAllocator>::~hkArray<hkGeometryUtils::Node,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141836390 {
// hkArray<hkGeometryUtils::Node, hkContainerTempAllocator>::~hkArray
// src: PDB 1.10.155


namespace hkGeometryUtils
{
    struct Node
    {
        float m_position[4];
        uint32_t m_flags;
        uint32_t m_index;

        ~Node();
    };
}

class hkTempAllocator
{
public:
    virtual ~hkTempAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkTempAllocator hkContainerTempAllocator_s_alloc;

class hkArray
{
public:
    hkGeometryUtils::Node* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_dtor(hkArray* array)
{
    hkGeometryUtils::Node* data = array->m_data;

    for (int i = array->m_size - 1; i >= 0; --i)
    {
        data[i].~Node();
    }

    array->m_size = 0;

    if (array->m_capacityAndFlags >= 0)
    {
        hkTempAllocator& allocator = hkContainerTempAllocator_s_alloc;
        allocator.bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkGeometryUtils::Node));
    }

    array->m_data = 0;
    array->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141836390

// @f4 0x141836400
// hkArray<hkGeometryUtils::Node::Triangle,hkContainerHeapAllocator>::~hkArray<hkGeometryUtils::Node::Triangle,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141836410 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141836410)

struct hkMemoryAllocator_141836410 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141836410 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141836410 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141836410() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141836410*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141836410<Elem_141836410>;
}   // namespace f4m_141836410

// @f4 0x141836460
// hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>::~hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141836470 {
// src: PC_PDB_2019 0x140060630 (twin 0x141836470)

struct hkMemoryAllocator_141836470 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141836470 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141836470 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141836470*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141836470<Elem_141836470>;
}   // namespace f4m_141836470

// @f4 0x1418364c0
// hkArray<triInfo,hkContainerTempAllocator>::~hkArray<triInfo,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1418364d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418364d0)

struct hkMemoryAllocator_1418364d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1418364d0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1418364d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418364d0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418364d0<Elem_1418364d0>;
}   // namespace f4m_1418364d0

// @f4 0x141836580
// hkGeometryUtils::Node::Edge::~Edge
namespace f4m_141836590 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkGeometryUtils
{

namespace Node
{

struct Triangle
{
    uint8_t data[24];
};

struct Edge
{
    unsigned int m_endpointIndex;
    uint8_t pad04[4];
    hkArray<Triangle> m_triangles;
    hkArray<unsigned int> m_triangleIndices;
    int m_numIncoming;
    int m_numOutgoing;
    bool m_nonManifold;
    bool m_inconsistentWinding;
    bool m_processed;

    ~Edge();
};

// src: PC_PDB_2019 0x141836590
Edge::~Edge()
{
    m_triangleIndices.clearAndDeallocate();
    m_triangles.clearAndDeallocate();
}

}

}
}   // namespace f4m_141836590

// @f4 0x141836610
// hkGeometryUtils::Node::~Node
namespace f4m_141836620 {
// src: PC_PDB_2019 0x141836620
//
// Destroys a geometry node: every edge's two arrays are released in reverse
// element order through the global heap allocator, then the edge block itself.

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int);
    virtual void blockFree(void*,int);
    virtual void* bufAlloc(int&);
    virtual void bufFree(void*,int);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };

template <class T>
class hkArray {
public:
    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacityAndFlags; // +0x0C

    void clearAndDeallocate(hkMemoryAllocator& allocator) {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            allocator.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkGeometryUtils {
    struct EdgeRef {
        unsigned __int64 m_value0;   // +0x00
        unsigned __int64 m_value1;   // +0x08
        unsigned __int64 m_value2;   // +0x10
    };

    struct Edge {
        unsigned __int64 m_unknown00;        // +0x00  not touched by the destructor
        hkArray<EdgeRef> m_references;       // +0x08  destroyed second
        hkArray<unsigned int> m_indices;     // +0x18  destroyed first
        unsigned __int64 m_unknown28;        // +0x28  not touched by the destructor
        unsigned __int64 m_unknown30;        // +0x30  not touched by the destructor

        void clear() {
            m_indices.clearAndDeallocate(hkContainerHeapAllocator::get());
            m_references.clearAndDeallocate(hkContainerHeapAllocator::get());
        }
    };

    struct Node {
        unsigned int m_vertexIndex;   // +0x00
        unsigned int m_pad04;         // +0x04
        hkArray<Edge> m_edges;        // +0x08

        ~Node();
    };
}

hkGeometryUtils::Node::~Node()
{
    Edge* edges = m_edges.m_data;
    for (int i = m_edges.m_size - 1; i >= 0; --i)
        edges[i].clear();
    m_edges.clearAndDeallocate(hkContainerHeapAllocator::get());
}
}   // namespace f4m_141836620

// @f4 0x141836720
// hkGeometryUtils::Node::Edge::operator delete   hkgeometryutils.h:156
namespace f4m_141836730 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void Node_Edge_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x38));
  }
  return;
}
}   // namespace f4m_141836730

// @f4 0x141836760
// hkGeometryUtils::Node::operator delete   hkgeometryutils.h:138
namespace f4m_141836770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkGeometryUtils_Node_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141836770

// @f4 0x141836930
// hkArray<hkGeometryUtils::Node::Triangle,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141836940 {
class hkMemoryAllocator;

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

namespace hkGeometryUtils
{
struct Node
{
    struct Triangle
    {
        int m_indices[3];
        int m_edgeIds[3];
    };
};
}

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

namespace hkArrayUtilHelpers
{
template <typename T>
inline void copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
    {
        dst[i] = src[i];
    }
}

template <typename T>
inline void constructWithArray(T* t, int n, const T* tcopy)
{
    for (int i = 0; i < n; ++i)
    {
        new (t + i) T(tcopy[i]);
    }
}
}

typedef hkArray<hkGeometryUtils::Node::Triangle, hkContainerHeapAllocator> TriangleArray;

// src: PC_PDB_2019 0x141836940
template <>
TriangleArray& TriangleArray::operator=(const TriangleArray& a)
{
    const int newSize = a.getSize();
    const int copiedSize = (newSize > m_size) ? m_size : newSize;

    _reserve(hkContainerHeapAllocator::get(), newSize);

    hkArrayUtilHelpers::copy(m_data, a.m_data, copiedSize);
    hkArrayUtilHelpers::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);

    m_size = newSize;
    return *this;
}
}   // namespace f4m_141836940

// @f4 0x141836b30
// hkGeometryUtils::Node::Edge::`scalar deleting destructor'
namespace f4m_141836b40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void Node_Edge_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141836b40(void* self, uint32_t flags) {
    Node_Edge_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x38);
    }
    return self;
}
}   // namespace f4m_141836b40

// @f4 0x141836b80
// hkGeometryUtils::Node::`scalar deleting destructor'
namespace f4m_141836b90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkGeometryUtils_Node_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141836b90(void* self, uint32_t flags) {
    hkGeometryUtils_Node_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141836b90

// @f4 0x141836bd0
// hkArrayBase<hk1AxisSweep::AabbInt>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141836be0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141836be0)

struct hkMemoryAllocator_141836be0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141836be0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141836be0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141836be0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141836be0<Elem_141836be0>;
}   // namespace f4m_141836be0

// @f4 0x141836d30
// hkArrayBase<hkGeometryUtils::Node>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141836d40 {
// src: PC_PDB_2019 0x141836d40
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void destroy();
};

namespace hkGeometryUtils
{
	class Node
	{
	public:
		~Node();

		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141836d40
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkGeometryUtils::Node>;
}   // namespace f4m_141836d40

// @f4 0x141836dc0
// hkArrayBase<hkGeometryUtils::Node::Triangle>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141836dd0 {
// src: PC_PDB_2019 0x141836dd0

struct hkMemoryAllocator_141836dd0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141836dd0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141836dd0(hkArrayBase_141836dd0* self, hkMemoryAllocator_141836dd0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141836dd0

// @f4 0x141836e10
// hkArrayBase<weldVerticesVirtualNs::VertexRef>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141836e20 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141836e20)

struct hkMemoryAllocator_141836e20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141836e20 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141836e20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141836e20& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141836e20<Elem_141836e20>;
}   // namespace f4m_141836e20

// @f4 0x141836e70
// hkArrayBase<triInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141836e80 {
// src: PC_PDB_2019 0x141836e80

// One triangle of a Havok geometry: three vertex indices and a flag word.
struct triInfo
{
    int m_vertexIndex[3];
    int m_flags;
};

class hkMemoryAllocator
{
public:
    virtual void vtable00() = 0;
    virtual void vtable08() = 0;
    virtual void vtable10() = 0;
    virtual void vtable18() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;

    if (m_capacityAndFlags >= 0)
    {
        alloc.blockFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    }

    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template class hkArrayBase<triInfo>;
}   // namespace f4m_141836e80

// @f4 0x141836ed0
// hkArrayBase<hkGeometryUtils::Node::Edge>::_pushBack   hkarray.inl:274
namespace f4m_141836ee0 {
struct ItemArray_141837cd0;

struct Item_141836ee0
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
};

struct ItemArray_141836ee0
{
    Item_141836ee0* data;       
    int32_t size;               
    uint32_t capacityBits;      
};
void hkArrayUtil_reserveMore(void*,ItemArray_141837cd0*,int);
void Node_Edge_ctor(void*,void*);

void hkArrayBase_pushBack(ItemArray_141836ee0* array, void* owner, const Item_141836ee0* source)
{
    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if (array->size == (int32_t)capacity)
        hkArrayUtil_reserveMore(owner, (ItemArray_141837cd0*)array, 0x38);

    Item_141836ee0* slot = array->data + array->size;
    if (slot != 0)
        Node_Edge_ctor((void*)slot, (void*)source);

    array->size++;
}
}   // namespace f4m_141836ee0

// @f4 0x141836f30
// hkArrayBase<hkGeometryUtils::Node>::_pushBack   hkarray.inl:274
namespace f4m_141836f40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

void* hkArrayUtil_reserveMore(void*, Object*, int);
void* hkGeometryUtils_Node_ctor(void*, void*);

void hkArrayBase_pushBack_2(Object* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        hkGeometryUtils_Node_ctor((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24, apArg3);
    }
    ++apArg1->m8;
}
}   // namespace f4m_141836f40

// @f4 0x141836f90
// hkArrayBase<hkGeometryUtils::Node::Triangle>::_pushBack   hkarray.inl:274
namespace f4m_141836fa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_pushBack_3(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        sub->m0 = apArg3->m0;
        sub->m4 = apArg3->m4;
        sub->m8 = apArg3->m8;
        sub->mc = apArg3->mc;
        sub->m10 = apArg3->m10;
        sub->m14 = apArg3->m14;
    }
    ++apArg1->m8;
}
}   // namespace f4m_141836fa0

// @f4 0x141837010
// hkArrayBase<hkGeometry::Triangle>::_pushBack   hkarray.inl:274
namespace f4m_141837020 {
namespace hkGeometry
{
// One triangle: four 32-bit indices/ids. // src: PDB 1.10.155
struct Triangle
{
    int m_a;
    int m_b;
    int m_c;
    int m_material;
};
}

// An allocator object; its first member is the vtable pointer. // src: PDB 1.10.155
struct hkMemoryAllocator
{
    void* vtable;
};

// hkArrayUtil::_reserveMore // src: PDB 1.10.155
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, const void** data, int elementSize);

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

// hkArrayBase<hkGeometry::Triangle>::_pushBack  // src: PC_PDB_2019 0x141837020
template <>
void hkArrayBase<hkGeometry::Triangle>::_pushBack(hkMemoryAllocator& alloc, const hkGeometry::Triangle& t)
{
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil_reserveMore(alloc, (const void**)&m_data, sizeof(hkGeometry::Triangle));

    hkGeometry::Triangle* slot = &m_data[m_size];
    slot->m_a = t.m_a;
    slot->m_b = t.m_b;
    slot->m_c = t.m_c;
    slot->m_material = t.m_material;
    ++m_size;
}
}   // namespace f4m_141837020

// @f4 0x141837070
// hkArrayBase<hkGeometryUtils::Node::Edge>::_reserve   hkarray.inl:76
namespace f4m_141837080 {
struct HashSlot_141837080
{
    uint32_t value;
};

struct HashTable_141837080
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141837080* slot, void* key, HashTable_141837080* table, int capacity, int mode);

HashSlot_141837080* hkArrayBase_reserve(HashTable_141837080* table, HashSlot_141837080* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x38);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141837080

// @f4 0x1418370c0
// hkArrayBase<hkGeometryUtils::Node::Triangle>::_reserve   hkarray.inl:76
namespace f4m_1418370d0 {
struct HashSlot_141837080;
struct HashTable_141837080;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141837080*,void*,HashTable_141837080*,int,int);

HashSlot* hkArrayBase_reserve_2(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141837080*)slot, key, (HashTable_141837080*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418370d0

// @f4 0x141837380
// hkArrayBase<hkGeometryUtils::Node>::clear   hkarray.inl:90
namespace f4m_141837390 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h, hkArray.inl, hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x141837390 (hkArrayBase<hkGeometryUtils::Node>::clear), 0x141836620 (Node's destructor)
// src: PDB 1.10.155 (the layout of hkArrayBase)
namespace hkGeometryUtils
{
    struct Node
    {
        ~Node();

        uint8_t unknown000[0x18];
    };
}

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, hkTrait::TypeIsClass());
        m_size = 0;
    }

    T* m_data;
    int m_size;
};

template void hkArrayBase<hkGeometryUtils::Node>::clear();
}   // namespace f4m_141837390

// @f4 0x141837400
// hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141837410 {
// src: PC_PDB_2019 0x140060630 (twin 0x141837410)

struct hkMemoryAllocator_141837410 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141837410 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141837410 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141837410*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141837410<Elem_141837410>;
}   // namespace f4m_141837410

// @f4 0x141837460
// hkArray<hkGeometryUtils::Node::Edge,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141837470 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

template <typename T>
struct hkArrayBase
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
struct hkArray : hkArrayBase<T>
{
    ~hkArray() throw()
    {
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(this->m_data, (this->m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T));
        }
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    void clearAndDeallocate();
};

namespace hkGeometryUtils {
struct Node {
    struct Edge {
        char data[8];
        hkArray<char[24], hkContainerHeapAllocator> first;
        hkArray<int, hkContainerHeapAllocator> second;
        char tail[16];
    };
};
}

// src: PC_PDB_2019 0x141837470
template <>
void hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>::clearAndDeallocate()
{
    hkGeometryUtils::Node::Edge* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Edge();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkGeometryUtils::Node::Edge));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141837470

// @f4 0x141837560
// hkArray<hkGeometryUtils::Node,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141837570 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
template <typename T, typename Allocator>
class hkArray {
public:
    void clearAndDeallocate();
    void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
namespace hkGeometryUtils { struct Node { ~Node(); uint64_t m_a, m_b, m_c; }; }

// src: PC_PDB_2019 0x141837570
template <>
void hkArray<hkGeometryUtils::Node, hkContainerTempAllocator>::clearAndDeallocate() {
    clear();
    releaseMemory();
}
}   // namespace f4m_141837570

// @f4 0x1418375e0
// hkArray<hkGeometryUtils::Node::Triangle,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418375f0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418375f0)

struct hkMemoryAllocator_1418375f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418375f0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1418375f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418375f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418375f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418375f0<Elem_1418375f0>;
}   // namespace f4m_1418375f0

// @f4 0x141837640
// hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141837650 {
// src: PC_PDB_2019 0x140060630 (twin 0x141837650)

struct hkMemoryAllocator_141837650 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141837650 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141837650 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141837650*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141837650<Elem_141837650>;
}   // namespace f4m_141837650

// @f4 0x1418376a0
// hkArray<triInfo,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418376b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418376b0)

struct hkMemoryAllocator_1418376b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1418376b0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1418376b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418376b0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418376b0<Elem_1418376b0>;
}   // namespace f4m_1418376b0

// @f4 0x141837700
// hkArrayBase<hkGeometryUtils::Node::Edge>::copy   hkarray.inl:99
namespace f4m_141837710 {
// addr: 0x141837710
// src: reasoned from callee symbol (element copy-assignment loop)

struct Edge_141837710
{
    uint8_t unk00[0x38];
};

void Node_Edge_op_assign(Edge_141837710* dst, const Edge_141837710* src);

void hkArrayBase_copy(Edge_141837710* dst, const Edge_141837710* src, int n)
{
    for (int i = 0; i < n; i++)
    {
        Node_Edge_op_assign(&dst[i], &src[i]);
    }
}
}   // namespace f4m_141837710

// @f4 0x141837920
// hkArrayBase<hkGeometryUtils::Node::Triangle>::copyFromArray   hkarray.inl:137
namespace f4m_141837930 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

struct hkGeometryUtils {
    struct Node {
        struct Triangle {
            uint32_t unk00;
            uint32_t unk04;
            uint32_t unk08;
            uint32_t unk0c;
            uint32_t unk10;
            uint32_t unk14;
        };
    };
};

// src: PC_PDB_2019 0x141837930
template <>
hkArrayBase<hkGeometryUtils::Node::Triangle>&
hkArrayBase<hkGeometryUtils::Node::Triangle>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkGeometryUtils::Node::Triangle>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkGeometryUtils::Node::Triangle));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141837930

// @f4 0x141837b80
// hkArray<hkGeometryUtils::Node::Edge,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141837b90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);
void Node_Edge_ctor(void*, void*);

void hkArray_pushBack(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x38);
    }
    if (((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x38)) != 0)
    {
        Node_Edge_ctor((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x38), apArg2);
    }
    ++apArg1->m8;
}
}   // namespace f4m_141837b90

// @f4 0x141837be0
// hkArray<hkGeometryUtils::Node,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_141837bf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);
void hkGeometryUtils_Node_ctor(void*, void*);

void hkArray_pushBack_2(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerTempAllocator_s_alloc, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        hkGeometryUtils_Node_ctor((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24, apArg2);
    }
    ++apArg1->m8;
}
}   // namespace f4m_141837bf0

// @f4 0x141837c40
// hkArray<hkGeometryUtils::Node::Triangle,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141837c50 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void pushBack(const T& e) {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        ::new (this->m_data + this->m_size) T(e);
        this->m_size++;
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkGeometryUtils { struct Node { struct Triangle { int m_a, m_b, m_c, m_d, m_e, m_f; }; }; }
typedef hkGeometryUtils::Node::Triangle GTri;

// src: PC_PDB_2019 0x141837c50
template void hkArray<GTri, hkContainerHeapAllocator>::pushBack(const GTri& e);
}   // namespace f4m_141837c50

// @f4 0x141837cc0
// hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141837cd0 {
struct Item_141837cd0
{
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct ItemArray_141837cd0
{
    Item_141837cd0* data;   
    int32_t size;           
    uint32_t capacity;      
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, ItemArray_141837cd0*, int);

void hkArray_pushBack_3(ItemArray_141837cd0* array, const Item_141837cd0* item)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x10);

    Item_141837cd0* slot = array->data + array->size;
    slot->unk00 = item->unk00;
    slot->unk04 = item->unk04;
    slot->unk08 = item->unk08;
    slot->unk0c = item->unk0c;

    ++array->size;
}
}   // namespace f4m_141837cd0

// @f4 0x141837dc0
// hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141837dd0 {
void hkArray_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141837dd0

// @f4 0x141837df0
// hkArray<hkVector4f,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141837e00 {
void hkArray_swap_2(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141837e00
