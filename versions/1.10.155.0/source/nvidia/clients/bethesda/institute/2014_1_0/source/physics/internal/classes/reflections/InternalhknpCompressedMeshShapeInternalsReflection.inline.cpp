// The inline functions and templates of headers that the original's compiler wrote out for InternalhknpCompressedMeshShapeInternalsReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkArray<hknpCompressedMeshShapeTreeDataRun, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpCompressedMeshShapeTreeDataRun>::hkArrayBase(hkFinishLoadedObjectFlag);

template hkArray<unsigned __int64, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<unsigned __int64>::hkArrayBase(hkFinishLoadedObjectFlag);
