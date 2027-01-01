// The inline functions and templates of headers that the original's compiler wrote out for hkUnionFind.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasedefs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasedefs.h"

template hkDebugOnlyMember<unsigned int>::hkDebugOnlyMember();
template int const & hkFixedArray<int>::operator[](int) const;
template hkResult hkArrayBase<int>::_trySetSize(hkMemoryAllocator &, int);
template hkResult hkArray<int, hkContainerHeapAllocator>::trySetSize(int);
template hkResult hkArray<int, hkContainerTempAllocator>::trySetSize(int);
