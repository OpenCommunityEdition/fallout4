// The inline functions and templates of headers that the original's compiler wrote out for hkaAnimationBindingReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaAnimationBinding;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkArray<short, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<short>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkaAnimationBinding::BlendHint, signed char>::hkEnum();
template hkRefPtr<hkaAnimation>::hkRefPtr(hkFinishLoadedObjectFlag);
