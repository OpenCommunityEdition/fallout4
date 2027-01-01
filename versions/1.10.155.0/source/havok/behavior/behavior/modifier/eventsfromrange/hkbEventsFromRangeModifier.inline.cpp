// The inline functions and templates of headers that the original's compiler wrote out for hkbEventsFromRangeModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hkBool>(hkBool *, int, hkTrait::TraitBool<1>);
template hkResult hkArrayBase<hkBool>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkBool>::_setSize(hkMemoryAllocator &, int);
template hkResult hkArray<hkBool, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<hkBool, hkContainerHeapAllocator>::setSize(int);
