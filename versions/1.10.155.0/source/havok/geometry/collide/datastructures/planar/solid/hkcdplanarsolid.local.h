#pragma once
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"

struct hkContainerHeapAllocator;
namespace hkcdBspImpl { struct MatPoly; struct StackEntry; }
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; }

namespace hkcdBspImpl {

struct StackEntry {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> * m_planeIds;  // 0x0
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> * m_polygonIds;  // 0x8
    int m_numPlaneIds;  // 0x10
    int m_numPolygonIds;  // 0x14
    int m_isLeftChild;  // 0x18
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> m_parentNodeId;  // 0x1c
};

class Stack {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void pop(hkcdBspImpl::StackEntry &);
    void push(const hkcdBspImpl::StackEntry &);
    bool isEmpty() const;
protected:
    hkArray<int, hkContainerHeapAllocator> m_storage;  // 0x0
};

enum PolyId {
    POLYS_IN,
    POLYS_ON,
    POLYS_OUT,
};

struct Job {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void setClassify(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, const hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> (&)[3]);
    void setMerge(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>);
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> & input();
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> & output();
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> m_nodeId;  // 0x0
    hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> m_arrays[4];  // 0x4
};

struct MatPoly {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static unsigned int less(const hkcdBspImpl::MatPoly &, const hkcdBspImpl::MatPoly &);
    unsigned int m_matId;  // 0x0
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_polyId;  // 0x4
};

}  // namespace hkcdBspImpl
