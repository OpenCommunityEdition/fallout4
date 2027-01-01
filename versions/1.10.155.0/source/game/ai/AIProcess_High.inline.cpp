// The inline functions and templates of headers that the original's compiler wrote out for AIProcess_High.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingAvoidNode;
struct __declspec(dllexport) DetectionEvent;
namespace NonMorphFaceManagement { struct __declspec(dllexport) InstanceData; }
struct __declspec(dllexport) MiddleLowProcessData;
class __declspec(dllexport) DetectionListener;
namespace AnimationSpeedInformationTypes { struct __declspec(dllexport) AnimationStateAdjustment; }
class __declspec(dllexport) TESPackage;
struct __declspec(dllexport) SubgraphIdentifier;
class __declspec(dllexport) AIProcess;
class __declspec(dllexport) BGSLoadedReferenceCollection;
class __declspec(dllexport) FleePackage;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) ActorMover;
class __declspec(dllexport) SpectatorPackage;
class __declspec(dllexport) TESSpellList;
class __declspec(dllexport) Crime;
class __declspec(dllexport) TESUseWeaponPackageData;
class __declspec(dllexport) TESPatrolPackageData;
class __declspec(dllexport) GuardActorPackageData;
class __declspec(dllexport) GuardPackageData;
class __declspec(dllexport) TrespassPackage;
class __declspec(dllexport) ActorKnowledge;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) Actor;
class __declspec(dllexport) DetectionState;
class __declspec(dllexport) TESFurniture;
class __declspec(dllexport) BoundAnimationData;
class __declspec(dllexport) ClipGeneratorData;
class __declspec(dllexport) BSFaceGenPendingHeadData;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) BGSAttractionRule;
class __declspec(dllexport) DialoguePackage;
namespace Movement { struct __declspec(dllexport) TypeData; }
class __declspec(dllexport) PathingRequestCover;
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) DialogueItem;
class __declspec(dllexport) BSFaceGenNiNode;
class __declspec(dllexport) PathingRequestFlyLand;
class __declspec(dllexport) BSFaceGenAnimationData;
class __declspec(dllexport) BSPathingGoal;

