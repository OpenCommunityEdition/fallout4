// The inline functions and templates of headers that the original's compiler wrote out for hkIndexedTransformSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkResult hkArrayBase<hkMeshBoneIndexMapping>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkStringPtr>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator>::reserveExactly(int);
template hkResult hkArray<hkStringPtr, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArrayBase<short>::setSizeUnchecked(int);
template void hkArrayBase<hkStringPtr>::setSizeUnchecked(int);
