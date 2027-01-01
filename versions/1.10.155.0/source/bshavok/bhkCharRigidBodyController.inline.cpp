// The inline functions and templates of headers that the original's compiler wrote out for bhkCharRigidBodyController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkCharacterRigidBody;
struct __declspec(dllexport) bhkCharacterRigidBodyCinfo;
class __declspec(dllexport) bhkCharRigidBodyController;
class __declspec(dllexport) hknpCharacterRigidBodyListener;
class __declspec(dllexport) bhkCharRigidBodyControllerCinfo;
class __declspec(dllexport) hknpBSCharacterRigidBody;
class __declspec(dllexport) hknpCharacterRigidBody;
class __declspec(dllexport) hkContactPoint;

#include <xmmintrin.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharacterrigidbody.h"
#include "bshavok/bhkcharproxycontroller.h"
#include "bshavok/bhkcharrigidbodycontroller.h"
#include "bshavok/bhkcharrigidbodymanager.h"
#include "bshavok/bhkconvert.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodylistener.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, bhkCharRigidBodyController *, char const *);
template void BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharRigidBodyManager::HandleBumpedCharacterCmd const &>(unsigned int, unsigned int, bhkCharRigidBodyManager::HandleBumpedCharacterCmd const &);
template unsigned int Find<hknpBody const *, ArrayEqualFunctor<hknpBody const *, hknpBody const *>, BSScrapArrayAllocator, hknpBody const *>(BSTArray<hknpBody const *, BSScrapArrayAllocator> const &, hknpBody const *const &, unsigned int, ArrayEqualFunctor<hknpBody const *, hknpBody const *> const &);
template unsigned int Find<hknpBody const *, BSScrapArrayAllocator, hknpBody const *>(BSTArray<hknpBody const *, BSScrapArrayAllocator> const &, hknpBody const *const &);
template hknpCharacterRigidBody::ContactPointInfo * hkAllocateStack<hknpCharacterRigidBody::ContactPointInfo>(int, char const *);
template void hkDeallocateStack<hknpCharacterRigidBody::ContactPointInfo>(hknpCharacterRigidBody::ContactPointInfo *, int);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::subscribe<bhkCharRigidBodyController, void (bhkCharRigidBodyController::*)(hknpEventHandlerInput const &, hknpEvent const &)>(bhkCharRigidBodyController *, void (bhkCharRigidBodyController::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkBool hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::unsubscribe<bhkCharRigidBodyController, void (bhkCharRigidBodyController::*)(hknpEventHandlerInput const &, hknpEvent const &)>(bhkCharRigidBodyController *, void (bhkCharRigidBodyController::*)(hknpEventHandlerInput const &, hknpEvent const &));
template BSScrapArray<NiPointer<bhkCharProxyController>>::BSScrapArray(unsigned int);
template BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<bhkCharRigidBodyController, void (bhkCharRigidBodyController::*)(hknpEventHandlerInput const &, hknpEvent const &)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, bhkCharRigidBodyController *, void (bhkCharRigidBodyController::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkLocalArray<hknpCharacterRigidBody::ContactPointInfo>::hkLocalArray(int);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<bhkCharRigidBodyController, void (bhkCharRigidBodyController::*)(hknpEventHandlerInput const &, hknpEvent const &)>::~MemberSlot();
template hkLocalArray<hknpCharacterRigidBody::ContactPointInfo>::~hkLocalArray();
template void * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<bhkCharRigidBodyController, void (bhkCharRigidBodyController::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator new(unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<bhkCharRigidBodyController, void (bhkCharRigidBodyController::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator delete(void *, unsigned __int64);
template hknpBody const *const & BSTArray<hknpBody const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<hknpBody const *, hknpBody const *>::operator()(hknpBody const *const &, hknpBody const *const &) const;
template unsigned int BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(bhkCharRigidBodyManager::HandleBumpedCharacterCmd const &);
template unsigned int BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template bool BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template unsigned int BSTEventSource<bhkNonSupportContactEvent>::QNumSinks() const;
template hknpCharacterRigidBody::ContactPointInfo * hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::begin();
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<bhkCharRigidBodyController, void (bhkCharRigidBodyController::*)(hknpEventHandlerInput const &, hknpEvent const &)>::call(hknpEventHandlerInput const &, hknpEvent const &);
template hknpCharacterRigidBody::ContactPointInfo * hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::end();
template hkBool hkLocalArray<hknpCharacterRigidBody::ContactPointInfo>::wasReallocated() const;
