// The inline functions and templates of headers that the original's compiler wrote out for hkpShapeKeyTable.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayBase<int>::_setSize(hkMemoryAllocator &, int, int const &);
template void hkArray<int, hkContainerHeapAllocator>::setSize(int, int const &);
#endif
