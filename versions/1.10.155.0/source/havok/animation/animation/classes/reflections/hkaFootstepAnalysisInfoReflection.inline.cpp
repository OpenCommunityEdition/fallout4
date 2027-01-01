// The inline functions and templates of headers that the original's compiler wrote out for hkaFootstepAnalysisInfoReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaFootstepAnalysisInfo;
class __declspec(dllexport) hkaFootstepAnalysisInfoContainer;

#include "havok/animation/animation/motionanalysis/hkafootstepanalysisinfo.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<hkRefPtr<hkaFootstepAnalysisInfo>>(hkRefPtr<hkaFootstepAnalysisInfo> *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>();
template hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo>>::~hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo>>();
template hkRefPtr<hkaFootstepAnalysisInfo>::~hkRefPtr<hkaFootstepAnalysisInfo>();
template void hkRefPtr<hkaFootstepAnalysisInfo>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo>>::clear();
template void hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo>>::getCapacity() const;
