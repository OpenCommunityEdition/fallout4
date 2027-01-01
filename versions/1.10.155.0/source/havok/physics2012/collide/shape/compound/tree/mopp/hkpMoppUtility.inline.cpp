// The inline functions and templates of headers that the original's compiler wrote out for hkpMoppUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#endif

#ifdef BETAVERSION
template char * hkMemoryAllocator::_blockAlloc<char>(int);
template char * hkMemTempBlockAlloc<char>(int);
template void hkMemTempBlockFree<char>(char *, int);
#endif
