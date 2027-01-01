// The inline functions and templates of headers that the original's compiler wrote out for hkxMeshSectionReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkxMeshSection;
struct __declspec(dllexport) hkMeshBoneIndexMapping;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"
#include "havok/common/scenedata/mesh/hkxmeshsection.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/material/hkxmaterial.h"
#include "havok/source/common/scenedata/mesh/hkxindexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxmeshsection.h"
#include "havok/source/common/scenedata/mesh/hkxvertexanimation.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"

template void hkArrayUtil::destruct<hkMeshBoneIndexMapping>(hkMeshBoneIndexMapping *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkxIndexBuffer>>(hkRefPtr<hkxIndexBuffer> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkxVertexAnimation>>(hkRefPtr<hkxVertexAnimation> *, int, hkTrait::TraitBool<0>);
template hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkxVertexAnimation>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkMeshBoneIndexMapping>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkxIndexBuffer>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkxVertexAnimation>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkRefPtr<hkxMaterial>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkxVertexBuffer>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkxVertexAnimation>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkMeshBoneIndexMapping>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkxIndexBuffer>>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkxVertexAnimation>>::~hkArrayBase();
template hkRefPtr<hkxIndexBuffer>::~hkRefPtr();
template hkRefPtr<hkxMaterial>::~hkRefPtr();
template hkRefPtr<hkxVertexAnimation>::~hkRefPtr();
template hkRefPtr<hkxVertexBuffer>::~hkRefPtr();
template void hkRefPtr<hkxIndexBuffer>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkxVertexAnimation>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkMeshBoneIndexMapping>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkxIndexBuffer>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkxVertexAnimation>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMeshBoneIndexMapping>::clear();
template void hkArrayBase<hkRefPtr<hkxIndexBuffer>>::clear();
template void hkArrayBase<hkRefPtr<hkxVertexAnimation>>::clear();
template void hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkxVertexAnimation>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkMeshBoneIndexMapping>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkxIndexBuffer>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkxVertexAnimation>>::getCapacity() const;
