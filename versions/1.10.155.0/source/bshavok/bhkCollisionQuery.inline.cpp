// The inline functions and templates of headers that the original's compiler wrote out for bhkCollisionQuery.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpFixedClosestHitCollector;
struct __declspec(dllexport) bhkCollisionQueryResultHandle;
class __declspec(dllexport) bhkCollisionQueryRequest;

#include <xmmintrin.h>
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkcollisionquery.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/hknpfixedclosesthitcollector.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void hkArrayUtil::constructWithCopy<hknpShape const *>(hknpShape const **, int, hknpShape const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpClosestPointsQuery>(hknpClosestPointsQuery *, int, hknpClosestPointsQuery const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpRayCastQuery>(hknpRayCastQuery *, int, hknpRayCastQuery const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpShapeCastQuery>(hknpShapeCastQuery *, int, hknpShapeCastQuery const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkRotationf>(hkRotationf *, int, hkRotationf const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpShape const *>(hknpShape const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpClosestPointsQuery>(hknpClosestPointsQuery *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpRayCastQuery>(hknpRayCastQuery *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpShapeCastQuery>(hknpShapeCastQuery *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRotationf>(hkRotationf *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpBSCustomCollisionFilter>(hknpBSCustomCollisionFilter *, int, hkTrait::TraitBool<0>);
template hknpClosestPointsQuery const * hkAddByteOffsetConst<hknpClosestPointsQuery>(hknpClosestPointsQuery const *, __int64);
template hknpRayCastQuery const * hkAddByteOffsetConst<hknpRayCastQuery>(hknpRayCastQuery const *, __int64);
template hknpShapeCastQuery const * hkAddByteOffsetConst<hknpShapeCastQuery>(hknpShapeCastQuery const *, __int64);
template hknpShape const ** hkAllocateStack<hknpShape const *>(int, char const *);
template hknpClosestPointsQuery * hkAllocateStack<hknpClosestPointsQuery>(int, char const *);
template hknpRayCastQuery * hkAllocateStack<hknpRayCastQuery>(int, char const *);
template hknpShapeCastQuery * hkAllocateStack<hknpShapeCastQuery>(int, char const *);
template hkRotationf * hkAllocateStack<hkRotationf>(int, char const *);
template hkTransformf * hkAllocateStack<hkTransformf>(int, char const *);
template hknpBSCustomCollisionFilter * hkAllocateStack<hknpBSCustomCollisionFilter>(int, char const *);
template void hkDeallocateStack<hknpShape const *>(hknpShape const **, int);
template void hkDeallocateStack<hknpClosestPointsQuery>(hknpClosestPointsQuery *, int);
template void hkDeallocateStack<hknpRayCastQuery>(hknpRayCastQuery *, int);
template void hkDeallocateStack<hknpShapeCastQuery>(hknpShapeCastQuery *, int);
template void hkDeallocateStack<hkRotationf>(hkRotationf *, int);
template void hkDeallocateStack<hkTransformf>(hkTransformf *, int);
template void hkDeallocateStack<hknpBSCustomCollisionFilter>(hknpBSCustomCollisionFilter *, int);
template hkArray<hknpShape const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpClosestPointsQuery, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpRayCastQuery, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpShapeCastQuery, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRotationf, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpBSCustomCollisionFilter, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpShape const *>::hkArrayBase();
template hkArrayBase<hknpClosestPointsQuery>::hkArrayBase();
template hkArrayBase<hknpRayCastQuery>::hkArrayBase();
template hkArrayBase<hknpShapeCastQuery>::hkArrayBase();
template hkArrayBase<hkRotationf>::hkArrayBase();
template hkArrayBase<hknpBSCustomCollisionFilter>::hkArrayBase();
template hkLocalArray<hknpShape const *>::hkLocalArray(int);
template hkLocalArray<hknpClosestPointsQuery>::hkLocalArray(int);
template hkLocalArray<hknpRayCastQuery>::hkLocalArray(int);
template hkLocalArray<hknpShapeCastQuery>::hkLocalArray(int);
template hkLocalArray<hkRotationf>::hkLocalArray(int);
template hkLocalArray<hkTransformf>::hkLocalArray(int);
template hkLocalArray<hknpBSCustomCollisionFilter>::hkLocalArray(int);
template hkArray<hknpShape const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpClosestPointsQuery, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpRayCastQuery, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpShapeCastQuery, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRotationf, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpBSCustomCollisionFilter, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpShape const *>::~hkArrayBase();
template hkArrayBase<hknpClosestPointsQuery>::~hkArrayBase();
template hkArrayBase<hknpRayCastQuery>::~hkArrayBase();
template hkArrayBase<hknpShapeCastQuery>::~hkArrayBase();
template hkArrayBase<hkRotationf>::~hkArrayBase();
template hkArrayBase<hknpBSCustomCollisionFilter>::~hkArrayBase();
template hkLocalArray<hknpShape const *>::~hkLocalArray();
template hkLocalArray<hknpClosestPointsQuery>::~hkLocalArray();
template hkLocalArray<hknpRayCastQuery>::~hkLocalArray();
template hkLocalArray<hknpShapeCastQuery>::~hkLocalArray();
template hkLocalArray<hkRotationf>::~hkLocalArray();
template hkLocalArray<hkTransformf>::~hkLocalArray();
template hkLocalArray<hknpBSCustomCollisionFilter>::~hkLocalArray();
template hknpShape const *& hkArrayBase<hknpShape const *>::operator[](int);
template hknpClosestPointsQuery & hkArrayBase<hknpClosestPointsQuery>::operator[](int);
template hknpRayCastQuery & hkArrayBase<hknpRayCastQuery>::operator[](int);
template hknpShapeCastQuery & hkArrayBase<hknpShapeCastQuery>::operator[](int);
template hkRotationf & hkArrayBase<hkRotationf>::operator[](int);
template hkTransformf & hkArrayBase<hkTransformf>::operator[](int);
template void hkArrayBase<hknpShape const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpClosestPointsQuery>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpRayCastQuery>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpShapeCastQuery>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRotationf>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpBSCustomCollisionFilter>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpShape const *>::_pushBack(hkMemoryAllocator &, hknpShape const *const &);
template void hkArrayBase<hknpClosestPointsQuery>::_pushBack(hkMemoryAllocator &, hknpClosestPointsQuery const &);
template void hkArrayBase<hknpRayCastQuery>::_pushBack(hkMemoryAllocator &, hknpRayCastQuery const &);
template void hkArrayBase<hknpShapeCastQuery>::_pushBack(hkMemoryAllocator &, hknpShapeCastQuery const &);
template void hkArrayBase<hkRotationf>::_pushBack(hkMemoryAllocator &, hkRotationf const &);
template void hkArrayBase<hknpShape const *>::clear();
template void hkArrayBase<hknpClosestPointsQuery>::clear();
template void hkArrayBase<hknpRayCastQuery>::clear();
template void hkArrayBase<hknpShapeCastQuery>::clear();
template void hkArrayBase<hkRotationf>::clear();
template void hkArrayBase<hknpBSCustomCollisionFilter>::clear();
template void hkArray<hknpShape const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpClosestPointsQuery, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpRayCastQuery, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpShapeCastQuery, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRotationf, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpBSCustomCollisionFilter, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpShape const *>::getCapacity() const;
template int hkArrayBase<hknpClosestPointsQuery>::getCapacity() const;
template int hkArrayBase<hknpRayCastQuery>::getCapacity() const;
template int hkArrayBase<hknpShapeCastQuery>::getCapacity() const;
template int hkArrayBase<hkRotationf>::getCapacity() const;
template int hkArrayBase<hknpBSCustomCollisionFilter>::getCapacity() const;
template int hkArrayBase<hknpShape const *>::getSize() const;
template int hkArrayBase<hknpClosestPointsQuery>::getSize() const;
template int hkArrayBase<hknpRayCastQuery>::getSize() const;
template int hkArrayBase<hknpShapeCastQuery>::getSize() const;
template hkBool hkArrayBase<hknpClosestPointsQuery>::isEmpty() const;
template hkBool hkArrayBase<hknpRayCastQuery>::isEmpty() const;
template hkBool hkArrayBase<hknpShapeCastQuery>::isEmpty() const;
template void hkArray<hknpShape const *, hkContainerHeapAllocator>::pushBack(hknpShape const *const &);
template void hkArray<hknpClosestPointsQuery, hkContainerHeapAllocator>::pushBack(hknpClosestPointsQuery const &);
template void hkArray<hknpRayCastQuery, hkContainerHeapAllocator>::pushBack(hknpRayCastQuery const &);
template void hkArray<hknpShapeCastQuery, hkContainerHeapAllocator>::pushBack(hknpShapeCastQuery const &);
template void hkArray<hkRotationf, hkContainerHeapAllocator>::pushBack(hkRotationf const &);
template hkBool hkLocalArray<hknpShape const *>::wasReallocated() const;
template hkBool hkLocalArray<hknpClosestPointsQuery>::wasReallocated() const;
template hkBool hkLocalArray<hknpRayCastQuery>::wasReallocated() const;
template hkBool hkLocalArray<hknpShapeCastQuery>::wasReallocated() const;
template hkBool hkLocalArray<hkRotationf>::wasReallocated() const;
template hkBool hkLocalArray<hkTransformf>::wasReallocated() const;
template hkBool hkLocalArray<hknpBSCustomCollisionFilter>::wasReallocated() const;
