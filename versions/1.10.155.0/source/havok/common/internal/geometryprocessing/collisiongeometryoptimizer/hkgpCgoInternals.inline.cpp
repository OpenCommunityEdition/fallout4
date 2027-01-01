// The inline functions and templates of headers that the original's compiler wrote out for hkgpCgoInternals.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgo.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkgpCgo::ClusterData>(hkgpCgo::ClusterData *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::quickSort<int>(int *, int);
template void hkAlgorithm::quickSort<int, hkAlgorithm::less<int>>(int *, int, hkAlgorithm::less<int>);
template void hkAlgorithm::quickSort<float>(float *, int);
template void hkAlgorithm::quickSort<float, hkAlgorithm::less<float>>(float *, int, hkAlgorithm::less<float>);
template void hkAlgorithm::quickSort<hkgpCgo::ClusterData>(hkgpCgo::ClusterData *, int);
template void hkAlgorithm::quickSort<hkgpCgo::ClusterData, hkAlgorithm::less<hkgpCgo::ClusterData>>(hkgpCgo::ClusterData *, int, hkAlgorithm::less<hkgpCgo::ClusterData>);
template void hkAlgorithm::quickSortRecursive<int, hkAlgorithm::less<int>>(int *, int, int, hkAlgorithm::less<int>);
template void hkAlgorithm::quickSortRecursive<float, hkAlgorithm::less<float>>(float *, int, int, hkAlgorithm::less<float>);
template hkInplaceArray<float, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<float, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkgpIndexedMeshDefinitions::Triangle *const & hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::operator[](int) const;
template hkgpCgo::ClusterData & hkArrayBase<hkgpCgo::ClusterData>::operator[](int);
template unsigned int hkAlgorithm::less<int>::operator()(int const &, int const &);
template unsigned int hkAlgorithm::less<float>::operator()(float const &, float const &);
template hkResult hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::_reserve(hkMemoryAllocator &, int);
template hkgpCgo::ClusterData * hkArrayBase<hkgpCgo::ClusterData>::begin();
template int hkArrayBase<hkgpCgo::ClusterData>::getSize() const;
template void hkArrayBase<hkgpCgo::ClusterData>::removeAtAndCopy(int);
template hkResult hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>::reserve(int);
template void hkArray<int, hkContainerHeapAllocator>::swap(hkArray<int, hkContainerHeapAllocator> &);
