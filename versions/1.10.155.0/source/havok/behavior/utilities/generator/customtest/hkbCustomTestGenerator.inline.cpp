// The inline functions and templates of headers that the original's compiler wrote out for hkbCustomTestGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkbBindable ** hkMemoryAllocator::_bufAlloc<hkbBindable *>(int &);
template hkbCustomIdSelector ** hkMemoryAllocator::_bufAlloc<hkbCustomIdSelector *>(int &);
template bool * hkMemoryAllocator::_bufAlloc<bool>(int &);
template void hkMemoryAllocator::_bufFree<signed char>(void *, int);
template void hkMemoryAllocator::_bufFree<hkbBindable *>(void *, int);
template void hkMemoryAllocator::_bufFree<hkbCustomIdSelector *>(void *, int);
template void hkMemoryAllocator::_bufFree<hkBool>(void *, int);
template void hkMemoryAllocator::_bufFree<bool>(void *, int);
template void hkArrayUtil::constructWithArray<hkRefPtr<hkbCustomIdSelector>>(hkRefPtr<hkbCustomIdSelector> *, int, hkRefPtr<hkbCustomIdSelector> const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkRefPtr<hkbModifier>>(hkRefPtr<hkbModifier> *, int, hkRefPtr<hkbModifier> const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbCustomIdSelector *>(hkbCustomIdSelector **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRefPtr<hkbCustomIdSelector>>(hkRefPtr<hkbCustomIdSelector> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkbModifier>>(hkRefPtr<hkbModifier> *, int, hkTrait::TraitBool<0>);
template hkArray<signed char, hkContainerHeapAllocator>::hkArray<signed char, hkContainerHeapAllocator>();
template hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator>::hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator>();
template hkArray<char const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>();
template hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>();
template hkArray<bool, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<signed char>::hkArrayBase<signed char>();
template hkArrayBase<hkbCustomIdSelector *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbCustomIdSelector *>::hkArrayBase<hkbCustomIdSelector *>();
template hkArrayBase<char const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::hkArrayBase<hkRefPtr<hkbCustomIdSelector>>();
template hkArrayBase<hkRefPtr<hkbModifier>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkbModifier>>::hkArrayBase<hkRefPtr<hkbModifier>>();
template hkArrayBase<bool>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator>::~hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator>();
template hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>();
template hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>();
template hkArrayBase<hkbCustomIdSelector *>::~hkArrayBase<hkbCustomIdSelector *>();
template hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::~hkArrayBase<hkRefPtr<hkbCustomIdSelector>>();
template hkArrayBase<hkRefPtr<hkbModifier>>::~hkArrayBase<hkRefPtr<hkbModifier>>();
template void hkRefPtr<hkbCustomIdSelector>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkbModifier>::operator delete(void *, unsigned __int64);
template hkArray<signed char, hkContainerHeapAllocator> & hkArray<signed char, hkContainerHeapAllocator>::operator=(hkArray<signed char, hkContainerHeapAllocator> const &);
template hkArray<hkbBindable *, hkContainerHeapAllocator> & hkArray<hkbBindable *, hkContainerHeapAllocator>::operator=(hkArray<hkbBindable *, hkContainerHeapAllocator> const &);
template hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator> & hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator>::operator=(hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator> const &);
template hkArray<hkBool, hkContainerHeapAllocator> & hkArray<hkBool, hkContainerHeapAllocator>::operator=(hkArray<hkBool, hkContainerHeapAllocator> const &);
template hkArray<bool, hkContainerHeapAllocator> & hkArray<bool, hkContainerHeapAllocator>::operator=(hkArray<bool, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkbModifier>::operator=(hkRefPtr<hkbModifier> const &);
template void hkRefPtr<hkbVariableBindingSet>::operator=(hkRefPtr<hkbVariableBindingSet> const &);
template void hkArrayBase<hkbCustomIdSelector *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkbModifier>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkRefPtr<hkbModifier>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbCustomIdSelector *>::clear();
template void hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::clear();
template void hkArrayBase<hkRefPtr<hkbModifier>>::clear();
template void hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<signed char>::copy(signed char *, signed char const *, int);
template void hkArrayBase<hkbBindable *>::copy(hkbBindable **, hkbBindable *const *, int);
template void hkArrayBase<hkbCustomIdSelector *>::copy(hkbCustomIdSelector **, hkbCustomIdSelector *const *, int);
template void hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::copy(hkRefPtr<hkbCustomIdSelector> *, hkRefPtr<hkbCustomIdSelector> const *, int);
template void hkArrayBase<hkRefPtr<hkbModifier>>::copy(hkRefPtr<hkbModifier> *, hkRefPtr<hkbModifier> const *, int);
template void hkArrayBase<hkBool>::copy(hkBool *, hkBool const *, int);
template void hkArrayBase<bool>::copy(bool *, bool const *, int);
template hkArrayBase<signed char> & hkArrayBase<signed char>::copyFromArray(hkMemoryAllocator &, hkArrayBase<signed char> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkbBindable *> & hkArrayBase<hkbBindable *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbBindable *> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkbCustomIdSelector *> & hkArrayBase<hkbCustomIdSelector *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbCustomIdSelector *> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkBool> & hkArrayBase<hkBool>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkBool> const &, hkTrait::TraitBool<1>);
template hkArrayBase<bool> & hkArrayBase<bool>::copyFromArray(hkMemoryAllocator &, hkArrayBase<bool> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<hkbCustomIdSelector *>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkbModifier>>::getCapacity() const;
template int hkArrayBase<signed char>::getSize() const;
template int hkArrayBase<hkbCustomIdSelector *>::getSize() const;
template int hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::getSize() const;
template int hkArrayBase<hkRefPtr<hkbModifier>>::getSize() const;
template int hkArrayBase<hkBool>::getSize() const;
template int hkArrayBase<bool>::getSize() const;
