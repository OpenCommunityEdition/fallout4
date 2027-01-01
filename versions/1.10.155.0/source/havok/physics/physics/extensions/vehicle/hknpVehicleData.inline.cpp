// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<signed char>(signed char *, int, hkTrait::TraitBool<1>);
template signed char & hkArrayBase<signed char>::operator[](int);
template hkResult hkArrayBase<signed char>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<signed char>::_setSize(hkMemoryAllocator &, int);
template void hkArray<signed char, hkContainerHeapAllocator>::setSize(int);

#ifdef BETAVERSION
template hkArray<signed char, hkContainerHeapAllocator>::hkArray<signed char, hkContainerHeapAllocator>();
template hkArrayBase<signed char>::hkArrayBase<signed char>();
template int hkArrayBase<signed char>::getSize() const;
#endif
