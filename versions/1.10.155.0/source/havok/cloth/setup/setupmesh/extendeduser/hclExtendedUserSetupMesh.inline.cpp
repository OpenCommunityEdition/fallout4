// The inline functions and templates of headers that the original's compiler wrote out for hclExtendedUserSetupMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template hkGeometry const * hkAddByteOffsetConst<hkGeometry>(hkGeometry const *, __int64);
template hkInplaceArray<unsigned int, 16, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<unsigned int, 16, hkContainerHeapAllocator>::~hkInplaceArray();
template void hkArrayBase<hkGeometry>::_pushBack(hkMemoryAllocator &, hkGeometry const &);
template void hkArray<hkGeometry, hkContainerHeapAllocator>::pushBack(hkGeometry const &);
#endif
