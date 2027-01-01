// The inline functions and templates of headers that the original's compiler wrote out for hkaSkeletonReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<float, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkaBone, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<float>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkaBone>::hkArrayBase(hkFinishLoadedObjectFlag);
