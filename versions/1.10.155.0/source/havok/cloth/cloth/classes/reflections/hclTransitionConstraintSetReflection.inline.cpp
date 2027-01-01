// The inline functions and templates of headers that the original's compiler wrote out for hclTransitionConstraintSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclTransitionConstraintSet;

#include "havok/cloth/cloth/constraint/transition/hcltransitionconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclTransitionConstraintSet::PerParticle>(hclTransitionConstraintSet::PerParticle *, int, hkTrait::TraitBool<0>);
template hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclTransitionConstraintSet::PerParticle>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclTransitionConstraintSet::PerParticle>::~hkArrayBase();
template void hkArrayBase<hclTransitionConstraintSet::PerParticle>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclTransitionConstraintSet::PerParticle>::clear();
template void hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclTransitionConstraintSet::PerParticle>::getCapacity() const;
