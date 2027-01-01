// The inline functions and templates of headers that the original's compiler wrote out for hkaFootstepAnalysisInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaFootstepAnalysisInfo;

#include "havok/animation/animation/motionanalysis/hkafootstepanalysisinfo.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::constructWithCopy<hkRefPtr<hkaFootstepAnalysisInfo>>(hkRefPtr<hkaFootstepAnalysisInfo> *, int, hkRefPtr<hkaFootstepAnalysisInfo> const &, hkTrait::TraitBool<0>);
template hkRefPtr<hkaFootstepAnalysisInfo> const * hkAddByteOffsetConst<hkRefPtr<hkaFootstepAnalysisInfo>>(hkRefPtr<hkaFootstepAnalysisInfo> const *, __int64);
template hkArray<char, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<float, hkContainerHeapAllocator>::hkArray(int, float const &);
template hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<char>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo>>::hkArrayBase();
template hkRefPtr<hkaFootstepAnalysisInfo>::hkRefPtr(hkRefPtr<hkaFootstepAnalysisInfo> const &);
template hkRefPtr<hkaFootstepAnalysisInfo>::hkRefPtr(hkaFootstepAnalysisInfo *);
template hkRefPtr<hkaFootstepAnalysisInfo> & hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo>>::operator[](int);
template hkaFootstepAnalysisInfo * hkRefPtr<hkaFootstepAnalysisInfo>::operator->() const;
template void hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkaFootstepAnalysisInfo> const &);
template int hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo>>::getSize() const;
template void hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkaFootstepAnalysisInfo> const &);
template hkaFootstepAnalysisInfo * hkRefPtr<hkaFootstepAnalysisInfo>::val() const;
