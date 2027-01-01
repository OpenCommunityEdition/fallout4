// The inline functions and templates of headers that the original's compiler wrote out for hclSimulateSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template hclConstraintSetType const * hkAddByteOffsetConst<hclConstraintSetType>(hclConstraintSetType const *, __int64);
template hkArray<hclConstraintSetType, hkContainerHeapAllocator>::hkArray<hclConstraintSetType, hkContainerHeapAllocator>();
template hkArrayBase<hclConstraintSetType>::hkArrayBase<hclConstraintSetType>();
template hkArray<hclConstraintSetType, hkContainerHeapAllocator>::~hkArray<hclConstraintSetType, hkContainerHeapAllocator>();
template hkArrayBase<hclConstraintSetType>::~hkArrayBase<hclConstraintSetType>();
template hclConstraintSetType const & hkArrayBase<hclConstraintSetType>::operator[](int) const;
template void hkArrayBase<hclConstraintSetType>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclConstraintSetType>::_pushBack(hkMemoryAllocator &, hclConstraintSetType const &);
template void hkArrayBase<hclConstraintSetType>::clear();
template void hkArray<hclConstraintSetType, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclConstraintSetType>::getCapacity() const;
template int hkArrayBase<hclConstraintSetType>::getSize() const;
template void hkArray<hclConstraintSetType, hkContainerHeapAllocator>::pushBack(hclConstraintSetType const &);
#endif
