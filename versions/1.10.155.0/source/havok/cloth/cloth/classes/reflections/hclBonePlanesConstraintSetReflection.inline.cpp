// The inline functions and templates of headers that the original's compiler wrote out for hclBonePlanesConstraintSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBonePlanesConstraintSet;

#include "havok/cloth/cloth/constraint/boneplanes/hclboneplanesconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclBonePlanesConstraintSet::BonePlane>(hclBonePlanesConstraintSet::BonePlane *, int, hkTrait::TraitBool<0>);
template hkArray<hclBonePlanesConstraintSet::BonePlane, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclBonePlanesConstraintSet::BonePlane, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::~hkArrayBase();
template void hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::clear();
template void hkArray<hclBonePlanesConstraintSet::BonePlane, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::getCapacity() const;
