// The inline functions and templates of headers that the original's compiler wrote out for hkxVertexAnimationReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkxVertexAnimation;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/mesh/hkxvertexanimation.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

template void hkArrayUtil::destruct<hkxVertexDescription::ElementDecl>(hkxVertexDescription::ElementDecl *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkxVertexAnimation::UsageMap>(hkxVertexAnimation::UsageMap *, int, hkTrait::TraitBool<0>);
template hkArray<hkxVertexAnimation::UsageMap, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkxVertexAnimation::UsageMap>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkxVertexDescription::ElementDecl, hkContainerHeapAllocator>::~hkArray<hkxVertexDescription::ElementDecl, hkContainerHeapAllocator>();
template hkArray<hkxVertexAnimation::UsageMap, hkContainerHeapAllocator>::~hkArray<hkxVertexAnimation::UsageMap, hkContainerHeapAllocator>();
template hkArrayBase<hkxVertexDescription::ElementDecl>::~hkArrayBase<hkxVertexDescription::ElementDecl>();
template hkArrayBase<hkxVertexAnimation::UsageMap>::~hkArrayBase<hkxVertexAnimation::UsageMap>();
template void hkArrayBase<hkxVertexDescription::ElementDecl>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkxVertexAnimation::UsageMap>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkxVertexDescription::ElementDecl>::clear();
template void hkArrayBase<hkxVertexAnimation::UsageMap>::clear();
template void hkArray<hkxVertexDescription::ElementDecl, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkxVertexAnimation::UsageMap, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkxVertexDescription::ElementDecl>::getCapacity() const;
template int hkArrayBase<hkxVertexAnimation::UsageMap>::getCapacity() const;
