// The inline functions and templates of headers that the original's compiler wrote out for hclSimulationSetupMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hclSetupMeshSection const *>(hclSetupMeshSection const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclSetupMeshSection const *>(hclSetupMeshSection const **, int, hclSetupMeshSection const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclSetupMeshSection const *>(hclSetupMeshSection const **, int, hkTrait::TraitBool<1>);

template hkArray<hclSetupMeshSection const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkBool, hkContainerHeapAllocator>::hkArray(int, hkBool const &);
template hkArrayBase<hclSetupMeshSection const *>::hkArrayBase();
template hkArray<hclSetupMeshSection const *, hkContainerHeapAllocator>::~hkArray();

template hkArrayBase<hclSetupMeshSection const *>::~hkArrayBase();

template void * hkArrayBase<hclSetupMeshSection const *>::operator new(unsigned __int64);
template void hkArrayBase<hclSetupMeshSection const *>::operator delete(void *, unsigned __int64);
template hclSetupMeshSection const *& hkArrayBase<hclSetupMeshSection const *>::operator[](int);

template hkArray<int, hkContainerHeapAllocator> const & hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::operator[](int) const;
template void hkArrayBase<hclSetupMeshSection const *>::_clearAndDeallocate(hkMemoryAllocator &);

template void hkArrayBase<hclSetupMeshSection const *>::_pushBack(hkMemoryAllocator &, hclSetupMeshSection const *const &);
template hkResult hkArrayBase<hclSetupMeshSection const *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkBool>::_setDataUnchecked(hkBool *, int, int);
template void hkArrayBase<hclSetupMeshSection const *>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclSetupMeshSection const *>::clear();

template void hkArray<hclSetupMeshSection const *, hkContainerHeapAllocator>::clearAndDeallocate();

template int hkArrayBase<hclSetupMeshSection const *>::getCapacity() const;

template int hkArrayBase<hclSetupMeshSection const *>::getSize() const;
template void hkArray<hclSetupMeshSection const *, hkContainerHeapAllocator>::pushBack(hclSetupMeshSection const *const &);
template hkResult hkArray<hclSetupMeshSection const *, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hclSetupMeshSection const *, hkContainerHeapAllocator>::setSize(int);
