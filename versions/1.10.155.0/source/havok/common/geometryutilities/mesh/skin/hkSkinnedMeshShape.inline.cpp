// The inline functions and templates of headers that the original's compiler wrote out for hkSkinnedMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::construct<hkMeshShape const *>(hkMeshShape const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkMeshShape const *>(hkMeshShape const **, int, hkTrait::TraitBool<1>);
template hkArray<hkMeshShape const *, hkContainerHeapAllocator>::hkArray<hkMeshShape const *, hkContainerHeapAllocator>();
template hkArrayBase<hkMeshShape const *>::hkArrayBase<hkMeshShape const *>();
template hkRefPtr<hkMeshShape>::hkRefPtr(hkMeshShape *);
template hkRefPtr<hkMeshShape>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkMeshShape const *, hkContainerHeapAllocator>::~hkArray<hkMeshShape const *, hkContainerHeapAllocator>();
template hkArrayBase<hkMeshShape const *>::~hkArrayBase<hkMeshShape const *>();
template void hkRefPtr<hkMeshShape>::operator=(hkRefPtr<hkMeshShape> const &);
template void hkRefPtr<hkMeshShape>::operator=(hkMeshShape *);
template hkBool hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char>::operator==(hkMeshSection::MeshSectionIndexType) const;
template hkMeshShape const *& hkArrayBase<hkMeshShape const *>::operator[](int);
template void hkArrayBase<hkMeshShape const *>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkMeshShape const *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkMeshShape const *>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkMeshShape const *>::clear();
template void hkArray<hkMeshShape const *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkMeshShape const *>::getCapacity() const;
template void hkArray<hkMeshShape const *, hkContainerHeapAllocator>::setSize(int);
template hkMeshShape * hkRefPtr<hkMeshShape>::val() const;
