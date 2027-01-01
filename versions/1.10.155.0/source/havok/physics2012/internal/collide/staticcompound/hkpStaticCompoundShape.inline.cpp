// The inline functions and templates of headers that the original's compiler wrote out for hkpStaticCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#endif

#ifdef BETAVERSION
template void hkArray<unsigned int, hkContainerHeapAllocator>::append<unsigned int>(hkArrayBase<unsigned int> const &);
template unsigned int hkPointerMapCast<unsigned int, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<unsigned int, unsigned __int64>::StoreCast(unsigned int);
#endif
