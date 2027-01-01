// The inline functions and templates of headers that the original's compiler wrote out for hkbHandIkControlsModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbHandIkControlsModifier;

#include "havok/behavior/behavior/modifier/handik/hkbhandikcontrolsmodifier.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithArray<hkbHandIkControlsModifier::Hand>(hkbHandIkControlsModifier::Hand *, int, hkbHandIkControlsModifier::Hand const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbHandIkControlsModifier::Hand>(hkbHandIkControlsModifier::Hand *, int, hkTrait::TraitBool<0>);
template hkArray<hkbHandIkControlsModifier::Hand, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbHandIkControlsModifier::Hand, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbHandIkControlsModifier::Hand>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbHandIkControlsModifier::Hand>::hkArrayBase();
template hkArray<hkbHandIkControlsModifier::Hand, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbHandIkControlsModifier::Hand>::~hkArrayBase();
template hkArray<hkbHandIkControlsModifier::Hand, hkContainerHeapAllocator> & hkArray<hkbHandIkControlsModifier::Hand, hkContainerHeapAllocator>::operator=(hkArray<hkbHandIkControlsModifier::Hand, hkContainerHeapAllocator> const &);
template hkbHandIkControlsModifier::Hand & hkArrayBase<hkbHandIkControlsModifier::Hand>::operator[](int);
template hkbHandIkControlsModifier::Hand const & hkArrayBase<hkbHandIkControlsModifier::Hand>::operator[](int) const;
template void hkArrayBase<hkbHandIkControlsModifier::Hand>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkbHandIkControlsModifier::Hand>::_reserve(hkMemoryAllocator &, int);
template bool * hkFixedArray<bool>::begin();
template void hkArrayBase<hkbHandIkControlsModifier::Hand>::clear();
template void hkArray<hkbHandIkControlsModifier::Hand, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkbHandIkControlsModifier::Hand>::copy(hkbHandIkControlsModifier::Hand *, hkbHandIkControlsModifier::Hand const *, int);
template hkArrayBase<hkbHandIkControlsModifier::Hand> & hkArrayBase<hkbHandIkControlsModifier::Hand>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbHandIkControlsModifier::Hand> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkbHandIkControlsModifier::Hand>::getCapacity() const;
template int hkArrayBase<hkbHandIkControlsModifier::Hand>::getSize() const;
