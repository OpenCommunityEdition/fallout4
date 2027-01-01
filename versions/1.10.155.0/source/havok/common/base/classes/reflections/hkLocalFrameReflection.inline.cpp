// The inline functions and templates of headers that the original's compiler wrote out for hkLocalFrameReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkLocalFrameGroup;
class __declspec(dllexport) hkSimpleLocalFrame;
class __declspec(dllexport) hkLocalFrame;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"

template hkArray<hkLocalFrame *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkLocalFrame *>::hkArrayBase(hkFinishLoadedObjectFlag);
