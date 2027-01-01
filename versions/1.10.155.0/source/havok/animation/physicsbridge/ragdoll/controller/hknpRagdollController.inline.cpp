// The inline functions and templates of headers that the original's compiler wrote out for hknpRagdollController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpRagdollController;
class __declspec(dllexport) hkQsTransformf;

#include "havok/animation/physicsbridge/ragdoll/controller/hknpragdollcontroller.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithArray<hkQsTransformf>(hkQsTransformf *, int, hkQsTransformf const *, hkTrait::TraitBool<1>);
template void hkArrayBase<hkQsTransformf>::_append(hkMemoryAllocator &, hkQsTransformf const *, int);
template void hkArray<hkQsTransformf, hkContainerHeapAllocator>::append(hkQsTransformf const *, int);
