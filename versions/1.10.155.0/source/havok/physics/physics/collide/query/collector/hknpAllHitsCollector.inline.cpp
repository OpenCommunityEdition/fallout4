// The inline functions and templates of headers that the original's compiler wrote out for hknpAllHitsCollector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"

template void hkArrayUtil::constructWithCopy<hknpCollisionResult>(hknpCollisionResult *, int, hknpCollisionResult const &, hkTrait::TraitBool<0>);
template hknpCollisionResult const * hkAddByteOffsetConst<hknpCollisionResult>(hknpCollisionResult const *, __int64);
template void hkAlgorithm::quickSort<hknpCollisionResult>(hknpCollisionResult *, int);
template void hkAlgorithm::quickSort<hknpCollisionResult, hkAlgorithm::less<hknpCollisionResult>>(hknpCollisionResult *, int, hkAlgorithm::less<hknpCollisionResult>);
template unsigned int hkAlgorithm::less<hknpCollisionResult>::operator()(hknpCollisionResult const &, hknpCollisionResult const &);
template void hkArrayBase<hknpCollisionResult>::_pushBack(hkMemoryAllocator &, hknpCollisionResult const &);
template hknpCollisionResult * hkArrayBase<hknpCollisionResult>::begin();
template void hkArray<hknpCollisionResult, hkContainerHeapAllocator>::pushBack(hknpCollisionResult const &);
