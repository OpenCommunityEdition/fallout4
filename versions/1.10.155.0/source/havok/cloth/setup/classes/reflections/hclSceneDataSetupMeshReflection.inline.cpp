// The inline functions and templates of headers that the original's compiler wrote out for hclSceneDataSetupMeshReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclSceneDataSetupMesh;

#include "havok/cloth/setup/setupmesh/scenedata/hclscenedatasetupmesh.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclSceneDataSetupMeshSection *>(hclSceneDataSetupMeshSection **, int, hkTrait::TraitBool<1>);
template hkArray<hclSceneDataSetupMeshSection *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclSceneDataSetupMeshSection *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclSceneDataSetupMeshSection *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclSceneDataSetupMeshSection *>::~hkArrayBase();
template void hkArrayBase<hclSceneDataSetupMeshSection *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclSceneDataSetupMeshSection *>::clear();
template void hkArray<hclSceneDataSetupMeshSection *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclSceneDataSetupMeshSection *>::getCapacity() const;
