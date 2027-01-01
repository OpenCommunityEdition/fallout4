// The inline functions and templates of headers that the original's compiler wrote out for hkpCollisionDispatcher.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkMemoryRouter;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#endif

#ifdef BETAVERSION
template void hkMemoryAllocator::_blockFree<void>(void *, int);
template void hkMemDebugBlockFree<void>(void *, int);
template void hkMemUtil::memCpy<4>(void *, void const *, int);
#endif
