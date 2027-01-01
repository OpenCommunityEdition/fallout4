// The inline functions and templates of headers that the original's compiler wrote out for Main.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstlist.h"
#include "bscore/bstoptional.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bscore/scrapheap.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/controlmap.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmenu/bsgfxeventbuffer.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/menucursor.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bspathfinding/bsdynamicnavmesh.h"
#include "bspathfinding/bspatheventmanager.h"
#include "bspathfinding/movementavoidboxmanager.h"
#include "bspathfinding/movementcontrollerdescription.h"
#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsresourcereloadmanager.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bspackedtaskqueue.h"
#include "bssystem/bsthreadstages.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/actormediator.h"
#include "game/ai/attractionobjectlos.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/bgsfootstepmanager.h"
#include "game/ai/combat/combatmanager.h"
#include "game/ai/movement/charactercollisionhandler.h"
#include "game/ai/movement/movementavoidancemanager.h"
#include "game/ai/movement/movementcontrollernpcsetdescriptions.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/movement/staticavoidnodemanager.h"
#include "game/ai/playerregionstate.h"
#include "game/ai/processlists.h"
#include "game/dialogue/menutopic.h"
#include "game/interface/backgroundscreenmodel.h"
#include "game/interface/bsidleinputwatcher.h"
#include "game/interface/flatscreenmodel.h"
#include "game/interface/helpmessagemanager.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hudscreenmodel.h"
#include "game/interface/menucontrols.h"
#include "game/interface/menus/consolelog.h"
#include "game/interface/menus/holotapemenu.h"
#include "game/interface/menus/looksmenu.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/menus/multiactivatemenu.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/subtitlemanager.h"
#include "game/interface/ui3dscenemanager.h"
#include "game/interface/uiblurmanager.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "game/misc/bgsimpactmanager.h"
#include "game/misc/calendar.h"
#include "game/misc/chargenutils.h"
#include "game/misc/mainstatus.h"
#include "game/misc/threadstagedefs.h"
#include "shared/ai/bgsaiopsmeter.h"
#include "shared/ai/bgsscenefiller.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/havok/focollisionlistener.h"
#include "shared/misc/bgsgrassmanager.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"
#include "shared/pathfinding/pathing/pathfind.h"
#include "shared/radiant_story/bgsstorymanager.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/speedtree/bstreemanager.h"

