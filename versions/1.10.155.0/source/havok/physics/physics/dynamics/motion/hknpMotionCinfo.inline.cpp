// The inline functions and templates of headers that the original's compiler wrote out for hknpMotionCinfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpMotionPropertiesId;
class __declspec(dllexport) hkSimdFloat32;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkMatrix3f::setElement<3, 3>(hkSimdFloat32 const &);
template void hkTransformf::setElement<3, 3>(hkSimdFloat32 const &);
template hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::hkHandle(int);
template hkResult hkArrayBase<hkMassElement>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkMassElement>::_setSize(hkMemoryAllocator &, int);
template hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant> hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::invalid();
template void hkArray<hkMassElement, hkContainerHeapAllocator>::setSize(int);
