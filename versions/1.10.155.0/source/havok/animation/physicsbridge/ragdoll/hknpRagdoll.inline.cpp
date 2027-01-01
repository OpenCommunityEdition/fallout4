// The inline functions and templates of headers that the original's compiler wrote out for hknpRagdoll.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpRagdoll;
class __declspec(dllexport) hknpRagdollData;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkMemoryAllocator::_bufFree<int>(void *, int);
template void hkArrayUtil::constructWithArray<hknpBodyCinfo>(hknpBodyCinfo *, int, hknpBodyCinfo const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkRefPtr<hkReferencedObject const>>(hkRefPtr<hkReferencedObject const> *, int, hkRefPtr<hkReferencedObject const> const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hknpConstraintCinfo>(hknpConstraintCinfo *, int, hknpConstraintCinfo const *, hkTrait::TraitBool<0>);
template hkRefPtr<hkpConstraintData>::hkRefPtr(hkRefPtr<hkpConstraintData> const &);
template hkArray<int, hkContainerHeapAllocator> & hkArray<int, hkContainerHeapAllocator>::operator=(hkArray<int, hkContainerHeapAllocator> const &);
template hkArray<int, hkContainerHeapAllocator> & hkArray<int, hkContainerHeapAllocator>::operator=(hkArrayBase<int> const &);
template hkArray<hknpBodyCinfo, hkContainerHeapAllocator> & hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::operator=(hkArray<hknpBodyCinfo, hkContainerHeapAllocator> const &);
template hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator> & hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::operator=(hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator> const &);
template hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> & hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::operator=(hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkReferencedObject const>::operator=(hkRefPtr<hkReferencedObject const> const &);
template hkResult hkArrayBase<hknpBodyCinfo>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkRefPtr<hkReferencedObject const>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpConstraintCinfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<int>::copy(int *, int const *, int);
template void hkArrayBase<hknpBodyCinfo>::copy(hknpBodyCinfo *, hknpBodyCinfo const *, int);
template void hkArrayBase<hkRefPtr<hkReferencedObject const>>::copy(hkRefPtr<hkReferencedObject const> *, hkRefPtr<hkReferencedObject const> const *, int);
template void hkArrayBase<hknpConstraintCinfo>::copy(hknpConstraintCinfo *, hknpConstraintCinfo const *, int);
template hkArrayBase<int> & hkArrayBase<int>::copyFromArray(hkMemoryAllocator &, hkArrayBase<int> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hknpBodyCinfo> & hkArrayBase<hknpBodyCinfo>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hknpBodyCinfo> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkRefPtr<hkReferencedObject const>> & hkArrayBase<hkRefPtr<hkReferencedObject const>>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkRefPtr<hkReferencedObject const>> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hknpConstraintCinfo> & hkArrayBase<hknpConstraintCinfo>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hknpConstraintCinfo> const &, hkTrait::TraitBool<0>);

template hkRefPtr<hkaSkeleton const>::hkRefPtr(hkFinishLoadedObjectFlag);
