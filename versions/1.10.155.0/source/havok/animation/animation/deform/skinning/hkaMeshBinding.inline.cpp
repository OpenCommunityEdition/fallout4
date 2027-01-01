// The inline functions and templates of headers that the original's compiler wrote out for hkaMeshBinding.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaMeshBinding;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/deform/skinning/hkameshbinding.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"

template void hkArrayUtil::destruct<hkaMeshBinding::Mapping>(hkaMeshBinding::Mapping *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkTransformf>(hkTransformf *, int, hkTrait::TraitBool<1>);
template hkArray<hkaMeshBinding::Mapping, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkaMeshBinding::Mapping, hkContainerHeapAllocator>::hkArray();
template hkArray<hkTransformf, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkTransformf, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkaMeshBinding::Mapping>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkaMeshBinding::Mapping>::hkArrayBase();
template hkArrayBase<hkTransformf>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkTransformf>::hkArrayBase();
template hkRefPtr<hkaSkeleton>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkaSkeleton>::hkRefPtr();
template hkRefPtr<hkxMesh>::hkRefPtr(hkxMesh *);
template hkRefPtr<hkxMesh>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkaMeshBinding::Mapping, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkTransformf, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaMeshBinding::Mapping>::~hkArrayBase();
template hkArrayBase<hkTransformf>::~hkArrayBase();
template hkRefPtr<hkxMesh>::~hkRefPtr();
template void hkArrayBase<hkaMeshBinding::Mapping>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTransformf>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaMeshBinding::Mapping>::clear();
template void hkArrayBase<hkTransformf>::clear();
template void hkArray<hkaMeshBinding::Mapping, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkTransformf, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkaMeshBinding::Mapping>::getCapacity() const;
