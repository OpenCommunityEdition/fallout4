// The inline functions and templates of headers that the original's compiler wrote out for hkbStateMachineInternalState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkMemoryAllocator::_bufFree<unsigned char>(void *, int);
template hkArray<unsigned char, hkContainerHeapAllocator> & hkArray<unsigned char, hkContainerHeapAllocator>::operator=(hkArray<unsigned char, hkContainerHeapAllocator> const &);
template void hkArrayBase<unsigned char>::copy(unsigned char *, unsigned char const *, int);
template hkArrayBase<unsigned char> & hkArrayBase<unsigned char>::copyFromArray(hkMemoryAllocator &, hkArrayBase<unsigned char> const &, hkTrait::TraitBool<1>);
