// The inline functions and templates of headers that the original's compiler wrote out for hknpCollisionDispatcher.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCollisionDispatcher;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/dispatcher/hknpcollisiondispatcher.h"
#include "havok/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/hknptypes.h"

template hkFixedArray<hknpMaterial const>::hkFixedArray(hknpMaterial const *, int);
template hkPadSpu<hknpMaterial const *>::hkPadSpu(hknpMaterial const *);
template hknpMaterial const & hkFixedArray<hknpMaterial const>::operator[](int);
template hkResult hkArrayBase<hknpCollisionCacheRange>::_reserveExactly(hkMemoryAllocator &, int);
template hknpMaterial const * hkArrayBase<hknpMaterial>::begin() const;
template hknpCollisionCacheRange * hkArrayBase<hknpCollisionCacheRange>::expandByUnchecked(int);
template hkResult hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::reserveExactly(int);
template void hkFlags<void, int>::setAll(int);
