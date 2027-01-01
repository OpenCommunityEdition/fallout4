// The inline functions and templates of headers that the original's compiler wrote out for hkaPose.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/types/hktrait.h"
#endif

template hkResult hkArrayBase<float>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArray<float, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<float, hkContainerHeapAllocator>::setSize(int, float const &);

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<float>(float *, int, float const &, hkTrait::TraitBool<1>);
template void hkArrayBase<float>::_setSize(hkMemoryAllocator &, int, float const &);
#endif
