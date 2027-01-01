// The inline functions and templates of headers that the original's compiler wrote out for hkpTriSampledHeightFieldCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpTriSampledHeightFieldCollection;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkResult hkArrayBase<unsigned short>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArray<unsigned short, hkContainerHeapAllocator>::reserveExactly(int);
