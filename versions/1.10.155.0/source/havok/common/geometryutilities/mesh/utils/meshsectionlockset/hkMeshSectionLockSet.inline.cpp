// The inline functions and templates of headers that the original's compiler wrote out for hkMeshSectionLockSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::construct<hkMeshSection>(hkMeshSection *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkMeshShape const *>(hkMeshShape const **, int, hkMeshShape const *const &, hkTrait::TraitBool<1>);
template void hkMemUtil::memCpyOneAligned<64, 8>(void *, void const *);
template hkMeshShape const *const & hkArrayBase<hkMeshShape const *>::operator[](int) const;
template hkMeshSection & hkArrayBase<hkMeshSection>::operator[](int);
template hkMeshShape const ** hkArrayBase<hkMeshShape const *>::_expandBy(hkMemoryAllocator &, int);
template hkMeshSection * hkArrayBase<hkMeshSection>::_expandBy(hkMemoryAllocator &, int);
template hkMeshSection & hkArrayBase<hkMeshSection>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkMeshShape const *>::_pushBack(hkMemoryAllocator &, hkMeshShape const *const &);
template hkResult hkArrayBase<hkMeshSection>::_reserve(hkMemoryAllocator &, int);
template hkMeshShape const ** hkArray<hkMeshShape const *, hkContainerHeapAllocator>::expandBy(int);
template hkMeshSection * hkArray<hkMeshSection, hkContainerHeapAllocator>::expandBy(int);
template hkMeshSection & hkArray<hkMeshSection, hkContainerHeapAllocator>::expandOne();
template void hkArray<hkMeshShape const *, hkContainerHeapAllocator>::pushBack(hkMeshShape const *const &);
template void hkArrayBase<hkMeshShape const *>::removeAt(int);
template void hkArrayBase<hkMeshSection>::removeAt(int);
#endif
