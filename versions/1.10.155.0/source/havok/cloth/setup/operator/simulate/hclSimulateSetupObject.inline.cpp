// The inline functions and templates of headers that the original's compiler wrote out for hclSimulateSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclSimulateOperator;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/operator/simulate/hclsimulateoperator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"





template hclConstraintSetType const * hkAddByteOffsetConst<hclConstraintSetType>(hclConstraintSetType const *, __int64);
template hkArray<hclConstraintSetType, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclConstraintSetType>::hkArrayBase();

template hkArray<hclConstraintSetType, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclConstraintSetType>::~hkArrayBase();

template hclConstraintSetType const & hkArrayBase<hclConstraintSetType>::operator[](int) const;
template void hkArrayBase<hclConstraintSetType>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclConstraintSetType>::_pushBack(hkMemoryAllocator &, hclConstraintSetType const &);
template void hkArrayBase<hclConstraintSetType>::clear();
template void hkArray<hclConstraintSetType, hkContainerHeapAllocator>::clearAndDeallocate();


template int hkArrayBase<hclConstraintSetType>::getCapacity() const;
template int hkArrayBase<hclConstraintSetType>::getSize() const;
template void hkArray<hclConstraintSetType, hkContainerHeapAllocator>::pushBack(hclConstraintSetType const &);
