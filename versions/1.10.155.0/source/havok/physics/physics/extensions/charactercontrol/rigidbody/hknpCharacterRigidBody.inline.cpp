// The inline functions and templates of headers that the original's compiler wrote out for hknpCharacterRigidBody.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCharacterRigidBody;
class __declspec(dllexport) hkContactPoint;

#include <new>
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/common/internal/simplexsolver/hksimplexsolver.h"
#include "havok/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/physics/physics/collide/narrowphase/hknpmanifold.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpstepinput.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodylistener.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkSignal1<hknpWorld *>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCharacterRigidBody *, char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCharacterRigidBody *, char const *);
template hkSignal2<hknpWorld *, hknpStepInput const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCharacterRigidBody *, char const *);
template hkSignal2<hknpWorld *, hknpSolverData *>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCharacterRigidBody *, char const *);
template void hkArrayUtil::constructWithCopy<hknpCharacterRigidBody::ContactPointInfo>(hknpCharacterRigidBody::ContactPointInfo *, int, hknpCharacterRigidBody::ContactPointInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpCharacterRigidBody::ContactPointInfo>(hknpCharacterRigidBody::ContactPointInfo *, int, hkTrait::TraitBool<0>);
template hknpCharacterRigidBody::ContactPointInfo const * hkAddByteOffsetConst<hknpCharacterRigidBody::ContactPointInfo>(hknpCharacterRigidBody::ContactPointInfo const *, __int64);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::subscribe<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>(hknpCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal1<hknpWorld *>::Slot * hkSignal1<hknpWorld *>::subscribe<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>(hknpCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpWorld *), char const *);
template hkSignal2<hknpWorld *, hknpStepInput const &>::Slot * hkSignal2<hknpWorld *, hknpStepInput const &>::subscribe<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>(hknpCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &), char const *);
template hkSignal2<hknpWorld *, hknpSolverData *>::Slot * hkSignal2<hknpWorld *, hknpSolverData *>::subscribe<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpSolverData *)>(hknpCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpSolverData *), char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpWorld *), char const *);
template hkSignal2<hknpWorld *, hknpStepInput const &>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &), char const *);
template hkSignal2<hknpWorld *, hknpSolverData *>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpSolverData *)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpSolverData *), char const *);
template hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::hkArrayBase();
template hkEnum<hknpCharacterRigidBody::ContactType, unsigned char>::hkEnum();
template hkRefPtr<hknpCharacterRigidBodyListener>::hkRefPtr();
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>::~MemberSlot();
template hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>::~MemberSlot();
template hkSignal2<hknpWorld *, hknpStepInput const &>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>::~MemberSlot();
template hkSignal2<hknpWorld *, hknpSolverData *>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpSolverData *)>::~MemberSlot();
template hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::~hkArrayBase();
template hkRefPtr<hknpCharacterRigidBodyListener>::~hkRefPtr();
template hkSignal2<hknpWorld *, hknpSolverData *>::Slot::~Slot();
template void * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator new(unsigned __int64);
template void * hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hknpStepInput const &>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hknpSolverData *>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpSolverData *)>::operator new(unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator delete(void *, unsigned __int64);
template void hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpStepInput const &>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpSolverData *>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpSolverData *)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpSolverData *>::Slot::operator delete(void *, unsigned __int64);
template void hkEnum<hknpCharacterRigidBody::ContactType, unsigned char>::operator=(hknpCharacterRigidBody::ContactType);
template void hkRefPtr<hknpCharacterRigidBodyListener>::operator=(hknpCharacterRigidBodyListener *);
template hkBool hkEnum<hknpCharacterRigidBody::ContactType, unsigned char>::operator==(hknpCharacterRigidBody::ContactType) const;
template hkBool hkEnum<hknpCharacterRigidBody::ContactType, unsigned char>::operator!=(hknpCharacterRigidBody::ContactType) const;
template hknpCharacterRigidBody::ContactPointInfo & hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::operator[](int);
template hknpCharacterRigidBody::ContactPointInfo const & hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::operator[](int) const;
template struct EmitConversion<hkEnum<hknpWorld::AdditionMode, unsigned char>, hknpWorld::AdditionMode>;
template struct EmitConversion<hkRefPtr<hknpCharacterRigidBodyListener>, hknpCharacterRigidBodyListener *>;
template hknpCharacterRigidBodyListener * hkRefPtr<hknpCharacterRigidBodyListener>::operator->() const;
template void hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template hkSurfaceConstraintInfo & hkArrayBase<hkSurfaceConstraintInfo>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_pushBack(hkMemoryAllocator &, hknpCharacterRigidBody::ContactPointInfo const &);
template hkResult hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_reserve(hkMemoryAllocator &, int);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>::call(hknpEventHandlerInput const &, hknpEvent const &);
template void hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>::call(hknpWorld *);
template void hkSignal2<hknpWorld *, hknpStepInput const &>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>::call(hknpWorld *, hknpStepInput const &);
template void hkSignal2<hknpWorld *, hknpSolverData *>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpSolverData *)>::call(hknpWorld *, hknpSolverData *);
template void hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::clear();
template void hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template hkSurfaceConstraintInfo & hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::getCapacity() const;
template int hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::getSize() const;
template hkBool hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::isEmpty() const;
template unsigned int hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>::matchMethod(void const *, int) const;
template unsigned int hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>::matchMethod(void const *, int) const;
template unsigned int hkSignal2<hknpWorld *, hknpStepInput const &>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>::matchMethod(void const *, int) const;
template unsigned int hkSignal2<hknpWorld *, hknpSolverData *>::MemberSlot<hknpCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpSolverData *)>::matchMethod(void const *, int) const;
template void hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>::pushBack(hknpCharacterRigidBody::ContactPointInfo const &);
template hkResult hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>::reserve(int);
template hknpCharacterRigidBodyListener * hkRefPtr<hknpCharacterRigidBodyListener>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hknpCharacterRigidBody::ContactPointInfo(); }
void EmitCall2(void *p) { ::new (p) hknpSolverData::SimpleMaterial(); }
#pragma inline_depth()
