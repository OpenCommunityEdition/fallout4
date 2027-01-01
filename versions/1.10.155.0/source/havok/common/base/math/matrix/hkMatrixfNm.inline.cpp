// The inline functions and templates of headers that the original's compiler wrote out for hkMatrixfNm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<float *>(float **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<float *>(float **, int, hkTrait::TraitBool<1>);
template hkArray<float *, hkContainerHeapAllocator>::hkArray(float **, int, int);
template hkArrayBase<float *>::hkArrayBase(float **, int, int);
template hkInplaceArray<unsigned char, 4, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<float *, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<float *, hkContainerHeapAllocator>::~hkArray<float *, hkContainerHeapAllocator>();
template hkArrayBase<float *>::~hkArrayBase<float *>();
template hkInplaceArray<unsigned char, 4, hkContainerHeapAllocator>::~hkInplaceArray<unsigned char, 4, hkContainerHeapAllocator>();
template hkInplaceArray<float *, 32, hkContainerHeapAllocator>::~hkInplaceArray<float *, 32, hkContainerHeapAllocator>();
template float *& hkArrayBase<float *>::operator[](int);
template void hkArrayBase<float *>::clear();
template void hkArray<float *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<float *>::getCapacity() const;
template void hkArray<float *, hkContainerHeapAllocator>::setSize(int);
