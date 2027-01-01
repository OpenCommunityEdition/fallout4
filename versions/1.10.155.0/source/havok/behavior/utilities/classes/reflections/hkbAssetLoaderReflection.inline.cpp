// The inline functions and templates of headers that the original's compiler wrote out for hkbAssetLoaderReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hkRefVariant, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefVariant>::hkArrayBase(hkFinishLoadedObjectFlag);
