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
#include "shared/tesforms/character/bgsinstancedquestobjective.h"
#include "shared/tesforms/character/tesfaction.h"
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
#include "shared/tesforms/character/tesqueststage.h"
#endif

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
template unsigned int AddUnique<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> &, BSTTuple<NiPointer<NiLight>, bool> const &);
template TESAmmo * BSBetaDyncast<TESAmmo *, TESBoundObject *>(TESBoundObject *);
template TESImageSpaceModifier * BSBetaDyncast<TESImageSpaceModifier *, TESForm *>(TESForm *);
template TESObjectWEAP * BSBetaDyncast<TESObjectWEAP *, TESBoundObject *>(TESBoundObject *);
template unsigned int BSCRC32::CRC<TESFaction const *>(TESFaction const *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESFaction const *>(TESFaction const *const &, unsigned int, BSIntToType<8>);
template void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::ConstructItems<MagicItem *const &>(unsigned int, unsigned int, MagicItem *const &);
template void BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<NiPointer<NiLight>, bool> const &>(unsigned int, unsigned int, BSTTuple<NiPointer<NiLight>, bool> const &);
template void BSTArray<NiAVObject *, BSScrapArrayAllocator>::ConstructItems<NiPointer<NiNode>>(unsigned int, unsigned int, NiPointer<NiNode>);
template unsigned int Find<MagicItem *, ArrayEqualFunctor<MagicItem *, MagicItem *>, BSTSmallArrayHeapAllocator<32>, MagicItem *>(BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>> const &, MagicItem *const &, unsigned int, ArrayEqualFunctor<MagicItem *, MagicItem *> const &);
template unsigned int Find<MagicItem *, BSTSmallArrayHeapAllocator<32>, MagicItem *>(BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>> const &, MagicItem *const &);
template unsigned int Find<BSTTuple<NiPointer<NiLight>, bool>, ArrayEqualFunctor<BSTTuple<NiPointer<NiLight>, bool>, BSTTuple<NiPointer<NiLight>, bool>>, BSTArrayHeapAllocator, BSTTuple<NiPointer<NiLight>, bool>>(BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> const &, BSTTuple<NiPointer<NiLight>, bool> const &, unsigned int, ArrayEqualFunctor<BSTTuple<NiPointer<NiLight>, bool>, BSTTuple<NiPointer<NiLight>, bool>> const &);
template unsigned int Find<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator, BSTTuple<NiPointer<NiLight>, bool>>(BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> const &, BSTTuple<NiPointer<NiLight>, bool> const &);
template unsigned int Find<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, TESCameraState const *>, BSTSmallArrayHeapAllocator<104>, TESCameraState const *>(BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState const *const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, TESCameraState const *> const &);
template TESGlobal * GetFormAsTypeChecked<TESGlobal>(TESForm *);
template bool IsInArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, TESCameraState const *>, BSTSmallArrayHeapAllocator<104>, TESCameraState const *>(BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState const *const &, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, TESCameraState const *> const &);
template bool IsInArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>, TESCameraState const *>(BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState const *const &);
template bool BGSLoadGameBuffer::LoadFormID<TESFaction const>(TESFaction const *&);
template void BSTGlobalEvent::Notify<QueueSurvivalBumpDownMessage>(QueueSurvivalBumpDownMessage const &);
template void BSTGlobalEvent::Notify<RevertPlayerCharacterEvent>(RevertPlayerCharacterEvent const &);
template void BSTGlobalEvent::Notify<HUDExperienceUpdateEvent>(HUDExperienceUpdateEvent const &);
template TESEffectShader * BGSDefaultObject::QFormT<TESEffectShader>() const;
template TESObjectSTAT * BGSDefaultObject::QFormT<TESObjectSTAT>() const;
template bool RemoveFirstEqual<BSTTuple<NiPointer<NiLight>, bool>, ArrayEqualFunctor<BSTTuple<NiPointer<NiLight>, bool>, BSTTuple<NiPointer<NiLight>, bool>>, BSTArrayHeapAllocator, BSTTuple<NiPointer<NiLight>, bool>>(BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> &, BSTTuple<NiPointer<NiLight>, bool> const &, ArrayEqualFunctor<BSTTuple<NiPointer<NiLight>, bool>, BSTTuple<NiPointer<NiLight>, bool>> const &);
template bool RemoveFirstEqual<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator, BSTTuple<NiPointer<NiLight>, bool>>(BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> &, BSTTuple<NiPointer<NiLight>, bool> const &);
template BSTTuple<int, int> && std::move<BSTTuple<int, int> &>(BSTTuple<int, int> &);
template BSScrapArray<TESQuestTarget *>::BSScrapArray(unsigned int);
template BSScrapArray<BGSBehaviorRootData>::BSScrapArray<BGSBehaviorRootData>();
template BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>();
template BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>::BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>();
template BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>();
template BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>::BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>();
template BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>();
template BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>();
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
template BSTEventSource<BGSActorCellEvent>::BSTEventSource<BGSActorCellEvent>();
template BSTEventSource<BGSActorDeathEvent>::BSTEventSource<BGSActorDeathEvent>();
template BSTEventSource<PositionPlayerEvent>::BSTEventSource<PositionPlayerEvent>();
template BSTScatterTableDefaultHashPolicy<TESFaction const *>::BSTScatterTableDefaultHashPolicy<TESFaction const *>();
template BSTSmallArray<MagicItem *, 4>::BSTSmallArray<MagicItem *, 4>();
template BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>();
template BSTTuple<int, int>::BSTTuple(BSTTuple<int, int> &&);
template BSTTuple<int, int>::BSTTuple(int const &, int const &);
template BSTTuple<NiPointer<NiLight>, bool>::BSTTuple(BSTTuple<NiPointer<NiLight>, bool> const &);
template BSTTuple<NiPointer<NiLight>, bool>::BSTTuple(NiPointer<NiLight> const &, bool const &);
template BSTTuple<NiPoint3, AITimeStamp>::BSTTuple<NiPoint3, AITimeStamp>();
template BSTValueEvent<XPChangeData>::BSTValueEvent(XPChangeData const &);
template NiPointer<ImageSpaceModifierInstanceDOF>::NiPointer<ImageSpaceModifierInstanceDOF>();
template NiTMap<unsigned int, unsigned char>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::NiTMapBase(unsigned int);
template BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>();
template BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>::~BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>();
template BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::~BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>();
template BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>::~BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>();
template BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::~BSTArray<TESQuestTarget *, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>();
template BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::~BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BGSActorCellEvent> *>::~BSTArrayConstIterator<BSTEventSink<BGSActorCellEvent> *>();
template BSTArrayConstIterator<BSTEventSink<BGSActorDeathEvent> *>::~BSTArrayConstIterator<BSTEventSink<BGSActorDeathEvent> *>();
template BSTArrayConstIterator<BSTEventSink<PositionPlayerEvent> *>::~BSTArrayConstIterator<BSTEventSink<PositionPlayerEvent> *>();
template BSTArrayConstIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *>::~BSTArrayConstIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *>();
template BSTArrayConstIterator<BSTEventSink<RevertPlayerCharacterEvent> *>::~BSTArrayConstIterator<BSTEventSink<RevertPlayerCharacterEvent> *>();
template BSTArrayConstIterator<BSTEventSink<HUDExperienceUpdateEvent> *>::~BSTArrayConstIterator<BSTEventSink<HUDExperienceUpdateEvent> *>();
template BSTArrayConstIterator<MagicItem *>::~BSTArrayConstIterator<MagicItem *>();
template BSTArrayConstIterator<BSTTuple<NiPointer<NiLight>, bool>>::~BSTArrayConstIterator<BSTTuple<NiPointer<NiLight>, bool>>();
template BSTArrayIterator<BSTEventSink<BGSActorCellEvent> *>::~BSTArrayIterator<BSTEventSink<BGSActorCellEvent> *>();
template BSTArrayIterator<BSTEventSink<BGSActorDeathEvent> *>::~BSTArrayIterator<BSTEventSink<BGSActorDeathEvent> *>();
template BSTArrayIterator<BSTEventSink<PositionPlayerEvent> *>::~BSTArrayIterator<BSTEventSink<PositionPlayerEvent> *>();
template BSTArrayIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *>::~BSTArrayIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *>();
template BSTArrayIterator<BSTEventSink<RevertPlayerCharacterEvent> *>::~BSTArrayIterator<BSTEventSink<RevertPlayerCharacterEvent> *>();
template BSTArrayIterator<BSTEventSink<HUDExperienceUpdateEvent> *>::~BSTArrayIterator<BSTEventSink<HUDExperienceUpdateEvent> *>();
template BSTArrayIterator<MagicItem *>::~BSTArrayIterator<MagicItem *>();
template BSTArrayIterator<BSTTuple<NiPointer<NiLight>, bool>>::~BSTArrayIterator<BSTTuple<NiPointer<NiLight>, bool>>();
template BSTEventSink<OtherEventEnabledEvent>::~BSTEventSink<OtherEventEnabledEvent>();
template BSTScatterTableDefaultHashPolicy<TESFaction const *>::~BSTScatterTableDefaultHashPolicy<TESFaction const *>();
template BSTTuple<NiPointer<NiLight>, bool>::~BSTTuple<NiPointer<NiLight>, bool>();
template BSTValueEvent<XPChangeData>::~BSTValueEvent<XPChangeData>();
template NiPointer<ImageSpaceModifierInstanceDOF>::~NiPointer<ImageSpaceModifierInstanceDOF>();
template NiTMap<unsigned int, unsigned char>::~NiTMap<unsigned int, unsigned char>();
template NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::~NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>();
template BSTArrayIterator<MagicItem *> const & BSTArrayIterator<MagicItem *>::operator=(BSTArrayIterator<MagicItem *> const &);
template BSTArrayIterator<BGSBehaviorRootData> const & BSTArrayIterator<BGSBehaviorRootData>::operator=(BSTArrayIterator<BGSBehaviorRootData> const &);
template BSTArrayIterator<BGSInstancedQuestObjective> const & BSTArrayIterator<BGSInstancedQuestObjective>::operator=(BSTArrayIterator<BGSInstancedQuestObjective> const &);
template bool NiPointer<NiLight>::operator==(NiPointer<NiLight> const &) const;
template bool NiPointer<NiLight>::operator==(NiLight *) const;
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
template BSTTuple<int, int> const & BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<NiPointer<NiLight>, bool> const & BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<NiPoint3, AITimeStamp> & BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPrecomputedVisibility::CellVisibilityData * BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSTEventSink<BGSActorCellEvent> *& BSTArrayIterator<BSTEventSink<BGSActorCellEvent> *>::operator*() const;
template BSTEventSink<BGSActorDeathEvent> *& BSTArrayIterator<BSTEventSink<BGSActorDeathEvent> *>::operator*() const;
template BSTEventSink<PositionPlayerEvent> *& BSTArrayIterator<BSTEventSink<PositionPlayerEvent> *>::operator*() const;
template BSTEventSink<QueueSurvivalBumpDownMessage> *& BSTArrayIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *>::operator*() const;
template BSTEventSink<RevertPlayerCharacterEvent> *& BSTArrayIterator<BSTEventSink<RevertPlayerCharacterEvent> *>::operator*() const;
template BSTEventSink<HUDExperienceUpdateEvent> *& BSTArrayIterator<BSTEventSink<HUDExperienceUpdateEvent> *>::operator*() const;
template MagicItem *& BSTArrayIterator<MagicItem *>::operator*() const;
template BSTTuple<NiPointer<NiLight>, bool> & BSTArrayIterator<BSTTuple<NiPointer<NiLight>, bool>>::operator*() const;
template TESCameraState & BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTArrayIterator<BSTEventSink<BGSActorCellEvent> *> & BSTArrayIterator<BSTEventSink<BGSActorCellEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<BGSActorDeathEvent> *> & BSTArrayIterator<BSTEventSink<BGSActorDeathEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<PositionPlayerEvent> *> & BSTArrayIterator<BSTEventSink<PositionPlayerEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *> & BSTArrayIterator<BSTEventSink<QueueSurvivalBumpDownMessage> *>::operator++();
template BSTArrayIterator<BSTEventSink<RevertPlayerCharacterEvent> *> & BSTArrayIterator<BSTEventSink<RevertPlayerCharacterEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<HUDExperienceUpdateEvent> *> & BSTArrayIterator<BSTEventSink<HUDExperienceUpdateEvent> *>::operator++();
template BSTArrayIterator<MagicItem *> & BSTArrayIterator<MagicItem *>::operator++();
template BSTArrayIterator<BSTTuple<NiPointer<NiLight>, bool>> & BSTArrayIterator<BSTTuple<NiPointer<NiLight>, bool>>::operator++();
template bool ArrayEqualFunctor<MagicItem *, MagicItem *>::operator()(MagicItem *const &, MagicItem *const &) const;
template bool ArrayEqualFunctor<BSTTuple<NiPointer<NiLight>, bool>, BSTTuple<NiPointer<NiLight>, bool>>::operator()(BSTTuple<NiPointer<NiLight>, bool> const &, BSTTuple<NiPointer<NiLight>, bool> const &) const;
template bool ArrayEqualFunctor<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, TESCameraState const *>::operator()(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> const &, TESCameraState const *const &) const;
template unsigned int BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::Add(MagicItem *const &);
template unsigned int BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::Add(BSTTuple<int, int> &&);
template unsigned int BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::Add(BSTTuple<NiPointer<NiLight>, bool> const &);
template unsigned int BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::AddUninitialized();
template void * DFALL<NiTMapItem<unsigned int, unsigned char>>::Allocate();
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
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::ClearValue(NiTMapItem<unsigned int, unsigned char> *);
template void BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void DFALL<NiTMapItem<unsigned int, unsigned char>>::Deallocate(void *);
template void NiTMap<unsigned int, unsigned char>::DeleteItem(NiTMapItem<unsigned int, unsigned char> *);
template void BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::GetAt(unsigned int, unsigned char &) const;
template BSBezierCurve::Sample const & BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::GetFirst() const;
template unsigned int BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::GetIndex(BSTArrayIterator<MagicItem *>);
template unsigned int BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::GetIndex(BSTArrayIterator<BGSBehaviorRootData>);
template unsigned int BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSInstancedQuestObjective>);
template BSBezierCurve::Sample const & BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::GetLast() const;
template unsigned int BSTScatterTableDefaultHashPolicy<TESFaction const *>::Hash(TESFaction const *const &) const;
template bool BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::IsKeysEqual(unsigned int, unsigned int) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::KeyToHashIndex(unsigned int) const;
template void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template NiTMapItem<unsigned int, unsigned char> * NiTMap<unsigned int, unsigned char>::NewItem();
template void BSTEventSource<BGSActorCellEvent>::Notify(BGSActorCellEvent const &);
template void BSTEventSource<BGSActorDeathEvent>::Notify(BGSActorDeathEvent const &);
template void BSTEventSource<PositionPlayerEvent>::Notify(PositionPlayerEvent const &);
template void BSTEventSource<QueueSurvivalBumpDownMessage>::Notify(QueueSurvivalBumpDownMessage const &);
template void BSTEventSource<RevertPlayerCharacterEvent>::Notify(RevertPlayerCharacterEvent const &);
template void BSTEventSource<HUDExperienceUpdateEvent>::Notify(HUDExperienceUpdateEvent const &);
template void const * BSTSmallArrayHeapAllocator<32>::QBuffer() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<TESBoundObject const *, unsigned int, BSTDefaultScatterTable<TESBoundObject const *, unsigned int>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template void NiPointer<ImageSpaceModifierInstanceDOF>::Release(ImageSpaceModifierInstanceDOF *);
template void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::RemoveAll();
template BSTArrayIterator<MagicItem *> BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::RemoveAt(BSTArrayIterator<MagicItem *>);
template BSTArrayIterator<BGSBehaviorRootData> BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BGSBehaviorRootData>);
template BSTArrayIterator<MagicItem *> BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::RemoveFast(BSTArrayIterator<MagicItem *>);
template void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BGSBehaviorRootData> BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::RemoveFast(BSTArrayIterator<BGSBehaviorRootData>);
template void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSSimpleList<Crime *>::RemoveHead(void (*)(BSSimpleList<Crime *> *, void *), void *);
template bool BSTArray<NiAVObject *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::SetAt(unsigned int, unsigned char);
template bool BSTArray<unsigned int, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>::SetValue(NiTMapItem<unsigned int, unsigned char> *, unsigned int, unsigned char);
template int BSStringT<char, 260, FixedLengthMemoryManagementPol>::StrCmp(char const *, bool) const;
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
template bool BSSimpleList<TESQuestStageItem *>::IsEmpty() const;
template BSTArrayIterator<BGSInstancedQuestObjective> BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSInstancedQuestObjective>);
template BSTArrayIterator<BGSInstancedQuestObjective> BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BGSInstancedQuestObjective>);
#endif
