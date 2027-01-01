// The inline functions and templates of headers that the original's compiler wrote out for hkxMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkxMesh;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"
#include "havok/source/common/scenedata/mesh/hkxmeshsection.h"

template void hkArrayUtil::destruct<hkRefPtr<hkxMesh::UserChannelInfo>>(hkRefPtr<hkxMesh::UserChannelInfo> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkxMeshSection>>(hkRefPtr<hkxMeshSection> *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefPtr<hkxMesh::UserChannelInfo>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkxMeshSection>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkxMeshSection>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkxMesh::UserChannelInfo>, hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkxMesh::UserChannelInfo>, hkContainerHeapAllocator>();
template hkArray<hkRefPtr<hkxMeshSection>, hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkxMeshSection>, hkContainerHeapAllocator>();
template hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>::~hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>();
template hkArrayBase<hkRefPtr<hkxMeshSection>>::~hkArrayBase<hkRefPtr<hkxMeshSection>>();
template hkRefPtr<hkxMesh::UserChannelInfo>::~hkRefPtr<hkxMesh::UserChannelInfo>();
template hkRefPtr<hkxMeshSection>::~hkRefPtr<hkxMeshSection>();
template void hkRefPtr<hkxMesh::UserChannelInfo>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkxMeshSection>::operator delete(void *, unsigned __int64);
template hkRefPtr<hkxMeshSection> & hkArrayBase<hkRefPtr<hkxMeshSection>>::operator[](int);
template hkRefPtr<hkxMeshSection> const & hkArrayBase<hkRefPtr<hkxMeshSection>>::operator[](int) const;
template hkxMeshSection * hkRefPtr<hkxMeshSection>::operator->() const;
template void hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkxMeshSection>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometry::Triangle>::_insertAt(hkMemoryAllocator &, int, hkGeometry::Triangle const *, int);
template void hkArrayBase<hkGeometry::Triangle>::_spliceInto(hkMemoryAllocator &, int, int, hkGeometry::Triangle const *, int);
template void hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>::clear();
template void hkArrayBase<hkRefPtr<hkxMeshSection>>::clear();
template void hkArray<hkRefPtr<hkxMesh::UserChannelInfo>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkxMeshSection>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkxMeshSection>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>::getSize() const;
template int hkArrayBase<hkRefPtr<hkxMeshSection>>::getSize() const;
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::insertAt(int, hkGeometry::Triangle const *, int);
template void hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>::removeAt(int);
template hkxMeshSection * hkRefPtr<hkxMeshSection>::val() const;
