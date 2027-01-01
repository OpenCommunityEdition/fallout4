// The inline functions and templates of headers that the original's compiler wrote out for FOCollisionListener.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BGSCollisionSoundEvent;
struct __declspec(dllexport) hknpEvent;
struct __declspec(dllexport) hknpEventHandlerInput;
struct __declspec(dllexport) hknpContactSolverEvent;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/misc/bgsimpactmanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.h"
#include "havok/source/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/hknptypes.h"
#include "shared/ai/actorcause.h"
#include "shared/havok/focollisionlistener.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template struct Emit<float (*)(float, float), &hkMath::max2<float, float>>;
template BSTArray<FOCollisionListener::ObjectDamageImpactData, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<FOCollisionListener::ObjectDamageImpactData>::BSTArrayConstIterator(FOCollisionListener::ObjectDamageImpactData const *);
template BSTArrayIterator<FOCollisionListener::ObjectDamageImpactData>::BSTArrayIterator(FOCollisionListener::ObjectDamageImpactData *);
template BSTSingletonSDM<FOCollisionListener, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener, BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<FOCollisionListener>::BSTSingletonSDMOpStaticBuffer();
template NiPointer<ActorCause>::NiPointer(ActorCause *);
template BSTArrayConstIterator<FOCollisionListener::ObjectDamageImpactData>::~BSTArrayConstIterator();
template BSTArrayIterator<FOCollisionListener::ObjectDamageImpactData>::~BSTArrayIterator();
template BSTSingletonSDM<FOCollisionListener, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener, BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<FOCollisionListener>::~BSTSingletonSDMOpStaticBuffer();
template NiPointer<bhkNPCollisionObject> & NiPointer<bhkNPCollisionObject>::operator=(bhkNPCollisionObject *);
template hkBool hkEnum<hknpContactSolverType::Enum, unsigned char>::operator==(hknpContactSolverType::Enum) const;
template bool BSTArrayConstIterator<FOCollisionListener::ObjectDamageImpactData>::operator!=(BSTArrayConstIterator<FOCollisionListener::ObjectDamageImpactData> const &) const;
template FOCollisionListener::ObjectDamageImpactData & BSTArrayIterator<FOCollisionListener::ObjectDamageImpactData>::operator*() const;
template BSTArrayIterator<FOCollisionListener::ObjectDamageImpactData> & BSTArrayIterator<FOCollisionListener::ObjectDamageImpactData>::operator++();
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (ActorCause::*)(), &ActorCause::QActor>;
template BSTArrayIterator<FOCollisionListener::ObjectDamageImpactData> BSTArray<FOCollisionListener::ObjectDamageImpactData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<FOCollisionListener::ObjectDamageImpactData> BSTArray<FOCollisionListener::ObjectDamageImpactData, BSTArrayHeapAllocator>::end();
template struct Emit<const hknpMxContactJacobianBase<1> * (hknpContactSolverEvent::*)() const, &hknpContactSolverEvent::getJacobianMx>;
