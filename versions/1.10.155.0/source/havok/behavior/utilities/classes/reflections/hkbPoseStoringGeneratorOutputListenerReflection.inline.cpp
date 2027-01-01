// The inline functions and templates of headers that the original's compiler wrote out for hkbPoseStoringGeneratorOutputListenerReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGeneratorOutputListener;
class __declspec(dllexport) hkbPoseStoringGeneratorOutputListener;

#include <new>
#include "havok/behavior/behavior/generator/hkbgeneratoroutputlistener.h"
#include "havok/behavior/utilities/generator/listener/hkbposestoringgeneratoroutputlistener.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template void hkArrayUtil::destruct<hkbPoseStoringGeneratorOutputListener::StoredPose *>(hkbPoseStoringGeneratorOutputListener::StoredPose **, int, hkTrait::TraitBool<1>);
template hkArray<hkbPoseStoringGeneratorOutputListener::StoredPose *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbPoseStoringGeneratorOutputListener::StoredPose *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkbPoseStoringGeneratorOutputListener::StoredPose *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbPoseStoringGeneratorOutputListener::StoredPose *>::~hkArrayBase();
template void * hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void hkArrayBase<hkbPoseStoringGeneratorOutputListener::StoredPose *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbPoseStoringGeneratorOutputListener::StoredPose *>::clear();
template void hkArray<hkbPoseStoringGeneratorOutputListener::StoredPose *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbPoseStoringGeneratorOutputListener::StoredPose *>::getCapacity() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbPoseStoringGeneratorOutputListener::StoredPose(a0); }
#pragma inline_depth()
