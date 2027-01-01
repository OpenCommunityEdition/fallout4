// The inline functions and templates of headers that the original's compiler wrote out for hkGeomConvexHullBuilder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template unsigned int hkVector4fComparison::allAreSet<3>() const;
template hkInplaceArray<int, 3, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<int, 3, hkContainerHeapAllocator>::~hkInplaceArray<int, 3, hkContainerHeapAllocator>();
template void hkArrayBase<int>::setSizeUnchecked(int);
#endif
