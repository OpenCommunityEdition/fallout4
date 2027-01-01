// The inline functions and templates of headers that the original's compiler wrote out for hknpCharacterProxy.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCharacterProxy;
struct __declspec(dllexport) hknpShapeCastQueryResult;

#include <new>
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasedefs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/simplexsolver/hksimplexsolver.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxyinternals.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasedefs.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxyinternals.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxylistener.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkSignal1<hknpWorld *>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCharacterProxy *, char const *);
template void hkArrayUtil::construct<hknpCharacterProxy::ObjectInteraction>(hknpCharacterProxy::ObjectInteraction *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpCharacterProxyInternals::TriggerHit>(hknpCharacterProxyInternals::TriggerHit *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkSurfaceConstraintInfo>(hkSurfaceConstraintInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkSurfaceConstraintInteraction>(hkSurfaceConstraintInteraction *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpCharacterProxy::Contact>(hknpCharacterProxy::Contact *, int, hknpCharacterProxy::Contact const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpCharacterProxy::TriggerShape>(hknpCharacterProxy::TriggerShape *, int, hknpCharacterProxy::TriggerShape const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpCharacterProxyListener *>(hknpCharacterProxyListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpCharacterProxy::Contact>(hknpCharacterProxy::Contact *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpCharacterProxyInternals::TriggerHit>(hknpCharacterProxyInternals::TriggerHit *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpCharacterProxy::TriggerShape>(hknpCharacterProxy::TriggerShape *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSurfaceConstraintInfo>(hkSurfaceConstraintInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSurfaceConstraintInteraction>(hkSurfaceConstraintInteraction *, int, hkTrait::TraitBool<0>);
template hknpCharacterProxy::Contact const * hkAddByteOffsetConst<hknpCharacterProxy::Contact>(hknpCharacterProxy::Contact const *, __int64);
template hknpCharacterProxy::TriggerShape const * hkAddByteOffsetConst<hknpCharacterProxy::TriggerShape>(hknpCharacterProxy::TriggerShape const *, __int64);
template hknpCharacterProxy::TriggerShape * hkAllocateStack<hknpCharacterProxy::TriggerShape>(int, char const *);
template hkSurfaceConstraintInfo * hkAllocateStack<hkSurfaceConstraintInfo>(int, char const *);
template hkSurfaceConstraintInteraction * hkAllocateStack<hkSurfaceConstraintInteraction>(int, char const *);
template void hkDeallocateStack<hknpCharacterProxy::TriggerShape>(hknpCharacterProxy::TriggerShape *, int);
template void hkDeallocateStack<hkSurfaceConstraintInfo>(hkSurfaceConstraintInfo *, int);
template void hkDeallocateStack<hkSurfaceConstraintInteraction>(hkSurfaceConstraintInteraction *, int);
template void hknpWorld::setBodyProperty<hknpCharacterProxyProperty>(hknpBodyId, unsigned short, hknpCharacterProxyProperty const &);
template hkSignal1<hknpWorld *>::Slot * hkSignal1<hknpWorld *>::subscribe<hknpCharacterProxy, void (hknpCharacterProxy::*)(hknpWorld *)>(hknpCharacterProxy *, void (hknpCharacterProxy::*)(hknpWorld *), char const *);
template hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterProxy, void (hknpCharacterProxy::*)(hknpWorld *)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCharacterProxy *, void (hknpCharacterProxy::*)(hknpWorld *), char const *);
template hkArray<hknpCharacterProxyListener *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpCharacterProxyInternals::TriggerHit, hkContainerHeapAllocator>::hkArray(hknpCharacterProxyInternals::TriggerHit *, int, int);
template hkArray<hknpCharacterProxy::TriggerShape, hkContainerHeapAllocator>::hkArray();
template hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkSurfaceConstraintInteraction, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpCharacterProxyListener *>::hkArrayBase();
template hkArrayBase<hknpCharacterProxy::Contact>::hkArrayBase();
template hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::hkArrayBase(hknpCharacterProxyInternals::TriggerHit *, int, int);
template hkArrayBase<hknpCharacterProxy::TriggerShape>::hkArrayBase();
template hkArrayBase<hkSurfaceConstraintInfo>::hkArrayBase();
template hkArrayBase<hkSurfaceConstraintInteraction>::hkArrayBase();
template hkDebugOnlyMember<hkBool>::hkDebugOnlyMember();
template hkInplaceArray<hknpCharacterProxyInternals::TriggerHit, 4, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalArray<hknpCharacterProxy::TriggerShape>::hkLocalArray(int);
template hkLocalArray<hkSurfaceConstraintInfo>::hkLocalArray(int);
template hkLocalArray<hkSurfaceConstraintInteraction>::hkLocalArray(int);
template hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterProxy, void (hknpCharacterProxy::*)(hknpWorld *)>::~MemberSlot();
template hkArray<hknpCharacterProxyListener *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpCharacterProxyInternals::TriggerHit, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpCharacterProxy::TriggerShape, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkSurfaceConstraintInteraction, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpCharacterProxyListener *>::~hkArrayBase();
template hkArrayBase<hknpCharacterProxy::Contact>::~hkArrayBase();
template hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::~hkArrayBase();
template hkArrayBase<hknpCharacterProxy::TriggerShape>::~hkArrayBase();
template hkArrayBase<hkSurfaceConstraintInfo>::~hkArrayBase();
template hkArrayBase<hkSurfaceConstraintInteraction>::~hkArrayBase();
template hkInplaceArray<hknpCharacterProxyInternals::TriggerHit, 4, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalArray<hknpCharacterProxy::TriggerShape>::~hkLocalArray();
template hkLocalArray<hkSurfaceConstraintInfo>::~hkLocalArray();
template hkLocalArray<hkSurfaceConstraintInteraction>::~hkLocalArray();
template void * hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterProxy, void (hknpCharacterProxy::*)(hknpWorld *)>::operator new(unsigned __int64);
template void hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterProxy, void (hknpCharacterProxy::*)(hknpWorld *)>::operator delete(void *, unsigned __int64);
template void hkEnum<hknpCharacterSurfaceInfo::SupportedState, unsigned char>::operator=(hknpCharacterSurfaceInfo::SupportedState);
template struct Emit<bool (hknpCharacterProxy::TriggerShape::*)(const hknpCharacterProxy::TriggerShape &), &hknpCharacterProxy::TriggerShape::operator==>;
template hknpCharacterProxyListener *& hkArrayBase<hknpCharacterProxyListener *>::operator[](int);
template hknpCharacterProxy::Contact & hkArrayBase<hknpCharacterProxy::Contact>::operator[](int);
template hknpCharacterProxy::ObjectInteraction const & hkArrayBase<hknpCharacterProxy::ObjectInteraction>::operator[](int) const;
template hknpCharacterProxyInternals::TriggerHit const & hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::operator[](int) const;
template hknpCharacterProxy::TriggerShape & hkArrayBase<hknpCharacterProxy::TriggerShape>::operator[](int);
template hknpCharacterProxy::TriggerShape const & hkArrayBase<hknpCharacterProxy::TriggerShape>::operator[](int) const;
template hkSurfaceConstraintInfo & hkArrayBase<hkSurfaceConstraintInfo>::operator[](int);
template hkSurfaceConstraintInteraction & hkArrayBase<hkSurfaceConstraintInteraction>::operator[](int);
template void hkArrayBase<hknpCharacterProxyListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpCharacterProxy::Contact>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpCharacterProxy::TriggerShape>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSurfaceConstraintInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSurfaceConstraintInteraction>::_clearAndDeallocate(hkMemoryAllocator &);
template hknpCharacterProxy::ObjectInteraction & hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_expandOne(hkMemoryAllocator &);
template hknpCharacterProxyInternals::TriggerHit & hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hknpCharacterProxy::Contact>::_pushBack(hkMemoryAllocator &, hknpCharacterProxy::Contact const &);
template void hkArrayBase<hknpCharacterProxy::TriggerShape>::_pushBack(hkMemoryAllocator &, hknpCharacterProxy::TriggerShape const &);
template hkResult hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkSurfaceConstraintInfo>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkSurfaceConstraintInteraction>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkSurfaceConstraintInfo>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkSurfaceConstraintInteraction>::_setSize(hkMemoryAllocator &, int);
template hkSurfaceConstraintInfo * hkArrayBase<hkSurfaceConstraintInfo>::begin();
template hkSurfaceConstraintInteraction * hkArrayBase<hkSurfaceConstraintInteraction>::begin();
template void hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterProxy, void (hknpCharacterProxy::*)(hknpWorld *)>::call(hknpWorld *);
template void hkArrayBase<hknpCharacterProxyListener *>::clear();
template void hkArrayBase<hknpCharacterProxy::Contact>::clear();
template void hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::clear();
template void hkArrayBase<hknpCharacterProxy::TriggerShape>::clear();
template void hkArrayBase<hkSurfaceConstraintInfo>::clear();
template void hkArrayBase<hkSurfaceConstraintInteraction>::clear();
template void hkArray<hknpCharacterProxyListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpCharacterProxyInternals::TriggerHit, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpCharacterProxy::TriggerShape, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSurfaceConstraintInteraction, hkContainerHeapAllocator>::clearAndDeallocate();
template hknpCharacterProxy::ObjectInteraction & hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator>::expandOne();
template hknpCharacterProxyInternals::TriggerHit & hkArray<hknpCharacterProxyInternals::TriggerHit, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hknpCharacterProxyListener *>::getCapacity() const;
template int hkArrayBase<hknpCharacterProxy::Contact>::getCapacity() const;
template int hkArrayBase<hknpCharacterProxy::ObjectInteraction>::getCapacity() const;
template int hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::getCapacity() const;
template int hkArrayBase<hknpCharacterProxy::TriggerShape>::getCapacity() const;
template int hkArrayBase<hkSurfaceConstraintInfo>::getCapacity() const;
template int hkArrayBase<hkSurfaceConstraintInteraction>::getCapacity() const;
template int hkArrayBase<hknpCharacterProxyListener *>::getSize() const;
template int hkArrayBase<hknpCharacterProxy::Contact>::getSize() const;
template int hkArrayBase<hknpCharacterProxy::ObjectInteraction>::getSize() const;
template int hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::getSize() const;
template int hkArrayBase<hknpCharacterProxy::TriggerShape>::getSize() const;
template int hkArrayBase<hkSurfaceConstraintInfo>::getSize() const;
template int hkArrayBase<hknpCharacterProxy::TriggerShape>::indexOf(hknpCharacterProxy::TriggerShape const &, int, int) const;
template hkBool hkArrayBase<hknpCharacterProxy::Contact>::isEmpty() const;
template unsigned int hkSignal1<hknpWorld *>::MemberSlot<hknpCharacterProxy, void (hknpCharacterProxy::*)(hknpWorld *)>::matchMethod(void const *, int) const;
template void hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator>::pushBack(hknpCharacterProxy::Contact const &);
template void hkArray<hknpCharacterProxy::TriggerShape, hkContainerHeapAllocator>::pushBack(hknpCharacterProxy::TriggerShape const &);
template void hkArrayBase<hknpCharacterProxy::TriggerShape>::removeAt(int);
template hkResult hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator>::reserve(int);
template struct Emit<void (hknpCharacterProxy::Contact::*)(const hknpShapeCastQueryResult &, const hkVector4f &), &hknpCharacterProxy::Contact::set>;
template void hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkSurfaceConstraintInteraction, hkContainerHeapAllocator>::setSize(int);
template void hkArrayBase<hkSurfaceConstraintInteraction>::setSizeUnchecked(int);
template hkBool hkLocalArray<hknpCharacterProxy::TriggerShape>::wasReallocated() const;
template hkBool hkLocalArray<hkSurfaceConstraintInfo>::wasReallocated() const;
template hkBool hkLocalArray<hkSurfaceConstraintInteraction>::wasReallocated() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hknpBodyId a0, unsigned int a1, float a2) { ::new (p) hknpCharacterProxyInternals::TriggerHit(a0, a1, a2); }
void EmitCall2(void *p) { ::new (p) hknpCharacterProxyInternals::TriggerHit(); }
void EmitCall3(void *p, hknpBodyId a0, unsigned int a1) { ::new (p) hknpCharacterProxy::TriggerShape(a0, a1); }
void EmitCall4(void *p) { ::new (p) hknpCharacterProxy::TriggerShape(); }
#pragma inline_depth()
