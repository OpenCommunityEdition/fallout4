#pragma once
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/physics2012/internal/collide/bvcompressedmesh/hkpbvcompressedmeshshapeinternals.h"

struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkpBvCompressedMeshShapeTreeDataRun;
template <class T, class U, int V, int W> struct hkcdStaticMeshTreeCommonConfig;
template <class T, class U> class hkArray;

struct hkpBvCompressedMeshShapeGc : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hkpBvCompressedMeshShapeTreeDataRun>::CustomGeometryConverter {
    hkpBvCompressedMeshShapeGc();
    virtual bool isKeyConvertionAllowed(unsigned int) const;
    virtual void appendCustomPrimitiveToGeometry(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hkpBvCompressedMeshShapeTreeDataRun>::Decoder &, int, hkGeometry &) const;
    const hkArray<unsigned int, hkContainerHeapAllocator> *m_includeKeys;
    const hkArray<unsigned int, hkContainerHeapAllocator> *m_excludeKeys;
};
