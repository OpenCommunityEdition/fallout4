// The inline functions and templates of headers that the original's compiler wrote out for hkpInertiaTensorComputer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpMultiSphereShape;
class __declspec(dllexport) hkpConvexTransformShape;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkmatrix3util.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics2012/collide/shape/convex/capsule/hkpcapsuleshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;


template void hkSimdFloat32::div<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)0>(hkSimdFloat32 const &);
template hkVector4f const & hkpCapsuleShape::getVertex<1>() const;
template hkVector4f const & hkpCapsuleShape::getVertex<0>() const;


template void hkSimdFloat32::setDiv<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)0>(hkSimdFloat32 const &, hkSimdFloat32 const &);





template hkInplaceArrayAligned16<hkMassElement, 2, hkContainerHeapAllocator>::hkInplaceArrayAligned16(int);




template hkInplaceArrayAligned16<hkMassElement, 2, hkContainerHeapAllocator>::~hkInplaceArrayAligned16();













