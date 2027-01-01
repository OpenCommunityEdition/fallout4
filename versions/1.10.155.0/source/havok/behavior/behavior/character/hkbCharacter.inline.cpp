// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix4f;
class __declspec(dllexport) hkaBoneAttachment;
class __declspec(dllexport) hkbCharacterControllerDriver;
class __declspec(dllexport) hkbDockingDriver;
class __declspec(dllexport) hkbEventQueue;
class __declspec(dllexport) hkbFootIkDriver;
class __declspec(dllexport) hkbHandIkDriver;
class __declspec(dllexport) hkbRagdollDriver;
class __declspec(dllexport) hkbCharacter;
class __declspec(dllexport) hkVector4f;
struct __declspec(dllexport) hkSimplePropertyValue;
class __declspec(dllexport) hkStringPtr;
class __declspec(dllexport) hkbWorld;
class __declspec(dllexport) hkbGeneratorOutput;
class __declspec(dllexport) hkbPhysicsUtils;

#include <xmmintrin.h>
#include "havok/behavior/behavior/event/hkbeventqueue.h"
#include "havok/behavior/behavior/world/hkbworldlistener.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/types/properties/hksimpleproperty.h"
#include "havok/source/animation/animation/rig/hkaboneattachment.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/driver/charactercontroller/hkbcharactercontrollerdriver.h"
#include "havok/source/behavior/behavior/driver/docking/hkbdockingdriver.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriver.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriver.h"
#include "havok/source/behavior/behavior/driver/ragdoll/hkbragdolldriver.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/character/hkbmirroredskeletoninfo.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriverinfo.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsutils.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArrayUtil::constructWithCopy<hkaBoneAttachment *>(hkaBoneAttachment **, int, hkaBoneAttachment *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbCharacter *>(hkbCharacter **, int, hkbCharacter *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkaBoneAttachment *>(hkaBoneAttachment **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbCharacter *>(hkbCharacter **, int, hkTrait::TraitBool<1>);
template void hkReferencedObject::removeReferences<hkaBoneAttachment>(hkaBoneAttachment const *const *, int, int);
template hkArray<hkaBoneAttachment *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkaBoneAttachment *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbCharacter *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbCharacter *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkaBoneAttachment *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkaBoneAttachment *>::hkArrayBase();
template hkArrayBase<hkbCharacter *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbCharacter *>::hkArrayBase();
template hkRefPtr<hkbBehaviorGraph>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbCharacterControllerDriver>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbCharacterControllerDriver>::hkRefPtr();
template hkRefPtr<hkbCharacterSetup>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbCharacterSetup>::hkRefPtr();
template hkRefPtr<hkbDockingDriver>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbDockingDriver>::hkRefPtr();
template hkRefPtr<hkbDockingTarget>::hkRefPtr(hkbDockingTarget *);
template hkRefPtr<hkbFootIkDriver>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbFootIkDriver>::hkRefPtr();
template hkRefPtr<hkbHandIkDriver>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbHandIkDriver>::hkRefPtr();
template hkRefPtr<hkbProjectData>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbProjectData>::hkRefPtr();
template hkRefPtr<hkbRagdollDriver>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbRagdollDriver>::hkRefPtr();
template hkRefPtr<hkbRagdollInterface>::hkRefPtr();
template hkArray<hkaBoneAttachment *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbCharacter *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaBoneAttachment *>::~hkArrayBase();
template hkArrayBase<hkbCharacter *>::~hkArrayBase();
template hkRefPtr<hkbCharacterControllerDriver>::~hkRefPtr();
template hkRefPtr<hkbCharacterSetup>::~hkRefPtr();
template hkRefPtr<hkbDockingDriver>::~hkRefPtr();
template hkRefPtr<hkbDockingTarget>::~hkRefPtr();
template hkRefPtr<hkbFootIkDriver>::~hkRefPtr();
template hkRefPtr<hkbHandIkDriver>::~hkRefPtr();
template hkRefPtr<hkbProjectData>::~hkRefPtr();
template hkRefPtr<hkbRagdollDriver>::~hkRefPtr();
template hkRefPtr<hkbRagdollInterface>::~hkRefPtr();
template void hkRefPtr<hkbAnimationBindingSet>::operator=(hkbAnimationBindingSet *);
template void hkRefPtr<hkbCharacterControllerDriver>::operator=(hkbCharacterControllerDriver *);
template void hkRefPtr<hkbDockingDriver>::operator=(hkbDockingDriver *);
template void hkRefPtr<hkbFootIkDriver>::operator=(hkbFootIkDriver *);
template void hkRefPtr<hkbHandIkDriver>::operator=(hkbHandIkDriver *);
template void hkRefPtr<hkbRagdollDriver>::operator=(hkbRagdollDriver *);
template void hkRefPtr<hkbRagdollInterface>::operator=(hkbRagdollInterface *);
template hkbCharacter *& hkArrayBase<hkbCharacter *>::operator[](int);
template hkbWorldListener *const & hkArrayBase<hkbWorldListener *>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkbCharacterControllerDriver>, hkbCharacterControllerDriver *>;
template struct EmitConversion<hkRefPtr<hkbDockingDriver>, hkbDockingDriver *>;
template hkbCharacterControllerDriver * hkRefPtr<hkbCharacterControllerDriver>::operator->() const;
template hkbFootIkDriver * hkRefPtr<hkbFootIkDriver>::operator->() const;
template hkbHandIkDriver * hkRefPtr<hkbHandIkDriver>::operator->() const;
template hkbRagdollDriver * hkRefPtr<hkbRagdollDriver>::operator->() const;
template void hkArrayBase<hkaBoneAttachment *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbCharacter *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaBoneAttachment *>::_pushBack(hkMemoryAllocator &, hkaBoneAttachment *const &);
template void hkArrayBase<hkbCharacter *>::_pushBack(hkMemoryAllocator &, hkbCharacter *const &);
template hkaBoneAttachment ** hkArrayBase<hkaBoneAttachment *>::begin();
template void hkArrayBase<hkaBoneAttachment *>::clear();
template void hkArrayBase<hkbCharacter *>::clear();
template void hkArray<hkaBoneAttachment *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbCharacter *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkaBoneAttachment *>::getCapacity() const;
template int hkArrayBase<hkbCharacter *>::getCapacity() const;
template int hkArrayBase<hkaBoneAttachment *>::getSize() const;
template int hkArrayBase<hkbCharacter *>::getSize() const;
template int hkArrayBase<hkbWorldListener *>::getSize() const;
template void hkArray<hkaBoneAttachment *, hkContainerHeapAllocator>::pushBack(hkaBoneAttachment *const &);
template void hkArray<hkbCharacter *, hkContainerHeapAllocator>::pushBack(hkbCharacter *const &);
template void hkArrayBase<hkReferencedObject *>::removeAt(int);
template void hkRefPtr<hkbCharacterControllerDriver>::setAndDontIncrementRefCount(hkbCharacterControllerDriver *);
template void hkRefPtr<hkbDockingDriver>::setAndDontIncrementRefCount(hkbDockingDriver *);
template void hkRefPtr<hkbFootIkDriver>::setAndDontIncrementRefCount(hkbFootIkDriver *);
template void hkRefPtr<hkbHandIkDriver>::setAndDontIncrementRefCount(hkbHandIkDriver *);
template void hkRefPtr<hkbRagdollDriver>::setAndDontIncrementRefCount(hkbRagdollDriver *);
template hkbCharacterControllerDriver * hkRefPtr<hkbCharacterControllerDriver>::val() const;
template hkbDockingDriver * hkRefPtr<hkbDockingDriver>::val() const;

template hkRefPtr<hkbBehaviorGraph>::hkRefPtr(hkRefPtr<hkbBehaviorGraph> const &);
template struct EmitConversion<hkRefPtr<hkbHandIkDriver>, hkbHandIkDriver *>;
template struct EmitConversion<hkRefPtr<hkbHandIkDriverInfo>, hkbHandIkDriverInfo *>;
template struct EmitConversion<hkRefPtr<hkbMirroredSkeletonInfo>, hkbMirroredSkeletonInfo *>;
template struct EmitConversion<hkRefPtr<hkbPhysicsInterface>, hkbPhysicsInterface *>;
template struct EmitConversion<hkRefPtr<hkbRagdollDriver>, hkbRagdollDriver *>;
template hkbHandIkDriver * hkRefPtr<hkbHandIkDriver>::val() const;
template hkbHandIkDriverInfo * hkRefPtr<hkbHandIkDriverInfo>::val() const;
template hkbMirroredSkeletonInfo * hkRefPtr<hkbMirroredSkeletonInfo>::val() const;
template hkbPhysicsInterface * hkRefPtr<hkbPhysicsInterface>::val() const;
template hkbRagdollDriver * hkRefPtr<hkbRagdollDriver>::val() const;
