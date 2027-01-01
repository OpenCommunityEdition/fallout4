// The inline functions and templates of headers that the original's compiler wrote out for hkbSyncUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkaAnimation;
#endif

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hklocalpointermap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#ifdef BETAVERSION
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

template void hkArrayUtil::constructWithArray<float>(float *, int, float const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hkbGenerator *>(hkbGenerator **, int, hkbGenerator *const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hkbGeneratorSyncInfo *>(hkbGeneratorSyncInfo **, int, hkbGeneratorSyncInfo *const *, hkTrait::TraitBool<1>);
template void hkMemUtil::memCpy<4>(void *, void const *, int);
template hkLocalPointerMap<int, int, hkContainerHeapAllocator>::hkLocalPointerMap(int);
template hkPointerMap<int, int, hkContainerHeapAllocator>::hkPointerMap(hkPointerMap<int, int, hkContainerHeapAllocator>::InternalInitializer);
template hkLocalPointerMap<int, int, hkContainerHeapAllocator>::~hkLocalPointerMap();
template void hkArrayBase<float>::_append(hkMemoryAllocator &, float const *, int);
template void hkArrayBase<hkbGenerator *>::_append(hkMemoryAllocator &, hkbGenerator *const *, int);
template void hkArrayBase<hkbGeneratorSyncInfo *>::_append(hkMemoryAllocator &, hkbGeneratorSyncInfo *const *, int);
template hkResult hkArrayBase<hkbGenerator *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbGeneratorSyncInfo *>::_reserve(hkMemoryAllocator &, int);
template void hkArray<float, hkContainerHeapAllocator>::append(float const *, int);
template void hkArray<hkbGenerator *, hkContainerHeapAllocator>::append(hkbGenerator *const *, int);
template void hkArray<hkbGeneratorSyncInfo *, hkContainerHeapAllocator>::append(hkbGeneratorSyncInfo *const *, int);
template unsigned int hkLocalPointerMap<int, int, hkContainerHeapAllocator>::insert(int, int);
template void hkArrayBase<float>::removeAtAndCopy(int);
template void hkArrayBase<hkbGeneratorSyncInfo *>::removeAtAndCopy(int);
template void hkPointerMap<int, int, hkContainerHeapAllocator>::setValue(Dummy *, int);

#ifdef BETAVERSION
template hkBool hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum, signed char>::operator==(hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum) const;
#endif
