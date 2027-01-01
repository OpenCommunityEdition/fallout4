// The inline functions and templates of headers that the original's compiler wrote out for hkpCompressedMeshShapeBuilder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::constructWithArray<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkGeometry::Triangle const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkGeometry::Triangle const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpIndexedMesh::EdgeMatch>(hkgpIndexedMesh::EdgeMatch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpIndexedMesh::SetInfos>(hkgpIndexedMesh::SetInfos *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<int, hkContainerHeapAllocator>>(hkArray<int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>(hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template hkArray<int, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
#endif
