#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"

struct hkContainerHeapAllocator;
namespace hkcdBspImpl { struct MatPoly; struct StackEntry; }
namespace hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant; }

namespace hkcdBspImpl {

struct StackEntry {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(StackEntry);
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *m_planeIds;
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *m_polygonIds;
    int m_numPlaneIds;
    int m_numPolygonIds;
    int m_isLeftChild;
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> m_parentNodeId;
};

class Stack {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Stack);
    void pop(hkcdBspImpl::StackEntry &);
    void push(const hkcdBspImpl::StackEntry &);
    bool isEmpty() const;
protected:
    hkArray<int, hkContainerHeapAllocator> m_storage;
};

enum PolyId {
    POLYS_IN,
    POLYS_ON,
    POLYS_OUT,
};

struct Job {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Job);
    template <int N>
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> &inputs();
    template <int N>
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> &outputs();
    void setClassify(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, const hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> (&)[3]);
    void setMerge(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>);
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> &input();
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> &output();
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> m_nodeId;
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> m_arrays[4];
};

struct MatPoly {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MatPoly);
    static unsigned int less(const hkcdBspImpl::MatPoly &, const hkcdBspImpl::MatPoly &);
    unsigned int m_matId;
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_polyId;
};

}  // namespace hkcdBspImpl
