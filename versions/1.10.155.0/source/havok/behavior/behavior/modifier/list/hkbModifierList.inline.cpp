// The inline functions and templates of headers that the original's compiler wrote out for hkbModifierList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbModifierList;

#include "havok/behavior/behavior/modifier/list/hkbmodifierlist.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkbModifier ** hkMemoryAllocator::_bufAlloc<hkbModifier *>(int &);
template void hkMemoryAllocator::_bufFree<hkbModifier *>(void *, int);
template void hkArrayUtil::constructWithCopy<hkbModifier *>(hkbModifier **, int, hkbModifier *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbModifier *>(hkbModifier **, int, hkTrait::TraitBool<1>);
template hkArray<hkbModifier *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbModifier *, hkContainerHeapAllocator>::hkArray<hkbModifier *, hkContainerHeapAllocator>();
template hkArrayBase<hkbModifier *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbModifier *>::hkArrayBase<hkbModifier *>();
template hkArray<hkbModifier *, hkContainerHeapAllocator>::~hkArray<hkbModifier *, hkContainerHeapAllocator>();
template hkArrayBase<hkbModifier *>::~hkArrayBase<hkbModifier *>();
template hkArray<hkbModifier *, hkContainerHeapAllocator> & hkArray<hkbModifier *, hkContainerHeapAllocator>::operator=(hkArray<hkbModifier *, hkContainerHeapAllocator> const &);
template hkbModifier *& hkArrayBase<hkbModifier *>::operator[](int);
template hkbModifier *const & hkArrayBase<hkbModifier *>::operator[](int) const;
template void hkArrayBase<hkbModifier *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbModifier *>::_pushBack(hkMemoryAllocator &, hkbModifier *const &);
template void hkArrayBase<hkbModifier *>::clear();
template void hkArray<hkbModifier *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkbModifier *>::copy(hkbModifier **, hkbModifier *const *, int);
template hkArrayBase<hkbModifier *> & hkArrayBase<hkbModifier *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbModifier *> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<hkbModifier *>::getCapacity() const;
template int hkArrayBase<hkbModifier *>::getSize() const;
template void hkArray<hkbModifier *, hkContainerHeapAllocator>::pushBack(hkbModifier *const &);
