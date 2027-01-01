// The inline functions and templates of headers that the original's compiler wrote out for hkgpCgoInternals.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgo.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkgpCgo::ClusterData>(hkgpCgo::ClusterData *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::quickSort<int>(int *, int);
template void hkAlgorithm::quickSort<int, hkAlgorithm::less<int>>(int *, int, hkAlgorithm::less<int>);
template void hkAlgorithm::quickSort<float>(float *, int);
template void hkAlgorithm::quickSort<float, hkAlgorithm::less<float>>(float *, int, hkAlgorithm::less<float>);
template void hkAlgorithm::quickSort<hkgpCgo::ClusterData>(hkgpCgo::ClusterData *, int);
template void hkAlgorithm::quickSort<hkgpCgo::ClusterData, hkAlgorithm::less<hkgpCgo::ClusterData>>(hkgpCgo::ClusterData *, int, hkAlgorithm::less<hkgpCgo::ClusterData>);
template hkInplaceArray<float, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<float, 128, hkContainerHeapAllocator>::~hkInplaceArray<float, 128, hkContainerHeapAllocator>();
template hkgpCgo::ClusterData & hkArrayBase<hkgpCgo::ClusterData>::operator[](int);
template unsigned int hkAlgorithm::less<int>::operator()(int const &, int const &);
template unsigned int hkAlgorithm::less<float>::operator()(float const &, float const &);
template hkgpCgo::ClusterData * hkArrayBase<hkgpCgo::ClusterData>::begin();
template int hkArrayBase<hkgpCgo::ClusterData>::getSize() const;
