// The inline functions and templates of headers that the original's compiler wrote out for hkaSkeletonReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaSkeleton;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkArray<float, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkaSkeleton::LocalFrameOnBone, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkQsTransformf, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkaBone, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<float>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkaSkeleton::LocalFrameOnBone>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkaSkeleton::Partition>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkQsTransformf>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkaBone>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkRefPtr<hkLocalFrame>::hkRefPtr(hkFinishLoadedObjectFlag);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkaSkeleton::LocalFrameOnBone(a0); }
void EmitCall2(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkaSkeleton::Partition(a0); }
#pragma inline_depth()
