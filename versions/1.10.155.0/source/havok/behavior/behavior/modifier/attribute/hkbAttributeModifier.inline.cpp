// The inline functions and templates of headers that the original's compiler wrote out for hkbAttributeModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbAttributeModifier;
class __declspec(dllexport) hkbBehaviorGraph;

#include "havok/behavior/behavior/modifier/attribute/hkbattributemodifier.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithArray<hkbAttributeModifier::Assignment>(hkbAttributeModifier::Assignment *, int, hkbAttributeModifier::Assignment const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbAttributeModifier::Assignment>(hkbAttributeModifier::Assignment *, int, hkTrait::TraitBool<0>);
template hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>::hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>();
template hkArrayBase<hkbAttributeModifier::Assignment>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbAttributeModifier::Assignment>::hkArrayBase<hkbAttributeModifier::Assignment>();
template hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>::~hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>();
template hkArrayBase<hkbAttributeModifier::Assignment>::~hkArrayBase<hkbAttributeModifier::Assignment>();
template hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator> & hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>::operator=(hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator> const &);
template hkbAttributeModifier::Assignment const & hkArrayBase<hkbAttributeModifier::Assignment>::operator[](int) const;
template void hkArrayBase<hkbAttributeModifier::Assignment>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkbAttributeModifier::Assignment>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbAttributeModifier::Assignment>::clear();
template void hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkbAttributeModifier::Assignment>::copy(hkbAttributeModifier::Assignment *, hkbAttributeModifier::Assignment const *, int);
template hkArrayBase<hkbAttributeModifier::Assignment> & hkArrayBase<hkbAttributeModifier::Assignment>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbAttributeModifier::Assignment> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkbAttributeModifier::Assignment>::getCapacity() const;
template int hkArrayBase<hkbAttributeModifier::Assignment>::getSize() const;
