// The inline functions and templates of headers that the original's compiler wrote out for hknpSpaceSplitter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkSimdFloat32 const hkSimdFloat32::getConstant<13>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<14>();
template void hkArrayBase<unsigned char>::_pushBack(hkMemoryAllocator &, unsigned char const &);
template void hkArray<unsigned char, hkContainerHeapAllocator>::pushBack(unsigned char const &);