#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementquerydesireddeltas.h"
#include "bspathfinding/imovementsetstate.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsresource/bsresourceutil.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aiprocess_high.local.h"
#include "game/ai/aiprocesspriv.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/custompackages/dialoguepackage.h"
#include "game/ai/custompackages/fleepackage.h"
#include "game/ai/custompackages/guardpackage.h"
#include "game/ai/custompackages/spectatorpackage.h"
#include "game/ai/custompackages/trespasspackage.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/ai/detection/detectionstate.h"
#include "game/ai/movement/actormover.h"
#include "game/ai/nonmorphfacemanagement.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/dialogue/dialogueitem.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatapatrol.h"
#include "shared/ai/packagedatauseweapon.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradatalist.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/formcomponents/tesspelllist.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/lipsynchanim.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestcover.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/tesforms/character/bgsattractionrule.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#ifdef BETAVERSION
#include "bsanimation/bsanimationgraphevent.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSTSmartPointer<PathingRequestCover, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathfindingTemporary<PathingRequestCover> *);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlee *);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlee>(BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::AppendTo<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &) const;
template unsigned int ArrayPartitionRecursive<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator> &, TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator> &, TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>> const &, unsigned int, unsigned int);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<NiPoint3, NiPoint3A>(NiPoint3 const &, NiPoint3A const &);
template void ClearArray<QueuedDialogueType, BSTArrayHeapAllocator>(BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator> &, bool);
template bool CompareArraysIgnoreOrder<SubgraphIdentifier, ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier>, BSTSmallArrayHeapAllocator<16>, BSTSmallArrayHeapAllocator<16>>(BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>> const &, BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>> const &, ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier> const &);
template bool CompareArraysIgnoreOrder<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>, BSTSmallArrayHeapAllocator<16>>(BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>> const &, BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>> const &);
template void BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::ConstructItems<QueuedDialogueType *const &>(unsigned int, unsigned int, QueuedDialogueType *const &);
template void BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<unsigned int, NiPointer<ActorKnowledge>> const &>(unsigned int, unsigned int, BSTTuple<unsigned int, NiPointer<ActorKnowledge>> const &);
template void BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::ConstructItems<AnimationSpeedInformationTypes::AnimationStateAdjustment const &>(unsigned int, unsigned int, AnimationSpeedInformationTypes::AnimationStateAdjustment const &);
template void BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::ConstructItems<SubgraphIdentifier const &>(unsigned int, unsigned int, SubgraphIdentifier const &);
template void BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::ConstructItems<DEFAULT_OBJECT const &>(unsigned int, unsigned int, DEFAULT_OBJECT const &);
template bool BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::CopyTo<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &) const;
template unsigned int Find<AnimationSpeedInformationTypes::AnimationStateAdjustment, ArrayEqualFunctor<AnimationSpeedInformationTypes::AnimationStateAdjustment, AnimationSpeedInformationTypes::AnimationStateAdjustment>, BSTArrayHeapAllocator, AnimationSpeedInformationTypes::AnimationStateAdjustment>(BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator> const &, AnimationSpeedInformationTypes::AnimationStateAdjustment const &, unsigned int, ArrayEqualFunctor<AnimationSpeedInformationTypes::AnimationStateAdjustment, AnimationSpeedInformationTypes::AnimationStateAdjustment> const &);
template unsigned int Find<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator, BSTTuple<unsigned int, NiPointer<ActorKnowledge>>>(BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator> const &, BSTTuple<unsigned int, NiPointer<ActorKnowledge>> const &, TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator, BSTTuple<unsigned int, NiPointer<ActorKnowledge>>>(BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator> const &, BSTTuple<unsigned int, NiPointer<ActorKnowledge>> const &, TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>> const &, bool &);
template BSContainer::ForEachResult BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<QueuedDialogueType>>(BSContainer::ArrayElementDeleter<QueuedDialogueType> &);
template BSContainer::ForEachResult BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ForEach<RandomDialogueFunctor>(RandomDialogueFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<AITimeStamp>(BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSKeyword const *const &, AITimeStamp &) const;
template IMovementQueryDesiredDeltas * MovementControllerAI::GetInterface<IMovementQueryDesiredDeltas>();
template IMovementSetState * MovementControllerAI::GetInterface<IMovementSetState>();
template bool IsInArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, ArrayEqualFunctor<AnimationSpeedInformationTypes::AnimationStateAdjustment, AnimationSpeedInformationTypes::AnimationStateAdjustment>, BSTArrayHeapAllocator, AnimationSpeedInformationTypes::AnimationStateAdjustment>(BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator> const &, AnimationSpeedInformationTypes::AnimationStateAdjustment const &, ArrayEqualFunctor<AnimationSpeedInformationTypes::AnimationStateAdjustment, AnimationSpeedInformationTypes::AnimationStateAdjustment> const &);
template bool IsInArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator, AnimationSpeedInformationTypes::AnimationStateAdjustment>(BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator> const &, AnimationSpeedInformationTypes::AnimationStateAdjustment const &);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSKeyword const *const &, AITimeStamp const &)>(void (&)(BGSKeyword const *const &, AITimeStamp const &), bool);
template bool BGSLoadGameBuffer::LoadFormID<BGSListForm>(BGSListForm *&);
template bool BSResource::QBusy<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>> const &);
template bool BSResource::QFailed<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>> const &);
template void QuickSort<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator> &, TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSKeyword const *const &, AITimeStamp const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSKeyword const *const &, AITimeStamp const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int SortedInsert<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator> &, BSTTuple<unsigned int, NiPointer<ActorKnowledge>> const &, TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>> const &);
template BSContainer::ArrayElementDeleter<QueuedDialogueType>::ArrayElementDeleter();
template BSPathfindingTemporary<PathingRequestCover>::BSPathfindingTemporary();
template BSScrapArray<AttractData>::BSScrapArray(unsigned int);
template BSScrapArray<InteractionUtils::MarkerData>::BSScrapArray(unsigned int);
template BSScrapArray<PathingCoverLocation>::BSScrapArray();
template BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<AttractData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::BSTArray();
template BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::BSTArray();
template BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::BSTArray();
template BSTArrayConstIterator<QueuedDialogueType *>::BSTArrayConstIterator(QueuedDialogueType *const *);
template BSTArrayConstIterator<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>> const &);
template BSTArrayConstIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment>::BSTArrayConstIterator(AnimationSpeedInformationTypes::AnimationStateAdjustment const *);
template BSTArrayConstIterator<AnimationSystemUtils::UtilsClipData>::BSTArrayConstIterator(AnimationSystemUtils::UtilsClipData const *);
template BSTArrayIterator<QueuedDialogueType *>::BSTArrayIterator(QueuedDialogueType **);
template BSTArrayIterator<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>> const &);
template BSTArrayIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment>::BSTArrayIterator(AnimationSpeedInformationTypes::AnimationStateAdjustment *);
template BSTArrayIterator<AnimationSystemUtils::UtilsClipData>::BSTArrayIterator(AnimationSystemUtils::UtilsClipData *);
template BSTDefaultScatterTable<BGSKeyword const *, AITimeStamp>::BSTDefaultScatterTable();
template BSTHashMap<BGSKeyword const *, AITimeStamp, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, AITimeStamp, BSTDefaultScatterTable<BGSKeyword const *, AITimeStamp>>>::BSTHashMapBase();
template BSTScatterTable<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BGSKeyword const *, AITimeStamp>::BSTScatterTableDefaultKVStorage(BGSKeyword const *const &, AITimeStamp const &);
template BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> *, BGSKeyword const *const &, AITimeStamp const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSmallArray<IDLE_REPLAY_DELAY, 1>::BSTSmallArray();
template BSTSmallArray<DEFAULT_OBJECT, 2>::BSTSmallArray();
template BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTTuple<unsigned int, NiPointer<ActorKnowledge>>::BSTTuple(unsigned int const &, NiPointer<ActorKnowledge> const &);
template BSTTuple<unsigned int, NiPointer<ActorKnowledge>>::BSTTuple(BSTTuple<unsigned int, NiPointer<ActorKnowledge>> const &);
template BSTTuple<unsigned int, NiPointer<ActorKnowledge>>::BSTTuple();
template BSTTuple<float, bool>::BSTTuple(float const &, bool const &);
template TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>>::FirstObjectSortingFunctor();
template NiPointer<ActorKnowledge>::NiPointer(NiPointer<ActorKnowledge> const &);
template NiPointer<ActorKnowledge>::NiPointer(ActorKnowledge *);
template NiPointer<ActorKnowledge>::NiPointer();
template NiPointer<DetectionState>::NiPointer(NiPointer<DetectionState> const &);
template NiPointer<StandardDetectionListener>::NiPointer();
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator::Iterator(AnimationSpeedInformationTypes::AnimationStateAdjustment *, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Page *);
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator::Iterator(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator const &);
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Page::Page(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Page **&);
template BSPathfindingTemporary<PathingRequestCover>::~BSPathfindingTemporary();
template BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<AttractData, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::~BSTArray();
template BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::~BSTArray();
template BSTArrayConstIterator<QueuedDialogueType *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment>::~BSTArrayConstIterator();
template BSTArrayConstIterator<AnimationSystemUtils::UtilsClipData>::~BSTArrayConstIterator();
template BSTArrayIterator<QueuedDialogueType *>::~BSTArrayIterator();
template BSTArrayIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment>::~BSTArrayIterator();
template BSTArrayIterator<AnimationSystemUtils::UtilsClipData>::~BSTArrayIterator();
template BSTDefaultScatterTable<BGSKeyword const *, AITimeStamp>::~BSTDefaultScatterTable();
template BSTEventSink<BGSEventProcessedEvent>::~BSTEventSink();
template BSTEventSink<FirstThirdPersonSwitch::Event>::~BSTEventSink();
template BSTHashMap<BGSKeyword const *, AITimeStamp, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, AITimeStamp, BSTDefaultScatterTable<BGSKeyword const *, AITimeStamp>>>::~BSTHashMapBase();
template BSTScatterTable<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSmartPointer<PathingRequestCover, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTTuple<unsigned int, NiPointer<ActorKnowledge>>::~BSTTuple();
template NiPointer<ActorKnowledge>::~NiPointer();
template NiPointer<DetectionState>::~NiPointer();
template NiPointer<StandardDetectionListener>::~NiPointer();
template BSTArrayIterator<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>> const & BSTArrayIterator<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>>::operator=(BSTArrayIterator<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>> const &);
template BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount>::operator=(PathingRequestFlee *);
template NiPointer<ActorKnowledge> & NiPointer<ActorKnowledge>::operator=(ActorKnowledge *);
template NiPointer<StandardDetectionListener> & NiPointer<StandardDetectionListener>::operator=(StandardDetectionListener *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(AITimeStamp const &);
template bool BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator::operator==(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator const &) const;
template bool BSTArrayConstIterator<QueuedDialogueType *>::operator!=(BSTArrayConstIterator<QueuedDialogueType *> const &) const;
template bool BSTArrayConstIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment>::operator!=(BSTArrayConstIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment> const &) const;
template bool BSTArrayConstIterator<AnimationSystemUtils::UtilsClipData>::operator!=(BSTArrayConstIterator<AnimationSystemUtils::UtilsClipData> const &) const;
template bool BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::operator!=(BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>> const &);
template bool BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator::operator!=(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator const &) const;
template QueuedDialogueType *& BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, NiPointer<ActorKnowledge>> & BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, NiPointer<ActorKnowledge>> const & BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template AnimationSpeedInformationTypes::AnimationStateAdjustment const & BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template AttractData & BSTArray<AttractData, BSScrapArrayAllocator>::operator[](unsigned int);
template InteractionUtils::MarkerData const & BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::operator[](unsigned int) const;
template ObjectstoAcquire & BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::operator[](unsigned int);
template SubgraphIdentifier & BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int);
template SubgraphIdentifier const & BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int) const;
template PathingCoverLocation & BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::operator[](unsigned int);
template DEFAULT_OBJECT & BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template struct EmitConversion<NiPointer<ActorKnowledge>, ActorKnowledge *>;
template struct EmitConversion<NiPointer<StandardDetectionListener>, StandardDetectionListener *>;
template AnimationSpeedInformationTypes::AnimationStateAdjustment const & BSTArrayConstIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment>::operator*() const;
template SubgraphIdentifier const & BSTArrayConstIterator<SubgraphIdentifier>::operator*() const;
template QueuedDialogueType *& BSTArrayIterator<QueuedDialogueType *>::operator*() const;
template AnimationSpeedInformationTypes::AnimationStateAdjustment & BSTArrayIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment>::operator*() const;
template AnimationSystemUtils::UtilsClipData & BSTArrayIterator<AnimationSystemUtils::UtilsClipData>::operator*() const;
template AnimationSpeedInformationTypes::AnimationStateAdjustment & BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator::operator*();
template BSTArrayConstIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment> & BSTArrayConstIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment>::operator++();
template BSTArrayConstIterator<SubgraphIdentifier> & BSTArrayConstIterator<SubgraphIdentifier>::operator++();
template BSTArrayIterator<QueuedDialogueType *> & BSTArrayIterator<QueuedDialogueType *>::operator++();
template BSTArrayIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment> & BSTArrayIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment>::operator++();
template BSTArrayIterator<AnimationSystemUtils::UtilsClipData> & BSTArrayIterator<AnimationSystemUtils::UtilsClipData>::operator++();
template unsigned int BSTAtomicValue<unsigned int>::operator++();
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator & BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator::operator++();
template unsigned int BSTAtomicValue<unsigned int>::operator--();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<QueuedDialogueType>::operator()(QueuedDialogueType *);
template bool ArrayEqualFunctor<AnimationSpeedInformationTypes::AnimationStateAdjustment, AnimationSpeedInformationTypes::AnimationStateAdjustment>::operator()(AnimationSpeedInformationTypes::AnimationStateAdjustment const &, AnimationSpeedInformationTypes::AnimationStateAdjustment const &) const;
template int TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge>>::operator()(BSTTuple<unsigned int, NiPointer<ActorKnowledge>> const &, BSTTuple<unsigned int, NiPointer<ActorKnowledge>> const &) const;
template BSPathfindingTemporary<PathingRequestCover> * BSTSmartPointerIntrusiveRefCount<BSPathfindingTemporary<PathingRequestCover>>::Acquire(BSPathfindingTemporary<PathingRequestCover> *);
template ActorKnowledge * NiPointer<ActorKnowledge>::Acquire(ActorKnowledge *);
template DetectionState * NiPointer<DetectionState>::Acquire(DetectionState *);
template unsigned int BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::Add(QueuedDialogueType *const &);
template unsigned int BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::Add(AnimationSpeedInformationTypes::AnimationStateAdjustment const &);
template unsigned int BSTArray<AttractData, BSScrapArrayAllocator>::Add(AttractData &&);
template unsigned int BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::Add(SubgraphIdentifier const &);
template unsigned int BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::Add(DEFAULT_OBJECT const &);
template unsigned int BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Add(AnimationSpeedInformationTypes::AnimationStateAdjustment const &);
template void BSSimpleList<ObjectstoAcquire *>::AddTail(ObjectstoAcquire *const &, BSSimpleList<ObjectstoAcquire *> * (*)(ObjectstoAcquire *, void *), void *);
template unsigned int BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<AttractData, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();
template unsigned int BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Begin() const;
template void BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<AttractData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::Clear(bool);
template void BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Clear(bool);
template void BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::ClearFront(bool);
template void BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<EquippedItem, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> *, BGSKeyword const *const &, AITimeStamp const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<AttractData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::End() const;
template QueuedDialogueType *const & BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, AITimeStamp, BSTDefaultScatterTable<BGSKeyword const *, AITimeStamp>>>::GetAt(BGSKeyword const *const &, AITimeStamp &) const;
template BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSKeyword const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSKeyword const *const &, AITimeStamp &) const;
template SubgraphIdentifier & BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::GetFirst();
template unsigned int BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>>);
template BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> *);
template struct Emit<const BSTArray<BSFixedString, BSTArrayHeapAllocator> & (TESRace::*)() const, &TESRace::GetPhonemeNames>;
template ExtraDataList const * BSTSmartPointer<ExtraDataList const, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (FleePackage::*)(), &FleePackage::GetTeleportDoor>;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (GuardActorPackageData::*)() const, &GuardActorPackageData::GetWarnedActor>;
template BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<AttractData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::Insert(unsigned int, BSTTuple<unsigned int, NiPointer<ActorKnowledge>> const &);
template bool BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::IsInList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &) const;
template void BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSKeyword const *const &, AITimeStamp const &);
template char const * BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::PageEnd(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Page const *);
template AnimationSpeedInformationTypes::AnimationStateAdjustment const * BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::PageEndT(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Page const *);
template unsigned int BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::QAllocSize() const;
template bool BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::QEmpty() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<ProcessLists, BSTSingletonSDMOpStaticBuffer<ProcessLists>>>::QInitialized();
template BGSKeyword const *const & BSTScatterTableDefaultKVStorage<BGSKeyword const *, AITimeStamp>::QKey() const;
template BGSKeyword const *const & BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (ActorKnowledge::*)() const, &ActorKnowledge::QOwner>;
template unsigned int BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::QSize() const;
template BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template AITimeStamp const & BSTScatterTableDefaultKVStorage<BGSKeyword const *, AITimeStamp>::QValue() const;
template AITimeStamp const & BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<PathingRequestCover>::Release(PathingRequestCover *);
template void NiPointer<ActorKnowledge>::Release(ActorKnowledge *);
template void NiPointer<DetectionState>::Release(DetectionState *);
template void NiPointer<StandardDetectionListener>::Release(StandardDetectionListener *);
template void BSSimpleList<Crime *>::Remove(Crime *const &, void (*)(BSSimpleList<Crime *> *, void *), void *);
template void BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>> BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>>);
template BSTArrayIterator<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>> BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>>);
template void BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::RemoveHeadPage(bool);
template void * BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Reserve();
template bool BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, AITimeStamp, BSTDefaultScatterTable<BGSKeyword const *, AITimeStamp>>>::SetAt(BGSKeyword const *const &, AITimeStamp const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSKeyword const *const &, AITimeStamp const &);
template bool BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::SetSize(unsigned int);
template bool BSTArray<EquippedItem, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSKeyword const *, AITimeStamp>::SetValue(AITimeStamp const &);
template void BSTScatterTableEntry<BGSKeyword const *, AITimeStamp, ::BSTScatterTableDefaultKVStorage>::SetValue(AITimeStamp const &);
template void BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::Swap(BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator> &);
template void BSTArrayInternal::SwapItems<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, 16>::Swap(BSTTuple<unsigned int, NiPointer<ActorKnowledge>> *, BSTTuple<unsigned int, NiPointer<ActorKnowledge>> *);
template BSTArrayIterator<QueuedDialogueType *> BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment> BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment> BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<SubgraphIdentifier> BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::begin() const;
template BSTArrayIterator<AnimationSystemUtils::UtilsClipData> BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator>::begin();
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::begin() const;
template BSTArrayIterator<QueuedDialogueType *> BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment> BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<AnimationSpeedInformationTypes::AnimationStateAdjustment> BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<SubgraphIdentifier> BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::end() const;
template BSTArrayIterator<AnimationSystemUtils::UtilsClipData> BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator>::end();
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::end() const;

#ifdef BETAVERSION
template void ProcessLists::ForHighProcessArray<RandomDialogueStoryEventProcessor::VisitHighProcesses>(RandomDialogueStoryEventProcessor::VisitHighProcesses &) const;
template unsigned int SortedFind<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, FindSortedActorKnowledgeFunctor, BSTArrayHeapAllocator, unsigned int>(BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator> const &, unsigned int const &, FindSortedActorKnowledgeFunctor const &);
template BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTEventSource<BSAnimationGraphEvent>::BSTEventSource();
template BSTArray<BSTEventSink<BSAnimationGraphEvent> *, BSTArrayHeapAllocator>::~BSTArray();
#endif
