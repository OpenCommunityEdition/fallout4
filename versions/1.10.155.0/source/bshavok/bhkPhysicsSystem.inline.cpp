// The inline functions and templates of headers that the original's compiler wrote out for bhkPhysicsSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpRagdollData;
class __declspec(dllexport) bhkPhysicsSystem;
class __declspec(dllexport) bhkRagdollSystem;

#include <xmmintrin.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkphysicssystem.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"
#include "havok/source/physics/physics/extensions/shapeprocessing/shapescaling/hknpshapescalingutil.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void BSTArray<hknpMaterialId, BSScrapArrayAllocator>::ConstructItems<hknpMaterialId const &>(unsigned int, unsigned int, hknpMaterialId const &);
template void BSTArray<hknpMotionId, BSScrapArrayAllocator>::ConstructItems<hknpMotionId const &>(unsigned int, unsigned int, hknpMotionId const &);
template void BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>::ConstructItems<hknpMotionPropertiesId const &>(unsigned int, unsigned int, hknpMotionPropertiesId const &);
template unsigned int Find<hknpMaterialId, ArrayEqualFunctor<hknpMaterialId, hknpMaterialId>, BSScrapArrayAllocator, hknpMaterialId>(BSTArray<hknpMaterialId, BSScrapArrayAllocator> const &, hknpMaterialId const &, unsigned int, ArrayEqualFunctor<hknpMaterialId, hknpMaterialId> const &);
template unsigned int Find<hknpMaterialId, BSScrapArrayAllocator, hknpMaterialId>(BSTArray<hknpMaterialId, BSScrapArrayAllocator> const &, hknpMaterialId const &);
template unsigned int Find<hknpMotionId, ArrayEqualFunctor<hknpMotionId, hknpMotionId>, BSScrapArrayAllocator, hknpMotionId>(BSTArray<hknpMotionId, BSScrapArrayAllocator> const &, hknpMotionId const &, unsigned int, ArrayEqualFunctor<hknpMotionId, hknpMotionId> const &);
template unsigned int Find<hknpMotionId, BSScrapArrayAllocator, hknpMotionId>(BSTArray<hknpMotionId, BSScrapArrayAllocator> const &, hknpMotionId const &);
template unsigned int Find<hknpMotionPropertiesId, ArrayEqualFunctor<hknpMotionPropertiesId, hknpMotionPropertiesId>, BSScrapArrayAllocator, hknpMotionPropertiesId>(BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator> const &, hknpMotionPropertiesId const &, unsigned int, ArrayEqualFunctor<hknpMotionPropertiesId, hknpMotionPropertiesId> const &);
template unsigned int Find<hknpMotionPropertiesId, BSScrapArrayAllocator, hknpMotionPropertiesId>(BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator> const &, hknpMotionPropertiesId const &);
template void hkArrayUtil::constructWithCopy<hknpShapeScalingUtil::ShapePair>(hknpShapeScalingUtil::ShapePair *, int, hknpShapeScalingUtil::ShapePair const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpShapeScalingUtil::ShapePair>(hknpShapeScalingUtil::ShapePair *, int, hkTrait::TraitBool<0>);
template hknpShapeScalingUtil::ShapePair const * hkAddByteOffsetConst<hknpShapeScalingUtil::ShapePair>(hknpShapeScalingUtil::ShapePair const *, __int64);
template hknpShapeScalingUtil::ShapePair * hkAllocateStack<hknpShapeScalingUtil::ShapePair>(int, char const *);
template void hkDeallocateStack<hknpShapeScalingUtil::ShapePair>(hknpShapeScalingUtil::ShapePair *, int);
template BSScrapArray<hknpMaterialId>::BSScrapArray(unsigned int);
template BSScrapArray<hknpMotionId>::BSScrapArray(unsigned int);
template BSScrapArray<hknpMotionPropertiesId>::BSScrapArray(unsigned int);
template BSTArray<hknpMaterialId, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<hknpMotionId, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>::BSTArray(unsigned int);
template hkArray<hknpShapeScalingUtil::ShapePair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpShapeScalingUtil::ShapePair>::hkArrayBase();
template hkLocalArray<hknpShapeScalingUtil::ShapePair>::hkLocalArray(int);
template hkRefPtr<hknpShape const>::hkRefPtr();
template hkRefPtr<hknpPhysicsSystem>::hkRefPtr();
template hkRefPtr<hknpPhysicsSystemData>::hkRefPtr();
template BSTArray<hknpMaterialId, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<hknpMotionId, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>::~BSTArray();
template hkArray<hknpShapeScalingUtil::ShapePair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpShapeScalingUtil::ShapePair>::~hkArrayBase();
template hkLocalArray<hknpShapeScalingUtil::ShapePair>::~hkLocalArray();
template hkRefPtr<hknpPhysicsSystem>::~hkRefPtr();
template void hkRefPtr<hkReferencedObject const>::operator=(hkReferencedObject const *);
template void hkRefPtr<hknpPhysicsSystem>::operator=(hknpPhysicsSystem *);
template void hkRefPtr<hknpPhysicsSystemData>::operator=(hkRefPtr<hknpPhysicsSystemData> const &);
template hknpMaterialId & BSTArray<hknpMaterialId, BSScrapArrayAllocator>::operator[](unsigned int);
template hknpMaterialId const & BSTArray<hknpMaterialId, BSScrapArrayAllocator>::operator[](unsigned int) const;
template hknpMotionId & BSTArray<hknpMotionId, BSScrapArrayAllocator>::operator[](unsigned int);
template hknpMotionId const & BSTArray<hknpMotionId, BSScrapArrayAllocator>::operator[](unsigned int) const;
template hknpMotionPropertiesId & BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>::operator[](unsigned int);
template hknpMotionPropertiesId const & BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>::operator[](unsigned int) const;
template hknpPhysicsSystemData * hkRefPtr<hknpPhysicsSystemData>::operator->() const;
template hknpShape * hkRefPtr<hknpShape>::operator->() const;
template bool ArrayEqualFunctor<hknpMaterialId, hknpMaterialId>::operator()(hknpMaterialId const &, hknpMaterialId const &) const;
template bool ArrayEqualFunctor<hknpMotionId, hknpMotionId>::operator()(hknpMotionId const &, hknpMotionId const &) const;
template bool ArrayEqualFunctor<hknpMotionPropertiesId, hknpMotionPropertiesId>::operator()(hknpMotionPropertiesId const &, hknpMotionPropertiesId const &) const;
template unsigned int BSTArray<hknpMaterialId, BSScrapArrayAllocator>::Add(hknpMaterialId const &);
template unsigned int BSTArray<hknpMotionId, BSScrapArrayAllocator>::Add(hknpMotionId const &);
template unsigned int BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>::Add(hknpMotionPropertiesId const &);
template unsigned int BSTArray<hknpMaterialId, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<hknpMotionId, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<hknpMaterialId, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<hknpMotionId, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<hknpMaterialId, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hknpMotionId, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<hknpMaterialId, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<hknpMotionId, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void hkArrayBase<hknpShapeScalingUtil::ShapePair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpShapeScalingUtil::ShapePair>::_pushBack(hkMemoryAllocator &, hknpShapeScalingUtil::ShapePair const &);
template void hkArrayBase<hknpBodyCinfo>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hknpShapeScalingUtil::ShapePair>::clear();
template void hkArray<hknpShapeScalingUtil::ShapePair, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpShapeScalingUtil::ShapePair>::getCapacity() const;
template void hkArray<hknpShapeScalingUtil::ShapePair, hkContainerHeapAllocator>::pushBack(hknpShapeScalingUtil::ShapePair const &);
template void hkRefPtr<hknpPhysicsSystem>::setAndDontIncrementRefCount(hknpPhysicsSystem *);
template void hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::setSize(int);
template hkBool hkLocalArray<hknpShapeScalingUtil::ShapePair>::wasReallocated() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(const bhkPhysicsSystem *p) { p->bhkPhysicsSystem::GetRTTI(); }
#endif
#pragma inline_depth()
