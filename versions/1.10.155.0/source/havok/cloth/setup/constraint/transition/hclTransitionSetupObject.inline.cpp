// The inline functions and templates of headers that the original's compiler wrote out for hclTransitionSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclTransitionConstraintSet;
#endif

#ifdef BETAVERSION
#include "havok/cloth/cloth/constraint/transition/hcltransitionconstraintset.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::construct<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>>(hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hclTransitionConstraintSet::PerParticle>(hclTransitionConstraintSet::PerParticle *, int, hclTransitionConstraintSet::PerParticle const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclTransitionConstraintSet::PerParticle>(hclTransitionConstraintSet::PerParticle *, int, hclTransitionConstraintSet::PerParticle const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>>(hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template hclTransitionConstraintSet::PerParticle const * hkAddByteOffsetConst<hclTransitionConstraintSet::PerParticle>(hclTransitionConstraintSet::PerParticle const *, __int64);
template void hkAlgorithm::quickSort<hclTransitionConstraintSet::PerParticle, hkBool (*)(hclTransitionConstraintSet::PerParticle const &, hclTransitionConstraintSet::PerParticle const &)>(hclTransitionConstraintSet::PerParticle *, int, hkBool (*)(hclTransitionConstraintSet::PerParticle const &, hclTransitionConstraintSet::PerParticle const &));
template void hkAlgorithm::quickSortRecursive<hclTransitionConstraintSet::PerParticle, hkBool (*)(hclTransitionConstraintSet::PerParticle const &, hclTransitionConstraintSet::PerParticle const &)>(hclTransitionConstraintSet::PerParticle *, int, int, hkBool (*)(hclTransitionConstraintSet::PerParticle const &, hclTransitionConstraintSet::PerParticle const &));
template hkArray<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>>::hkArrayBase();
template hkArray<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>>::~hkArrayBase();
template void hkArrayBase<hclTransitionConstraintSet::PerParticle>::operator delete(void *, unsigned __int64);
template hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator> & hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>::operator=(hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator> const &);
template hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator> & hkArrayBase<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>>::operator[](int);
template void hkArrayBase<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclTransitionConstraintSet::PerParticle>::_pushBack(hkMemoryAllocator &, hclTransitionConstraintSet::PerParticle const &);
template hkResult hkArrayBase<hclTransitionConstraintSet::PerParticle>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template hclTransitionConstraintSet::PerParticle * hkArrayBase<hclTransitionConstraintSet::PerParticle>::begin();
template void hkArrayBase<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>>::clear();
template void hkArray<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hclTransitionConstraintSet::PerParticle>::copy(hclTransitionConstraintSet::PerParticle *, hclTransitionConstraintSet::PerParticle const *, int);
template hkArrayBase<hclTransitionConstraintSet::PerParticle> & hkArrayBase<hclTransitionConstraintSet::PerParticle>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclTransitionConstraintSet::PerParticle> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>>::getCapacity() const;
template void hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>::pushBack(hclTransitionConstraintSet::PerParticle const &);
template void hkArray<hkArray<hclTransitionConstraintSet::PerParticle, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
#endif
