// The inline functions and templates of headers that the original's compiler wrote out for PlayerControls.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace SpellAttack { struct __declspec(dllexport) Event; }
class __declspec(dllexport) HeldStateHandler;
class __declspec(dllexport) PlayerInputHandler;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) NiPoint2;
class __declspec(dllexport) CompanionListener;
class __declspec(dllexport) PlayerControls;
class __declspec(dllexport) InputEvent;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) BSInputEventUser;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/movement/playercontrols.local.h"
#include "game/ai/playercharacter.h"
#include "game/interface/companionlistener.h"
#include "game/interface/hud/hudevents.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#ifdef BETAVERSION
#include "bscore/bstsmallarray.h"
#endif

template HeldStateHandler * BSBetaDyncast<HeldStateHandler *, PlayerInputHandler *>(PlayerInputHandler *);
template ButtonEvent const * BSBetaDyncast<ButtonEvent const *, InputEvent const *>(InputEvent const *);
template void BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<SpellAttack::Event> *const &>(unsigned int, unsigned int, BSTEventSink<SpellAttack::Event> *const &);
template void BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator>::ConstructItems<PlayerInputHandler *const &>(unsigned int, unsigned int, PlayerInputHandler *const &);
template unsigned int Find<BSTEventSink<SpellAttack::Event> *, ArrayEqualFunctor<BSTEventSink<SpellAttack::Event> *, BSTEventSink<SpellAttack::Event> *>, BSTArrayHeapAllocator, BSTEventSink<SpellAttack::Event> *>(BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<SpellAttack::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<SpellAttack::Event> *, BSTEventSink<SpellAttack::Event> *> const &);
template unsigned int Find<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator, BSTEventSink<SpellAttack::Event> *>(BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<SpellAttack::Event> *const &);
template unsigned int Find<HeldStateHandler *, ArrayEqualFunctor<HeldStateHandler *, PlayerInputHandler *>, BSTArrayHeapAllocator, PlayerInputHandler *>(BSTArray<HeldStateHandler *, BSTArrayHeapAllocator> const &, PlayerInputHandler *const &, unsigned int, ArrayEqualFunctor<HeldStateHandler *, PlayerInputHandler *> const &);
template unsigned int Find<HeldStateHandler *, BSTArrayHeapAllocator, PlayerInputHandler *>(BSTArray<HeldStateHandler *, BSTArrayHeapAllocator> const &, PlayerInputHandler *const &);
template unsigned int Find<PlayerInputHandler *, ArrayEqualFunctor<PlayerInputHandler *, PlayerInputHandler *>, BSTArrayHeapAllocator, PlayerInputHandler *>(BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator> const &, PlayerInputHandler *const &, unsigned int, ArrayEqualFunctor<PlayerInputHandler *, PlayerInputHandler *> const &);
template unsigned int Find<PlayerInputHandler *, BSTArrayHeapAllocator, PlayerInputHandler *>(BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator> const &, PlayerInputHandler *const &);
template bool IsInArray<BSTEventSink<SpellAttack::Event> *, ArrayEqualFunctor<BSTEventSink<SpellAttack::Event> *, BSTEventSink<SpellAttack::Event> *>, BSTArrayHeapAllocator, BSTEventSink<SpellAttack::Event> *>(BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<SpellAttack::Event> *const &, ArrayEqualFunctor<BSTEventSink<SpellAttack::Event> *, BSTEventSink<SpellAttack::Event> *> const &);
template bool IsInArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator, BSTEventSink<SpellAttack::Event> *>(BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<SpellAttack::Event> *const &);
template void BSTGlobalEvent::Notify<MeleeAttackJustReleasedEvent>(MeleeAttackJustReleasedEvent const &);
template HeldStateHandler *&& std::move<HeldStateHandler *&>(HeldStateHandler *&);
template BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<HeldStateHandler *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<SpellAttack::Event> *>::BSTArrayConstIterator(BSTEventSink<SpellAttack::Event> *const *);
template BSTArrayConstIterator<BSTEventSink<MeleeAttackJustReleasedEvent> *>::BSTArrayConstIterator(BSTEventSink<MeleeAttackJustReleasedEvent> *const *);
template BSTArrayConstIterator<HeldStateHandler *>::BSTArrayConstIterator(HeldStateHandler *const *);
template BSTArrayConstIterator<PlayerInputHandler *>::BSTArrayConstIterator(PlayerInputHandler *const *);
template BSTArrayIterator<BSTEventSink<SpellAttack::Event> *>::BSTArrayIterator(BSTEventSink<SpellAttack::Event> **);
template BSTArrayIterator<BSTEventSink<MeleeAttackJustReleasedEvent> *>::BSTArrayIterator(BSTEventSink<MeleeAttackJustReleasedEvent> **);
template BSTArrayIterator<HeldStateHandler *>::BSTArrayIterator(HeldStateHandler **);
template BSTArrayIterator<PlayerInputHandler *>::BSTArrayIterator(PlayerInputHandler **);
template BSTEventSource<SpellAttack::Event>::BSTEventSource();
template BSTSingletonSDM<PlayerControls, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<PlayerControls, BSTSingletonSDMOpStaticBuffer<PlayerControls>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<PlayerControls>::BSTSingletonSDMOpStaticBuffer();
template BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<HeldStateHandler *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<SpellAttack::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<MeleeAttackJustReleasedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<HeldStateHandler *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<PlayerInputHandler *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<SpellAttack::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<MeleeAttackJustReleasedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<HeldStateHandler *>::~BSTArrayIterator();
template BSTArrayIterator<PlayerInputHandler *>::~BSTArrayIterator();
template BSTSingletonSDM<PlayerControls, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<PlayerControls, BSTSingletonSDMOpStaticBuffer<PlayerControls>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<PlayerControls>::~BSTSingletonSDMOpStaticBuffer();
template bool BSTArrayConstIterator<BSTEventSink<SpellAttack::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<SpellAttack::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<MeleeAttackJustReleasedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<MeleeAttackJustReleasedEvent> *> const &) const;
template bool BSTArrayConstIterator<HeldStateHandler *>::operator!=(BSTArrayConstIterator<HeldStateHandler *> const &) const;
template bool BSTArrayConstIterator<PlayerInputHandler *>::operator!=(BSTArrayConstIterator<PlayerInputHandler *> const &) const;
template BSTEventSink<SpellAttack::Event> *const & BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template HeldStateHandler *const & BSTArray<HeldStateHandler *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template PlayerInputHandler *const & BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<SpellAttack::Event> *& BSTArrayIterator<BSTEventSink<SpellAttack::Event> *>::operator*() const;
template BSTEventSink<MeleeAttackJustReleasedEvent> *& BSTArrayIterator<BSTEventSink<MeleeAttackJustReleasedEvent> *>::operator*() const;
template HeldStateHandler *& BSTArrayIterator<HeldStateHandler *>::operator*() const;
template PlayerInputHandler *& BSTArrayIterator<PlayerInputHandler *>::operator*() const;
template BSTArrayIterator<BSTEventSink<SpellAttack::Event> *> & BSTArrayIterator<BSTEventSink<SpellAttack::Event> *>::operator++();
template BSTArrayIterator<BSTEventSink<MeleeAttackJustReleasedEvent> *> & BSTArrayIterator<BSTEventSink<MeleeAttackJustReleasedEvent> *>::operator++();
template BSTArrayIterator<HeldStateHandler *> & BSTArrayIterator<HeldStateHandler *>::operator++();
template BSTArrayIterator<PlayerInputHandler *> & BSTArrayIterator<PlayerInputHandler *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<SpellAttack::Event> *, BSTEventSink<SpellAttack::Event> *>::operator()(BSTEventSink<SpellAttack::Event> *const &, BSTEventSink<SpellAttack::Event> *const &) const;
template bool ArrayEqualFunctor<HeldStateHandler *, PlayerInputHandler *>::operator()(HeldStateHandler *const &, PlayerInputHandler *const &) const;
template bool ArrayEqualFunctor<PlayerInputHandler *, PlayerInputHandler *>::operator()(PlayerInputHandler *const &, PlayerInputHandler *const &) const;
template unsigned int BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<SpellAttack::Event> *const &);
template unsigned int BSTArray<HeldStateHandler *, BSTArrayHeapAllocator>::Add(HeldStateHandler *&&);
template unsigned int BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator>::Add(PlayerInputHandler *const &);
template unsigned int BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<HeldStateHandler *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<HeldStateHandler *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<HeldStateHandler *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<HeldStateHandler *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<SpellAttack::Event>::Notify(SpellAttack::Event const &);
template void BSTEventSource<MeleeAttackJustReleasedEvent>::Notify(MeleeAttackJustReleasedEvent const &);
template void BSTEventSource<SpellAttack::Event>::RegisterSink(BSTEventSink<SpellAttack::Event> *);
template void BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<HeldStateHandler *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<SpellAttack::Event>::UnregisterSink(BSTEventSink<SpellAttack::Event> *);
template BSTArrayIterator<BSTEventSink<SpellAttack::Event> *> BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<MeleeAttackJustReleasedEvent> *> BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<HeldStateHandler *> BSTArray<HeldStateHandler *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<PlayerInputHandler *> BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<SpellAttack::Event> *> BSTArray<BSTEventSink<SpellAttack::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<MeleeAttackJustReleasedEvent> *> BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<HeldStateHandler *> BSTArray<HeldStateHandler *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<PlayerInputHandler *> BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template BSTArray<PlayerControlsUtils::DebugData, BSTSmallArrayHeapAllocator<16>>::BSTArray();
template BSTArray<PlayerControlsData, BSTSmallArrayHeapAllocator<76>>::BSTArray();
template BSTSmallArray<PlayerControlsUtils::DebugData, 1>::BSTSmallArray();
template BSTSmallArray<PlayerControlsData, 1>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<76>::BSTSmallArrayHeapAllocator();
template BSTArray<PlayerControlsUtils::DebugData, BSTSmallArrayHeapAllocator<16>>::~BSTArray();
template BSTArray<PlayerControlsData, BSTSmallArrayHeapAllocator<76>>::~BSTArray();
template PlayerControlsUtils::DebugData & BSTArray<PlayerControlsUtils::DebugData, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int);
template PlayerControlsData & BSTArray<PlayerControlsData, BSTSmallArrayHeapAllocator<76>>::operator[](unsigned int);
template bool BSTSmallArrayHeapAllocator<76>::Allocate(unsigned int, unsigned int);
template void BSTArray<PlayerControlsUtils::DebugData, BSTSmallArrayHeapAllocator<16>>::Clear(bool);
template void BSTArray<PlayerControlsData, BSTSmallArrayHeapAllocator<76>>::Clear(bool);
template void BSTArray<PlayerControlsUtils::DebugData, BSTSmallArrayHeapAllocator<16>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTSmallArrayHeapAllocator<76>::Deallocate();
template void BSTArray<PlayerControlsUtils::DebugData, BSTSmallArrayHeapAllocator<16>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<PlayerControlsData, BSTSmallArrayHeapAllocator<76>>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTSmallArrayHeapAllocator<76>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<76>::QBuffer();
template bool BSTSmallArrayHeapAllocator<76>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTArray<PlayerControlsUtils::DebugData, BSTSmallArrayHeapAllocator<16>>::SetSize(unsigned int);
template bool BSTArray<PlayerControlsData, BSTSmallArrayHeapAllocator<76>>::SetSize(unsigned int);
#endif
