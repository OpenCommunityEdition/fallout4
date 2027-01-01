// The inline functions and templates of headers that the original's compiler wrote out for hkpConvexVerticesShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpConvexVerticesShape;
class __declspec(dllexport) hkFourTransposedPointsf;
class __declspec(dllexport) hkpConvexVerticesConnectivity;
class __declspec(dllexport) hkIntVector;
class __declspec(dllexport) hkSphere;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/math/vector/hkfourtransposedpointsf.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkMemoryAllocator::_bufFree<hkVector4f>(void *, int);
template void hkArrayUtil::construct<hkFourTransposedPointsf>(hkFourTransposedPointsf *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkFourTransposedPointsf>(hkFourTransposedPointsf *, int, hkTrait::TraitBool<1>);
template hkIntVector const & hkIntVector::getConstant<4>();
template hkVector4f * hkAllocateStack<hkVector4f>(int, char const *);
template void hkDeallocateStack<hkVector4f>(hkVector4f *, int);
template void hkMemUtil::memCpyOneAligned<16, 16>(void *, void const *);
template hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::hkArray(hkFourTransposedPointsf *, int, int);
template hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::hkArray();
template hkArray<hkVector4f, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkFourTransposedPointsf>::hkArrayBase(hkFourTransposedPointsf *, int, int);
template hkArrayBase<hkFourTransposedPointsf>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkFourTransposedPointsf>::hkArrayBase();
template hkArrayBase<hkVector4f>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkLocalArray<hkVector4f>::hkLocalArray(int);
template hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkFourTransposedPointsf>::~hkArrayBase();
template hkLocalArray<hkVector4f>::~hkLocalArray();
template hkArray<hkVector4f, hkContainerHeapAllocator> & hkArray<hkVector4f, hkContainerHeapAllocator>::operator=(hkArray<hkVector4f, hkContainerHeapAllocator> const &);
template unsigned char const & hkArrayBase<unsigned char>::operator[](int) const;
template hkFourTransposedPointsf & hkArrayBase<hkFourTransposedPointsf>::operator[](int);
template hkFourTransposedPointsf const & hkArrayBase<hkFourTransposedPointsf>::operator[](int) const;
template void hkArrayBase<hkFourTransposedPointsf>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkVector4f>::_insertAt(hkMemoryAllocator &, int, hkVector4f const *, int);
template hkResult hkArrayBase<hkFourTransposedPointsf>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkFourTransposedPointsf>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkVector4f>::_spliceInto(hkMemoryAllocator &, int, int, hkVector4f const *, int);
template hkFourTransposedPointsf const * hkArrayBase<hkFourTransposedPointsf>::begin() const;
template void hkArrayBase<hkFourTransposedPointsf>::clear();
template void hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkVector4f>::copy(hkVector4f *, hkVector4f const *, int);
template hkArrayBase<hkVector4f> & hkArrayBase<hkVector4f>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkVector4f> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<hkFourTransposedPointsf>::getCapacity() const;
template int hkArrayBase<hkFourTransposedPointsf>::getSize() const;
template void hkArray<hkVector4f, hkContainerHeapAllocator>::insertAt(int, hkVector4f const *, int);
template hkBool hkArrayBase<hkVector4f>::isEmpty() const;
template void hkArrayBase<hkVector4f>::removeAt(int);
template void hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::setSize(int);
template hkBool hkLocalArray<hkVector4f>::wasReallocated() const;
