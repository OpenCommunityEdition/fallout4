// The inline functions and templates of headers that the original's compiler wrote out for Interactions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/animation/actoranimationchannels.h"
#include "game/ai/interactions.h"
#include "game/ai/refrinteraction.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/movement/imovementplayercontrols.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTAnimationGraphDataChannel<Actor, int, ::ActorCopyGraphVariableChannel> *);
template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTAnimationGraphDataChannel<Actor, float, ::ActorCopyGraphVariableChannel> *);
template BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MountInteraction *);
template BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MountInteraction *);
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add<BSTAnimationGraphDataChannel<Actor, int, ::ActorCopyGraphVariableChannel> *>(BSTAnimationGraphDataChannel<Actor, int, ::ActorCopyGraphVariableChannel> *);
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add<BSTAnimationGraphDataChannel<Actor, float, ::ActorCopyGraphVariableChannel> *>(BSTAnimationGraphDataChannel<Actor, float, ::ActorCopyGraphVariableChannel> *);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTAnimationGraphDataChannel<Actor, int, ::ActorCopyGraphVariableChannel> *>(unsigned int, unsigned int, BSTAnimationGraphDataChannel<Actor, int, ::ActorCopyGraphVariableChannel> *);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTAnimationGraphDataChannel<Actor, float, ::ActorCopyGraphVariableChannel> *>(unsigned int, unsigned int, BSTAnimationGraphDataChannel<Actor, float, ::ActorCopyGraphVariableChannel> *);
template IMovementSetPlayerControls * MovementControllerAI::GetInterface<IMovementSetPlayerControls>();
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>::UnsafeDowncast<Actor>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template AutoRegisterCreator<MountInteraction, BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>>::AutoRegisterCreator(RefrInteraction::INTERACT_METHOD const &);
template AutoRegisterFactory<BSTDerivedCreator<MountInteraction, RefrInteraction>, BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>>::AutoRegisterFactory(RefrInteraction::INTERACT_METHOD const &);
template BSTAnimationGraphDataChannel<Actor, int, ::ActorCopyGraphVariableChannel>::BSTAnimationGraphDataChannel(BSFixedString const &, Actor const &, int const &);
template BSTAnimationGraphDataChannel<Actor, float, ::ActorCopyGraphVariableChannel>::BSTAnimationGraphDataChannel(BSFixedString const &, Actor const &, float const &);
template BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTDerivedCreator<MountInteraction, RefrInteraction>::BSTDerivedCreator();
template AutoRegisterCreator<MountInteraction, BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MountInteraction, RefrInteraction>, BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>>::~AutoRegisterFactory();
template BSTAnimationGraphDataChannel<Actor, int, ::ActorCopyGraphVariableChannel>::~BSTAnimationGraphDataChannel();
template BSTAnimationGraphDataChannel<Actor, float, ::ActorCopyGraphVariableChannel>::~BSTAnimationGraphDataChannel();
template BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTDerivedCreator<MountInteraction, RefrInteraction>::~BSTDerivedCreator();
template BSTAnimationGraphDataChannel<Actor, int, ::ActorCopyGraphVariableChannel> * BSTSmartPointerIntrusiveRefCount<BSTAnimationGraphDataChannel<Actor, int, ::ActorCopyGraphVariableChannel>>::Acquire(BSTAnimationGraphDataChannel<Actor, int, ::ActorCopyGraphVariableChannel> *);
template BSTAnimationGraphDataChannel<Actor, float, ::ActorCopyGraphVariableChannel> * BSTSmartPointerIntrusiveRefCount<BSTAnimationGraphDataChannel<Actor, float, ::ActorCopyGraphVariableChannel>>::Acquire(BSTAnimationGraphDataChannel<Actor, float, ::ActorCopyGraphVariableChannel> *);
template MountInteraction * BSTSmartPointerIntrusiveRefCount<MountInteraction>::Acquire(MountInteraction *);
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template RefrInteraction * BSTDerivedCreator<MountInteraction, RefrInteraction>::Create() const;
template void BSTDerivedCreator<MountInteraction, RefrInteraction>::Destroy(RefrInteraction const *) const;
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTAnimationGraphDataChannel<Actor, int, ::ActorCopyGraphVariableChannel>::PollChannelUpdateImpl(bool);
template void BSTAnimationGraphDataChannel<Actor, float, ::ActorCopyGraphVariableChannel>::PollChannelUpdateImpl(bool);
template void ActorCopyGraphVariableChannel<Actor, int>::Reset(Actor const &);
template void ActorCopyGraphVariableChannel<Actor, float>::Reset(Actor const &);
template void BSTAnimationGraphDataChannel<Actor, int, ::ActorCopyGraphVariableChannel>::ResetImpl();
template void BSTAnimationGraphDataChannel<Actor, float, ::ActorCopyGraphVariableChannel>::ResetImpl();

#ifdef BETAVERSION
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::QAllocSize() const;
#endif
