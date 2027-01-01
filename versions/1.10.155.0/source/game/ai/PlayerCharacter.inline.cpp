// The inline functions and templates of headers that the original's compiler wrote out for PlayerCharacter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/bsbeziercurve.h"
#include "bsshader/bslight.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/bgsplayerevents.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/playercharacter.local.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudnotificationevents.h"
#include "game/interface/hud/xpchangedata.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "shared/animation/bgsbehaviorrootdata.h"
#include "shared/camera/tescamerastate.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/tesforms/character/bgsinstancedquestobjective.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquesttarget.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/teseffectshader.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"
#ifdef BETAVERSION
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/tesqueststage.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool operator==<NiPointer<NiLight>, bool>(BSTTuple<NiPointer<NiLight>, bool> const &, BSTTuple<NiPointer<NiLight>, bool> const &);
template bool BGSObjectInstance::operator==<TESAmmo>(TESAmmo *) const;
template unsigned int BSTArray<NiAVObject *, BSScrapArrayAllocator>::Add<NiPointer<NiNode>>(NiPointer<NiNode>);
template unsigned int BGSStoryEventManager::AddEvent<BGSAddToPlayerInventoryEvent>(BGSAddToPlayerInventoryEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSChangeLocationEvent>(BGSChangeLocationEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSEscapeJailEvent>(BGSEscapeJailEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSIncreaseLevelEvent>(BGSIncreaseLevelEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSJailEvent>(BGSJailEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSPayFine>(BGSPayFine const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSPickPocket>(BGSPickPocket const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSRemoveFromPlayerEvent>(BGSRemoveFromPlayerEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSServedTime>(BGSServedTime const &);
template unsigned int AddUnique<MagicItem *, BSTSmallArrayHeapAllocator<32>>(BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>> &, MagicItem *const &);
template unsigned int AddUnique<TESQuest *, BSScrapArrayAllocator>(BSTArray<TESQuest *, BSScrapArrayAllocator> &, TESQuest *const &);
template unsigned int AddUnique<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> &, BSTTuple<NiPointer<NiLight>, bool> const &);
template TESAmmo * BSBetaDyncast<TESAmmo *, TESBoundObject *>(TESBoundObject *);
template TESImageSpaceModifier * BSBetaDyncast<TESImageSpaceModifier *, TESForm *>(TESForm *);
template TESObjectWEAP * BSBetaDyncast<TESObjectWEAP *, TESBoundObject *>(TESBoundObject *);
template unsigned int BSCRC32::CRC<TESFaction const *>(TESFaction const *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESFaction const *>(TESFaction const *const &, unsigned int, BSIntToType<8>);
template void BSTHashMapBase<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>>::ClearEach<BSContainer::HashMapDeleter<TESQuest *, QuestTargetArray *>>(BSContainer::HashMapDeleter<TESQuest *, QuestTargetArray *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<TESQuest *, QuestTargetArray *>>(BSContainer::HashMapDeleter<TESQuest *, QuestTargetArray *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>>(BSTHashMapBase<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESQuest *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::ConstructItems<MagicItem *const &>(unsigned int, unsigned int, MagicItem *const &);
template void BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<NiPointer<NiLight>, bool> const &>(unsigned int, unsigned int, BSTTuple<NiPointer<NiLight>, bool> const &);
template void BSTArray<NiAVObject *, BSScrapArrayAllocator>::ConstructItems<NiPointer<NiNode>>(unsigned int, unsigned int, NiPointer<NiNode>);
template unsigned int Find<MagicItem *, ArrayEqualFunctor<MagicItem *, MagicItem *>, BSTSmallArrayHeapAllocator<32>, MagicItem *>(BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>> const &, MagicItem *const &, unsigned int, ArrayEqualFunctor<MagicItem *, MagicItem *> const &);
template unsigned int Find<MagicItem *, BSTSmallArrayHeapAllocator<32>, MagicItem *>(BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>> const &, MagicItem *const &);
template unsigned int Find<TESQuest *, ArrayEqualFunctor<TESQuest *, TESQuest *>, BSScrapArrayAllocator, TESQuest *>(BSTArray<TESQuest *, BSScrapArrayAllocator> const &, TESQuest *const &, unsigned int, ArrayEqualFunctor<TESQuest *, TESQuest *> const &);
template unsigned int Find<TESQuest *, BSScrapArrayAllocator, TESQuest *>(BSTArray<TESQuest *, BSScrapArrayAllocator> const &, TESQuest *const &);
template unsigned int Find<BSTTuple<NiPointer<NiLight>, bool>, ArrayEqualFunctor<BSTTuple<NiPointer<NiLight>, bool>, BSTTuple<NiPointer<NiLight>, bool>>, BSTArrayHeapAllocator, BSTTuple<NiPointer<NiLight>, bool>>(BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> const &, BSTTuple<NiPointer<NiLight>, bool> const &, unsigned int, ArrayEqualFunctor<BSTTuple<NiPointer<NiLight>, bool>, BSTTuple<NiPointer<NiLight>, bool>> const &);
template unsigned int Find<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator, BSTTuple<NiPointer<NiLight>, bool>>(BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> const &, BSTTuple<NiPointer<NiLight>, bool> const &);
template unsigned int Find<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState const *>, BSTSmallArrayHeapAllocator<104>, TESCameraState const *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState const *const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState const *> const &);
template void BGSInventoryList::ForEach<StatInventoryVisitor>(StatInventoryVisitor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<QuestTargetArray *>(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESQuest *const &, QuestTargetArray *&) const;
template TESGlobal * GetFormAsTypeChecked<TESGlobal>(TESForm *);
template bool IsInArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState const *>, BSTSmallArrayHeapAllocator<104>, TESCameraState const *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState const *const &, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState const *> const &);
template bool IsInArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>, TESCameraState const *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState const *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESQuest *const &, QuestTargetArray *const &)>(void (&)(TESQuest *const &, QuestTargetArray *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<TESQuest *, QuestTargetArray *>>(BSContainer::HashMapDeleter<TESQuest *, QuestTargetArray *> &, bool);
template bool BGSLoadGameBuffer::LoadFormID<TESFaction const>(TESFaction const *&);
template void BSTGlobalEvent::Notify<QueueSurvivalBumpDownMessage>(QueueSurvivalBumpDownMessage const &);
template void BSTGlobalEvent::Notify<RevertPlayerCharacterEvent>(RevertPlayerCharacterEvent const &);
template void BSTGlobalEvent::Notify<HUDExperienceUpdateEvent>(HUDExperienceUpdateEvent const &);
template TESEffectShader * BGSDefaultObject::QFormT<TESEffectShader>() const;
template TESObjectSTAT * BGSDefaultObject::QFormT<TESObjectSTAT>() const;
template bool RemoveFirstEqual<BSTTuple<NiPointer<NiLight>, bool>, ArrayEqualFunctor<BSTTuple<NiPointer<NiLight>, bool>, BSTTuple<NiPointer<NiLight>, bool>>, BSTArrayHeapAllocator, BSTTuple<NiPointer<NiLight>, bool>>(BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> &, BSTTuple<NiPointer<NiLight>, bool> const &, ArrayEqualFunctor<BSTTuple<NiPointer<NiLight>, bool>, BSTTuple<NiPointer<NiLight>, bool>> const &);
template bool RemoveFirstEqual<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator, BSTTuple<NiPointer<NiLight>, bool>>(BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> &, BSTTuple<NiPointer<NiLight>, bool> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESQuest *const &, QuestTargetArray *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESQuest *const &, QuestTargetArray *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTTuple<int, int> && std::move<BSTTuple<int, int> &>(BSTTuple<int, int> &);
template BSScrapArray<TESQuestTarget *>::BSScrapArray(unsigned int);
template BSScrapArray<BGSBehaviorRootData>::BSScrapArray();
template BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::BSTArray();
template BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BGSActorCellEvent> *>::BSTArrayConstIterator(BSTEventSink<BGSActorCellEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<BGSActorDeathEvent> *>::BSTArrayConstIterator(BSTEventSink<BGSActorDeathEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<PositionPlayerEvent> *>::BSTArrayConstIterator(BSTEventSink<PositionPlayerEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *>::BSTArrayConstIterator(BSTEventSink<QueueSurvivalBumpDownMessage> *const *);
template BSTArrayConstIterator<BSTEventSink<RevertPlayerCharacterEvent> *>::BSTArrayConstIterator(BSTEventSink<RevertPlayerCharacterEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<HUDExperienceUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<HUDExperienceUpdateEvent> *const *);
template BSTArrayConstIterator<MagicItem *>::BSTArrayConstIterator(MagicItem *const *);
template BSTArrayConstIterator<MagicItem *>::BSTArrayConstIterator(BSTArrayConstIterator<MagicItem *> const &);
template BSTArrayConstIterator<BSTTuple<NiPointer<NiLight>, bool>>::BSTArrayConstIterator(BSTTuple<NiPointer<NiLight>, bool> const *);
template BSTArrayConstIterator<BGSBehaviorRootData>::BSTArrayConstIterator(BSTArrayConstIterator<BGSBehaviorRootData> const &);
template BSTArrayIterator<BSTEventSink<BGSActorCellEvent> *>::BSTArrayIterator(BSTEventSink<BGSActorCellEvent> **);
template BSTArrayIterator<BSTEventSink<BGSActorDeathEvent> *>::BSTArrayIterator(BSTEventSink<BGSActorDeathEvent> **);
template BSTArrayIterator<BSTEventSink<PositionPlayerEvent> *>::BSTArrayIterator(BSTEventSink<PositionPlayerEvent> **);
template BSTArrayIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *>::BSTArrayIterator(BSTEventSink<QueueSurvivalBumpDownMessage> **);
template BSTArrayIterator<BSTEventSink<RevertPlayerCharacterEvent> *>::BSTArrayIterator(BSTEventSink<RevertPlayerCharacterEvent> **);
template BSTArrayIterator<BSTEventSink<HUDExperienceUpdateEvent> *>::BSTArrayIterator(BSTEventSink<HUDExperienceUpdateEvent> **);
template BSTArrayIterator<MagicItem *>::BSTArrayIterator(MagicItem **);
template BSTArrayIterator<MagicItem *>::BSTArrayIterator(BSTArrayIterator<MagicItem *> const &);
template BSTArrayIterator<BSTTuple<NiPointer<NiLight>, bool>>::BSTArrayIterator(BSTTuple<NiPointer<NiLight>, bool> *);
template BSTArrayIterator<BGSBehaviorRootData>::BSTArrayIterator(BSTArrayIterator<BGSBehaviorRootData> const &);
template BSTArrayIterator<BGSInstancedQuestObjective>::BSTArrayIterator(BSTArrayIterator<BGSInstancedQuestObjective> const &);
template BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>::BSTDefaultScatterTable();
template BSTEventSource<BGSActorCellEvent>::BSTEventSource();
template BSTEventSource<BGSActorDeathEvent>::BSTEventSource();
template BSTEventSource<PositionPlayerEvent>::BSTEventSource();
template BSTHashMap<TESQuest *, QuestTargetArray *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>>::BSTHashMapBase();
template BSTScatterTable<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESFaction const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESQuest *, QuestTargetArray *>::BSTScatterTableDefaultKVStorage(TESQuest *const &, QuestTargetArray *const &);
template BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *, TESQuest *const &, QuestTargetArray *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSmallArray<MagicItem *, 4>::BSTSmallArray();
template BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTTuple<int, int>::BSTTuple(BSTTuple<int, int> &&);
template BSTTuple<int, int>::BSTTuple(int const &, int const &);
template BSTTuple<NiPointer<NiLight>, bool>::BSTTuple(BSTTuple<NiPointer<NiLight>, bool> const &);
template BSTTuple<NiPointer<NiLight>, bool>::BSTTuple(NiPointer<NiLight> const &, bool const &);
template BSTTuple<NiPoint3, AITimeStamp>::BSTTuple();
template BSTValueEvent<XPChangeData>::BSTValueEvent(XPChangeData const &);
template NiPointer<ImageSpaceModifierInstanceDOF>::NiPointer();
template NiTMap<unsigned int, unsigned char>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::NiTMapBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> const *);
template BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::~BSTArray();
template BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BGSActorCellEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BGSActorDeathEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<PositionPlayerEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<RevertPlayerCharacterEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<HUDExperienceUpdateEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<MagicItem *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<NiPointer<NiLight>, bool>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BGSActorCellEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BGSActorDeathEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<PositionPlayerEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<RevertPlayerCharacterEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<HUDExperienceUpdateEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<MagicItem *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<NiPointer<NiLight>, bool>>::~BSTArrayIterator();
template BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>::~BSTDefaultScatterTable();
template BSTEventSink<OtherEventEnabledEvent>::~BSTEventSink();
template BSTHashMap<TESQuest *, QuestTargetArray *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>>::~BSTHashMapBase();
template BSTScatterTable<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESFaction const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTTuple<NiPointer<NiLight>, bool>::~BSTTuple();
template BSTValueEvent<XPChangeData>::~BSTValueEvent();
template NiPointer<ImageSpaceModifierInstanceDOF>::~NiPointer();
template NiTMap<unsigned int, unsigned char>::~NiTMap();
template NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::~NiTMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template BSTArrayIterator<MagicItem *> const & BSTArrayIterator<MagicItem *>::operator=(BSTArrayIterator<MagicItem *> const &);
template BSTArrayIterator<BGSBehaviorRootData> const & BSTArrayIterator<BGSBehaviorRootData>::operator=(BSTArrayIterator<BGSBehaviorRootData> const &);
template BSTArrayIterator<BGSInstancedQuestObjective> const & BSTArrayIterator<BGSInstancedQuestObjective>::operator=(BSTArrayIterator<BGSInstancedQuestObjective> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(QuestTargetArray *const &);
template bool BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::operator==(BSStringT<char, 260, ::FixedLengthMemoryManagementPol> const &) const;
template bool NiPointer<NiLight>::operator==(NiPointer<NiLight> const &) const;
template bool NiPointer<NiLight>::operator==(NiLight *) const;
template bool BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::operator!=(BSStringT<char, 260, ::FixedLengthMemoryManagementPol> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BGSActorCellEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BGSActorCellEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BGSActorDeathEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BGSActorDeathEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PositionPlayerEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PositionPlayerEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *>::operator!=(BSTArrayConstIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<RevertPlayerCharacterEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<RevertPlayerCharacterEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<HUDExperienceUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HUDExperienceUpdateEvent> *> const &) const;
template bool BSTArrayConstIterator<MagicItem *>::operator!=(BSTArrayConstIterator<MagicItem *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<NiPointer<NiLight>, bool>>::operator!=(BSTArrayConstIterator<BSTTuple<NiPointer<NiLight>, bool>> const &) const;
template bool NiPointer<BSLight>::operator!=(BSLight *) const;
template bool NiPointer<NiLight>::operator!=(NiLight *) const;
template ImageSpaceModifierInstanceForm *& BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>::operator[](unsigned int);
template MagicItem *const & BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int) const;
template TESImageSpaceModifier *& BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESQuest *const & BSTArray<TESQuest *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<int, int> const & BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<NiPointer<NiLight>, bool> const & BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<NiPoint3, AITimeStamp> & BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::operator[](unsigned int);
template bool ArrayEqualFunctor<MagicItem *, MagicItem *>::operator()(MagicItem *const &, MagicItem *const &) const;
template bool ArrayEqualFunctor<BSTTuple<NiPointer<NiLight>, bool>, BSTTuple<NiPointer<NiLight>, bool>>::operator()(BSTTuple<NiPointer<NiLight>, bool> const &, BSTTuple<NiPointer<NiLight>, bool> const &) const;
template bool ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState const *>::operator()(BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const &, TESCameraState const *const &) const;
template BSContainer::ForEachResult BSContainer::HashMapDeleter<TESQuest *, QuestTargetArray *>::operator()(TESQuest *const &, QuestTargetArray *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(TESQuest *const &, QuestTargetArray *const &) const;
template unsigned int BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::Add(MagicItem *const &);
template unsigned int BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::Add(BSTTuple<int, int> &&);
template unsigned int BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::Add(BSTTuple<NiPointer<NiLight>, bool> const &);
template unsigned int BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void * DFALL<NiTMapItem<unsigned int, unsigned char>>::Allocate();
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template void BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::Clear(bool);
template void BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::ClearValue(NiTMapItem<unsigned int, unsigned char> *);
template void BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *, TESQuest *const &, QuestTargetArray *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *) const;
template void DFALL<NiTMapItem<unsigned int, unsigned char>>::Deallocate(void *);
template void NiTMap<unsigned int, unsigned char>::DeleteItem(NiTMapItem<unsigned int, unsigned char> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>>::End();
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template bool BSTHashMapBase<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>>::GetAt(TESQuest *const &, QuestTargetArray *&) const;
template BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESQuest *const &) const;
template bool NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::GetAt(unsigned int, unsigned char &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESQuest *const &, QuestTargetArray *&) const;
template BSBezierCurve::Sample const & BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::GetFirst() const;
template unsigned int BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::GetIndex(BSTArrayIterator<MagicItem *>);
template unsigned int BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::GetIndex(BSTArrayIterator<BGSBehaviorRootData>);
template unsigned int BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSInstancedQuestObjective>);
template BSBezierCurve::Sample const & BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::GetLast() const;
template BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTHashMapBase<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>>::GetValue(BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, QuestTargetArray *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetValueImpl(BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, QuestTargetArray *&) const;
template unsigned int BSTScatterTableDefaultHashPolicy<TESFaction const *>::Hash(TESFaction const *const &) const;
template BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *);
template bool NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::IsKeysEqual(unsigned int, unsigned int) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::KeyToHashIndex(unsigned int) const;
template void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template NiTMapItem<unsigned int, unsigned char> * NiTMap<unsigned int, unsigned char>::NewItem();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESQuest *const &, QuestTargetArray *const &);
template void BSTEventSource<BGSActorCellEvent>::Notify(BGSActorCellEvent const &);
template void BSTEventSource<BGSActorDeathEvent>::Notify(BGSActorDeathEvent const &);
template void BSTEventSource<PositionPlayerEvent>::Notify(PositionPlayerEvent const &);
template void BSTEventSource<QueueSurvivalBumpDownMessage>::Notify(QueueSurvivalBumpDownMessage const &);
template void BSTEventSource<RevertPlayerCharacterEvent>::Notify(RevertPlayerCharacterEvent const &);
template void BSTEventSource<HUDExperienceUpdateEvent>::Notify(HUDExperienceUpdateEvent const &);
template void const * BSTSmallArrayHeapAllocator<32>::QBuffer() const;
template struct Emit<const BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator> & (BSBezierCurve::*)() const, &BSBezierCurve::QSamples>;
template unsigned int BSTHashMapBase<BSTHashMapTraits<TESBoundObject const *, unsigned int, BSTDefaultScatterTable<TESBoundObject const *, unsigned int>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<ImageSpaceModifierInstanceDOF>::Release(ImageSpaceModifierInstanceDOF *);
template void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>>::Remove(TESQuest *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESQuest *const &);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::RemoveAll();
template BSTArrayIterator<MagicItem *> BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::RemoveAt(BSTArrayIterator<MagicItem *>);
template BSTArrayIterator<BGSBehaviorRootData> BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BGSBehaviorRootData>);
template BSTArrayIterator<BGSInstancedQuestObjective> BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSInstancedQuestObjective>);
template BSTArrayIterator<MagicItem *> BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::RemoveFast(BSTArrayIterator<MagicItem *>);
template void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BGSBehaviorRootData> BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::RemoveFast(BSTArrayIterator<BGSBehaviorRootData>);
template void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BGSInstancedQuestObjective> BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BGSInstancedQuestObjective>);
template void BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSSimpleList<Crime *>::RemoveHead(void (*)(BSSimpleList<Crime *> *, void *), void *);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(TESQuest *const &);
template bool BSTArray<NiAVObject *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>>::SetAt(TESQuest *const &, QuestTargetArray *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::SetAt(unsigned int, unsigned char);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESQuest *const &, QuestTargetArray *const &);
template bool BSTArray<unsigned int, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESQuest *, QuestTargetArray *>::SetValue(QuestTargetArray *const &);
template void BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>::SetValue(QuestTargetArray *const &);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::SetValue(NiTMapItem<unsigned int, unsigned char> *, unsigned int, unsigned char);
template int BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::StrCmp(BSStringT<char, 260, ::FixedLengthMemoryManagementPol> const &, bool) const;
template int BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::StrCmp(char const *, bool) const;
template BSTArrayConstIterator<unsigned int> BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::begin() const;
template BSTArrayIterator<BSTEventSink<BGSActorCellEvent> *> BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BGSActorDeathEvent> *> BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PositionPlayerEvent> *> BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *> BSTArray<BSTEventSink<QueueSurvivalBumpDownMessage> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<RevertPlayerCharacterEvent> *> BSTArray<BSTEventSink<RevertPlayerCharacterEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<HUDExperienceUpdateEvent> *> BSTArray<BSTEventSink<HUDExperienceUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<MagicItem *> BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::begin();
template BSTArrayIterator<BSTTuple<NiPointer<NiLight>, bool>> BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSInstancedQuestObjective> BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<unsigned int> BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::end() const;
template BSTArrayIterator<BSTEventSink<BGSActorCellEvent> *> BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BGSActorDeathEvent> *> BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<PositionPlayerEvent> *> BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *> BSTArray<BSTEventSink<QueueSurvivalBumpDownMessage> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<RevertPlayerCharacterEvent> *> BSTArray<BSTEventSink<RevertPlayerCharacterEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<HUDExperienceUpdateEvent> *> BSTArray<BSTEventSink<HUDExperienceUpdateEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<MagicItem *> BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::end();
template BSTArrayIterator<BSTTuple<NiPointer<NiLight>, bool>> BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSInstancedQuestObjective> BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<StatInventoryVisitor>(StatInventoryVisitor &) const;
template BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template bool BSSimpleList<TESQuestStageItem *>::IsEmpty() const;
#endif
