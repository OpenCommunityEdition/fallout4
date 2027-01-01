// The inline functions and templates of headers that the original's compiler wrote out for hkbFootIkDriver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template bool * hkAllocateStack<bool>(int, char const *);
template void hkDeallocateStack<bool>(bool *, int);
template hkArray<float, hkContainerHeapAllocator>::hkArray(float *, int, int);
template hkArrayBase<float>::hkArrayBase(float *, int, int);
template hkFixedArray<bool>::hkFixedArray<bool>();
template hkLocalBuffer<bool>::hkLocalBuffer(int, char const *);
template hkPadSpu<bool *>::hkPadSpu<bool *>();
template hkLocalBuffer<bool>::~hkLocalBuffer<bool>();
template void hkPadSpu<bool *>::operator=(bool *);
template bool & hkFixedArray<bool>::operator[](int);
template hkPadSpu<bool *>::operator bool *() const;
template char * hkFixedArray<char>::begin();
template bool * hkPadSpu<bool *>::val() const;
