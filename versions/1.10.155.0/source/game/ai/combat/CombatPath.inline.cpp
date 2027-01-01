// The inline functions and templates of headers that the original's compiler wrote out for CombatPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PathingRequestFlyHover;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) PathingRequestFlyOrbit;
class __declspec(dllexport) PathingRequestFlyLand;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathmanager.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BSTArray<float, BSTArrayHeapAllocator>::BSTArray(BSTArray<float, BSScrapArrayAllocator> const &);
template bool CombatEventSource::IsEventRegistered<CombatPathStateChangeEvent const>() const;
template bool CombatEventSource::Notify<CombatPathStateChangeEvent>(CombatPathStateChangeEvent const &);
template bool CombatEventSource::NotifyInternal<CombatPathStateChangeEvent const>(CombatPathStateChangeEvent const &);
template bool BSPathingStreamRead::Read<BSPathingGoal>(BSPathingGoal &);
template bool BSPathingStreamWrite::Write<BSPathingGoal>(BSPathingGoal const &);
template BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>>::BSTArrayConstIterator(BSTTuple<BGSWorldLocation, float> const *);
template BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>::BSTTuple();
template BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>>::~BSTArrayConstIterator();
template BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>>::operator!=(BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>> const &) const;
template BSTTuple<BGSWorldLocation, float> & BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BGSWorldLocation, float> const & BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void CombatDelegate<void (CombatPathStateChangeEvent const &)>::operator()(CombatPathStateChangeEvent const &) const;
template void BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template __int64 CombatFlagsT<__int64>::GetMasked(__int64) const;
template bool BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<float> BSTArray<float, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>> BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSPathingGoal> BSTArray<BSPathingGoal, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<float> BSTArray<float, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>> BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSPathingGoal> BSTArray<BSPathingGoal, BSScrapArrayAllocator>::end() const;
