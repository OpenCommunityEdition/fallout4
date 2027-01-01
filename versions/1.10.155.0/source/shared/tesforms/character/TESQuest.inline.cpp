// The inline functions and templates of headers that the original's compiler wrote out for TESQuest.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace QuestStatus { struct __declspec(dllexport) Event; }
namespace TESQuestEvent { struct __declspec(dllexport) Event; }
struct __declspec(dllexport) QUEST_DATA;
struct __declspec(dllexport) QUEST_DATA_PERSIST;
class __declspec(dllexport) BGSInstancedQuestObjective;
class __declspec(dllexport) PeriodicUpdateTimer;
class __declspec(dllexport) BGSDialogueBranch;
class __declspec(dllexport) TESQuestStageItem;
class __declspec(dllexport) TESQuestTarget;
class __declspec(dllexport) TESQuest;
class __declspec(dllexport) TESQuestStage;
class __declspec(dllexport) TESTopic;
class __declspec(dllexport) BGSLocAlias;
class __declspec(dllexport) BGSRefCollectionAlias;
class __declspec(dllexport) BGSBaseAlias;
class __declspec(dllexport) BGSRefAlias;
class __declspec(dllexport) BGSStoryEventMember;
class __declspec(dllexport) BGSStoryEvent;
class __declspec(dllexport) BGSStartQuestEvent;
struct __declspec(dllexport) BSTSmallIndexScatterTableUtil;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) BGSQuestObjective;
class __declspec(dllexport) BGSStoryTeller;
class __declspec(dllexport) BGSScene;
struct __declspec(dllexport) QUEST_STAGE_DATA;
#ifdef BETAVERSION
class __declspec(dllexport) TESConditionItem;
#endif

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstbtree.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstsmallindexscattertable.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/events/bgsstoryeventmember.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/enums.h"
#include "shared/misc/gridcell.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/bgsinstancedquestobjective.h"
#include "shared/tesforms/character/bgslocalias.h"
#include "shared/tesforms/character/bgsquestinstancetext.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsrefcollectionalias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquest.local.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/character/tesquesttarget.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicdef.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"
#ifdef BETAVERSION
#include "bscore/bstset.h"
#include "shared/ai/tesconditionitem.h"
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

