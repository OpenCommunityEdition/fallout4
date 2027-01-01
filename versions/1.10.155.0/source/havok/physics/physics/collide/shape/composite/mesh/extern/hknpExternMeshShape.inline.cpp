// The inline functions and templates of headers that the original's compiler wrote out for hknpExternMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template hkGeometry::Triangle * hkArrayBase<hkGeometry::Triangle>::_expandBy(hkMemoryAllocator &, int);
template hkGeometry::Triangle * hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandBy(int);
#endif
