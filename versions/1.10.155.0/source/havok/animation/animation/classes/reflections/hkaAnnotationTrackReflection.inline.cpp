// The inline functions and templates of headers that the original's compiler wrote out for hkaAnnotationTrackReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaAnnotationTrack;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/hkaannotationtrack.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkaAnnotationTrack::Annotation>::hkArrayBase(hkFinishLoadedObjectFlag);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkaAnnotationTrack::Annotation(a0); }
#pragma inline_depth()
