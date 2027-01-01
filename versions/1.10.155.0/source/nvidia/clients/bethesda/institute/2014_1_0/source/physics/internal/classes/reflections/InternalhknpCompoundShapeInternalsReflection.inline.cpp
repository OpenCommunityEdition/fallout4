// The inline functions and templates of headers that the original's compiler wrote out for InternalhknpCompoundShapeInternalsReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"

template hkArray<unsigned int, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpShapeKeyMask *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<unsigned int>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpShapeKeyMask *>::hkArrayBase(hkFinishLoadedObjectFlag);
