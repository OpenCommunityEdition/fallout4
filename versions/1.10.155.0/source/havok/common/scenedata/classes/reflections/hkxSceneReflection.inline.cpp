// The inline functions and templates of headers that the original's compiler wrote out for hkxSceneReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkxScene;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"



template void hkArrayUtil::destruct<hkRefPtr<hkxMesh>>(hkRefPtr<hkxMesh> *, int, hkTrait::TraitBool<0>);







template hkArray<hkRefPtr<hkxMesh>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);







template hkArrayBase<hkRefPtr<hkxMesh>>::hkArrayBase(hkFinishLoadedObjectFlag);








template hkArray<hkRefPtr<hkxMesh>, hkContainerHeapAllocator>::~hkArray();







template hkArrayBase<hkRefPtr<hkxMesh>>::~hkArrayBase();














template void hkRefPtr<hkxMesh>::operator delete(void *, unsigned __int64);







template void hkArrayBase<hkRefPtr<hkxMesh>>::_clearAndDeallocate(hkMemoryAllocator &);







template void hkArrayBase<hkRefPtr<hkxMesh>>::clear();







template void hkArray<hkRefPtr<hkxMesh>, hkContainerHeapAllocator>::clearAndDeallocate();







template int hkArrayBase<hkRefPtr<hkxMesh>>::getCapacity() const;





