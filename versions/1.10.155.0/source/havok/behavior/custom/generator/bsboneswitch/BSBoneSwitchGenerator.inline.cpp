// The inline functions and templates of headers that the original's compiler wrote out for BSBoneSwitchGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<bool>(bool *, int, hkTrait::TraitBool<1>);
template void hkArrayBase<bool>::_setSize(hkMemoryAllocator &, int);
template void hkArray<bool, hkContainerHeapAllocator>::setSize(int);
