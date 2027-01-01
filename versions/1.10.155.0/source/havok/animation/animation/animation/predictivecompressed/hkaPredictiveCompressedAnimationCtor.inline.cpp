// The inline functions and templates of headers that the original's compiler wrote out for hkaPredictiveCompressedAnimationCtor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hkArray<short, hkContainerTempAllocator>>(hkArray<short, hkContainerTempAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<short, hkContainerTempAllocator>>(hkArray<short, hkContainerTempAllocator> *, int, hkTrait::TraitBool<0>);
