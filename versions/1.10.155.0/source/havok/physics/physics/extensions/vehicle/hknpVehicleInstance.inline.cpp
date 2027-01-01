// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hkBool, hkContainerHeapAllocator>::hkArray(hkBool *, int, int);
template hkArrayBase<hkBool>::hkArrayBase(hkBool *, int, int);
template hkInplaceArray<float, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkBool, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<float, 32, hkContainerHeapAllocator>::~hkInplaceArray<float, 32, hkContainerHeapAllocator>();
template hkInplaceArray<hkBool, 32, hkContainerHeapAllocator>::~hkInplaceArray<hkBool, 32, hkContainerHeapAllocator>();
