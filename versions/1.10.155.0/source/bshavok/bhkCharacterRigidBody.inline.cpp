// The inline functions and templates of headers that the original's compiler wrote out for bhkCharacterRigidBody.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpBSCharacterRigidBody;

#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkcharacterrigidbody.h"
#include "bshavok/bhkcharrigidbodymanager.h"
#include "bshavok/bhkconvert.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpstepinput.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodylistener.h"

template hkSignal1<hknpWorld *>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSCharacterRigidBody *, char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSCharacterRigidBody *, char const *);
template hkSignal2<hknpWorld *, hknpStepInput const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSCharacterRigidBody *, char const *);
template void BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharRigidBodyManager::AddConstraintImmediateCmd const &>(unsigned int, unsigned int, bhkCharRigidBodyManager::AddConstraintImmediateCmd const &);
template void BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharRigidBodyManager::SetCharRBLinVelCmd const &>(unsigned int, unsigned int, bhkCharRigidBodyManager::SetCharRBLinVelCmd const &);
template void hkArrayUtil::construct<hknpCharacterRigidBody::ContactPointInfo>(hknpCharacterRigidBody::ContactPointInfo *, int, hkTrait::TraitBool<0>);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::subscribe<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>(hknpBSCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal1<hknpWorld *>::Slot * hkSignal1<hknpWorld *>::subscribe<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>(hknpBSCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpWorld *), char const *);
template hkSignal2<hknpWorld *, hknpStepInput const &>::Slot * hkSignal2<hknpWorld *, hknpStepInput const &>::subscribe<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>(hknpBSCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &), char const *);
template BSTArrayConstIterator<bhkCharRigidBodyManager::AddConstraintImmediateCmd>::BSTArrayConstIterator(bhkCharRigidBodyManager::AddConstraintImmediateCmd const *);
template BSTArrayConstIterator<bhkCharRigidBodyManager::HandleBumpedCharacterCmd>::BSTArrayConstIterator(bhkCharRigidBodyManager::HandleBumpedCharacterCmd const *);
template BSTArrayConstIterator<bhkCharRigidBodyManager::SetCharRBLinVelCmd>::BSTArrayConstIterator(bhkCharRigidBodyManager::SetCharRBLinVelCmd const *);
template BSTArrayConstIterator<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds>::BSTArrayConstIterator(bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal1<hknpWorld *>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpWorld *), char const *);
template hkSignal2<hknpWorld *, hknpStepInput const &>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpBSCharacterRigidBody *, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &), char const *);
template BSTArrayConstIterator<bhkCharRigidBodyManager::AddConstraintImmediateCmd>::~BSTArrayConstIterator();
template BSTArrayConstIterator<bhkCharRigidBodyManager::HandleBumpedCharacterCmd>::~BSTArrayConstIterator();
template BSTArrayConstIterator<bhkCharRigidBodyManager::SetCharRBLinVelCmd>::~BSTArrayConstIterator();
template BSTArrayConstIterator<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds>::~BSTArrayConstIterator();
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>::~MemberSlot();
template hkSignal1<hknpWorld *>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>::~MemberSlot();
template hkSignal2<hknpWorld *, hknpStepInput const &>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>::~MemberSlot();
template void * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator new(unsigned __int64);
template void * hkSignal1<hknpWorld *>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hknpStepInput const &>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>::operator new(unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator delete(void *, unsigned __int64);
template void hkSignal1<hknpWorld *>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpStepInput const &>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>::operator delete(void *, unsigned __int64);
template bool BSTArrayConstIterator<bhkCharRigidBodyManager::AddConstraintImmediateCmd>::operator!=(BSTArrayConstIterator<bhkCharRigidBodyManager::AddConstraintImmediateCmd> const &) const;
template bool BSTArrayConstIterator<bhkCharRigidBodyManager::HandleBumpedCharacterCmd>::operator!=(BSTArrayConstIterator<bhkCharRigidBodyManager::HandleBumpedCharacterCmd> const &) const;
template bool BSTArrayConstIterator<bhkCharRigidBodyManager::SetCharRBLinVelCmd>::operator!=(BSTArrayConstIterator<bhkCharRigidBodyManager::SetCharRBLinVelCmd> const &) const;
template bool BSTArrayConstIterator<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds>::operator!=(BSTArrayConstIterator<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds> const &) const;
template bhkCharRigidBodyManager::AddConstraintImmediateCmd const & BSTArrayConstIterator<bhkCharRigidBodyManager::AddConstraintImmediateCmd>::operator*() const;
template bhkCharRigidBodyManager::HandleBumpedCharacterCmd const & BSTArrayConstIterator<bhkCharRigidBodyManager::HandleBumpedCharacterCmd>::operator*() const;
template bhkCharRigidBodyManager::SetCharRBLinVelCmd const & BSTArrayConstIterator<bhkCharRigidBodyManager::SetCharRBLinVelCmd>::operator*() const;
template bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds const & BSTArrayConstIterator<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds>::operator*() const;
template BSTArrayConstIterator<bhkCharRigidBodyManager::AddConstraintImmediateCmd> & BSTArrayConstIterator<bhkCharRigidBodyManager::AddConstraintImmediateCmd>::operator++();
template BSTArrayConstIterator<bhkCharRigidBodyManager::HandleBumpedCharacterCmd> & BSTArrayConstIterator<bhkCharRigidBodyManager::HandleBumpedCharacterCmd>::operator++();
template BSTArrayConstIterator<bhkCharRigidBodyManager::SetCharRBLinVelCmd> & BSTArrayConstIterator<bhkCharRigidBodyManager::SetCharRBLinVelCmd>::operator++();
template BSTArrayConstIterator<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds> & BSTArrayConstIterator<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds>::operator++();
template unsigned int BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(bhkCharRigidBodyManager::AddConstraintImmediateCmd const &);
template unsigned int BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(bhkCharRigidBodyManager::SetCharRBLinVelCmd const &);
template unsigned int BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template unsigned int BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template void hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_setSize(hkMemoryAllocator &, int);
template BSTArrayConstIterator<bhkCharRigidBodyManager::AddConstraintImmediateCmd> BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
template BSTArrayConstIterator<bhkCharRigidBodyManager::HandleBumpedCharacterCmd> BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
template BSTArrayConstIterator<bhkCharRigidBodyManager::SetCharRBLinVelCmd> BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
template BSTArrayConstIterator<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds> BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
template hknpCharacterRigidBody::ContactPointInfo const * hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::begin() const;
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>::call(hknpEventHandlerInput const &, hknpEvent const &);
template void hkSignal1<hknpWorld *>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>::call(hknpWorld *);
template void hkSignal2<hknpWorld *, hknpStepInput const &>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>::call(hknpWorld *, hknpStepInput const &);
template void hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(hknpCharacterRigidBody::ContactPointInfo *, hknpCharacterRigidBody::ContactPointInfo const *, int);
template BSTArrayConstIterator<bhkCharRigidBodyManager::AddConstraintImmediateCmd> BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::end() const;
template BSTArrayConstIterator<bhkCharRigidBodyManager::HandleBumpedCharacterCmd> BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::end() const;
template BSTArrayConstIterator<bhkCharRigidBodyManager::SetCharRBLinVelCmd> BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::end() const;
template BSTArrayConstIterator<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds> BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>::end() const;
template unsigned int hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpEventHandlerInput const &, hknpEvent const &)>::matchMethod(void const *, int) const;
template unsigned int hkSignal1<hknpWorld *>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *)>::matchMethod(void const *, int) const;
template unsigned int hkSignal2<hknpWorld *, hknpStepInput const &>::MemberSlot<hknpBSCharacterRigidBody, void (hknpCharacterRigidBody::*)(hknpWorld *, hknpStepInput const &)>::matchMethod(void const *, int) const;
template void hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>::setSize(int);
