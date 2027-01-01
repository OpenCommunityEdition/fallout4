// The inline functions and templates of headers that the original's compiler wrote out for hkTjunctionDetector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpSimpleMeshShape;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics2012/collide/shape/compound/collection/simplemesh/hkpsimplemeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::construct<hkpSimpleMeshShape::Triangle>(hkpSimpleMeshShape::Triangle *, int, hkTrait::TraitBool<0>);

template void hkArrayUtil::destruct<hkpSimpleMeshShape::Triangle>(hkpSimpleMeshShape::Triangle *, int, hkTrait::TraitBool<0>);

template hkpSimpleMeshShape::Triangle & hkArrayBase<hkpSimpleMeshShape::Triangle>::operator[](int);

template hkResult hkArrayBase<hkpSimpleMeshShape::Triangle>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkpSimpleMeshShape::Triangle>::_setSize(hkMemoryAllocator &, int);
template int hkArrayBase<hkpSimpleMeshShape::Triangle>::getCapacity() const;

template void hkArray<hkpSimpleMeshShape::Triangle, hkContainerHeapAllocator>::setSize(int);
