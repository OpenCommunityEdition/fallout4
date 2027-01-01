// The inline functions and templates of headers that the original's compiler wrote out for hclLocalRangeSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclLocalRangeConstraintSet;
#endif

#ifdef BETAVERSION
#include "havok/cloth/cloth/constraint/localrange/hcllocalrangeconstraintset.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::construct<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>>(hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hclLocalRangeConstraintSet::LocalConstraint>(hclLocalRangeConstraintSet::LocalConstraint *, int, hclLocalRangeConstraintSet::LocalConstraint const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclLocalRangeConstraintSet::LocalConstraint>(hclLocalRangeConstraintSet::LocalConstraint *, int, hclLocalRangeConstraintSet::LocalConstraint const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>>(hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template hclLocalRangeConstraintSet::LocalConstraint const * hkAddByteOffsetConst<hclLocalRangeConstraintSet::LocalConstraint>(hclLocalRangeConstraintSet::LocalConstraint const *, __int64);
template void hkAlgorithm::quickSort<hclLocalRangeConstraintSet::LocalConstraint, hkBool (*)(hclLocalRangeConstraintSet::LocalConstraint const &, hclLocalRangeConstraintSet::LocalConstraint const &)>(hclLocalRangeConstraintSet::LocalConstraint *, int, hkBool (*)(hclLocalRangeConstraintSet::LocalConstraint const &, hclLocalRangeConstraintSet::LocalConstraint const &));
template hkArray<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>>::hkArrayBase();
template hkArray<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>>::~hkArrayBase();
template void hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::operator delete(void *, unsigned __int64);
template hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator> & hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>::operator=(hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator> const &);
template hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator> & hkArrayBase<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>>::operator[](int);
template void hkArrayBase<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::_pushBack(hkMemoryAllocator &, hclLocalRangeConstraintSet::LocalConstraint const &);
template hkResult hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template hclLocalRangeConstraintSet::LocalConstraint * hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::begin();
template void hkArrayBase<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>>::clear();
template void hkArray<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::copy(hclLocalRangeConstraintSet::LocalConstraint *, hclLocalRangeConstraintSet::LocalConstraint const *, int);
template hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint> & hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>>::getCapacity() const;
template void hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>::pushBack(hclLocalRangeConstraintSet::LocalConstraint const &);
template void hkArray<hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
#endif
