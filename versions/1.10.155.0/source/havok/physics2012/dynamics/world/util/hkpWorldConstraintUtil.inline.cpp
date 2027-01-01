// The inline functions and templates of headers that the original's compiler wrote out for hkpWorldConstraintUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template hkResult hkArrayBase<unsigned char>::_reserveExactly(hkMemoryAllocator &, int);
template unsigned char * hkArrayBase<unsigned char>::end();
template void hkArrayBase<unsigned char>::popBack(int);
template hkResult hkArray<unsigned char, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArrayBase<unsigned char>::setSizeUnchecked(int);
#endif
