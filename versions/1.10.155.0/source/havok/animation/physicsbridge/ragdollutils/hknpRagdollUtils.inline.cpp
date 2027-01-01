// The inline functions and templates of headers that the original's compiler wrote out for hknpRagdollUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaBone;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hkaBone>(hkaBone *, int, hkTrait::TraitBool<0>);
template short & hkArrayBase<short>::_expandOne(hkMemoryAllocator &);
template hkaBone & hkArrayBase<hkaBone>::_expandOne(hkMemoryAllocator &);
template short & hkArray<short, hkContainerHeapAllocator>::expandOne();
template hkaBone & hkArray<hkaBone, hkContainerHeapAllocator>::expandOne();
