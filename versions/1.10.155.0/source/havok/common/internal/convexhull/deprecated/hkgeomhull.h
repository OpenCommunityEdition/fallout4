#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/internal/convexhull/deprecated/hkgeomedge.h"

class hkBool;
class hkVector4f;

class hkGeomHull {
public:
    struct WrappingEdge {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WrappingEdge);
        unsigned short m_index[2];
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkGeomHull);
    hkGeomHull();
    void initializeWithVertex(int);
    void initializeWithEdge(int, int);
    void initializeWithTriangle(int, int, int);
    hkBool isValidTopology();
    void visitAllNextAndMirrorEdges(hkGeomEdge *);
    hkVector4f *m_vertexBase;
    hkInplaceArray<hkGeomEdge, 128, hkContainerHeapAllocator> m_edges;
};
