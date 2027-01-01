#pragma once
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"

struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

namespace hkgpIndexedMeshInternals {

class TriangleSortLess {
public:
    unsigned int operator()(const hkgpIndexedMeshDefinitions::Triangle *, const hkgpIndexedMeshDefinitions::Triangle *);
};

struct DefaultEdgeCollapseInterface : public hkgpIndexedMesh::IEdgeCollapse {
    virtual void bind(hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Edge);
    virtual bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *> &, const hkgpIndexedMeshDefinitions::Vertex *, const hkgpIndexedMeshDefinitions::Vertex *);
    virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex *);
    virtual void removeTriangle(hkgpIndexedMeshDefinitions::Triangle *);
};

struct RingCollector {
    RingCollector(hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator> &);
    bool operator()(const hkgpIndexedMeshDefinitions::Edge &);
    void appendTriangle(hkgpIndexedMeshDefinitions::Triangle *);
    hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator> & m_ring;  // 0x0
    int m_cardinality;  // 0x8
};

}  // namespace hkgpIndexedMeshInternals
