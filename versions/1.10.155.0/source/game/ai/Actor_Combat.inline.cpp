// The inline functions and templates of headers that the original's compiler wrote out for Actor_Combat.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) AutoCacheCombatActorHandles;
struct __declspec(dllexport) BGSCombatImpactEvent;
namespace Bleedout { struct __declspec(dllexport) Event; }
class __declspec(dllexport) CombatUtilities;
class __declspec(dllexport) ActorKnowledge;
class __declspec(dllexport) BSFlattenedBoneTree;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) BSFlattenedBoneRef;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) Actor;
class __declspec(dllexport) BGSBodyPartData;
class __declspec(dllexport) ActorPackage;
class __declspec(dllexport) BGSAttackData;
class __declspec(dllexport) ActorStance;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) EquippedItem;
struct __declspec(dllexport) hknpShapeCastQueryResult;
struct __declspec(dllexport) hknpClosestPointsQueryResult;

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/animationstancedata.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "game/ai/actor_combat.local.h"
#include "game/ai/actorpackage.h"
#include "game/ai/aiprocess.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/ai/detection/detectionstate.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "shared/ai/actordefshared.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/processlists.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Bleedout::Event> *const &>(unsigned int, unsigned int, BSTEventSink<Bleedout::Event> *const &);
template void BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ContractedDisease::Event> *const &>(unsigned int, unsigned int, BSTEventSink<ContractedDisease::Event> *const &);
template unsigned int Find<BSTEventSink<Bleedout::Event> *, ArrayEqualFunctor<BSTEventSink<Bleedout::Event> *, BSTEventSink<Bleedout::Event> *>, BSTArrayHeapAllocator, BSTEventSink<Bleedout::Event> *>(BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<Bleedout::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Bleedout::Event> *, BSTEventSink<Bleedout::Event> *> const &);
template unsigned int Find<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator, BSTEventSink<Bleedout::Event> *>(BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<Bleedout::Event> *const &);
template unsigned int Find<BSTEventSink<ContractedDisease::Event> *, ArrayEqualFunctor<BSTEventSink<ContractedDisease::Event> *, BSTEventSink<ContractedDisease::Event> *>, BSTArrayHeapAllocator, BSTEventSink<ContractedDisease::Event> *>(BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ContractedDisease::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ContractedDisease::Event> *, BSTEventSink<ContractedDisease::Event> *> const &);
template unsigned int Find<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator, BSTEventSink<ContractedDisease::Event> *>(BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ContractedDisease::Event> *const &);
template BGSObjectInstanceT<TESObjectLIGH> Actor::GetCurrentItem<TESObjectLIGH, 34>(BGSEquipIndex) const;
template BGSObjectInstanceT<TESObjectWEAP> Actor::GetCurrentItem<TESObjectWEAP, 43>(BGSEquipIndex) const;
template bool IsInArray<BSTEventSink<Bleedout::Event> *, ArrayEqualFunctor<BSTEventSink<Bleedout::Event> *, BSTEventSink<Bleedout::Event> *>, BSTArrayHeapAllocator, BSTEventSink<Bleedout::Event> *>(BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<Bleedout::Event> *const &, ArrayEqualFunctor<BSTEventSink<Bleedout::Event> *, BSTEventSink<Bleedout::Event> *> const &);
template bool IsInArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator, BSTEventSink<Bleedout::Event> *>(BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<Bleedout::Event> *const &);
template bool IsInArray<BSTEventSink<ContractedDisease::Event> *, ArrayEqualFunctor<BSTEventSink<ContractedDisease::Event> *, BSTEventSink<ContractedDisease::Event> *>, BSTArrayHeapAllocator, BSTEventSink<ContractedDisease::Event> *>(BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ContractedDisease::Event> *const &, ArrayEqualFunctor<BSTEventSink<ContractedDisease::Event> *, BSTEventSink<ContractedDisease::Event> *> const &);
template bool IsInArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator, BSTEventSink<ContractedDisease::Event> *>(BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ContractedDisease::Event> *const &);
template BGSObjectInstanceT<TESObjectLIGH>::BGSObjectInstanceT(BGSObjectInstanceT<TESObjectLIGH> const &);
template BGSObjectInstanceT<TESObjectLIGH>::BGSObjectInstanceT(BGSObjectInstance const &);
template BGSObjectInstanceT<TESObjectLIGH>::BGSObjectInstanceT(TESObjectLIGH *, TBO_InstanceData *);
template BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<Bleedout::Event> *>::BSTArrayConstIterator(BSTEventSink<Bleedout::Event> *const *);
template BSTArrayConstIterator<BSTEventSink<ContractedDisease::Event> *>::BSTArrayConstIterator(BSTEventSink<ContractedDisease::Event> *const *);
template BSTArrayIterator<BSTEventSink<Bleedout::Event> *>::BSTArrayIterator(BSTEventSink<Bleedout::Event> **);
template BSTArrayIterator<BSTEventSink<ContractedDisease::Event> *>::BSTArrayIterator(BSTEventSink<ContractedDisease::Event> **);
template BSTEventSource<Bleedout::Event>::BSTEventSource();
template BSTEventSource<ContractedDisease::Event>::BSTEventSource();
template BSTPoint2<char, BSTPointDefaultOps<char>>::BSTPoint2(char, char);
template BSTPoint2Base<char>::BSTPoint2Base(char, char);
template BGSObjectInstanceT<TESObjectLIGH>::~BGSObjectInstanceT();
template BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<Bleedout::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<ContractedDisease::Event> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<Bleedout::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<ContractedDisease::Event> *>::~BSTArrayIterator();
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>> & BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>::operator=(NiPointer<Actor> const &);
template bool BSTArrayConstIterator<BSTEventSink<Bleedout::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Bleedout::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ContractedDisease::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ContractedDisease::Event> *> const &) const;
template BSTEventSink<Bleedout::Event> *const & BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ContractedDisease::Event> *const & BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Bleedout::Event> *& BSTArrayIterator<BSTEventSink<Bleedout::Event> *>::operator*() const;
template BSTEventSink<ContractedDisease::Event> *& BSTArrayIterator<BSTEventSink<ContractedDisease::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<Bleedout::Event> *> & BSTArrayIterator<BSTEventSink<Bleedout::Event> *>::operator++();
template BSTArrayIterator<BSTEventSink<ContractedDisease::Event> *> & BSTArrayIterator<BSTEventSink<ContractedDisease::Event> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<Bleedout::Event> *, BSTEventSink<Bleedout::Event> *>::operator()(BSTEventSink<Bleedout::Event> *const &, BSTEventSink<Bleedout::Event> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ContractedDisease::Event> *, BSTEventSink<ContractedDisease::Event> *>::operator()(BSTEventSink<ContractedDisease::Event> *const &, BSTEventSink<ContractedDisease::Event> *const &) const;
template unsigned int BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Bleedout::Event> *const &);
template unsigned int BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ContractedDisease::Event> *const &);
template unsigned int BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<Bleedout::Event>::Notify(Bleedout::Event const &);
template void BSTEventSource<ContractedDisease::Event>::Notify(ContractedDisease::Event const &);
template struct Emit<const NiPointer<BGSAttackData> & (HitData::*)() const, &HitData::QAttackData>;
template NiPoint3 const & AnimationStanceFireLocationData<NiPoint3>::QFireLocation(BSTPoint2<char, BSTPointDefaultOps<char>> const &) const;
template NiPoint3 const & AnimationStanceFireLocationData<NiPoint3>::QFireLocation() const;
template BSTPoint2<char, BSTPointDefaultOps<char>> const & AnimationStanceFireLocationData<NiPoint3>::QGridExtents() const;
template unsigned int AnimationStanceFireLocationData<NiPoint3>::QGridOffset(BSTPoint2<char, BSTPointDefaultOps<char>> const &) const;
template BSTPoint2<float, BSTPointDefaultOps<float>> const & AnimationStanceFireLocationData<NiPoint3>::QGridSize() const;
template BSTPoint2<float, BSTPointDefaultOps<float>> const & AnimationStanceFireLocationData<NiPoint3>::QGridStart() const;
template bool AnimationStanceFireLocationData<NiPoint3>::QHasGrid() const;
template struct Emit<const NiPointer<BGSAttackData> & (*)(), &BGSAttackData::QNull>;
template struct Emit<float (HitData::*)() const, &HitData::QPushBack>;
template struct Emit<float (HitData::*)() const, &HitData::QReflectedDamage>;
template void BSTEventSource<Bleedout::Event>::RegisterSink(BSTEventSink<Bleedout::Event> *);
template void BSTEventSource<ContractedDisease::Event>::RegisterSink(BSTEventSink<ContractedDisease::Event> *);
template void BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<Bleedout::Event>::UnregisterSink(BSTEventSink<Bleedout::Event> *);
template void BSTEventSource<ContractedDisease::Event>::UnregisterSink(BSTEventSink<ContractedDisease::Event> *);
template bool hkFlags<void, int>::allAreSet(int) const;
template BSTArrayIterator<BSTEventSink<Bleedout::Event> *> BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ContractedDisease::Event> *> BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Bleedout::Event> *> BSTArray<BSTEventSink<Bleedout::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<ContractedDisease::Event> *> BSTArray<BSTEventSink<ContractedDisease::Event> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void TESObjectREFR::ForEachEquippedItem<GetCurrentWeaponHealthPctFunctor>(GetCurrentWeaponHealthPctFunctor &) const;
template void ProcessLists::ForHighProcessArray<SweepAttackFunctor>(SweepAttackFunctor &) const;
#endif
