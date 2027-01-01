// The inline functions and templates of headers that the original's compiler wrote out for hclAntiPinchConstraintSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclAntiPinchConstraintSet;
class __declspec(dllexport) hclConstraintSet;

#include "havok/cloth/cloth/constraint/antipinch/hclantipinchconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hclAntiPinchConstraintSet::PerParticle>(hclAntiPinchConstraintSet::PerParticle *, int, hkTrait::TraitBool<0>);
template hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hclConstraintSetType, unsigned int>::hkEnum();
template hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::~hkArrayBase();
template void hkEnum<hclConstraintSetType, unsigned int>::operator=(hclConstraintSetType);
template void hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::clear();
template void hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::getCapacity() const;
