// The inline functions and templates of headers that the original's compiler wrote out for hkbnpRagdollInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbRagdollInterface;
class __declspec(dllexport) hkbnpRagdollInterface;
class __declspec(dllexport) hknpRagdoll;
class __declspec(dllexport) hkbnpPhysicsInterface;
class __declspec(dllexport) hknpConstraintManager;

#include <xmmintrin.h>
#include "havok/behavior/physicsbridge/hkbnpphysicsinterface.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/physics/physics/extensions/physicssystem/hknpphysicssystem.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/behavior/physicsbridge/hkbnpphysicsinterface.h"
#include "havok/source/behavior/physicsbridge/ragdoll/hkbnpragdollinterface.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template hknpShape * hkPointerMap<hknpShape const *, hknpShape *, hkContainerHeapAllocator>::LoadCast<hknpShape *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hknpShape const *, hknpShape *, hkContainerHeapAllocator>::StoreCast<hknpShape *>(hknpShape *);
template unsigned __int64 hkPointerMap<hknpShape const *, hknpShape *, hkContainerHeapAllocator>::StoreCast<hknpShape const *>(hknpShape const *);
template hkReferencedObject ** hkMemoryAllocator::_bufAlloc<hkReferencedObject *>(int &);
template void hkMemoryAllocator::_bufFree<hkReferencedObject *>(void *, int);
template void hkArrayUtil::construct<hkRefPtr<hkReferencedObject>>(hkRefPtr<hkReferencedObject> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkLocalFrame *>(hkLocalFrame **, int, hkLocalFrame *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkReferencedObject *>(hkReferencedObject **, int, hkReferencedObject *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkLocalFrame *>(hkLocalFrame **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkReferencedObject *>(hkReferencedObject **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRefPtr<hkReferencedObject>>(hkRefPtr<hkReferencedObject> *, int, hkTrait::TraitBool<0>);
template void hkReferencedObject::removeReferences<hkReferencedObject>(hkReferencedObject const *const *, int, int);
template hkArray<hkLocalFrame *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkReferencedObject *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkLocalFrame *>::hkArrayBase();
template hkArrayBase<hkReferencedObject *>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkReferencedObject>>::hkArrayBase();
template hkPointerMap<hknpShape const *, hknpShape *, hkContainerHeapAllocator>::hkPointerMap();
template hkRefPtr<hkbnpPhysicsInterface>::hkRefPtr(hkbnpPhysicsInterface *);
template hkRefPtr<hkbnpPhysicsInterface>::hkRefPtr();
template hkRefPtr<hknpRagdollData>::hkRefPtr(hknpRagdollData *);
template hkArray<hkLocalFrame *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkReferencedObject *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkLocalFrame *>::~hkArrayBase();
template hkArrayBase<hkReferencedObject *>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkReferencedObject>>::~hkArrayBase();
template hkRefPtr<hkbnpPhysicsInterface>::~hkRefPtr();
template hkRefPtr<hknpRagdollData>::~hkRefPtr();
template void hkRefPtr<hkReferencedObject>::operator delete(void *, unsigned __int64);
template hkArray<hkReferencedObject *, hkContainerHeapAllocator> & hkArray<hkReferencedObject *, hkContainerHeapAllocator>::operator=(hkArray<hkReferencedObject *, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkbnpPhysicsInterface>::operator=(hkRefPtr<hkbnpPhysicsInterface> const &);
template hkReferencedObject *& hkArrayBase<hkReferencedObject *>::operator[](int);
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const & hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::operator[](int) const;
template hkRefPtr<hkReferencedObject> const & hkArrayBase<hkRefPtr<hkReferencedObject>>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkLocalFrame>, hkLocalFrame *>;
template struct EmitConversion<hkRefPtr<hknpRagdollData>, hknpRagdollData *>;
template hkbnpPhysicsInterface * hkRefPtr<hkbnpPhysicsInterface>::operator->() const;
template hknpShape * hkPointerMapCast<hknpShape *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hknpShape *, unsigned __int64>::StoreCast(hknpShape *);
template unsigned __int64 hkPointerMapCast<hknpShape const *, unsigned __int64>::StoreCast(hknpShape const *);
template void hkArrayBase<hkLocalFrame *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkReferencedObject *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkReferencedObject>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkRefPtr<hkReferencedObject> & hkArrayBase<hkRefPtr<hkReferencedObject>>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkLocalFrame *>::_pushBack(hkMemoryAllocator &, hkLocalFrame *const &);
template void hkArrayBase<hkReferencedObject *>::_pushBack(hkMemoryAllocator &, hkReferencedObject *const &);
template hkResult hkArrayBase<hkRefPtr<hkReferencedObject>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkReferencedObject *>::_reserveExactly(hkMemoryAllocator &, int);
template hkLocalFrame *& hkArrayBase<hkLocalFrame *>::back();
template hkReferencedObject ** hkArrayBase<hkReferencedObject *>::begin();
template void hkArrayBase<hkLocalFrame *>::clear();
template void hkArrayBase<hkReferencedObject *>::clear();
template void hkArrayBase<hkRefPtr<hkReferencedObject>>::clear();
template void hkArray<hkLocalFrame *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkReferencedObject *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkReferencedObject *>::copy(hkReferencedObject **, hkReferencedObject *const *, int);
template hkArrayBase<hkReferencedObject *> & hkArrayBase<hkReferencedObject *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkReferencedObject *> const &, hkTrait::TraitBool<1>);
template hkRefPtr<hkReferencedObject> & hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::expandOne();
template hkResult hkPointerMap<hknpShape const *, hknpShape *, hkContainerHeapAllocator>::get(hknpShape const *, hknpShape **) const;
template int hkArrayBase<hkLocalFrame *>::getCapacity() const;
template int hkArrayBase<hkReferencedObject *>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkReferencedObject>>::getCapacity() const;
template struct Emit<const hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> & (hknpPhysicsSystem::*)() const, &hknpPhysicsSystem::getConstraints>;
template int hkArrayBase<hkLocalFrame *>::getSize() const;
template int hkArrayBase<hkReferencedObject *>::getSize() const;
template hkBool hkPointerMap<hknpShape const *, hknpShape *, hkContainerHeapAllocator>::hasKey(hknpShape const *) const;
template int hkArrayBase<int>::indexOf(int const &, int, int) const;
template unsigned int hkPointerMap<hknpShape const *, hknpShape *, hkContainerHeapAllocator>::insert(hknpShape const *, hknpShape *);
template void hkArrayBase<hkLocalFrame *>::popBack(int);
template void hkArray<hkLocalFrame *, hkContainerHeapAllocator>::pushBack(hkLocalFrame *const &);
template void hkArray<hkReferencedObject *, hkContainerHeapAllocator>::pushBack(hkReferencedObject *const &);
template hkResult hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkReferencedObject *, hkContainerHeapAllocator>::reserveExactly(int);
template void hkRefPtr<hknpRagdoll>::setAndDontIncrementRefCount(hknpRagdoll *);
template void hkArray<hkReferencedObject *, hkContainerHeapAllocator>::swap(hkArray<hkReferencedObject *, hkContainerHeapAllocator> &);
template hkLocalFrame * hkRefPtr<hkLocalFrame>::val() const;
template hknpRagdollData * hkRefPtr<hknpRagdollData>::val() const;
