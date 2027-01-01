#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkVector4f;
struct hkGeometry;

class hkGeometryMatchingUtils {
public:
    struct Geometry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Geometry);
        Geometry(const hkGeometry *);
        Geometry();
        const hkVector4f *m_vertices;
        int m_vertexStride;
        int m_numVertices;
        const int *m_triangleIndices;
        int m_triangleIndexStride;
        int m_numTriangles;
    };
    struct TriangleMap {
        struct Hit {
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Hit);
            unsigned short m_geometryIndex;
            unsigned char m_indexOffset;
            int m_triangleIndex;
            bool m_flippedWinding;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TriangleMap);
        const TriangleMap::Hit &getBestMatchingTriangle(int, int) const;
        hkInplaceArray<unsigned int, 16, hkContainerHeapAllocator> m_startIndexPerGeometry;
        hkInplaceArray<TriangleMap::Hit, 128, hkContainerHeapAllocator> m_foundReferenceTriangle;
    };
    struct FullMap {
        struct VertexHit {
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VertexHit);
            VertexHit();
            bool m_gotHit;
            unsigned short m_geometryIndex;
            unsigned int m_triangleIndex;
            unsigned char m_trianglePos;
        };
        struct VertexTriangleEntry {
            VertexTriangleEntry();
            int m_triangleIndex;
            unsigned char m_trianglePos;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(FullMap);
        void getBestMatchingVertex(int, int, FullMap::VertexHit &) const;
        const FullMap::VertexTriangleEntry &_getSearchTriangleForSearchVertex(int, int) const;
        TriangleMap m_triangleMap;
        hkInplaceArray<unsigned int, 16, hkContainerHeapAllocator> m_startEntryPerGeometry;
        hkArray<FullMap::VertexTriangleEntry, hkContainerHeapAllocator> m_searchTrianglePerSearchVertex;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkGeometryMatchingUtils);
    static void matchTriangles(const hkArray<Geometry, hkContainerHeapAllocator> &, const hkArray<Geometry, hkContainerHeapAllocator> &, float, TriangleMap &);
    static void matchGeometries(const hkArray<Geometry, hkContainerHeapAllocator> &, const hkArray<Geometry, hkContainerHeapAllocator> &, float, FullMap &);
};
