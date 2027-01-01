// The inline functions and templates of headers that the original's compiler wrote out for hkbVariableValueSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkRefVariant;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkbVariableValue * hkMemoryAllocator::_bufAlloc<hkbVariableValue>(int &);
template void hkMemoryAllocator::_bufFree<hkbVariableValue>(void *, int);
template void hkArrayUtil::constructWithCopy<hkRefVariant>(hkRefVariant *, int, hkRefVariant const &, hkTrait::TraitBool<0>);
template hkRefVariant const * hkAddByteOffsetConst<hkRefVariant>(hkRefVariant const *, __int64);
template hkArray<hkbVariableValue, hkContainerHeapAllocator> & hkArray<hkbVariableValue, hkContainerHeapAllocator>::operator=(hkArray<hkbVariableValue, hkContainerHeapAllocator> const &);
template void hkArrayBase<hkRefVariant>::_pushBack(hkMemoryAllocator &, hkRefVariant const &);
template hkResult hkArrayBase<hkRefVariant>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkRefVariant>::_setSize(hkMemoryAllocator &, int, hkRefVariant const &);
template void hkArrayBase<hkbVariableValue>::copy(hkbVariableValue *, hkbVariableValue const *, int);
template hkArrayBase<hkbVariableValue> & hkArrayBase<hkbVariableValue>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbVariableValue> const &, hkTrait::TraitBool<1>);
template void hkArray<hkRefVariant, hkContainerHeapAllocator>::pushBack(hkRefVariant const &);
template void hkArray<hkRefVariant, hkContainerHeapAllocator>::setSize(int, hkRefVariant const &);

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hkbVariableValue>(hkbVariableValue *, int, hkbVariableValue const &, hkTrait::TraitBool<1>);
template hkRefVariant & hkArrayBase<hkRefVariant>::operator[](int);
template void hkArrayBase<hkbVariableValue>::_pushBack(hkMemoryAllocator &, hkbVariableValue const &);
template int hkArrayBase<hkRefVariant>::getSize() const;
template void hkArray<hkbVariableValue, hkContainerHeapAllocator>::pushBack(hkbVariableValue const &);
#endif
