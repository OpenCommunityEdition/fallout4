// The inline functions and templates of headers that the original's compiler wrote out for hkbVariableValueSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkbVariableValue * hkMemoryAllocator::_bufAlloc<hkbVariableValue>(int &);
template void hkMemoryAllocator::_bufFree<hkbVariableValue>(void *, int);
template hkRefVariant const * hkAddByteOffsetConst<hkRefVariant>(hkRefVariant const *, __int64);
template hkArray<hkbVariableValue, hkContainerHeapAllocator> & hkArray<hkbVariableValue, hkContainerHeapAllocator>::operator=(hkArray<hkbVariableValue, hkContainerHeapAllocator> const &);
template void hkArrayBase<hkbVariableValue>::copy(hkbVariableValue *, hkbVariableValue const *, int);
template hkArrayBase<hkbVariableValue> & hkArrayBase<hkbVariableValue>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbVariableValue> const &, hkTrait::TraitBool<1>);
