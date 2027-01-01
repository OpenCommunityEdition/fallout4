// The inline functions and templates of headers that the original's compiler wrote out for hkbClipGeneratorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbClipTriggerArray;
class __declspec(dllexport) hkbClipGenerator;
class __declspec(dllexport) hkbClipTrigger;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hkbClipTrigger, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbClipTrigger>::hkArrayBase(hkFinishLoadedObjectFlag);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbClipGenerator::Echo(a0); }
#pragma inline_depth()
