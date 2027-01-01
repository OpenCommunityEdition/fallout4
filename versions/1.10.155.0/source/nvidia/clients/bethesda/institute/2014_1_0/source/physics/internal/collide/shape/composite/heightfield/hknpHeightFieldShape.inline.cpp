// The inline functions and templates of headers that the original's compiler wrote out for hknpHeightFieldShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVector4fComparison;
class __declspec(dllexport) hkSimdFloat32;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<unsigned int>(unsigned int *, int, unsigned int const &, hkTrait::TraitBool<1>);
template hkGeometry::Triangle & hkArrayBase<hkGeometry::Triangle>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<unsigned int>::_pushBack(hkMemoryAllocator &, unsigned int const &);
template hkGeometry::Triangle & hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandOne();
template void hkArray<unsigned int, hkContainerHeapAllocator>::pushBack(unsigned int const &);
