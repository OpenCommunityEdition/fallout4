// The inline functions and templates of headers that the original's compiler wrote out for Actor_ActorValueOwner.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DragonSoulGained { struct __declspec(dllexport) Event; }
class __declspec(dllexport) Actor;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) ActorValueInfo;
class __declspec(dllexport) CombatState;
class __declspec(dllexport) ActorState;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/actor_actorvalueowner.local.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/ai/processlists.h"
#include "game/magic/magictarget.h"
#include "shared/ai/actorvalue.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/tesrace.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<DragonSoulGained::Event> *const &>(unsigned int, unsigned int, BSTEventSink<DragonSoulGained::Event> *const &);
template unsigned int Find<BSTEventSink<DragonSoulGained::Event> *, ArrayEqualFunctor<BSTEventSink<DragonSoulGained::Event> *, BSTEventSink<DragonSoulGained::Event> *>, BSTArrayHeapAllocator, BSTEventSink<DragonSoulGained::Event> *>(BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DragonSoulGained::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<DragonSoulGained::Event> *, BSTEventSink<DragonSoulGained::Event> *> const &);
template unsigned int Find<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator, BSTEventSink<DragonSoulGained::Event> *>(BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DragonSoulGained::Event> *const &);
template void ActiveEffectList::ForEach<HoldWardSpellsActiveEffectVisitor>(HoldWardSpellsActiveEffectVisitor &);
template void MagicTarget::ForEachActiveEffect<HoldWardSpellsActiveEffectVisitor>(HoldWardSpellsActiveEffectVisitor &);
template bool IsInArray<BSTEventSink<DragonSoulGained::Event> *, ArrayEqualFunctor<BSTEventSink<DragonSoulGained::Event> *, BSTEventSink<DragonSoulGained::Event> *>, BSTArrayHeapAllocator, BSTEventSink<DragonSoulGained::Event> *>(BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DragonSoulGained::Event> *const &, ArrayEqualFunctor<BSTEventSink<DragonSoulGained::Event> *, BSTEventSink<DragonSoulGained::Event> *> const &);
template bool IsInArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator, BSTEventSink<DragonSoulGained::Event> *>(BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DragonSoulGained::Event> *const &);
template BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<DragonSoulGained::Event> *>::BSTArrayConstIterator(BSTEventSink<DragonSoulGained::Event> *const *);
template BSTArrayIterator<BSTEventSink<DragonSoulGained::Event> *>::BSTArrayIterator(BSTEventSink<DragonSoulGained::Event> **);
template BSTEventSource<DragonSoulGained::Event>::BSTEventSource();
template BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<DragonSoulGained::Event> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<DragonSoulGained::Event> *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<DragonSoulGained::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<DragonSoulGained::Event> *> const &) const;
template BSTEventSink<DragonSoulGained::Event> *const & BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<DragonSoulGained::Event> *& BSTArrayIterator<BSTEventSink<DragonSoulGained::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<DragonSoulGained::Event> *> & BSTArrayIterator<BSTEventSink<DragonSoulGained::Event> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<DragonSoulGained::Event> *, BSTEventSink<DragonSoulGained::Event> *>::operator()(BSTEventSink<DragonSoulGained::Event> *const &, BSTEventSink<DragonSoulGained::Event> *const &) const;
template unsigned int BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<DragonSoulGained::Event> *const &);
template unsigned int BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<DragonSoulGained::Event>::Notify(DragonSoulGained::Event const &);
template void BSTEventSource<DragonSoulGained::Event>::RegisterSink(BSTEventSink<DragonSoulGained::Event> *);
template void BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<DragonSoulGained::Event>::UnregisterSink(BSTEventSink<DragonSoulGained::Event> *);
template BSTArrayIterator<BSTEventSink<DragonSoulGained::Event> *> BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<DragonSoulGained::Event> *> BSTArray<BSTEventSink<DragonSoulGained::Event> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template struct Emit<void (CombatState::*)(unsigned char), &CombatState::SetConfidence>;
#endif