template unsigned int AddUnique<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>(BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator> &, BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template void BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BGSFootstepEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BGSFootstepEvent> *const &);
template void BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<MainStatus::StageEvent> *const &>(unsigned int, unsigned int, BSTEventSink<MainStatus::StageEvent> *const &);
template void BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::ConstructItems<BSTPoint2<int, BSTPointDefaultOps<int>> const &>(unsigned int, unsigned int, BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template BSThreadStagesManager * BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>::Create<THREAD_STAGE_INDEX>(THREAD_STAGE_INDEX);
template BSInputEnableManager * BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>::Create<bool>(bool);
template unsigned int Find<BSTEventSink<BGSFootstepEvent> *, ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *, BSTEventSink<BGSFootstepEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSFootstepEvent> *>(BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSFootstepEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *, BSTEventSink<BGSFootstepEvent> *> const &);
template unsigned int Find<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSFootstepEvent> *>(BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSFootstepEvent> *const &);
template unsigned int Find<BSTEventSink<MainStatus::StageEvent> *, ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *, BSTEventSink<MainStatus::StageEvent> *>, BSTArrayHeapAllocator, BSTEventSink<MainStatus::StageEvent> *>(BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MainStatus::StageEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *, BSTEventSink<MainStatus::StageEvent> *> const &);
template unsigned int Find<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator, BSTEventSink<MainStatus::StageEvent> *>(BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MainStatus::StageEvent> *const &);
template unsigned int Find<BSTPoint2<int, BSTPointDefaultOps<int>>, ArrayEqualFunctor<BSTPoint2<int, BSTPointDefaultOps<int>>, BSTPoint2<int, BSTPointDefaultOps<int>>>, BSScrapArrayAllocator, BSTPoint2<int, BSTPointDefaultOps<int>>>(BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator> const &, BSTPoint2<int, BSTPointDefaultOps<int>> const &, unsigned int, ArrayEqualFunctor<BSTPoint2<int, BSTPointDefaultOps<int>>, BSTPoint2<int, BSTPointDefaultOps<int>>> const &);
template unsigned int Find<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator, BSTPoint2<int, BSTPointDefaultOps<int>>>(BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator> const &, BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template void BSTSingletonSDM<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer>::InitSDM<THREAD_STAGE_INDEX>(THREAD_STAGE_INDEX);
template void BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>::InitSDM<THREAD_STAGE_INDEX>(THREAD_STAGE_INDEX);
template void BSTSingletonSDM<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer>::InitSDM<bool>(bool);
template void BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>>>::InitSDM<bool>(bool);
template bool IsInArray<BSTEventSink<BGSFootstepEvent> *, ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *, BSTEventSink<BGSFootstepEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSFootstepEvent> *>(BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSFootstepEvent> *const &, ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *, BSTEventSink<BGSFootstepEvent> *> const &);
template bool IsInArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSFootstepEvent> *>(BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSFootstepEvent> *const &);
template bool IsInArray<BSTEventSink<MainStatus::StageEvent> *, ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *, BSTEventSink<MainStatus::StageEvent> *>, BSTArrayHeapAllocator, BSTEventSink<MainStatus::StageEvent> *>(BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MainStatus::StageEvent> *const &, ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *, BSTEventSink<MainStatus::StageEvent> *> const &);
template bool IsInArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator, BSTEventSink<MainStatus::StageEvent> *>(BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MainStatus::StageEvent> *const &);
template bool IsInArray<BSTPoint2<int, BSTPointDefaultOps<int>>, ArrayEqualFunctor<BSTPoint2<int, BSTPointDefaultOps<int>>, BSTPoint2<int, BSTPointDefaultOps<int>>>, BSScrapArrayAllocator, BSTPoint2<int, BSTPointDefaultOps<int>>>(BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator> const &, BSTPoint2<int, BSTPointDefaultOps<int>> const &, ArrayEqualFunctor<BSTPoint2<int, BSTPointDefaultOps<int>>, BSTPoint2<int, BSTPointDefaultOps<int>>> const &);
template bool IsInArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator, BSTPoint2<int, BSTPointDefaultOps<int>>>(BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator> const &, BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template void BSTGlobalEvent::Notify<DoBeforeNewOrLoadCompletedEvent>(DoBeforeNewOrLoadCompletedEvent const &);
template void BSTGlobalEvent::Notify<PlayerUpdateEvent>(PlayerUpdateEvent const &);
template void BSTGlobalEvent::Notify<HUDSubtitleDisplayEvent>(HUDSubtitleDisplayEvent const &);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *);
template BSScrapArray<BSTPoint2<int, BSTPointDefaultOps<int>>>::BSScrapArray<BSTPoint2<int, BSTPointDefaultOps<int>>>();
template BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>();
template BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>();
template BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::BSTArray<SubtitleInfo, BSTArrayHeapAllocator>();
template BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>();
template BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>();
template BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::BSTArrayConstIterator(BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<PlayerUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<PlayerUpdateEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<MainStatus::StageEvent> *>::BSTArrayConstIterator(BSTEventSink<MainStatus::StageEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::BSTArrayConstIterator(BSTEventSink<HUDSubtitleDisplayEvent> *const *);
template BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::BSTArrayIterator(BSTEventSink<DoBeforeNewOrLoadCompletedEvent> **);
template BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *>::BSTArrayIterator(BSTEventSink<PlayerUpdateEvent> **);
template BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *>::BSTArrayIterator(BSTEventSink<MainStatus::StageEvent> **);
template BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::BSTArrayIterator(BSTEventSink<HUDSubtitleDisplayEvent> **);
template BSTCommonMessageQueue<BSPackedTask>::BSTCommonMessageQueue<BSPackedTask>();
template BSTCommonScrapHeapMessageQueue<BSPackedTask>::BSTCommonScrapHeapMessageQueue(ScrapHeap *);
template BSTEventSink<BGSCollisionSoundEvent>::BSTEventSink<BGSCollisionSoundEvent>();
template BSTEventSink<BGSCombatImpactEvent>::BSTEventSink<BGSCombatImpactEvent>();
template BSTEventSink<BGSFootstepEvent>::BSTEventSink<BGSFootstepEvent>();
template BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>();
template BSTEventSource<InventoryInterface::CountChangedEvent>::BSTEventSource<InventoryInterface::CountChangedEvent>();
template BSTEventSource<ActorEquipManagerEvent::Event>::BSTEventSource<ActorEquipManagerEvent::Event>();
template BSTEventSource<InventoryInterface::FavoriteChangedEvent>::BSTEventSource<InventoryInterface::FavoriteChangedEvent>();
template BSTEventSource<MainStatus::StageEvent>::BSTEventSource<MainStatus::StageEvent>();
template BSTEventSource<TESDataHandlerPostBuildFileListEvent>::BSTEventSource<TESDataHandlerPostBuildFileListEvent>();
template BSTEventSource<LooksMenuEvent>::BSTEventSource<LooksMenuEvent>();
template BSTList<BGSImpactManager::CollisionSoundHistoryItem, BSTListHeapAllocator>::BSTList<BGSImpactManager::CollisionSoundHistoryItem, BSTListHeapAllocator>();
template BSTListHeapAllocator<BGSImpactManager::CollisionSoundHistoryItem>::BSTListHeapAllocator<BGSImpactManager::CollisionSoundHistoryItem>();
template BSTMessageQueue<BSPackedTask>::BSTMessageQueue<BSPackedTask>();
template BSTOptional<HUDSubtitleDisplayData>::BSTOptional(HUDSubtitleDisplayData const &);
template BSTPoint2<int, BSTPointDefaultOps<int>>::BSTPoint2(BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template BSTPoint2<int, BSTPointDefaultOps<int>>::BSTPoint2(int, int);
template BSTPoint2Base<int>::BSTPoint2Base(BSTPoint2Base<int> const &);
template BSTPoint2Base<int>::BSTPoint2Base(int, int);
template BSTSingletonExplicit<TESDataHandlerPostBuildFileListSource>::BSTSingletonExplicit<TESDataHandlerPostBuildFileListSource>();
template BSTSingletonSDM<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BGSImpactManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BGSImpactManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<ConsoleLog, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<ConsoleLog, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<HelpMessageManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<HelpMessageManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>>>::BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>>>();
template BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>::BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager, BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>::BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager, BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>::BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>>>::BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>>>::BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>>>();
template BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>();
template BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>::BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>::BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>();
template BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager, BSTSingletonSDMOpStaticBuffer<SubtitleManager>>>::BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager, BSTSingletonSDMOpStaticBuffer<SubtitleManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>::BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>();
template BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>::BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>();
template BSTSingletonSDMOpStaticBuffer<ActorEquipManager>::BSTSingletonSDMOpStaticBuffer<ActorEquipManager>();
template BSTSingletonSDMOpStaticBuffer<BGSImpactManager>::BSTSingletonSDMOpStaticBuffer<BGSImpactManager>();
template BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>::BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>();
template BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>::BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>();
template BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>::BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>();
template BSTSingletonSDMOpStaticBuffer<ConsoleLog>::BSTSingletonSDMOpStaticBuffer<ConsoleLog>();
template BSTSingletonSDMOpStaticBuffer<HelpMessageManager>::BSTSingletonSDMOpStaticBuffer<HelpMessageManager>();
template BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>::BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>();
template BSTSingletonSDMOpStaticBuffer<SubtitleManager>::BSTSingletonSDMOpStaticBuffer<SubtitleManager>();
template BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>::BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>();
template BSTValueEvent<HUDSubtitleDisplayData>::BSTValueEvent(HUDSubtitleDisplayData const &);
template BSTValueEvent<HUDSubtitleDisplayData>::BSTValueEvent<HUDSubtitleDisplayData>();
template BSTValueEventSource<HUDSubtitleDisplayEvent>::BSTValueEventSource<HUDSubtitleDisplayEvent>();
template BSScrapHeapQueueElem<BSPackedTask>::~BSScrapHeapQueueElem<BSPackedTask>();
template BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::~BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>();
template BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::~BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>();
template BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>::~BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>();
template BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>::~BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>();
template BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::~BSTArray<SubtitleInfo, BSTArrayHeapAllocator>();
template BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::~BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>();
template BSTArray<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::~BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::~BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::~BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>();
template BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::~BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>();
template BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::~BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::~BSTArrayConstIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>();
template BSTArrayConstIterator<BSTEventSink<PlayerUpdateEvent> *>::~BSTArrayConstIterator<BSTEventSink<PlayerUpdateEvent> *>();
template BSTArrayConstIterator<BSTEventSink<MainStatus::StageEvent> *>::~BSTArrayConstIterator<BSTEventSink<MainStatus::StageEvent> *>();
template BSTArrayConstIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::~BSTArrayConstIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>();
template BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::~BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>();
template BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *>::~BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *>();
template BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *>::~BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *>();
template BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::~BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>();
template BSTCommonMessageQueue<BSPackedTask>::~BSTCommonMessageQueue<BSPackedTask>();
template BSTEventSink<BGSCollisionSoundEvent>::~BSTEventSink<BGSCollisionSoundEvent>();
template BSTEventSink<BGSCombatImpactEvent>::~BSTEventSink<BGSCombatImpactEvent>();
template BSTEventSink<BGSFootstepEvent>::~BSTEventSink<BGSFootstepEvent>();
template BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::~BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>();
template BSTEventSource<InventoryInterface::CountChangedEvent>::~BSTEventSource<InventoryInterface::CountChangedEvent>();
template BSTEventSource<ActorEquipManagerEvent::Event>::~BSTEventSource<ActorEquipManagerEvent::Event>();
template BSTEventSource<InventoryInterface::FavoriteChangedEvent>::~BSTEventSource<InventoryInterface::FavoriteChangedEvent>();
template BSTEventSource<InputEnableLayerDestroyedEvent>::~BSTEventSource<InputEnableLayerDestroyedEvent>();
template BSTEventSource<LooksMenuEvent>::~BSTEventSource<LooksMenuEvent>();
template BSTEventSource<OtherEventEnabledEvent>::~BSTEventSource<OtherEventEnabledEvent>();
template BSTEventSource<UserEventEnabledEvent>::~BSTEventSource<UserEventEnabledEvent>();
template BSTList<BGSImpactManager::CollisionSoundHistoryItem, BSTListHeapAllocator>::~BSTList<BGSImpactManager::CollisionSoundHistoryItem, BSTListHeapAllocator>();
template BSTMessageQueue<BSPackedTask>::~BSTMessageQueue<BSPackedTask>();
template BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription>::~BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription>();
template BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription>::~BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription>();
template BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription>::~BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription>();
template BSTSingletonExplicit<ActiveSetForDirectControlActorDescription>::~BSTSingletonExplicit<ActiveSetForDirectControlActorDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription>::~BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription>::~BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription>::~BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription>::~BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription>::~BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription>::~BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription>::~BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription>();
template BSTSingletonExplicit<ActiveSetForMotionDrivenActorDescription>::~BSTSingletonExplicit<ActiveSetForMotionDrivenActorDescription>();
template BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription>::~BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription>();
template BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription>::~BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription>();
template BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription>::~BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription>();
template BSTSingletonExplicit<ActiveSetForMotionDrivenFlightLowActorDescription>::~BSTSingletonExplicit<ActiveSetForMotionDrivenFlightLowActorDescription>();
template BSTSingletonExplicit<ActiveSetForMotionDrivenLandLowActorDescription>::~BSTSingletonExplicit<ActiveSetForMotionDrivenLandLowActorDescription>();
template BSTSingletonExplicit<ActiveSetForNodeFollowingActorDescription>::~BSTSingletonExplicit<ActiveSetForNodeFollowingActorDescription>();
template BSTSingletonExplicit<ActiveSetForPlannerDirectControlActorDescription>::~BSTSingletonExplicit<ActiveSetForPlannerDirectControlActorDescription>();
template BSTSingletonExplicit<ActiveSetForStaticPathDescription>::~BSTSingletonExplicit<ActiveSetForStaticPathDescription>();
template BSTSingletonExplicit<LoadedSetForHighActorDescription>::~BSTSingletonExplicit<LoadedSetForHighActorDescription>();
template BSTSingletonExplicit<LoadedSetForHighActorWithFlightDescription>::~BSTSingletonExplicit<LoadedSetForHighActorWithFlightDescription>();
template BSTSingletonExplicit<LoadedSetForLowActorDescription>::~BSTSingletonExplicit<LoadedSetForLowActorDescription>();
template BSTSingletonExplicit<LoadedSetForLowActorWithFlightDescription>::~BSTSingletonExplicit<LoadedSetForLowActorWithFlightDescription>();
template BSTSingletonExplicit<TESDataHandlerPostBuildFileListSource>::~BSTSingletonExplicit<TESDataHandlerPostBuildFileListSource>();
template BSTSingletonSDM<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BGSImpactManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BGSImpactManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<ConsoleLog, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<ConsoleLog, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<HelpMessageManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<HelpMessageManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>>>::~BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>>>();
template BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager, BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager, BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>::~BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>>>::~BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::~BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>();
template BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>::~BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>();
template BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager, BSTSingletonSDMOpStaticBuffer<SubtitleManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager, BSTSingletonSDMOpStaticBuffer<SubtitleManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>();
template BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>::~BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>();
template BSTSingletonSDMOpStaticBuffer<ActorEquipManager>::~BSTSingletonSDMOpStaticBuffer<ActorEquipManager>();
template BSTSingletonSDMOpStaticBuffer<BGSImpactManager>::~BSTSingletonSDMOpStaticBuffer<BGSImpactManager>();
template BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>::~BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>();
template BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>::~BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>();
template BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>::~BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>();
template BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>::~BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>();
template BSTSingletonSDMOpStaticBuffer<ConsoleLog>::~BSTSingletonSDMOpStaticBuffer<ConsoleLog>();
template BSTSingletonSDMOpStaticBuffer<HelpMessageManager>::~BSTSingletonSDMOpStaticBuffer<HelpMessageManager>();
template BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>::~BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>();
template BSTSingletonSDMOpStaticBuffer<SubtitleManager>::~BSTSingletonSDMOpStaticBuffer<SubtitleManager>();
template BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>::~BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>();
template BSTSmallArray<MovementControllerActiveSetDescription::Description, 8>::~BSTSmallArray<MovementControllerActiveSetDescription::Description, 8>();
template BSTSmallArray<MovementControllerActiveSetDescription::Description, 32>::~BSTSmallArray<MovementControllerActiveSetDescription::Description, 32>();
template BSTSmallArray<BSFixedString, 8>::~BSTSmallArray<BSFixedString, 8>();
template BSTSmallArray<BSFixedString, 32>::~BSTSmallArray<BSFixedString, 32>();
template BSTValueEvent<HUDSubtitleDisplayData>::~BSTValueEvent<HUDSubtitleDisplayData>();
template BSTValueEventSource<HUDSubtitleDisplayEvent>::~BSTValueEventSource<HUDSubtitleDisplayEvent>();
template bool BSTPoint2<int, BSTPointDefaultOps<int>>::operator==(BSTPoint2<int, BSTPointDefaultOps<int>> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PlayerUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PlayerUpdateEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<MainStatus::StageEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<MainStatus::StageEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HUDSubtitleDisplayEvent> *> const &) const;
template BSTEventSink<BGSFootstepEvent> *const & BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<MainStatus::StageEvent> *const & BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTPoint2<int, BSTPointDefaultOps<int>> & BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTPoint2<int, BSTPointDefaultOps<int>> const & BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *& BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::operator*() const;
template BSTEventSink<PlayerUpdateEvent> *& BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *>::operator*() const;
template BSTEventSink<MainStatus::StageEvent> *& BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *>::operator*() const;
template BSTEventSink<HUDSubtitleDisplayEvent> *& BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *> & BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *> & BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *> & BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *> & BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *, BSTEventSink<BGSFootstepEvent> *>::operator()(BSTEventSink<BGSFootstepEvent> *const &, BSTEventSink<BGSFootstepEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *, BSTEventSink<MainStatus::StageEvent> *>::operator()(BSTEventSink<MainStatus::StageEvent> *const &, BSTEventSink<MainStatus::StageEvent> *const &) const;
template bool ArrayEqualFunctor<BSTPoint2<int, BSTPointDefaultOps<int>>, BSTPoint2<int, BSTPointDefaultOps<int>>>::operator()(BSTPoint2<int, BSTPointDefaultOps<int>> const &, BSTPoint2<int, BSTPointDefaultOps<int>> const &) const;
template unsigned int BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSFootstepEvent> *const &);
template unsigned int BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<MainStatus::StageEvent> *const &);
template unsigned int BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::Add(BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template unsigned int BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent();
template void BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>::Clear(bool);
template void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>::Clear(bool);
template void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::Clear(bool);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::Clear(bool);
template void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::Clear(bool);
template void BSTList<BGSImpactManager::CollisionSoundHistoryItem, BSTListHeapAllocator>::Clear();
template void BSTValueEventSource<HUDSubtitleDisplayEvent>::ClearValue();
template MovementControllerSetDescriptions * BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>::Create();
template ActorEquipManager * BSTSingletonSDMOpStaticBuffer<ActorEquipManager>::Create();
template ActorMediator * BSTSingletonSDMOpStaticBuffer<ActorMediator>::Create();
template AttractionObjectLOSManager * BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager>::Create();
template BGSAIOperationsMeter * BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>::Create();
template BGSCreatedObjectManager * BSTSingletonSDMOpStaticBuffer<BGSCreatedObjectManager>::Create();
template BGSFootstepManager * BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>::Create();
template BGSGrassManager * BSTSingletonSDMOpStaticBuffer<BGSGrassManager>::Create();
template BGSImpactManager * BSTSingletonSDMOpStaticBuffer<BGSImpactManager>::Create();
template BGSInventoryInterface * BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>::Create();
template BGSSceneFillerSingleton * BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>::Create();
template BGSStoryManager * BSTSingletonSDMOpStaticBuffer<BGSStoryManager>::Create();
template BGSStoryTeller * BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>::Create();
template BSFaceGenManager * BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>::Create();
template BSGFxEventBuffer * BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>::Create();
template BSIdleInputWatcher * BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>::Create();
template BSInputDeviceManager * BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>::Create();
template BSPathEventManager * BSTSingletonSDMOpStaticBuffer<BSPathEventManager>::Create();
template BSResourceReloadManager * BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>::Create();
template BSScaleformManager * BSTSingletonSDMOpStaticBuffer<BSScaleformManager>::Create();
template BSTreeManager * BSTSingletonSDMOpStaticBuffer<BSTreeManager>::Create();
template BackgroundScreenModel * BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>::Create();
template CharacterCollisionHandler * BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>::Create();
template CombatManager * BSTSingletonSDMOpStaticBuffer<CombatManager>::Create();
template ConsoleLog * BSTSingletonSDMOpStaticBuffer<ConsoleLog>::Create();
template ControlMap * BSTSingletonSDMOpStaticBuffer<ControlMap>::Create();
template DynamicNavmesh * BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>::Create();
template FOCollisionListener * BSTSingletonSDMOpStaticBuffer<FOCollisionListener>::Create();
template FlatScreenModel * BSTSingletonSDMOpStaticBuffer<FlatScreenModel>::Create();
template HUDScreenModel * BSTSingletonSDMOpStaticBuffer<HUDScreenModel>::Create();
template HelpMessageManager * BSTSingletonSDMOpStaticBuffer<HelpMessageManager>::Create();
template HolotapeDataManager * BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>::Create();
template LooksMenuEventHelper * BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>::Create();
template MenuControls * BSTSingletonSDMOpStaticBuffer<MenuControls>::Create();
template MenuCursor * BSTSingletonSDMOpStaticBuffer<MenuCursor>::Create();
template MenuTopicManager * BSTSingletonSDMOpStaticBuffer<MenuTopicManager>::Create();
template MessageMenuManager * BSTSingletonSDMOpStaticBuffer<MessageMenuManager>::Create();
template MovementAvoidBoxManager * BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>::Create();
template MovementAvoidanceManager * BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>::Create();
template MultiActivateManager * BSTSingletonSDMOpStaticBuffer<MultiActivateManager>::Create();
template NavMeshObstacleManager * BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager>::Create();
template Pathing * BSTSingletonSDMOpStaticBuffer<Pathing>::Create();
template PipboyDataManager * BSTSingletonSDMOpStaticBuffer<PipboyDataManager>::Create();
template PipboyManager * BSTSingletonSDMOpStaticBuffer<PipboyManager>::Create();
template PlayerControls * BSTSingletonSDMOpStaticBuffer<PlayerControls>::Create();
template ProcessLists * BSTSingletonSDMOpStaticBuffer<ProcessLists>::Create();
template StaticAvoidNodeManager * BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>::Create();
template SubtitleManager * BSTSingletonSDMOpStaticBuffer<SubtitleManager>::Create();
template UI3DSceneManager * BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>::Create();
template UIBlurManager * BSTSingletonSDMOpStaticBuffer<UIBlurManager>::Create();
template UISaveLoadManager * BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>::Create();
template void BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>::Destroy(MovementControllerSetDescriptions *);
template void BSTSingletonSDMOpStaticBuffer<ActorEquipManager>::Destroy(ActorEquipManager *);
template void BSTSingletonSDMOpStaticBuffer<ActorMediator>::Destroy(ActorMediator *);
template void BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager>::Destroy(AttractionObjectLOSManager *);
template void BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>::Destroy(BGSAIOperationsMeter *);
template void BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>::Destroy(BGSFootstepManager *);
template void BSTSingletonSDMOpStaticBuffer<BGSGrassManager>::Destroy(BGSGrassManager *);
template void BSTSingletonSDMOpStaticBuffer<BGSImpactManager>::Destroy(BGSImpactManager *);
template void BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>::Destroy(BGSInventoryInterface *);
template void BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>::Destroy(BGSSceneFillerSingleton *);
template void BSTSingletonSDMOpStaticBuffer<BGSStoryManager>::Destroy(BGSStoryManager *);
template void BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>::Destroy(BGSStoryTeller *);
template void BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>::Destroy(BSFaceGenManager *);
template void BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>::Destroy(BSGFxEventBuffer *);
template void BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>::Destroy(BSIdleInputWatcher *);
template void BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>::Destroy(BSInputDeviceManager *);
template void BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>::Destroy(BSInputEnableManager *);
template void BSTSingletonSDMOpStaticBuffer<BSMaterialManager>::Destroy(BSMaterialManager *);
template void BSTSingletonSDMOpStaticBuffer<BSPathEventManager>::Destroy(BSPathEventManager *);
template void BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>::Destroy(BSResourceReloadManager *);
template void BSTSingletonSDMOpStaticBuffer<BSScaleformManager>::Destroy(BSScaleformManager *);
template void BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>::Destroy(BSThreadStagesManager *);
template void BSTSingletonSDMOpStaticBuffer<BSTreeManager>::Destroy(BSTreeManager *);
template void BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>::Destroy(BackgroundScreenModel *);
template void BSTSingletonSDMOpStaticBuffer<Calendar>::Destroy(Calendar *);
template void BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>::Destroy(CharacterCollisionHandler *);
template void BSTSingletonSDMOpStaticBuffer<CombatManager>::Destroy(CombatManager *);
template void BSTSingletonSDMOpStaticBuffer<ConsoleLog>::Destroy(ConsoleLog *);
template void BSTSingletonSDMOpStaticBuffer<ControlMap>::Destroy(ControlMap *);
template void BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>::Destroy(DynamicNavmesh *);
template void BSTSingletonSDMOpStaticBuffer<FOCollisionListener>::Destroy(FOCollisionListener *);
template void BSTSingletonSDMOpStaticBuffer<FlatScreenModel>::Destroy(FlatScreenModel *);
template void BSTSingletonSDMOpStaticBuffer<HUDScreenModel>::Destroy(HUDScreenModel *);
template void BSTSingletonSDMOpStaticBuffer<HelpMessageManager>::Destroy(HelpMessageManager *);
template void BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>::Destroy(HolotapeDataManager *);
template void BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>::Destroy(LooksMenuEventHelper *);
template void BSTSingletonSDMOpStaticBuffer<MenuControls>::Destroy(MenuControls *);
template void BSTSingletonSDMOpStaticBuffer<MenuCursor>::Destroy(MenuCursor *);
template void BSTSingletonSDMOpStaticBuffer<MenuTopicManager>::Destroy(MenuTopicManager *);
template void BSTSingletonSDMOpStaticBuffer<MessageMenuManager>::Destroy(MessageMenuManager *);
template void BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>::Destroy(MovementAvoidBoxManager *);
template void BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>::Destroy(MovementAvoidanceManager *);
template void BSTSingletonSDMOpStaticBuffer<MultiActivateManager>::Destroy(MultiActivateManager *);
template void BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager>::Destroy(NavMeshObstacleManager *);
template void BSTSingletonSDMOpStaticBuffer<Pathing>::Destroy(Pathing *);
template void BSTSingletonSDMOpStaticBuffer<PipboyDataManager>::Destroy(PipboyDataManager *);
template void BSTSingletonSDMOpStaticBuffer<PipboyManager>::Destroy(PipboyManager *);
template void BSTSingletonSDMOpStaticBuffer<PlayerControls>::Destroy(PlayerControls *);
template void BSTSingletonSDMOpStaticBuffer<ProcessLists>::Destroy(ProcessLists *);
template void BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>::Destroy(StaticAvoidNodeManager *);
template void BSTSingletonSDMOpStaticBuffer<SubtitleManager>::Destroy(SubtitleManager *);
template void BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>::Destroy(UI3DSceneManager *);
template void BSTSingletonSDMOpStaticBuffer<UI>::Destroy(UI *);
template void BSTSingletonSDMOpStaticBuffer<UIBlurManager>::Destroy(UIBlurManager *);
template void BSTSingletonSDMOpStaticBuffer<UIMessageQueue>::Destroy(UIMessageQueue *);
template void BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>::Destroy(UISaveLoadManager *);
template void BSTList<BGSImpactManager::CollisionSoundHistoryItem, BSTListHeapAllocator>::DestroyList();
template void BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTCommonMessageQueue<BSPackedTask>::DoTryPop(BSPackedTask &);
template bool BSTCommonMessageQueue<BSPackedTask>::DoTryPush(BSPackedTask const &);
template void BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::InitSDM();
template void BSTSingletonSDM<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<ActorMediator, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<AttractionObjectLOSManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSImpactManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSStoryManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSPathEventManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSScaleformManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSTreeManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<ConsoleLog, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<FOCollisionListener, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<FlatScreenModel, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<HUDScreenModel, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<HelpMessageManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MenuControls, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MenuCursor, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MultiActivateManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<PipboyDataManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<PlayerControls, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<UIBlurManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AttractionObjectLOSManager, BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer<BGSCreatedObjectManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager, BSTSingletonSDMOpStaticBuffer<BGSGrassManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager, BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager, BSTSingletonSDMOpStaticBuffer<BGSStoryManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager, BSTSingletonSDMOpStaticBuffer<BSPathEventManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager, BSTSingletonSDMOpStaticBuffer<BSTreeManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ControlMap, BSTSingletonSDMOpStaticBuffer<ControlMap>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener, BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel, BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel, BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MenuControls, BSTSingletonSDMOpStaticBuffer<MenuControls>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager, BSTSingletonSDMOpStaticBuffer<MultiActivateManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<PipboyDataManager, BSTSingletonSDMOpStaticBuffer<PipboyDataManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<PipboyManager, BSTSingletonSDMOpStaticBuffer<PipboyManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<PlayerControls, BSTSingletonSDMOpStaticBuffer<PlayerControls>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ProcessLists, BSTSingletonSDMOpStaticBuffer<ProcessLists>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager, BSTSingletonSDMOpStaticBuffer<SubtitleManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>::InitSDM();
template void BSTSingletonSDM<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<ActorMediator, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<AttractionObjectLOSManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSImpactManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSStoryManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSMaterialManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSPathEventManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSScaleformManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTreeManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<Calendar, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<ConsoleLog, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<FOCollisionListener, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<FlatScreenModel, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<HUDScreenModel, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<HelpMessageManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MenuControls, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MenuCursor, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MultiActivateManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<PipboyDataManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<PlayerControls, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<UIBlurManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AttractionObjectLOSManager, BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager, BSTSingletonSDMOpStaticBuffer<BGSGrassManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager, BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager, BSTSingletonSDMOpStaticBuffer<BGSStoryManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager, BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSMaterialManager, BSTSingletonSDMOpStaticBuffer<BSMaterialManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager, BSTSingletonSDMOpStaticBuffer<BSPathEventManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager, BSTSingletonSDMOpStaticBuffer<BSTreeManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<Calendar, BSTSingletonSDMOpStaticBuffer<Calendar>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ControlMap, BSTSingletonSDMOpStaticBuffer<ControlMap>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener, BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel, BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel, BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MenuControls, BSTSingletonSDMOpStaticBuffer<MenuControls>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager, BSTSingletonSDMOpStaticBuffer<MultiActivateManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<PipboyDataManager, BSTSingletonSDMOpStaticBuffer<PipboyDataManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<PipboyManager, BSTSingletonSDMOpStaticBuffer<PipboyManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<PlayerControls, BSTSingletonSDMOpStaticBuffer<PlayerControls>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ProcessLists, BSTSingletonSDMOpStaticBuffer<ProcessLists>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager, BSTSingletonSDMOpStaticBuffer<SubtitleManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<UI, BSTSingletonSDMOpStaticBuffer<UI>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue, BSTSingletonSDMOpStaticBuffer<UIMessageQueue>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>::KillSDM();
template void BSStringT<char, 260, FixedLengthMemoryManagementPol>::MakeLower();
template void BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<DoBeforeNewOrLoadCompletedEvent>::Notify(DoBeforeNewOrLoadCompletedEvent const &);
template void BSTEventSource<PlayerUpdateEvent>::Notify(PlayerUpdateEvent const &);
template void BSTEventSource<MainStatus::StageEvent>::Notify(MainStatus::StageEvent const &);
template void BSTEventSource<HUDSubtitleDisplayEvent>::Notify(HUDSubtitleDisplayEvent const &);
template bool BSTCommonMessageQueue<BSPackedTask>::Pop(BSPackedTask &);
template BSEventNotifyControl BSTValueEventSource<HUDSubtitleDisplayEvent>::ProcessEvent(BSTValueRequestEvent<HUDSubtitleDisplayEvent> const &, BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *);
template bool BSTCommonMessageQueue<BSPackedTask>::Push(BSPackedTask const &);
template void * BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<ActorEquipManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<ActorMediator>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSCreatedObjectManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSGrassManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSImpactManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSStoryManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSPathEventManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSScaleformManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTreeManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<CombatManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<ConsoleLog>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<ControlMap>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<FOCollisionListener>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<FlatScreenModel>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<HUDScreenModel>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<HelpMessageManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MenuControls>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MenuCursor>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MenuTopicManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MessageMenuManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MultiActivateManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<Pathing>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<PipboyDataManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<PipboyManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<PlayerControls>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<PlayerRegionState>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<ProcessLists>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<SubtitleManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<UIBlurManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<Calendar, BSTSingletonSDMOpStaticBuffer<Calendar>>>::QInitialized();
template ActorMediator & BSTSingletonSDM<ActorMediator, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSFootstepManager & BSTSingletonSDM<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResourceReloadManager & BSTSingletonSDM<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template CharacterCollisionHandler & BSTSingletonSDM<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer>::QInstance();
template UI3DSceneManager & BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template ActorMediator & BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>::QInstance();
template BGSFootstepManager & BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>::QInstance();
template BSResourceReloadManager & BSTSingletonSDMBase<BSTSDMTraits<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>>>::QInstance();
template CharacterCollisionHandler & BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>::QInstance();
template UI3DSceneManager & BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>>>::QInstance();
template MovementControllerSetDescriptions *& BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>>>::QInstancePtr();
template ActorMediator *& BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>::QInstancePtr();
template BGSFootstepManager *& BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>::QInstancePtr();
template BSGFxEventBuffer *& BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>>>::QInstancePtr();
template BSPathEventManager *& BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager, BSTSingletonSDMOpStaticBuffer<BSPathEventManager>>>::QInstancePtr();
template BSResourceReloadManager *& BSTSingletonSDMBase<BSTSDMTraits<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>>>::QInstancePtr();
template CharacterCollisionHandler *& BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>::QInstancePtr();
template UI3DSceneManager *& BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>>>::QInstancePtr();
template ActiveSetForAnimationDrivenAllowControlsRotationActorDescription *& BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription>::QinstancePtr();
template ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription *& BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription>::QinstancePtr();
template ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription *& BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription>::QinstancePtr();
template ActiveSetForDirectControlActorDescription *& BSTSingletonExplicit<ActiveSetForDirectControlActorDescription>::QinstancePtr();
template ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription *& BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription>::QinstancePtr();
template ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription *& BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription>::QinstancePtr();
template ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription *& BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription>::QinstancePtr();
template ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription *& BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription>::QinstancePtr();
template ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription *& BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription>::QinstancePtr();
template ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription *& BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription>::QinstancePtr();
template ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription *& BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription>::QinstancePtr();
template ActiveSetForMotionDrivenActorDescription *& BSTSingletonExplicit<ActiveSetForMotionDrivenActorDescription>::QinstancePtr();
template ActiveSetForMotionDrivenControlsActorDescription *& BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription>::QinstancePtr();
template ActiveSetForMotionDrivenControlsWithTweenerActorDescription *& BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription>::QinstancePtr();
template ActiveSetForMotionDrivenFlightActorDescription *& BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription>::QinstancePtr();
template ActiveSetForMotionDrivenFlightLowActorDescription *& BSTSingletonExplicit<ActiveSetForMotionDrivenFlightLowActorDescription>::QinstancePtr();
template ActiveSetForMotionDrivenLandLowActorDescription *& BSTSingletonExplicit<ActiveSetForMotionDrivenLandLowActorDescription>::QinstancePtr();
template ActiveSetForNodeFollowingActorDescription *& BSTSingletonExplicit<ActiveSetForNodeFollowingActorDescription>::QinstancePtr();
template ActiveSetForPlannerDirectControlActorDescription *& BSTSingletonExplicit<ActiveSetForPlannerDirectControlActorDescription>::QinstancePtr();
template ActiveSetForStaticPathDescription *& BSTSingletonExplicit<ActiveSetForStaticPathDescription>::QinstancePtr();
template LoadedSetForHighActorDescription *& BSTSingletonExplicit<LoadedSetForHighActorDescription>::QinstancePtr();
template LoadedSetForHighActorWithFlightDescription *& BSTSingletonExplicit<LoadedSetForHighActorWithFlightDescription>::QinstancePtr();
template LoadedSetForLowActorDescription *& BSTSingletonExplicit<LoadedSetForLowActorDescription>::QinstancePtr();
template LoadedSetForLowActorWithFlightDescription *& BSTSingletonExplicit<LoadedSetForLowActorWithFlightDescription>::QinstancePtr();
template void BSTEventSource<BGSFootstepEvent>::RegisterSink(BSTEventSink<BGSFootstepEvent> *);
template void BSTEventSource<MainStatus::StageEvent>::RegisterSink(BSTEventSink<MainStatus::StageEvent> *);
template void BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *);
template void BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTCommonMessageQueue<BSPackedTask>::TryLock() const;
template void BSTCommonMessageQueue<BSPackedTask>::Unlock() const;
template void BSTEventSource<BGSFootstepEvent>::UnregisterSink(BSTEventSink<BGSFootstepEvent> *);
template void BSTEventSource<MainStatus::StageEvent>::UnregisterSink(BSTEventSink<MainStatus::StageEvent> *);
template void BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *);
template BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *> BSTArray<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *> BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *> BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *> BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *> BSTArray<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *> BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *> BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *> BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::end();