template BSContainer::ForEachResult ForEachReferenceFunc<CheckRefAgainstConditionsFunc>::operator()<TESObjectCELL>(TESObjectCELL &) const;
template BSContainer::ForEachResult ForEachReferenceFunc<CheckRefAgainstConditionsFunc>::operator()<TESObjectCELL>(TESObjectCELL *) const;
template unsigned int BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::Add<BGSLocAlias *>(BGSLocAlias *);
template unsigned int BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::Add<BGSRefAlias *>(BGSRefAlias *);
template unsigned int BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::Add<BGSRefCollectionAlias *>(BGSRefCollectionAlias *);
template unsigned int BSTArray<TESCondition const *, BSScrapArrayAllocator>::Add<TESCondition *>(TESCondition *);
template unsigned int BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator>::Add<TESFile *, unsigned int>(TESFile *, unsigned int);
template unsigned int BGSStoryEventManager::AddEvent<BGSStartQuestEvent>(BGSStartQuestEvent const &);
template unsigned int AddUnique<BGSBaseAlias *, BSTArrayHeapAllocator>(BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> &, BGSBaseAlias *const &);
template unsigned int AddUnique<BGSScene *, BSTArrayHeapAllocator>(BSTArray<BGSScene *, BSTArrayHeapAllocator> &, BGSScene *const &);
template unsigned int AddUnique<TESTopic *, BSTArrayHeapAllocator>(BSTArray<TESTopic *, BSTArrayHeapAllocator> &, TESTopic *const &);
template void AllocateSufficient<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>> &, unsigned int);
template void ArrayQuickSortRecursive<TESQuest *, QuestSorter, BSScrapArrayAllocator>(BSTArray<TESQuest *, BSScrapArrayAllocator> &, QuestSorter const &, unsigned int, unsigned int);
template unsigned int BSCRC32::CRC<BGSDialogueBranch *>(BGSDialogueBranch *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSDialogueBranch *>(BGSDialogueBranch *const &, unsigned int, BSIntToType<8>);
template void ClearArray<SharedConditionCache, BSTArrayHeapAllocator>(BSTArray<SharedConditionCache *, BSTArrayHeapAllocator> &, bool);
template void ClearArray<BGSQuestInstanceText, BSTArrayHeapAllocator>(BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator> &, bool);
template void ClearArray<BGSQuestObjective, BSTArrayHeapAllocator>(BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator> &, bool);
template void ClearArray<TESQuestStage, BSTArrayHeapAllocator>(BSTArray<TESQuestStage *, BSTArrayHeapAllocator> &, bool);
template void BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSDialogueBranch *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESQuest const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<SharedConditionCache *, BSTArrayHeapAllocator>::ConstructItems<SharedConditionCache *const &>(unsigned int, unsigned int, SharedConditionCache *const &);
template void BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<QuestStatus::Event> *const &>(unsigned int, unsigned int, BSTEventSink<QuestStatus::Event> *const &);
template void BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<TESQuestEvent::Event> *const &>(unsigned int, unsigned int, BSTEventSink<TESQuestEvent::Event> *const &);
template void BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::ConstructItems<BGSBaseAlias *const &>(unsigned int, unsigned int, BGSBaseAlias *const &);
template void BSTArray<BGSLocation *, BSScrapArrayAllocator>::ConstructItems<BGSLocation *const &>(unsigned int, unsigned int, BGSLocation *const &);
template void BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::ConstructItems<BGSQuestInstanceText *const &>(unsigned int, unsigned int, BGSQuestInstanceText *const &);
template void BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::ConstructItems<BGSQuestObjective *const &>(unsigned int, unsigned int, BGSQuestObjective *const &);
template void BSTArray<BGSScene *, BSTArrayHeapAllocator>::ConstructItems<BGSScene *const &>(unsigned int, unsigned int, BGSScene *const &);
template void BSTArray<TESQuest *, BSScrapArrayAllocator>::ConstructItems<TESQuest *const &>(unsigned int, unsigned int, TESQuest *const &);
template void BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::ConstructItems<TESQuestStage *const &>(unsigned int, unsigned int, TESQuestStage *const &);
template void BSTArray<TESTopic *, BSTArrayHeapAllocator>::ConstructItems<TESTopic *const &>(unsigned int, unsigned int, TESTopic *const &);
template void BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>::ConstructItems<BGSLocationReferenceIDArray const &>(unsigned int, unsigned int, BGSLocationReferenceIDArray const &);
template void BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::ConstructItems<UNLOADED_NPC_DATA const &>(unsigned int, unsigned int, UNLOADED_NPC_DATA const &);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::ConstructItems<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &>(unsigned int, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template void BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::ConstructItems<BGSLocAlias *>(unsigned int, unsigned int, BGSLocAlias *);
template void BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::ConstructItems<BGSRefAlias *>(unsigned int, unsigned int, BGSRefAlias *);
template void BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::ConstructItems<BGSRefCollectionAlias *>(unsigned int, unsigned int, BGSRefCollectionAlias *);
template void BSTArray<TESCondition const *, BSScrapArrayAllocator>::ConstructItems<TESCondition *>(unsigned int, unsigned int, TESCondition *);
template void BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<TESFile *, unsigned int>(unsigned int, unsigned int, TESFile *, unsigned int);
template unsigned int Find<BSTEventSink<QuestStatus::Event> *, ArrayEqualFunctor<BSTEventSink<QuestStatus::Event> *, BSTEventSink<QuestStatus::Event> *>, BSTArrayHeapAllocator, BSTEventSink<QuestStatus::Event> *>(BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<QuestStatus::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<QuestStatus::Event> *, BSTEventSink<QuestStatus::Event> *> const &);
template unsigned int Find<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator, BSTEventSink<QuestStatus::Event> *>(BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<QuestStatus::Event> *const &);
template unsigned int Find<BSTEventSink<TESQuestEvent::Event> *, ArrayEqualFunctor<BSTEventSink<TESQuestEvent::Event> *, BSTEventSink<TESQuestEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<TESQuestEvent::Event> *>(BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<TESQuestEvent::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<TESQuestEvent::Event> *, BSTEventSink<TESQuestEvent::Event> *> const &);
template unsigned int Find<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<TESQuestEvent::Event> *>(BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<TESQuestEvent::Event> *const &);
template unsigned int Find<BGSBaseAlias *, BSTArrayHeapAllocator, BGSBaseAlias *>(BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> const &, BGSBaseAlias *const &);
template unsigned int Find<BGSScene *, ArrayEqualFunctor<BGSScene *, BGSScene *>, BSTArrayHeapAllocator, BGSScene *>(BSTArray<BGSScene *, BSTArrayHeapAllocator> const &, BGSScene *const &, unsigned int, ArrayEqualFunctor<BGSScene *, BGSScene *> const &);
template unsigned int Find<BGSScene *, BSTArrayHeapAllocator, BGSScene *>(BSTArray<BGSScene *, BSTArrayHeapAllocator> const &, BGSScene *const &);
template unsigned int Find<TESGlobal *, ArrayEqualFunctor<TESGlobal *, TESGlobal *>, BSTArrayHeapAllocator, TESGlobal *>(BSTArray<TESGlobal *, BSTArrayHeapAllocator> const &, TESGlobal *const &, unsigned int, ArrayEqualFunctor<TESGlobal *, TESGlobal *> const &);
template unsigned int Find<TESQuestTarget *, BSScrapArrayAllocator, TESQuestTarget *>(BSTArray<TESQuestTarget *, BSScrapArrayAllocator> const &, TESQuestTarget *const &);
template unsigned int Find<TESQuestTarget *, BSTArrayHeapAllocator, TESQuestTarget *>(BSTArray<TESQuestTarget *, BSTArrayHeapAllocator> const &, TESQuestTarget *const &);
template unsigned int Find<TESTopic *, ArrayEqualFunctor<TESTopic *, TESTopic *>, BSTArrayHeapAllocator, TESTopic *>(BSTArray<TESTopic *, BSTArrayHeapAllocator> const &, TESTopic *const &, unsigned int, ArrayEqualFunctor<TESTopic *, TESTopic *> const &);
template unsigned int Find<TESTopic *, BSTArrayHeapAllocator, TESTopic *>(BSTArray<TESTopic *, BSTArrayHeapAllocator> const &, TESTopic *const &);
template unsigned int Find<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTSmallArrayHeapAllocator<4>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, unsigned int, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template unsigned int Find<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int Find<BGSInstancedQuestObjective, ArrayEqualFunctor<BGSInstancedQuestObjective, BGSInstancedQuestObjective>, BSTArrayHeapAllocator, BGSInstancedQuestObjective>(BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> const &, BGSInstancedQuestObjective const &, unsigned int, ArrayEqualFunctor<BGSInstancedQuestObjective, BGSInstancedQuestObjective> const &);
template unsigned int Find<BGSInstancedQuestObjective, BSTArrayHeapAllocator, BGSInstancedQuestObjective>(BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> const &, BGSInstancedQuestObjective const &);
template BSContainer::ForEachResult ProcessLists::ForAllActorsInProcessLevel<CheckRefAgainstConditionsFunc>(CheckRefAgainstConditionsFunc const &, PROCESS_TYPE) const;
template BSContainer::ForEachResult BSTArray<SharedConditionCache *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<SharedConditionCache>>(BSContainer::ArrayElementDeleter<SharedConditionCache> &);
template BSContainer::ForEachResult BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSQuestInstanceText>>(BSContainer::ArrayElementDeleter<BGSQuestInstanceText> &);
template BSContainer::ForEachResult BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSQuestObjective>>(BSContainer::ArrayElementDeleter<BGSQuestObjective> &);
template BSContainer::ForEachResult BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<TESQuestStage>>(BSContainer::ArrayElementDeleter<TESQuestStage> &);
template BSContainer::ForEachResult BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ForEach<ActorDialogueChecker>(ActorDialogueChecker &) const;
template BSContainer::ForEachResult BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::ForEach<TextDataClearFunc>(TextDataClearFunc &);
template void BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::ForEach<TESQuest::ForEachTopicFunctor<TESQuest::ClearAllSaidOnceInfosFunctor>>(TESQuest::ForEachTopicFunctor<TESQuest::ClearAllSaidOnceInfosFunctor> const &) const;
template void BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::ForEach<TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor>>(TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor> const &) const;
template void BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::ForEach<TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>>(TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor> const &) const;
template void BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::ForEach<TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor>>(TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor> const &) const;
template void BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::ForEach<TESQuest::ForEachTopicFunctor<TESQuest::HasGreetingsFunctor>>(TESQuest::ForEachTopicFunctor<TESQuest::HasGreetingsFunctor> const &) const;
template void BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::ForEach<TESQuest::ForEachTopicFunctor<TESQuest::HasHellosFunctor>>(TESQuest::ForEachTopicFunctor<TESQuest::HasHellosFunctor> const &) const;
template BSContainer::ForEachResult BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::ForEach<CheckRefAgainstConditionsFunc>(CheckRefAgainstConditionsFunc &);
template void BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::ForEach<TESQuest::ClearArraysFunctor>(TESQuest::ClearArraysFunctor const &) const;
template BSContainer::ForEachResult BSTArray<TESTopic *, BSTArrayHeapAllocator>::ForEach<TESQuest::GetAllMatchingInfosFunctor>(TESQuest::GetAllMatchingInfosFunctor &);
template void TESQuest::ForEachAlias<FindForceIntoFunc>(FindForceIntoFunc &) const;
template void TESQuest::ForEachAlias<SetForcedIntoFunc>(SetForcedIntoFunc &);
template void TESQuest::ForEachAlias<TextDataClearFunc>(TextDataClearFunc &);
template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<ForEachReferenceFunc<CheckRefAgainstConditionsFunc>>(ForEachReferenceFunc<CheckRefAgainstConditionsFunc> const &, TESObjectCELL *);
template void TESDataHandler::ForEachFormOfType<CheckUnloadedRefsFunctor>(ENUM_FORM_ID, CheckUnloadedRefsFunctor &);
template void TESDataHandler::ForEachFormOfType<GetAllGoodLocationsFunctor>(ENUM_FORM_ID, GetAllGoodLocationsFunctor &);
template void TESDataHandler::ForEachFormOfType<LocationUnloadedUniqueActorFunctor>(ENUM_FORM_ID, LocationUnloadedUniqueActorFunctor &);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor>>(TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<TESQuest::ClearArraysFunctor>(TESQuest::ClearArraysFunctor const &) const;
template BSContainer::ForEachResult TES::ForEachInteriorCell<ForEachReferenceFunc<CheckRefAgainstConditionsFunc>>(ForEachReferenceFunc<CheckRefAgainstConditionsFunc> const &, TESObjectCELL *);
template void ExtraDataList::ForEachLinkedRef<CheckRefAgainstConditionsFunc>(CheckRefAgainstConditionsFunc const &);
template BSContainer::ForEachResult TES::ForEachLoadedCell<ForEachReferenceFunc<CheckRefAgainstConditionsFunc>>(ForEachReferenceFunc<CheckRefAgainstConditionsFunc> const &, TESObjectCELL *) const;
template BSContainer::ForEachResult TES::ForEachLoadedReference<CheckRefAgainstConditionsFunc>(CheckRefAgainstConditionsFunc const &, TESObjectCELL *) const;
template BSContainer::ForEachResult TESWorldSpace::ForEachMobilePersistentRef<CheckRefAgainstConditionsFunc>(CheckRefAgainstConditionsFunc &);
template void ExtraLinkedRef::ForEachPair<CheckRefAgainstConditionsFunc>(CheckRefAgainstConditionsFunc const &, bool);
template BSContainer::ForEachResult TESObjectCELL::ForEachReference<CheckRefAgainstConditionsFunc>(CheckRefAgainstConditionsFunc const &);
template BSContainer::ForEachResult BGSLocation::ForEachUniqueNPC<FindUnloadedUniqueActorForAliasVisitor>(FindUnloadedUniqueActorForAliasVisitor &) const;
template BSContainer::ForEachResult BGSLocation::ForEachUniqueNPC<FindUnloadedUniqueNPCRefsForAliasVisitor>(FindUnloadedUniqueNPCRefsForAliasVisitor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSBaseAlias const *const &, unsigned int &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTArray<TESTopic *, BSTArrayHeapAllocator> *>(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<TESFile *>(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESQuest const *const &, TESFile *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESQuest const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template bool TESFile::GetChunkDataStruct<OLD_QUEST_DATA>(OLD_QUEST_DATA &);
template bool TESFile::GetChunkDataStruct<QUEST_DATA_PERSIST>(QUEST_DATA_PERSIST &);
template bool BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, TESQuest const *const &, TESQuest const *const &, BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(TESQuest const *const &, TESQuest const *const &, BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool IsInArray<BSTEventSink<QuestStatus::Event> *, ArrayEqualFunctor<BSTEventSink<QuestStatus::Event> *, BSTEventSink<QuestStatus::Event> *>, BSTArrayHeapAllocator, BSTEventSink<QuestStatus::Event> *>(BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<QuestStatus::Event> *const &, ArrayEqualFunctor<BSTEventSink<QuestStatus::Event> *, BSTEventSink<QuestStatus::Event> *> const &);
template bool IsInArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator, BSTEventSink<QuestStatus::Event> *>(BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<QuestStatus::Event> *const &);
template bool IsInArray<BSTEventSink<TESQuestEvent::Event> *, ArrayEqualFunctor<BSTEventSink<TESQuestEvent::Event> *, BSTEventSink<TESQuestEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<TESQuestEvent::Event> *>(BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<TESQuestEvent::Event> *const &, ArrayEqualFunctor<BSTEventSink<TESQuestEvent::Event> *, BSTEventSink<TESQuestEvent::Event> *> const &);
template bool IsInArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<TESQuestEvent::Event> *>(BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<TESQuestEvent::Event> *const &);
template bool IsInArray<TESGlobal *, ArrayEqualFunctor<TESGlobal *, TESGlobal *>, BSTArrayHeapAllocator, TESGlobal *>(BSTArray<TESGlobal *, BSTArrayHeapAllocator> const &, TESGlobal *const &, ArrayEqualFunctor<TESGlobal *, TESGlobal *> const &);
template bool IsInArray<TESGlobal *, BSTArrayHeapAllocator, TESGlobal *>(BSTArray<TESGlobal *, BSTArrayHeapAllocator> const &, TESGlobal *const &);
template bool IsInArray<TESQuestTarget *, ArrayEqualFunctor<TESQuestTarget *, TESQuestTarget *>, BSScrapArrayAllocator, TESQuestTarget *>(BSTArray<TESQuestTarget *, BSScrapArrayAllocator> const &, TESQuestTarget *const &, ArrayEqualFunctor<TESQuestTarget *, TESQuestTarget *> const &);
template bool IsInArray<TESQuestTarget *, ArrayEqualFunctor<TESQuestTarget *, TESQuestTarget *>, BSTArrayHeapAllocator, TESQuestTarget *>(BSTArray<TESQuestTarget *, BSTArrayHeapAllocator> const &, TESQuestTarget *const &, ArrayEqualFunctor<TESQuestTarget *, TESQuestTarget *> const &);
template bool IsInArray<TESQuestTarget *, BSScrapArrayAllocator, TESQuestTarget *>(BSTArray<TESQuestTarget *, BSScrapArrayAllocator> const &, TESQuestTarget *const &);
template bool IsInArray<TESQuestTarget *, BSTArrayHeapAllocator, TESQuestTarget *>(BSTArray<TESQuestTarget *, BSTArrayHeapAllocator> const &, TESQuestTarget *const &);
template bool IsInArray<BGSInstancedQuestObjective, ArrayEqualFunctor<BGSInstancedQuestObjective, BGSInstancedQuestObjective>, BSTArrayHeapAllocator, BGSInstancedQuestObjective>(BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> const &, BGSInstancedQuestObjective const &, ArrayEqualFunctor<BGSInstancedQuestObjective, BGSInstancedQuestObjective> const &);
template bool IsInArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator, BGSInstancedQuestObjective>(BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> const &, BGSInstancedQuestObjective const &);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &)>(void (&)(BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESQuest const *const &, TESFile *const &)>(void (&)(TESQuest const *const &, TESFile *const &), bool);
template void QuickSort<TESQuest *, QuestSorter, BSScrapArrayAllocator>(BSTArray<TESQuest *, BSScrapArrayAllocator> &, QuestSorter const &);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> & RandomElement<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> &);
template bool RemoveFirstEqual<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTSmallArrayHeapAllocator<4>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>> &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template bool RemoveFirstEqual<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>> &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSBaseAlias const *const &, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESQuest const *const &, TESFile *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl<BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(TESQuest const *const &, TESQuest const *const &, BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSBaseAlias const *const &, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESQuest const *const &, TESFile *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template TESGlobal *&& std::move<TESGlobal *&>(TESGlobal *&);
template BSContainer::ArrayElementDeleter<SharedConditionCache>::ArrayElementDeleter();
template BSContainer::ArrayElementDeleter<BGSQuestInstanceText>::ArrayElementDeleter();
template BSContainer::ArrayElementDeleter<BGSQuestObjective>::ArrayElementDeleter();
template BSContainer::ArrayElementDeleter<TESQuestStage>::ArrayElementDeleter();
template BSScrapArray<BGSLocation *>::BSScrapArray(unsigned int);
template BSScrapArray<TESQuest *>::BSScrapArray();
template BSScrapArray<TESCondition const *>::BSScrapArray();
template BSSimpleList<TESQuestStageItem *>::BSSimpleList(TESQuestStageItem *const &);
template BSTArray<SharedConditionCache *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSLocation *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSScene *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TESGlobal *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TESQuest *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TESTopic *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TESCondition const *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::BSTArray();
template BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<4> *);
template BSTArrayConstIterator<SharedConditionCache *>::BSTArrayConstIterator(SharedConditionCache *const *);
template BSTArrayConstIterator<BSTEventSink<QuestStatus::Event> *>::BSTArrayConstIterator(BSTEventSink<QuestStatus::Event> *const *);
template BSTArrayConstIterator<BSTEventSink<TESQuestEvent::Event> *>::BSTArrayConstIterator(BSTEventSink<TESQuestEvent::Event> *const *);
template BSTArrayConstIterator<BGSQuestInstanceText *>::BSTArrayConstIterator(BGSQuestInstanceText *const *);
template BSTArrayConstIterator<BGSScene *>::BSTArrayConstIterator(BGSScene *const *);
template BSTArrayConstIterator<BGSScene *>::BSTArrayConstIterator(BSTArrayConstIterator<BGSScene *> const &);
template BSTArrayConstIterator<TESQuest *>::BSTArrayConstIterator(TESQuest *const *);
template BSTArrayConstIterator<TESQuestStageItem *>::BSTArrayConstIterator(TESQuestStageItem *const *);
template BSTArrayConstIterator<TESTopic *>::BSTArrayConstIterator(TESTopic *const *);
template BSTArrayConstIterator<BSTTuple<TESFile *, unsigned int>>::BSTArrayConstIterator(BSTTuple<TESFile *, unsigned int> const *);
template BSTArrayConstIterator<UNLOADED_NPC_DATA>::BSTArrayConstIterator(UNLOADED_NPC_DATA const *);
template BSTArrayConstIterator<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>>::BSTArrayConstIterator(BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1> const *);
template BSTArrayIterator<SharedConditionCache *>::BSTArrayIterator(SharedConditionCache **);
template BSTArrayIterator<BSTEventSink<QuestStatus::Event> *>::BSTArrayIterator(BSTEventSink<QuestStatus::Event> **);
template BSTArrayIterator<BSTEventSink<TESQuestEvent::Event> *>::BSTArrayIterator(BSTEventSink<TESQuestEvent::Event> **);
template BSTArrayIterator<BGSBaseAlias *>::BSTArrayIterator(BGSBaseAlias **);
template BSTArrayIterator<BGSQuestInstanceText *>::BSTArrayIterator(BGSQuestInstanceText **);
template BSTArrayIterator<BGSQuestObjective *>::BSTArrayIterator(BGSQuestObjective **);
template BSTArrayIterator<BGSScene *>::BSTArrayIterator(BGSScene **);
template BSTArrayIterator<BGSScene *>::BSTArrayIterator(BSTArrayIterator<BGSScene *> const &);
template BSTArrayIterator<TESQuest *>::BSTArrayIterator(TESQuest **);
template BSTArrayIterator<TESQuestStage *>::BSTArrayIterator(TESQuestStage **);
template BSTArrayIterator<TESTopic *>::BSTArrayIterator(TESTopic **);
template BSTArrayIterator<BSTTuple<TESFile *, unsigned int>>::BSTArrayIterator(BSTTuple<TESFile *, unsigned int> *);
template BSTArrayIterator<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>>::BSTArrayIterator(BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1> *);
template BSTBTree<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTree<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScrapSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree(unsigned int);
template BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTBTreePolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScrapSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy(unsigned int);
template BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<TESQuest const *, TESFile *>::BSTDefaultScatterTable();
template BSTEventSource<QuestStatus::Event>::BSTEventSource();
template BSTEventSource<TESQuestEvent::Event>::BSTEventSource();
template BSTHashMap<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<TESQuest const *, TESFile *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<TESQuest const *, TESFile *, BSTDefaultScatterTable<TESQuest const *, TESFile *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<TESQuest const *, TESQuest const *, BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTBTreePolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScrapSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase(unsigned int);
template BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::BSTObjectArena();
template BSTScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>::BSTScatterTableDefaultKVStorage(BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &);
template BSTScatterTableDefaultKVStorage<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *>::BSTScatterTableDefaultKVStorage(BGSBaseAlias const *const &, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *const &);
template BSTScatterTableDefaultKVStorage<TESQuest const *, TESFile *>::BSTScatterTableDefaultKVStorage(TESQuest const *const &, TESFile *const &);
template BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &);
template BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BGSBaseAlias const *const &, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *const &);
template BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *, TESQuest const *const &, TESFile *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScrapSet<TESQuest const *>::BSTScrapSet();
template BSTScrapSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::BSTScrapSet(unsigned int);
template BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<4>::BSTSmallArrayHeapAllocator();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>, TESQuest::AliasesAccess>>::BSTSmallIndexScatterTable();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess>>::BSTSmallIndexScatterTable();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess>>::BSTSmallIndexScatterTable();
template BSTTuple<TESFile *, unsigned int>::BSTTuple(TESFile *const &, unsigned int const &);
template ConcreteFormFactory<TESQuest, 80>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESQuest, 80, 46, 5>::ConcreteObjectFormFactory(char const *);
template ForEachReferenceFunc<CheckRefAgainstConditionsFunc>::ForEachReferenceFunc(CheckRefAgainstConditionsFunc const &);
template TESQuest::ForEachTopicFunctor<TESQuest::ClearAllSaidOnceInfosFunctor>::ForEachTopicFunctor(TESQuest::ClearAllSaidOnceInfosFunctor &);
template TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor>::ForEachTopicFunctor(TESQuest::ContainsDialogueOfSubtypeFunctor &);
template TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>::ForEachTopicFunctor(ContainsKeywordDialogueFunctor &);
template TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor>::ForEachTopicFunctor(TESQuest::GetAllMatchingInfosFunctor &);
template TESQuest::ForEachTopicFunctor<TESQuest::HasGreetingsFunctor>::ForEachTopicFunctor(TESQuest::HasGreetingsFunctor &);
template TESQuest::ForEachTopicFunctor<TESQuest::HasHellosFunctor>::ForEachTopicFunctor(TESQuest::HasHellosFunctor &);
template NiPointer<QueuedPromoteQuestTask>::NiPointer();
template BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(BGSLocation **);
template BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(BSTArray<TESTopic *, BSTArrayHeapAllocator> **);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTScrapSet<TESQuest const *>::Entry::Entry(BSTScrapSet<TESQuest const *>::Entry const &);
template BSTScrapSet<TESQuest const *>::Entry::Entry();
template BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator::Iterator(BGSRefAlias **, BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Page *);
template BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator::Iterator(BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator const &);
template BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Page::Page(BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Page **&);
template BSTArray<SharedConditionCache *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSScene *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TESGlobal *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TESQuest *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TESTopic *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TESCondition const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::~BSTArray();
template BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<SharedConditionCache *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<QuestStatus::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<TESQuestEvent::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSQuestInstanceText *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSScene *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESQuest *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESQuestStageItem *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESTopic *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<TESFile *, unsigned int>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<UNLOADED_NPC_DATA>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>>::~BSTArrayConstIterator();
template BSTArrayIterator<SharedConditionCache *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<QuestStatus::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<TESQuestEvent::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BGSBaseAlias *>::~BSTArrayIterator();
template BSTArrayIterator<BGSQuestInstanceText *>::~BSTArrayIterator();
template BSTArrayIterator<BGSQuestObjective *>::~BSTArrayIterator();
template BSTArrayIterator<BGSScene *>::~BSTArrayIterator();
template BSTArrayIterator<TESQuest *>::~BSTArrayIterator();
template BSTArrayIterator<TESQuestStage *>::~BSTArrayIterator();
template BSTArrayIterator<TESTopic *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<TESFile *, unsigned int>>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>>::~BSTArrayIterator();
template BSTBTree<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<TESQuest const *, TESFile *>::~BSTDefaultScatterTable();
template BSTHashMap<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<TESQuest const *, TESFile *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<TESQuest const *, TESFile *, BSTDefaultScatterTable<TESQuest const *, TESFile *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<TESQuest const *, TESQuest const *, BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::~BSTObjectArena();
template BSTScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScrapSet<TESQuest const *>::~BSTScrapSet();
template BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>::~BSTSmallArray();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>, TESQuest::AliasesAccess>>::~BSTSmallIndexScatterTable();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess>>::~BSTSmallIndexScatterTable();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess>>::~BSTSmallIndexScatterTable();
template ConcreteFormFactory<TESQuest, 80>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESQuest, 80, 46, 5>::~ConcreteObjectFormFactory();
template NiPointer<QueuedPromoteQuestTask>::~NiPointer();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScrapSet<TESQuest const *>::Entry::~Entry();
template BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTArrayIterator<BGSScene *> const & BSTArrayIterator<BGSScene *>::operator=(BSTArrayIterator<BGSScene *> const &);
template NiPointer<QueuedPromoteQuestTask> & NiPointer<QueuedPromoteQuestTask>::operator=(QueuedPromoteQuestTask *);
template BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(TESQuest const *const &);
template BSTScrapSet<TESQuest const *>::Entry const & BSTScrapSet<TESQuest const *>::Entry::operator=(BSTScrapSet<TESQuest const *>::Entry const &);
template BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(TESQuest const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(TESFile *const &);
template bool BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator::operator==(BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator const &) const;
template bool BSTArrayConstIterator<SharedConditionCache *>::operator!=(BSTArrayConstIterator<SharedConditionCache *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<QuestStatus::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<QuestStatus::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<TESQuestEvent::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<TESQuestEvent::Event> *> const &) const;
template bool BSTArrayConstIterator<BGSQuestInstanceText *>::operator!=(BSTArrayConstIterator<BGSQuestInstanceText *> const &) const;
template bool BSTArrayConstIterator<BGSScene *>::operator!=(BSTArrayConstIterator<BGSScene *> const &) const;
template bool BSTArrayConstIterator<TESQuest *>::operator!=(BSTArrayConstIterator<TESQuest *> const &) const;
template bool BSTArrayConstIterator<TESQuestStageItem *>::operator!=(BSTArrayConstIterator<TESQuestStageItem *> const &) const;
template bool BSTArrayConstIterator<TESTopic *>::operator!=(BSTArrayConstIterator<TESTopic *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<TESFile *, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<TESFile *, unsigned int>> const &) const;
template bool BSTArrayConstIterator<UNLOADED_NPC_DATA>::operator!=(BSTArrayConstIterator<UNLOADED_NPC_DATA> const &) const;
template bool BSTArrayConstIterator<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>>::operator!=(BSTArrayConstIterator<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator::operator!=(BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator const &) const;
template SharedConditionCache *& BSTArray<SharedConditionCache *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTEventSink<QuestStatus::Event> *const & BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<TESQuestEvent::Event> *const & BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSBaseAlias *& BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSLocation *& BSTArray<BGSLocation *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSQuestInstanceText *& BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSQuestInstanceText *const & BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSQuestObjective *& BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSQuestObjective *const & BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSScene *const & BSTArray<BGSScene *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESGlobal *& BSTArray<TESGlobal *, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESGlobal *const & BSTArray<TESGlobal *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESQuest *& BSTArray<TESQuest *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESQuestStage *& BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESQuestStage *const & BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESTopic *const & BSTArray<TESTopic *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESCondition const *& BSTArray<TESCondition const *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSLocationReferenceIDArray & BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>::operator[](unsigned int);
template UNLOADED_NPC_DATA & BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::operator[](unsigned int);
template UniqueNPCData const & BSTArray<UniqueNPCData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> & BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::operator[](unsigned int);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const & BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::operator[](unsigned int) const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> & BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1> & BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSInstancedQuestObjective const & BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<QueuedPromoteQuestTask>, QueuedPromoteQuestTask *>;
template QueuedPromoteQuestTask * NiPointer<QueuedPromoteQuestTask>::operator->() const;
template TESQuestStageItem *const & BSTArrayConstIterator<TESQuestStageItem *>::operator*() const;
template TESTopic *const & BSTArrayConstIterator<TESTopic *>::operator*() const;
template BSTTuple<TESFile *, unsigned int> const & BSTArrayConstIterator<BSTTuple<TESFile *, unsigned int>>::operator*() const;
template UNLOADED_NPC_DATA const & BSTArrayConstIterator<UNLOADED_NPC_DATA>::operator*() const;
template SharedConditionCache *& BSTArrayIterator<SharedConditionCache *>::operator*() const;
template BSTEventSink<QuestStatus::Event> *& BSTArrayIterator<BSTEventSink<QuestStatus::Event> *>::operator*() const;
template BSTEventSink<TESQuestEvent::Event> *& BSTArrayIterator<BSTEventSink<TESQuestEvent::Event> *>::operator*() const;
template BGSBaseAlias *& BSTArrayIterator<BGSBaseAlias *>::operator*() const;
template BGSQuestInstanceText *& BSTArrayIterator<BGSQuestInstanceText *>::operator*() const;
template BGSQuestObjective *& BSTArrayIterator<BGSQuestObjective *>::operator*() const;
template BGSScene *& BSTArrayIterator<BGSScene *>::operator*() const;
template TESQuest *& BSTArrayIterator<TESQuest *>::operator*() const;
template TESQuestStage *& BSTArrayIterator<TESQuestStage *>::operator*() const;
template TESTopic *& BSTArrayIterator<TESTopic *>::operator*() const;
template BSTTuple<TESFile *, unsigned int> & BSTArrayIterator<BSTTuple<TESFile *, unsigned int>>::operator*() const;
template BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1> & BSTArrayIterator<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>>::operator*() const;
template BGSRefAlias *& BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator::operator*();
template BSTArrayConstIterator<TESQuestStageItem *> & BSTArrayConstIterator<TESQuestStageItem *>::operator++();
template BSTArrayConstIterator<TESTopic *> & BSTArrayConstIterator<TESTopic *>::operator++();
template BSTArrayConstIterator<BSTTuple<TESFile *, unsigned int>> & BSTArrayConstIterator<BSTTuple<TESFile *, unsigned int>>::operator++();
template BSTArrayConstIterator<UNLOADED_NPC_DATA> & BSTArrayConstIterator<UNLOADED_NPC_DATA>::operator++();
template BSTArrayIterator<SharedConditionCache *> & BSTArrayIterator<SharedConditionCache *>::operator++();
template BSTArrayIterator<BSTEventSink<QuestStatus::Event> *> & BSTArrayIterator<BSTEventSink<QuestStatus::Event> *>::operator++();
template BSTArrayIterator<BSTEventSink<TESQuestEvent::Event> *> & BSTArrayIterator<BSTEventSink<TESQuestEvent::Event> *>::operator++();
template BSTArrayIterator<BGSBaseAlias *> & BSTArrayIterator<BGSBaseAlias *>::operator++();
template BSTArrayIterator<BGSQuestInstanceText *> & BSTArrayIterator<BGSQuestInstanceText *>::operator++();
template BSTArrayIterator<BGSQuestObjective *> & BSTArrayIterator<BGSQuestObjective *>::operator++();
template BSTArrayIterator<BGSScene *> & BSTArrayIterator<BGSScene *>::operator++();
template BSTArrayIterator<TESQuest *> & BSTArrayIterator<TESQuest *>::operator++();
template BSTArrayIterator<TESQuestStage *> & BSTArrayIterator<TESQuestStage *>::operator++();
template BSTArrayIterator<TESTopic *> & BSTArrayIterator<TESTopic *>::operator++();
template BSTArrayIterator<BSTTuple<TESFile *, unsigned int>> & BSTArrayIterator<BSTTuple<TESFile *, unsigned int>>::operator++();
template BSTArrayIterator<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>> & BSTArrayIterator<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator & BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<SharedConditionCache>::operator()(SharedConditionCache *);
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSQuestInstanceText>::operator()(BGSQuestInstanceText *);
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSQuestObjective>::operator()(BGSQuestObjective *);
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<TESQuestStage>::operator()(TESQuestStage *);
template bool ArrayEqualFunctor<BSTEventSink<QuestStatus::Event> *, BSTEventSink<QuestStatus::Event> *>::operator()(BSTEventSink<QuestStatus::Event> *const &, BSTEventSink<QuestStatus::Event> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<TESQuestEvent::Event> *, BSTEventSink<TESQuestEvent::Event> *>::operator()(BSTEventSink<TESQuestEvent::Event> *const &, BSTEventSink<TESQuestEvent::Event> *const &) const;
template bool ArrayEqualFunctor<BGSScene *, BGSScene *>::operator()(BGSScene *const &, BGSScene *const &) const;
template bool ArrayEqualFunctor<TESGlobal *, TESGlobal *>::operator()(TESGlobal *const &, TESGlobal *const &) const;
template bool ArrayEqualFunctor<TESTopic *, TESTopic *>::operator()(TESTopic *const &, TESTopic *const &) const;
template bool ArrayEqualFunctor<BGSInstancedQuestObjective, BGSInstancedQuestObjective>::operator()(BGSInstancedQuestObjective const &, BGSInstancedQuestObjective const &) const;
template BSContainer::ForEachResult TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor>::operator()(BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *) const;
template BSContainer::ForEachResult TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>::operator()(BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *) const;
template BSContainer::ForEachResult TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor>::operator()(BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(unsigned int const &, BGSLocation *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(unsigned int const &, unsigned int const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(TESQuest const *const &, TESFile *const &) const;
template BSContainer::ForEachResult BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(TESQuest const *const &, TESQuest const *const &);
template QueuedPromoteQuestTask * NiPointer<QueuedPromoteQuestTask>::Acquire(QueuedPromoteQuestTask *);
template unsigned int BSTArray<SharedConditionCache *, BSTArrayHeapAllocator>::Add(SharedConditionCache *const &);
template unsigned int BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<QuestStatus::Event> *const &);
template unsigned int BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<TESQuestEvent::Event> *const &);
template unsigned int BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::Add(BGSBaseAlias *const &);
template unsigned int BSTArray<BGSLocation *, BSScrapArrayAllocator>::Add(BGSLocation *const &);
template unsigned int BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::Add(BGSQuestInstanceText *const &);
template unsigned int BSTArray<BGSScene *, BSTArrayHeapAllocator>::Add(BGSScene *const &);
template unsigned int BSTArray<TESGlobal *, BSTArrayHeapAllocator>::Add(TESGlobal *&&);
template unsigned int BSTArray<TESQuest *, BSScrapArrayAllocator>::Add(TESQuest *const &);
template unsigned int BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::Add(TESQuestStage *const &);
template unsigned int BSTArray<TESTopic *, BSTArrayHeapAllocator>::Add(TESTopic *const &);
template unsigned int BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>::Add(BGSLocationReferenceIDArray const &);
template unsigned int BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::Add(UNLOADED_NPC_DATA const &);
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::Add(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Add(BGSQuestObjective *const &);
template unsigned int BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Add(BGSRefAlias *const &);
template bool BSTScrapSet<TESQuest const *>::AddElementUnique(TESQuest const *const &);
template void BSSimpleList<TESQuestStageItem *>::AddHead(TESQuestStageItem *const &, BSSimpleList<TESQuestStageItem *> * (*)(TESQuestStageItem *, void *), void *);
template void BSSimpleList<TESQuestStageItem *>::AddTail(TESQuestStageItem *const &, BSSimpleList<TESQuestStageItem *> * (*)(TESQuestStageItem *, void *), void *);
template unsigned int BSTArray<SharedConditionCache *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSScene *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESGlobal *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESQuest *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESTopic *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESCondition const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::AddUninitialized();
template void BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<4>::Allocate(unsigned int, unsigned int);
template bool BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>, TESQuest::AliasesAccess>>::BaseInsert(unsigned int, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> const &);
template bool BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess>>::BaseInsert(unsigned int, BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator> const &);
template bool BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess>>::BaseInsert(unsigned int, BSTArray<TESQuestStage *, BSTArrayHeapAllocator> const &);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>::Begin() const;
template BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<SharedConditionCache *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSScene *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESGlobal *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESQuest *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESTopic *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESCondition const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::Clear(bool);
template void BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::Clear(bool);
template void BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Clear(bool);
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>, TESQuest::AliasesAccess>>::Clear(bool);
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess>>::Clear(bool);
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess>>::Clear(bool);
template void BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BGSBaseAlias const *const &, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *, TESQuest const *const &, TESFile *const &);
template TESForm * ConcreteFormFactory<TESQuest, 80>::Create();
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSmallArrayHeapAllocator<4>::Deallocate();
template void BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<SharedConditionCache *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSScene *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESGlobal *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESQuest *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESTopic *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESCondition const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>::End() const;
template BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BGSLocation *const & BSTArray<BGSLocation *, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template BGSStoryEventMember const & BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::GetAt(BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSBaseAlias const *, unsigned int, BSTDefaultScatterTable<BGSBaseAlias const *, unsigned int>>>::GetAt(BGSBaseAlias const *const &, unsigned int &) const;
template bool BSTHashMapBase<BSTHashMapTraits<TESQuest const *, TESFile *, BSTDefaultScatterTable<TESQuest const *, TESFile *>>>::GetAt(TESQuest const *const &, TESFile *&) const;
template BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSDialogueBranch *const &) const;
template BSTScatterTableEntry<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSBaseAlias const *const &) const;
template BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESQuest const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSBaseAlias const *const &, unsigned int &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESQuest const *const &, TESFile *&) const;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>, TESQuest::AliasesAccess>>::GetFirst(unsigned int) const;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess>>::GetFirst(unsigned int) const;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess>>::GetFirst(unsigned int) const;
template ENUM_FORM_ID ConcreteFormFactory<TESQuest, 80>::GetFormID() const;
template char const * ConcreteFormFactory<TESQuest, 80>::GetFormName() const;
template unsigned int BSTArray<BGSScene *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSScene *>);
template BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>, TESQuest::AliasesAccess>>::GetNext(unsigned int) const;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess>>::GetNext(unsigned int) const;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess>>::GetNext(unsigned int) const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESQuest, 80, 46, 5>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESQuest, 80, 46, 5>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESQuest, 80, 46, 5>::GetObjectType() const;
template BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *);
template struct Emit<BSSimpleList<TESQuestStageItem *> * (PlayerCharacter::*)(), &PlayerCharacter::GetQuestLog>;
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>::GetValue(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BGSLocation *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetValueImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BGSLocation *&) const;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>::Hash(BGSDialogueBranch *const &) const;
template struct Emit<unsigned int (BSTScatterTableDefaultHashPolicy<const TESQuest *>::*)(const TESQuest *) const, &BSTScatterTableDefaultHashPolicy<const TESQuest *>::Hash>;
template BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSBaseAlias const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>, TESQuest::AliasesAccess>>::InitFrom(BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> const &, unsigned short);
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess>>::InitFrom(BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator> const &, unsigned short);
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage *, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess>>::InitFrom(BSTArray<TESQuestStage *, BSTArrayHeapAllocator> const &, unsigned short);
template bool BSTArray<BGSLocation *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::Insert(unsigned int, BGSQuestObjective *const &);
template bool BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSLocation *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSScene *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESGlobal *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESTopic *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESQuest const *const &, TESFile *const &);
template void BSTEventSource<QuestStatus::Event>::Notify(QuestStatus::Event const &);
template void BSTEventSource<TESQuestEvent::Event>::Notify(TESQuestEvent::Event const &);
template char const * BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::PageEnd(BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Page const *);
template BGSRefAlias *const * BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::PageEndT(BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Page const *);
template unsigned int BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<4>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<4>::QBuffer();
template bool BSTHashMapBase<BSTHashMapTraits<TESQuest const *, TESFile *, BSTDefaultScatterTable<TESQuest const *, TESFile *>>>::QContainsKey(TESQuest const *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESQuest const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(TESQuest const *const &) const;
template bool BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::QEmpty() const;
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (BGSRefAlias::*)() const, &BGSRefAlias::QForcedRef>;
template BGSDialogueBranch *const & BSTScatterTableDefaultKVStorage<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>::QKey() const;
template TESQuest const *const & BSTScatterTableDefaultKVStorage<TESQuest const *, TESFile *>::QKey() const;
template BGSDialogueBranch *const & BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template TESQuest const *const & BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template TESQuest const *const & BSTScrapSet<TESQuest const *>::Entry::QKey() const;
template struct Emit<unsigned int (*)(const BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> &, unsigned int), &TESQuest::AliasesAccess::QKeyHash>;
template struct Emit<unsigned int (*)(const BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator> &, unsigned int), &TESQuest::ListObjectivesAccess::QKeyHash>;
template struct Emit<unsigned int (*)(const BSTArray<TESQuestStage *, BSTArrayHeapAllocator> &, unsigned int), &TESQuest::ListStagesAccess::QKeyHash>;
template BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>::QSize() const;
template unsigned int BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTArray<TESTopic *, BSTArrayHeapAllocator> *const & BSTScatterTableDefaultKVStorage<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>::QValue() const;
template TESFile *const & BSTScatterTableDefaultKVStorage<TESQuest const *, TESFile *>::QValue() const;
template BSTArray<TESTopic *, BSTArrayHeapAllocator> *const & BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template TESFile *const & BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template TESQuest const *const & BSTScrapSet<TESQuest const *>::Entry::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<4>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTEventSource<QuestStatus::Event>::RegisterSink(BSTEventSink<QuestStatus::Event> *);
template void BSTEventSource<TESQuestEvent::Event>::RegisterSink(BSTEventSink<TESQuestEvent::Event> *);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<QueuedPromoteQuestTask>::Release(QueuedPromoteQuestTask *);
template void BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BGSScene *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<TESGlobal *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<TESTopic *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::Remove(unsigned int const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESQuest const *, TESFile *, BSTDefaultScatterTable<TESQuest const *, TESFile *>>>::Remove(TESQuest const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESQuest const *const &);
template BSTArrayIterator<BGSScene *> BSTArray<BGSScene *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSScene *>);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>::RemoveAt(unsigned int const &, BGSLocation *&);
template bool BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::RemoveAt(BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *&);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BGSLocation *&);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *&);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(unsigned int const &, BGSLocation *&);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *&);
template void BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BGSLocation *, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BGSScene *> BSTArray<BGSScene *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BGSScene *>);
template void BSTArray<BGSScene *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::RemoveHeadPage(bool);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(TESQuest const *const &);
template void * BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Reserve();
template void BSTScrapSet<TESQuest const *>::Entry::Set(TESQuest const *const &, TESQuest const *const &);
template bool BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>>>::SetAt(BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *>>>::SetAt(BGSBaseAlias const *const &, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESQuest const *, TESFile *, BSTDefaultScatterTable<TESQuest const *, TESFile *>>>::SetAt(TESQuest const *const &, TESFile *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<TESQuest const *, TESQuest const *, BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAtIfNotPresent(TESQuest const *const &, TESQuest const *const &);
template bool BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl(TESQuest const *const &, TESQuest const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSDialogueBranch *const &, BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSBaseAlias const *const &, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESQuest const *const &, TESFile *const &);
template void BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template struct Emit<void (TESObjectREFR::*)(const NiPoint3 &), &TESObjectREFR::SetLocationOnReferenceSimple>;
template struct Emit<void (TESObjectREFR::*)(const NiPoint3A &), &TESObjectREFR::SetLocationOnReferenceSimple>;
template void BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template bool BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *>::SetValue(BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableDefaultKVStorage<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *>::SetValue(BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableDefaultKVStorage<TESQuest const *, TESFile *>::SetValue(TESFile *const &);
template void BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTArray<TESTopic *, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableEntry<BGSBaseAlias const *, BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableEntry<TESQuest const *, TESFile *, ::BSTScatterTableDefaultKVStorage>::SetValue(TESFile *const &);
template void BSTScrapSet<TESQuest const *>::Entry::SetValue(TESQuest const *const &);
template void BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<TESQuest const *, TESQuest const *, BSTScrapSet<TESQuest const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTArray<BGSLocation *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<TESQuest *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BGSLocation *, 8>::Swap(BGSLocation **, BGSLocation **);
template void BSTArrayInternal::SwapItems<TESQuest *, 8>::Swap(TESQuest **, TESQuest **);
template void BSTArrayInternal::SwapItems<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 4>::Swap(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> *);
template void BSTEventSource<QuestStatus::Event>::UnregisterSink(BSTEventSink<QuestStatus::Event> *);
template void BSTEventSource<TESQuestEvent::Event>::UnregisterSink(BSTEventSink<TESQuestEvent::Event> *);
template BSTArrayIterator<SharedConditionCache *> BSTArray<SharedConditionCache *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<QuestStatus::Event> *> BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<TESQuestEvent::Event> *> BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSBaseAlias *> BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSQuestInstanceText *> BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSQuestObjective *> BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSScene *> BSTArray<BGSScene *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESForm *> BSTArray<TESForm *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<TESQuest *> BSTArray<TESQuest *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<TESQuestStage *> BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<TESQuestStageItem *> BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<TESTopic *> BSTArray<TESTopic *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<TESTopic *> BSTArray<TESTopic *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<TESFile *, unsigned int>> BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<TESFile *, unsigned int>> BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<UNLOADED_NPC_DATA> BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::begin();
template BSTArrayIterator<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>> BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>, BSTArrayHeapAllocator>::begin();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>::begin() const;
template BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::begin() const;
template BSTArrayIterator<SharedConditionCache *> BSTArray<SharedConditionCache *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<QuestStatus::Event> *> BSTArray<BSTEventSink<QuestStatus::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<TESQuestEvent::Event> *> BSTArray<BSTEventSink<TESQuestEvent::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSBaseAlias *> BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSQuestInstanceText *> BSTArray<BGSQuestInstanceText *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSQuestObjective *> BSTArray<BGSQuestObjective *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSScene *> BSTArray<BGSScene *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<TESForm *> BSTArray<TESForm *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<TESQuest *> BSTArray<TESQuest *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<TESQuestStage *> BSTArray<TESQuestStage *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<TESQuestStageItem *> BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<TESTopic *> BSTArray<TESTopic *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<TESTopic *> BSTArray<TESTopic *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<TESFile *, unsigned int>> BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTTuple<TESFile *, unsigned int>> BSTArray<BSTTuple<TESFile *, unsigned int>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<UNLOADED_NPC_DATA> BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::end();
template BSTArrayIterator<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>> BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>, BSTArrayHeapAllocator>::end();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSLocation *, BSTDefaultScatterTable<unsigned int, BGSLocation *>>>::end() const;
template BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::end() const;

#ifdef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *, unsigned int, TESQuest const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor &);
template bool BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::CopyTo<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>(BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> &) const;
template BSContainer::ForEachResult ProcessLists::ForAllActors<CheckRefAgainstConditionsFunc>(CheckRefAgainstConditionsFunc const &) const;
template BSContainer::ForEachResult BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ForEach<CheckRefAgainstConditionsFunc>(CheckRefAgainstConditionsFunc const &);
template BSContainer::ForEachResult BSTArray<BGSScene *, BSTArrayHeapAllocator>::ForEach<TESQuest::PrintSceneInfoFunctor>(TESQuest::PrintSceneInfoFunctor &);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor>>(TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>>(TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor> const &) const;
template BSContainer::ForEachResult BGSLocation::ForEachSpecialRef<FindUnloadedSpecialRefsForRefTypeVisitor>(FindUnloadedSpecialRefsForRefTypeVisitor &) const;
template void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor>>(TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor> const &);
template void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>>(TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<TESQuest const *>(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> const *, unsigned int, TESQuest const *const &, TESQuest const *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (TESQuest const *const &, TESQuest const *const &)>(void (&)(TESQuest const *const &, TESQuest const *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *, unsigned int, TESQuest const *const &, TESQuest const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(TESQuest const *const &, TESQuest const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template BSTScatterTable<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *, TESQuest const *const &, TESQuest const *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTSet<TESQuest const *, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<TESQuest const *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<TESQuest const *, TESQuest const *>::BSTSetKeyValuePolicy(TESQuest const *const &, TESQuest const *const &);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BGSLocation *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTable<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<TESQuest const *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<TESQuest const *, TESQuest const *>::~BSTSetKeyValuePolicy();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(TESQuest const *const &);
template BSContainer::ForEachResult TESQuest::ForEachTopicFunctor<TESQuest::ClearAllSaidOnceInfosFunctor>::operator()(BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *) const;
template BSContainer::ForEachResult TESQuest::ForEachTopicFunctor<TESQuest::HasGreetingsFunctor>::operator()(BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *) const;
template BSContainer::ForEachResult TESQuest::ForEachTopicFunctor<TESQuest::HasHellosFunctor>::operator()(BGSDialogueBranch *, BSTArray<TESTopic *, BSTArrayHeapAllocator> *) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor::operator()(TESQuest const *const &, TESQuest const *const &) const;
template bool BSTSetBase<BSTSetTraits<TESQuest const *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(TESQuest const *const &);
template BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template void BSTObjectArena<BGSRefAlias *, BSTObjectArenaScrapAlloc, 128>::ClearFront(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *, TESQuest const *const &, TESQuest const *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> const *, unsigned int, TESQuest const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(TESQuest const *const &, TESQuest const *&) const;
template bool BSTSetBase<BSTSetTraits<TESQuest const *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::GetIsElement(TESQuest const *const &) const;
template BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(TESQuest const *const &, TESQuest const *const &);
template TESQuest const *const & BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>::QKey() const;
template TESQuest const *const & BSTSetKeyValuePolicy<TESQuest const *, TESQuest const *>::QKey() const;
template BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template TESQuest const *const & BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>::QValue() const;
template TESQuest const *const & BSTSetKeyValuePolicy<TESQuest const *, TESQuest const *>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::Remove(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *, unsigned int, TESQuest const *const &);
template bool BSTSetBase<BSTSetTraits<TESQuest const *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::RemoveElement(TESQuest const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::RemoveImpl(TESQuest const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(TESQuest const *const &, TESQuest const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESQuest const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableEntry<TESQuest const *, TESQuest const *, ::BSTSetKeyValuePolicy>::SetValue(TESQuest const *const &);
template void BSTSetKeyValuePolicy<TESQuest const *, TESQuest const *>::SetValue(TESQuest const *const &);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) TESQuest::ClearArraysFunctor(); }
void EmitCall2(void *p) { ::new (p) TESQuest::CompleteREFSceneActionFunctor(); }
void EmitCall3(void *p, BGSDialogueBranch * a0, DIALOGUE_SUBTYPE a1) { ::new (p) TESQuest::ContainsDialogueOfSubtypeFunctor(a0, a1); }
void EmitCall4(void *p) { ::new (p) TESQuest::GetAllMatchingInfosFunctor(); }
void EmitCall5(void *p) { ::new (p) TESQuest::HasGreetingsFunctor(); }
void EmitCall6(void *p) { ::new (p) TESQuest::HasHellosFunctor(); }
void EmitCall7(void *p) { ::new (p) TESQuest::OnStartUpShutDownFunctor(); }
void EmitCall8(void *p) { ::new (p) TESQuest::ResetAllSpeechChallengesFunctor(); }
void EmitCall9(void *p) { ::new (p) TESQuest::RestartSceneActionsOnForcedAliasRefFunctor(); }
void EmitCall10(void *p) { ::new (p) TESQuest::RunActiveSceneFunctor(); }
#ifdef BETAVERSION
void EmitCall11(void *p) { ::new (p) TESQuest::PrintSceneInfoFunctor(); }
#endif
#pragma inline_depth()
