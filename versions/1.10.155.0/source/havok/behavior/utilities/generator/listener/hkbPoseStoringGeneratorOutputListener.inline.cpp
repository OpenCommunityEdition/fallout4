// The inline functions and templates of headers that the original's compiler wrote out for hkbPoseStoringGeneratorOutputListener.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGeneratorOutputListener;

#include "havok/behavior/behavior/generator/hkbgeneratoroutputlistener.h"
#include "havok/behavior/utilities/generator/listener/hkbposestoringgeneratoroutputlistener.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template int hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkArray<hkbPoseStoringGeneratorOutputListener::StoredPose *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbPoseStoringGeneratorOutputListener::StoredPose *>::hkArrayBase();
template void hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template hkbPoseStoringGeneratorOutputListener::StoredPose *& hkArrayBase<hkbPoseStoringGeneratorOutputListener::StoredPose *>::operator[](int);
template void hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::clear();
template int hkArrayBase<hkbPoseStoringGeneratorOutputListener::StoredPose *>::getSize() const;
template int hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::getWithDefault(hkbNode const *, int) const;
template void hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::reserve(int);
