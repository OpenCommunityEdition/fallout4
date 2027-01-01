// The inline functions and templates of headers that the original's compiler wrote out for hkbFootIkControlsModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbFootIkControlData;
class __declspec(dllexport) hkbFootIkControlsModifier;

#include "havok/behavior/behavior/modifier/footik/hkbfootikcontroldata.h"
#include "havok/behavior/behavior/modifier/footik/hkbfootikcontrolsmodifier.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriver.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkbFootIkControlsModifier::Leg>(hkbFootIkControlsModifier::Leg *, int, hkTrait::TraitBool<0>);
template hkArray<hkbFootIkControlsModifier::Leg, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbFootIkControlsModifier::Leg, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbFootIkControlsModifier::Leg>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbFootIkControlsModifier::Leg>::hkArrayBase();
template hkArray<hkbFootIkControlsModifier::Leg, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbFootIkControlsModifier::Leg>::~hkArrayBase();
template hkbFootIkControlsModifier::Leg & hkArrayBase<hkbFootIkControlsModifier::Leg>::operator[](int);
template hkbFootIkControlsModifier::Leg const & hkArrayBase<hkbFootIkControlsModifier::Leg>::operator[](int) const;
template void hkArrayBase<hkbFootIkControlsModifier::Leg>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkbFootIkControlsModifier::Leg>::_reserve(hkMemoryAllocator &, int);
template hkbFootIkDriver::InternalLegData const * hkArrayBase<hkbFootIkDriver::InternalLegData>::begin() const;
template void hkArrayBase<hkbFootIkControlsModifier::Leg>::clear();
template void hkArray<hkbFootIkControlsModifier::Leg, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbFootIkControlsModifier::Leg>::getCapacity() const;
template int hkArrayBase<hkbFootIkControlsModifier::Leg>::getSize() const;
