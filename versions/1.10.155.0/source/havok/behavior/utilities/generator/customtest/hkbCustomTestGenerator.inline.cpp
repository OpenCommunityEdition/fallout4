// The inline functions and templates of headers that the original's compiler wrote out for hkbCustomTestGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template bool * hkMemoryAllocator::_bufAlloc<bool>(int &);
template void hkMemoryAllocator::_bufFree<signed char>(void *, int);
template void hkMemoryAllocator::_bufFree<hkBool>(void *, int);
template void hkMemoryAllocator::_bufFree<bool>(void *, int);
template hkArray<signed char, hkContainerHeapAllocator>::hkArray<signed char, hkContainerHeapAllocator>();
template hkArray<char const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<bool, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<signed char>::hkArrayBase<signed char>();
template hkArrayBase<char const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<bool>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<signed char, hkContainerHeapAllocator> & hkArray<signed char, hkContainerHeapAllocator>::operator=(hkArray<signed char, hkContainerHeapAllocator> const &);
template hkArray<hkBool, hkContainerHeapAllocator> & hkArray<hkBool, hkContainerHeapAllocator>::operator=(hkArray<hkBool, hkContainerHeapAllocator> const &);
template hkArray<bool, hkContainerHeapAllocator> & hkArray<bool, hkContainerHeapAllocator>::operator=(hkArray<bool, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkbVariableBindingSet>::operator=(hkRefPtr<hkbVariableBindingSet> const &);
template void hkArrayBase<signed char>::copy(signed char *, signed char const *, int);
template void hkArrayBase<hkBool>::copy(hkBool *, hkBool const *, int);
template void hkArrayBase<bool>::copy(bool *, bool const *, int);
template hkArrayBase<signed char> & hkArrayBase<signed char>::copyFromArray(hkMemoryAllocator &, hkArrayBase<signed char> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkBool> & hkArrayBase<hkBool>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkBool> const &, hkTrait::TraitBool<1>);
template hkArrayBase<bool> & hkArrayBase<bool>::copyFromArray(hkMemoryAllocator &, hkArrayBase<bool> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<signed char>::getSize() const;
template int hkArrayBase<hkBool>::getSize() const;
template int hkArrayBase<bool>::getSize() const;
