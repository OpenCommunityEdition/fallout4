// The inline functions and templates of headers that the original's compiler wrote out for Main.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSInventoryInterface;
struct __declspec(dllexport) BSAudioCallbacks;
struct __declspec(dllexport) BSAudioInit;
struct __declspec(dllexport) BSPackedTask;
class __declspec(dllexport) BSPackedTaskQueue;
namespace BSResource { namespace Archive2 { struct __declspec(dllexport) ClearRegistryEvent; } }
class __declspec(dllexport) ConsoleLog;
namespace Scaleform { namespace GFx { class __declspec(dllexport) Event; } }
class __declspec(dllexport) HUDSubtitleDisplayEvent;
class __declspec(dllexport) HelpMessageManager;
namespace Scaleform { class __declspec(dllexport) KeyModifiers; }
class __declspec(dllexport) Setting;
namespace MainStatus { struct __declspec(dllexport) StageEvent; }
class __declspec(dllexport) SubtitleManager;
class __declspec(dllexport) UISaveLoadManager;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) FileFinder;
class __declspec(dllexport) BSFlattenedBoneTree;
class __declspec(dllexport) BSSystemUtility;
class __declspec(dllexport) BSTimer;
class __declspec(dllexport) BSSceneGraph;
class __declspec(dllexport) BGSTerrainManager;
class __declspec(dllexport) BSAwardsSystemUtility;
class __declspec(dllexport) BSGameStreamUtility;
class __declspec(dllexport) CharacterCollisionHandler;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) Main;
class __declspec(dllexport) PipboyCompanionService;
class __declspec(dllexport) BSParticleSystemManager;
class __declspec(dllexport) ScreenSplatter;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) TESImageSpaceModifier;
class __declspec(dllexport) IAnimationGraphManagerHolder;
class __declspec(dllexport) IOManager;
class __declspec(dllexport) MenuCursor;
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) BSSearchPath;
class __declspec(dllexport) ImageSpaceEffectSunbeams;
class __declspec(dllexport) MainMenu;
class __declspec(dllexport) BSGameDataSystemUtility;
class __declspec(dllexport) NiColorA;
class __declspec(dllexport) UI;
class __declspec(dllexport) PathingRequestFlyHover;
class __declspec(dllexport) BSScaleformRenderer;
class __declspec(dllexport) BSThread;
struct __declspec(dllexport) PLAYER_TARGET_LOC;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) Precipitation;
class __declspec(dllexport) ImageSpaceModifierInstance;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) BSSoundHandle;
class __declspec(dllexport) BSAudioManager;
class __declspec(dllexport) BSFaceGenManager;
class __declspec(dllexport) BSDFCompositeShader;
class __declspec(dllexport) BSWaterShader;
class __declspec(dllexport) BSShaderAccumulator;
class __declspec(dllexport) ActorMediator;
class __declspec(dllexport) BSPathManager;
class __declspec(dllexport) BSMsgDialogSystemUtility;
class __declspec(dllexport) BGSDestructibleObjectForm;
class __declspec(dllexport) ImageSpaceManager;
class __declspec(dllexport) NiTransform;
class __declspec(dllexport) BSInputDeviceManager;
namespace BSGraphics { class __declspec(dllexport) RenderTargetManager; }
namespace BSGraphics { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) BSSaveDataSystemUtility;
class __declspec(dllexport) NiSearchPath;
class __declspec(dllexport) LoadingMenu;
class __declspec(dllexport) BSPerformanceTimerManager;
class __declspec(dllexport) AITimer;
#ifdef BETAVERSION
class __declspec(dllexport) BSPerformanceTimer;
class __declspec(dllexport) BSResourceStreamParser;
namespace StackTrace { class __declspec(dllexport) StackFrameDatum; }
class __declspec(dllexport) BSExceptionHandler;
namespace StackTrace { class __declspec(dllexport) PCPolicy; }
class __declspec(dllexport) TES;
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) NiTreeCtrl;
class __declspec(dllexport) DebugTextManager;
#endif

#include <new>
#include <windows.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bsaudiodefines.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscompanion/bscompanionautodiscover.h"
#include "bscore/bscoremath.h"
#include "bscore/bsperformancetimer.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthread.h"
#include "bscore/bstimer.h"
#include "bscore/bstlist.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstoptional.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/bstvalueevent.h"
#include "bscore/scrapheap.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/controlmap.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsparticlesystemmanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsscenegraph.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/iomanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmain/xregsetting.h"
#include "bsmenu/bsgfxeventbuffer.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/bsscaleformrenderer.h"
#include "bsmenu/menucursor.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bspathfinding/bsdynamicnavmesh.h"
#include "bspathfinding/bspatheventmanager.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathmanager.h"
#include "bspathfinding/movementavoidboxmanager.h"
#include "bspathfinding/movementcontrollerdescription.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementnavmeshboundsmanager.h"
#include "bsresource/bsresourcearchive2.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsfogproperty.h"
#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsresourcereloadmanager.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/imagespaceeffectsunbeams.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/shaders/bsdfcompositeshader.h"
#include "bsshader/shaders/bswatershader.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bspackedtaskqueue.h"
#include "bssystem/bssearchpath.h"
#include "bssystem/bsthreadstages.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystem/filefinder.h"
#include "bssystemutilities/bsawardssystemutility.h"
#include "bssystemutilities/bsgamedatasystemutility.h"
#include "bssystemutilities/bsgamestreamutility.h"
#include "bssystemutilities/bsmsgdialogsystemutility.h"
#include "bssystemutilities/bssavedatasystemutility.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/actormediator.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/ai/animation/animationobjects.h"
#include "game/ai/attractionobjectlos.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/bgsfootstepmanager.h"
#include "game/ai/camera/dialoguecamerastate.h"
#include "game/ai/combat/combatmanager.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/vats.h"
#include "game/ai/movement/charactercollisionhandler.h"
#include "game/ai/movement/movementavoidancemanager.h"
#include "game/ai/movement/movementcontrollernpcsetdescriptions.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/movement/staticavoidnodemanager.h"
#include "game/ai/playercharacter.h"
#include "game/ai/playerregionstate.h"
#include "game/ai/processlists.h"
#include "game/dialogue/menutopic.h"
#include "game/interface/backgroundscreenmodel.h"
#include "game/interface/bsidleinputwatcher.h"
#include "game/interface/companionapp/pipboycompanionservice.h"
#include "game/interface/flatscreenmodel.h"
#include "game/interface/helpmessagemanager.h"
#include "game/interface/hud/huddatamodel.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hudscreenmodel.h"
#include "game/interface/menucontrols.h"
#include "game/interface/menus/consolelog.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/holotapemenu.h"
#include "game/interface/menus/loadingmenu.h"
#include "game/interface/menus/looksmenu.h"
#include "game/interface/menus/mainmenu.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/menus/multiactivatemenu.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/subtitlemanager.h"
#include "game/interface/ui3dscenemanager.h"
#include "game/interface/uiblurmanager.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/magic/nonactormagiccaster.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "game/misc/bgsimpactmanager.h"
#include "game/misc/calendar.h"
#include "game/misc/chargenutils.h"
#include "game/misc/main.h"
#include "game/misc/main.local.h"
#include "game/misc/mainstatus.h"
#include "game/misc/scenegraph.h"
#include "game/misc/threadstagedefs.h"
#include "game/script/bgsgamevm.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/niparticle/niparticle.h"
#include "gamebryo/corelibs/nisystem/nisearchpath.h"
#include "scaleform/gfx/gfx_event.h"
#include "scaleform/kernel/sf_keycodes.h"
#include "scaleform/src/kernel/sf_keycodes.h"
#include "shared/ai/bgsaiopsmeter.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurerange.h"
#include "shared/ai/bgsscenefiller.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/facegen/bsfacegendb.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/havok/focollisionlistener.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bgsgrassmanager.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/screensplatter.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"
#include "shared/pathfinding/pathing/pathfind.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"
#include "shared/radiant_story/bgsstorymanager.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/sky/precipitation.h"
#include "shared/sky/sky.h"
#include "shared/sky/sun.h"
#include "shared/speedtree/bstreemanager.h"
#include "shared/tempeffects/bsdismember.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#ifdef BETAVERSION
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bsresourcestreamparser.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bspathfinding/bsnavmeshrender.h"
#include "bspathfinding/bspathingdebugmanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsstreamparser.h"
#include "game/debug/debugtextmanager.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::Add<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>);
template unsigned int BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Add<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>);
template unsigned int AddUnique<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>(BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator> &, BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template unsigned int ArrayPartitionRecursive<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, TupleUtils::FirstObjectSortingFunctor<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, TupleUtils::FirstObjectSortingFunctor<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BGSFootstepEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BGSFootstepEvent> *const &);
template void BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<MainStatus::StageEvent> *const &>(unsigned int, unsigned int, BSTEventSink<MainStatus::StageEvent> *const &);
template void BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::ConstructItems<BSTPoint2<int, BSTPointDefaultOps<int>> const &>(unsigned int, unsigned int, BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template void BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::ConstructItems<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(unsigned int, unsigned int, float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>);
template PlayerRegionState * BSTSingletonSDMOpStaticBuffer<PlayerRegionState>::Create<NiPointer<PlayerCharacter>>(NiPointer<PlayerCharacter>);
template BSThreadStagesManager * BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>::Create<THREAD_STAGE_INDEX>(THREAD_STAGE_INDEX);
template BSInputEnableManager * BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>::Create<bool>(bool);
template unsigned int Find<BSTEventSink<BGSFootstepEvent> *, ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *, BSTEventSink<BGSFootstepEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSFootstepEvent> *>(BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSFootstepEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *, BSTEventSink<BGSFootstepEvent> *> const &);
template unsigned int Find<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSFootstepEvent> *>(BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSFootstepEvent> *const &);
template unsigned int Find<BSTEventSink<MainStatus::StageEvent> *, ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *, BSTEventSink<MainStatus::StageEvent> *>, BSTArrayHeapAllocator, BSTEventSink<MainStatus::StageEvent> *>(BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MainStatus::StageEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *, BSTEventSink<MainStatus::StageEvent> *> const &);
template unsigned int Find<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator, BSTEventSink<MainStatus::StageEvent> *>(BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MainStatus::StageEvent> *const &);
template unsigned int Find<BSTPoint2<int, BSTPointDefaultOps<int>>, ArrayEqualFunctor<BSTPoint2<int, BSTPointDefaultOps<int>>, BSTPoint2<int, BSTPointDefaultOps<int>>>, BSScrapArrayAllocator, BSTPoint2<int, BSTPointDefaultOps<int>>>(BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator> const &, BSTPoint2<int, BSTPointDefaultOps<int>> const &, unsigned int, ArrayEqualFunctor<BSTPoint2<int, BSTPointDefaultOps<int>>, BSTPoint2<int, BSTPointDefaultOps<int>>> const &);
template unsigned int Find<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator, BSTPoint2<int, BSTPointDefaultOps<int>>>(BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator> const &, BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template void ProcessLists::ForHighProcessArray<PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor>(PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor &) const;
template void BSTSingletonSDM<PlayerRegionState, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<NiPointer<PlayerCharacter>>(NiPointer<PlayerCharacter>);
template void BSTSingletonSDMBase<BSTSDMTraits<PlayerRegionState, BSTSingletonSDMOpStaticBuffer<PlayerRegionState>>>::InitSDM<NiPointer<PlayerCharacter>>(NiPointer<PlayerCharacter>);
template void BSTSingletonSDM<BSThreadStagesManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<THREAD_STAGE_INDEX>(THREAD_STAGE_INDEX);
template void BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>::InitSDM<THREAD_STAGE_INDEX>(THREAD_STAGE_INDEX);
template void BSTSingletonSDM<BSInputEnableManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<bool>(bool);
template void BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>>>::InitSDM<bool>(bool);
template bool IsInArray<BSTEventSink<BGSFootstepEvent> *, ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *, BSTEventSink<BGSFootstepEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSFootstepEvent> *>(BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSFootstepEvent> *const &, ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *, BSTEventSink<BGSFootstepEvent> *> const &);
template bool IsInArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSFootstepEvent> *>(BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSFootstepEvent> *const &);
template bool IsInArray<BSTEventSink<MainStatus::StageEvent> *, ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *, BSTEventSink<MainStatus::StageEvent> *>, BSTArrayHeapAllocator, BSTEventSink<MainStatus::StageEvent> *>(BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MainStatus::StageEvent> *const &, ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *, BSTEventSink<MainStatus::StageEvent> *> const &);
template bool IsInArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator, BSTEventSink<MainStatus::StageEvent> *>(BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MainStatus::StageEvent> *const &);
template bool IsInArray<BSTPoint2<int, BSTPointDefaultOps<int>>, ArrayEqualFunctor<BSTPoint2<int, BSTPointDefaultOps<int>>, BSTPoint2<int, BSTPointDefaultOps<int>>>, BSScrapArrayAllocator, BSTPoint2<int, BSTPointDefaultOps<int>>>(BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator> const &, BSTPoint2<int, BSTPointDefaultOps<int>> const &, ArrayEqualFunctor<BSTPoint2<int, BSTPointDefaultOps<int>>, BSTPoint2<int, BSTPointDefaultOps<int>>> const &);
template bool IsInArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator, BSTPoint2<int, BSTPointDefaultOps<int>>>(BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator> const &, BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *const &)>(void (&)(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeLeaderInfo *const &)>(void (&)(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeLeaderInfo *const &), bool);
template void BSTGlobalEvent::Notify<DoBeforeNewOrLoadCompletedEvent>(DoBeforeNewOrLoadCompletedEvent const &);
template void BSTGlobalEvent::Notify<PlayerUpdateEvent>(PlayerUpdateEvent const &);
template void BSTGlobalEvent::Notify<HUDSubtitleDisplayEvent>(HUDSubtitleDisplayEvent const &);
template void QuickSort<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, TupleUtils::FirstObjectSortingFunctor<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *);
template BSScrapArray<BSTPoint2<int, BSTPointDefaultOps<int>>>::BSScrapArray();
template BSScrapHeapQueueElem<BSPackedTask>::BSScrapHeapQueueElem();
template BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::BSTArrayConstIterator(BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<PlayerUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<PlayerUpdateEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<MainStatus::StageEvent> *>::BSTArrayConstIterator(BSTEventSink<MainStatus::StageEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::BSTArrayConstIterator(BSTEventSink<HUDSubtitleDisplayEvent> *const *);
template BSTArrayConstIterator<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::BSTArrayConstIterator(BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const *);
template BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::BSTArrayIterator(BSTEventSink<DoBeforeNewOrLoadCompletedEvent> **);
template BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *>::BSTArrayIterator(BSTEventSink<PlayerUpdateEvent> **);
template BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *>::BSTArrayIterator(BSTEventSink<MainStatus::StageEvent> **);
template BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::BSTArrayIterator(BSTEventSink<HUDSubtitleDisplayEvent> **);
template BSTArrayIterator<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::BSTArrayIterator(BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> *);
template BSTCommonMessageQueue<BSPackedTask>::BSTCommonMessageQueue();
template BSTCommonScrapHeapMessageQueue<BSPackedTask>::BSTCommonScrapHeapMessageQueue(ScrapHeap *);
template BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>::BSTDefaultScatterTable();
template BSTEventSink<BGSCollisionSoundEvent>::BSTEventSink();
template BSTEventSink<BGSCombatImpactEvent>::BSTEventSink();
template BSTEventSink<BGSFootstepEvent>::BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::BSTEventSink();
template BSTEventSource<InventoryInterface::CountChangedEvent>::BSTEventSource();
template BSTEventSource<ActorEquipManagerEvent::Event>::BSTEventSource();
template BSTEventSource<InventoryInterface::FavoriteChangedEvent>::BSTEventSource();
template BSTEventSource<MainStatus::StageEvent>::BSTEventSource();
template BSTEventSource<TESDataHandlerPostBuildFileListEvent>::BSTEventSource();
template BSTEventSource<LooksMenuEvent>::BSTEventSource();
template BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>::BSTHashMapBase();
template BSTList<BGSImpactManager::CollisionSoundHistoryItem, ::BSTListHeapAllocator>::BSTList();
template BSTListHeapAllocator<BGSImpactManager::CollisionSoundHistoryItem>::BSTListHeapAllocator();
template BSTMessageQueue<BSPackedTask>::BSTMessageQueue();
template BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTOptional<HUDSubtitleDisplayData>::BSTOptional(HUDSubtitleDisplayData const &);
template BSTPoint2<int, BSTPointDefaultOps<int>>::BSTPoint2(BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template BSTPoint2<int, BSTPointDefaultOps<int>>::BSTPoint2(int, int);
template BSTPoint2Base<int>::BSTPoint2Base(BSTPoint2Base<int> const &);
template BSTPoint2Base<int>::BSTPoint2Base(int, int);
template BSTScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonExplicit<TESDataHandlerPostBuildFileListSource>::BSTSingletonExplicit();
template BSTSingletonImplicit<StageEventSource>::BSTSingletonImplicit();
template BSTSingletonSDM<MovementControllerSetDescriptions, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<ActorEquipManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BGSImpactManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BGSInventoryInterface, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BGSRangeFormationsSingleton, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BGSSceneFillerSingleton, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSGFxEventBuffer, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<ConsoleLog, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<HelpMessageManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<LooksMenuEventHelper, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<MainCullingCamera, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<Explosion::Manager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<Hazard::Manager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<SubtitleManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<UISaveLoadManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager, BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<MainCullingCamera, BSTSingletonSDMOpStaticBuffer<MainCullingCamera>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<Explosion::Manager, BSTSingletonSDMOpStaticBuffer<Explosion::Manager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager, BSTSingletonSDMOpStaticBuffer<Hazard::Manager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager, BSTSingletonSDMOpStaticBuffer<SubtitleManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<ActorEquipManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BGSImpactManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<ConsoleLog>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<HelpMessageManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<MainCullingCamera>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<Explosion::Manager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<Hazard::Manager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<SubtitleManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>::BSTSingletonSDMOpStaticBuffer();
template BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSTTuple(float const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template BSTValueEvent<HUDSubtitleDisplayData>::BSTValueEvent(HUDSubtitleDisplayData const &);
template BSTValueEvent<HUDSubtitleDisplayData>::BSTValueEvent();
template BSTValueEventSource<HUDSubtitleDisplayEvent>::BSTValueEventSource();
template TupleUtils::FirstObjectSortingFunctor<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::FirstObjectSortingFunctor();
template NiPointer<BSFogProperty>::NiPointer(BSFogProperty *);
template NiPointer<PlayerCharacter>::NiPointer();
template NiPointer<SceneGraph>::NiPointer(SceneGraph *);
template SettingT<INISettingCollection>::SettingT(char const *, unsigned char);
template SettingT<RegSettingCollection>::SettingT(char const *, char const *);
template BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> *, BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> *, BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSScrapHeapQueueElem<BSPackedTask>::~BSScrapHeapQueueElem();
template BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<LooksMenuEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>::~BSTArray();
template BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>::~BSTArray();
template BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::~BSTArray();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::~BSTArray();
template BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<PlayerUpdateEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<MainStatus::StageEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::~BSTArrayIterator();
template BSTCommonMessageQueue<BSPackedTask>::~BSTCommonMessageQueue();
template BSTCommonScrapHeapMessageQueue<BSPackedTask>::~BSTCommonScrapHeapMessageQueue();
template BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>::~BSTDefaultScatterTable();
template BSTEventSink<BGSCollisionSoundEvent>::~BSTEventSink();
template BSTEventSink<BGSCombatImpactEvent>::~BSTEventSink();
template BSTEventSink<BGSFootstepEvent>::~BSTEventSink();
template BSTEventSink<TESSleepStartEvent>::~BSTEventSink();
template BSTEventSink<TESSleepStopEvent>::~BSTEventSink();
template BSTEventSink<TESWaitStartEvent>::~BSTEventSink();
template BSTEventSink<TESWaitStopEvent>::~BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::~BSTEventSink();
template BSTEventSource<InventoryInterface::CountChangedEvent>::~BSTEventSource();
template BSTEventSource<ActorEquipManagerEvent::Event>::~BSTEventSource();
template BSTEventSource<InventoryInterface::FavoriteChangedEvent>::~BSTEventSource();
template BSTEventSource<MainStatus::StageEvent>::~BSTEventSource();
template BSTEventSource<InputEnableLayerDestroyedEvent>::~BSTEventSource();
template BSTEventSource<LooksMenuEvent>::~BSTEventSource();
template BSTEventSource<OtherEventEnabledEvent>::~BSTEventSource();
template BSTEventSource<UserEventEnabledEvent>::~BSTEventSource();
template BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *>>>::~BSTHashMapBase();
template BSTList<BGSImpactManager::CollisionSoundHistoryItem, ::BSTListHeapAllocator>::~BSTList();
template BSTMessageQueue<BSPackedTask>::~BSTMessageQueue();
template BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForDirectControlActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForMotionDrivenActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForMotionDrivenFlightLowActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForMotionDrivenLandLowActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForNodeFollowingActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForPlannerDirectControlActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForStaticPathDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<LoadedSetForHighActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<LoadedSetForHighActorWithFlightDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<LoadedSetForLowActorDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<LoadedSetForLowActorWithFlightDescription>::~BSTSingletonExplicit();
template BSTSingletonExplicit<TESDataHandlerPostBuildFileListSource>::~BSTSingletonExplicit();
template BSTSingletonImplicit<StageEventSource>::~BSTSingletonImplicit();
template BSTSingletonSDM<MovementControllerSetDescriptions, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<ActorEquipManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BGSImpactManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BGSInventoryInterface, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BGSRangeFormationsSingleton, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BGSSceneFillerSingleton, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSGFxEventBuffer, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSInputEnableManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<ConsoleLog, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<HelpMessageManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<LooksMenuEventHelper, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<MainCullingCamera, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<Explosion::Manager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<Hazard::Manager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<SubtitleManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<UISaveLoadManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager, BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<MainCullingCamera, BSTSingletonSDMOpStaticBuffer<MainCullingCamera>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<Explosion::Manager, BSTSingletonSDMOpStaticBuffer<Explosion::Manager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager, BSTSingletonSDMOpStaticBuffer<Hazard::Manager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager, BSTSingletonSDMOpStaticBuffer<SubtitleManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<ActorEquipManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BGSImpactManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<ConsoleLog>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<HelpMessageManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<MainCullingCamera>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<Explosion::Manager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<Hazard::Manager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<SubtitleManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<MovementControllerActiveSetDescription::Description, 8>::~BSTSmallArray();
template BSTSmallArray<MovementControllerActiveSetDescription::Description, 32>::~BSTSmallArray();
template BSTSmallArray<BSFixedString, 8>::~BSTSmallArray();
template BSTSmallArray<BSFixedString, 32>::~BSTSmallArray();
template BSTValueEvent<HUDSubtitleDisplayData>::~BSTValueEvent();
template BSTValueEventSource<HUDSubtitleDisplayEvent>::~BSTValueEventSource();
template NiPointer<SceneGraph>::~NiPointer();
template SettingT<RegSettingCollection>::~SettingT();
template NiPointer<BSParticleSystemManager> & NiPointer<BSParticleSystemManager>::operator=(BSParticleSystemManager *);
template NiPointer<SceneGraph> & NiPointer<SceneGraph>::operator=(SceneGraph *);
template bool BSTPoint2<int, BSTPointDefaultOps<int>>::operator==(BSTPoint2<int, BSTPointDefaultOps<int>> const &) const;
template bool BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PlayerUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PlayerUpdateEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<MainStatus::StageEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<MainStatus::StageEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HUDSubtitleDisplayEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::operator!=(BSTArrayConstIterator<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>> const &) const;
template bool NiPointer<BSGeometry>::operator!=(BSGeometry *) const;
template bool BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTEventSink<BGSFootstepEvent> *const & BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<MainStatus::StageEvent> *const & BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> & BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTPoint2<int, BSTPointDefaultOps<int>> & BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTPoint2<int, BSTPointDefaultOps<int>> const & BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSParticleSystemManager * NiPointer<BSParticleSystemManager>::operator->() const;
template SceneGraph * NiPointer<SceneGraph>::operator->() const;
template BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *& BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::operator*() const;
template BSTEventSink<PlayerUpdateEvent> *& BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *>::operator*() const;
template BSTEventSink<MainStatus::StageEvent> *& BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *>::operator*() const;
template BSTEventSink<HUDSubtitleDisplayEvent> *& BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::operator*() const;
template BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> & BSTArrayIterator<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::operator*() const;
template BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> & BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> & BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *> & BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *> & BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *> & BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *> & BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *>::operator++();
template BSTArrayIterator<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>> & BSTArrayIterator<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::operator++();
template BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *, BSTEventSink<BGSFootstepEvent> *>::operator()(BSTEventSink<BGSFootstepEvent> *const &, BSTEventSink<BGSFootstepEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *, BSTEventSink<MainStatus::StageEvent> *>::operator()(BSTEventSink<MainStatus::StageEvent> *const &, BSTEventSink<MainStatus::StageEvent> *const &) const;
template bool ArrayEqualFunctor<BSTPoint2<int, BSTPointDefaultOps<int>>, BSTPoint2<int, BSTPointDefaultOps<int>>>::operator()(BSTPoint2<int, BSTPointDefaultOps<int>> const &, BSTPoint2<int, BSTPointDefaultOps<int>> const &) const;
template int TupleUtils::FirstObjectSortingFunctor<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::operator()(BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &, BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &) const;
template BSParticleSystemManager * NiPointer<BSParticleSystemManager>::Acquire(BSParticleSystemManager *);
template SceneGraph * NiPointer<SceneGraph>::Acquire(SceneGraph *);
template unsigned int BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSFootstepEvent> *const &);
template unsigned int BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<MainStatus::StageEvent> *const &);
template unsigned int BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::Add(BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template unsigned int BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Add(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &&);
template unsigned int BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Add(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::AddUninitialized();
template struct Emit<int (*)(const char *, const char *, int), &BSCopyFile>;
template struct Emit<HWND__ * (*)(const char *, const char *), &BSFindWindow>;
template struct Emit<unsigned int (*)(const char *), &BSGetDriveType>;
template struct Emit<unsigned long (*)(unsigned long, char *), &BSGetLogicalDriveStrings>;
template struct Emit<bool (*)(), &BSIsDebuggerPresent>;
template struct Emit<long (*)(HWND__ *, int, void *, unsigned long, char *), &BSSHGetFolderPath>;
template BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent();
template void BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>::Clear(bool);
template void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>::Clear(bool);
template void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::Clear(bool);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::Clear(bool);
template void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, Setting *, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>>>::Clear(bool);
template void BSTList<BGSImpactManager::CollisionSoundHistoryItem, ::BSTListHeapAllocator>::Clear();
template void BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void SettingCollectionMap<Setting>::Clear();
template void BSTValueEventSource<HUDSubtitleDisplayEvent>::ClearValue();
template MovementControllerSetDescriptions * BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>::Create();
template ActorEquipManager * BSTSingletonSDMOpStaticBuffer<ActorEquipManager>::Create();
template ActorMediator * BSTSingletonSDMOpStaticBuffer<ActorMediator>::Create();
template AnimationObjects * BSTSingletonSDMOpStaticBuffer<AnimationObjects>::Create();
template AttractionObjectLOSManager * BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager>::Create();
template BGSAIOperationsMeter * BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>::Create();
template BGSCreatedObjectManager * BSTSingletonSDMOpStaticBuffer<BGSCreatedObjectManager>::Create();
template BGSDecalManager * BSTSingletonSDMOpStaticBuffer<BGSDecalManager>::Create();
template BGSDismembermentManager * BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>::Create();
template BGSFootstepManager * BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>::Create();
template BGSGrassManager * BSTSingletonSDMOpStaticBuffer<BGSGrassManager>::Create();
template BGSImpactManager * BSTSingletonSDMOpStaticBuffer<BGSImpactManager>::Create();
template BGSInventoryInterface * BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>::Create();
template BGSRangeFormationsSingleton * BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create();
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
template FavoritesManager * BSTSingletonSDMOpStaticBuffer<FavoritesManager>::Create();
template FlatScreenModel * BSTSingletonSDMOpStaticBuffer<FlatScreenModel>::Create();
template GameUIModel * BSTSingletonSDMOpStaticBuffer<GameUIModel>::Create();
template GameVM * BSTSingletonSDMOpStaticBuffer<GameVM>::Create();
template HUDScreenModel * BSTSingletonSDMOpStaticBuffer<HUDScreenModel>::Create();
template HelpMessageManager * BSTSingletonSDMOpStaticBuffer<HelpMessageManager>::Create();
template HolotapeDataManager * BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>::Create();
template LooksMenuEventHelper * BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>::Create();
template Explosion::Manager * BSTSingletonSDMOpStaticBuffer<Explosion::Manager>::Create();
template Hazard::Manager * BSTSingletonSDMOpStaticBuffer<Hazard::Manager>::Create();
template NonActorMagicCaster::Manager * BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>::Create();
template Projectile::Manager * BSTSingletonSDMOpStaticBuffer<Projectile::Manager>::Create();
template MenuControls * BSTSingletonSDMOpStaticBuffer<MenuControls>::Create();
template MenuCursor * BSTSingletonSDMOpStaticBuffer<MenuCursor>::Create();
template MenuTopicManager * BSTSingletonSDMOpStaticBuffer<MenuTopicManager>::Create();
template MessageMenuManager * BSTSingletonSDMOpStaticBuffer<MessageMenuManager>::Create();
template MovementAvoidBoxManager * BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>::Create();
template MovementAvoidanceManager * BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>::Create();
template MovementNavmeshBoundsManager * BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager>::Create();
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
template VATS * BSTSingletonSDMOpStaticBuffer<VATS>::Create();
template struct Emit<void (Sky::*)(), &Sky::DeleteInstance>;
template void BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>::Destroy(MovementControllerSetDescriptions *);
template void BSTSingletonSDMOpStaticBuffer<ActorEquipManager>::Destroy(ActorEquipManager *);
template void BSTSingletonSDMOpStaticBuffer<ActorMediator>::Destroy(ActorMediator *);
template void BSTSingletonSDMOpStaticBuffer<AnimationObjects>::Destroy(AnimationObjects *);
template void BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager>::Destroy(AttractionObjectLOSManager *);
template void BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>::Destroy(BGSAIOperationsMeter *);
template void BSTSingletonSDMOpStaticBuffer<BGSDecalManager>::Destroy(BGSDecalManager *);
template void BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>::Destroy(BGSDismembermentManager *);
template void BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>::Destroy(BGSFootstepManager *);
template void BSTSingletonSDMOpStaticBuffer<BGSGrassManager>::Destroy(BGSGrassManager *);
template void BSTSingletonSDMOpStaticBuffer<BGSImpactManager>::Destroy(BGSImpactManager *);
template void BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>::Destroy(BGSInventoryInterface *);
template void BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Destroy(BGSRangeFormationsSingleton *);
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
template void BSTSingletonSDMOpStaticBuffer<FavoritesManager>::Destroy(FavoritesManager *);
template void BSTSingletonSDMOpStaticBuffer<FlatScreenModel>::Destroy(FlatScreenModel *);
template void BSTSingletonSDMOpStaticBuffer<GameUIModel>::Destroy(GameUIModel *);
template void BSTSingletonSDMOpStaticBuffer<GameVM>::Destroy(GameVM *);
template void BSTSingletonSDMOpStaticBuffer<HUDScreenModel>::Destroy(HUDScreenModel *);
template void BSTSingletonSDMOpStaticBuffer<HelpMessageManager>::Destroy(HelpMessageManager *);
template void BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>::Destroy(HolotapeDataManager *);
template void BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>::Destroy(LooksMenuEventHelper *);
template void BSTSingletonSDMOpStaticBuffer<MainCullingCamera>::Destroy(MainCullingCamera *);
template void BSTSingletonSDMOpStaticBuffer<Explosion::Manager>::Destroy(Explosion::Manager *);
template void BSTSingletonSDMOpStaticBuffer<Hazard::Manager>::Destroy(Hazard::Manager *);
template void BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>::Destroy(NonActorMagicCaster::Manager *);
template void BSTSingletonSDMOpStaticBuffer<Projectile::Manager>::Destroy(Projectile::Manager *);
template void BSTSingletonSDMOpStaticBuffer<MenuControls>::Destroy(MenuControls *);
template void BSTSingletonSDMOpStaticBuffer<MenuCursor>::Destroy(MenuCursor *);
template void BSTSingletonSDMOpStaticBuffer<MenuTopicManager>::Destroy(MenuTopicManager *);
template void BSTSingletonSDMOpStaticBuffer<MessageMenuManager>::Destroy(MessageMenuManager *);
template void BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>::Destroy(MovementAvoidBoxManager *);
template void BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>::Destroy(MovementAvoidanceManager *);
template void BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager>::Destroy(MovementNavmeshBoundsManager *);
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
template void BSTSingletonSDMOpStaticBuffer<VATS>::Destroy(VATS *);
template void BSTList<BGSImpactManager::CollisionSoundHistoryItem, ::BSTListHeapAllocator>::DestroyList();
template void BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTPoint2<int, BSTPointDefaultOps<int>>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTCommonMessageQueue<BSPackedTask>::DoTryPop(BSPackedTask &);
template bool BSTCommonScrapHeapMessageQueue<BSPackedTask>::DoTryPop(BSPackedTask &);
template bool BSTCommonMessageQueue<BSPackedTask>::DoTryPush(BSPackedTask const &);
template bool BSTCommonScrapHeapMessageQueue<BSPackedTask>::DoTryPush(BSPackedTask const &);
template BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::End() const;
template struct Emit<const NiPointer<NiDirectionalLight> & (Sun::*)() const, &Sun::GetCloudSunLight>;
template struct Emit<const NiPointer<BSTriShape> & (Sun::*)() const, &Sun::GetSunQueryGeo>;
template void SettingT<RegSettingCollection>::InitCollection();
template void BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::InitSDM();
template void BSTSingletonSDM<MovementControllerSetDescriptions, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<ActorEquipManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<ActorMediator, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<AnimationObjects, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<AttractionObjectLOSManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSAIOperationsMeter, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSCreatedObjectManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSDecalManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSDismembermentManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSFootstepManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSGrassManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSImpactManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSInventoryInterface, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSRangeFormationsSingleton, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSSceneFillerSingleton, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSStoryManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSStoryTeller, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSFaceGenManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSGFxEventBuffer, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSIdleInputWatcher, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSInputDeviceManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSPathEventManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSResourceReloadManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSScaleformManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSTreeManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BackgroundScreenModel, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<CharacterCollisionHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<CombatManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<ConsoleLog, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<ControlMap, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<DynamicNavmesh, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<FOCollisionListener, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<FavoritesManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<FlatScreenModel, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<GameUIModel, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<GameVM, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<HUDScreenModel, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<HelpMessageManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<HolotapeDataManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<LooksMenuEventHelper, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<Explosion::Manager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<Hazard::Manager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<NonActorMagicCaster::Manager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<Projectile::Manager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MenuControls, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MenuCursor, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MenuTopicManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MessageMenuManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MovementAvoidBoxManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MovementAvoidanceManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MovementNavmeshBoundsManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<MultiActivateManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<NavMeshObstacleManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<Pathing, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<PipboyDataManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<PipboyManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<PlayerControls, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<ProcessLists, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<StaticAvoidNodeManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<SubtitleManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<UI3DSceneManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<UIBlurManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<UISaveLoadManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<VATS, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationObjects, BSTSingletonSDMOpStaticBuffer<AnimationObjects>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AttractionObjectLOSManager, BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer<BGSCreatedObjectManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager, BSTSingletonSDMOpStaticBuffer<BGSDecalManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager, BSTSingletonSDMOpStaticBuffer<BGSGrassManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager, BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>>>::InitSDM();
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
template void BSTSingletonSDMBase<BSTSDMTraits<FavoritesManager, BSTSingletonSDMOpStaticBuffer<FavoritesManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel, BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameUIModel, BSTSingletonSDMOpStaticBuffer<GameUIModel>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameVM, BSTSingletonSDMOpStaticBuffer<GameVM>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel, BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<Explosion::Manager, BSTSingletonSDMOpStaticBuffer<Explosion::Manager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager, BSTSingletonSDMOpStaticBuffer<Hazard::Manager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<NonActorMagicCaster::Manager, BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<Projectile::Manager, BSTSingletonSDMOpStaticBuffer<Projectile::Manager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MenuControls, BSTSingletonSDMOpStaticBuffer<MenuControls>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementNavmeshBoundsManager, BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager>>>::InitSDM();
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
template void BSTSingletonSDMBase<BSTSDMTraits<VATS, BSTSingletonSDMOpStaticBuffer<VATS>>>::InitSDM();
template void BSTSingletonSDM<MovementControllerSetDescriptions, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<ActorEquipManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<ActorMediator, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<AnimationObjects, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<AttractionObjectLOSManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSAIOperationsMeter, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSDecalManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSDismembermentManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSFootstepManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSGrassManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSImpactManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSInventoryInterface, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSRangeFormationsSingleton, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSSceneFillerSingleton, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSStoryManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSStoryTeller, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSFaceGenManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSGFxEventBuffer, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSIdleInputWatcher, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSInputDeviceManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSInputEnableManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSMaterialManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSPathEventManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSResourceReloadManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSScaleformManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSThreadStagesManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTreeManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BackgroundScreenModel, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<Calendar, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<CharacterCollisionHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<CombatManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<ConsoleLog, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<ControlMap, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<DynamicNavmesh, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<FOCollisionListener, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<FavoritesManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<FlatScreenModel, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameUIModel, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameVM, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<HUDScreenModel, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<HelpMessageManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<HolotapeDataManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<LooksMenuEventHelper, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MainCullingCamera, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<Explosion::Manager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<Hazard::Manager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<NonActorMagicCaster::Manager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<Projectile::Manager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MenuControls, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MenuCursor, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MenuTopicManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MessageMenuManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MovementAvoidBoxManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MovementAvoidanceManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MovementNavmeshBoundsManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<MultiActivateManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<NavMeshObstacleManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<Pathing, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<PipboyDataManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<PipboyManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<PlayerControls, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<ProcessLists, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<StaticAvoidNodeManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<SubtitleManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<UI3DSceneManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<UI, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<UIBlurManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<UIMessageQueue, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<UISaveLoadManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<VATS, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, BSTSingletonSDMOpStaticBuffer<ActorEquipManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationObjects, BSTSingletonSDMOpStaticBuffer<AnimationObjects>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AttractionObjectLOSManager, BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager, BSTSingletonSDMOpStaticBuffer<BGSDecalManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager, BSTSingletonSDMOpStaticBuffer<BGSGrassManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager, BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>>>::KillSDM();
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
template void BSTSingletonSDMBase<BSTSDMTraits<FavoritesManager, BSTSingletonSDMOpStaticBuffer<FavoritesManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel, BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameUIModel, BSTSingletonSDMOpStaticBuffer<GameUIModel>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameVM, BSTSingletonSDMOpStaticBuffer<GameVM>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel, BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MainCullingCamera, BSTSingletonSDMOpStaticBuffer<MainCullingCamera>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<Explosion::Manager, BSTSingletonSDMOpStaticBuffer<Explosion::Manager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager, BSTSingletonSDMOpStaticBuffer<Hazard::Manager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<NonActorMagicCaster::Manager, BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<Projectile::Manager, BSTSingletonSDMOpStaticBuffer<Projectile::Manager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MenuControls, BSTSingletonSDMOpStaticBuffer<MenuControls>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager, BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<MovementNavmeshBoundsManager, BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager>>>::KillSDM();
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
template void BSTSingletonSDMBase<BSTSDMTraits<VATS, BSTSingletonSDMOpStaticBuffer<VATS>>>::KillSDM();
template void BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::MakeLower();
template void BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeFollowerInfo *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, RangeLeaderInfo *const &);
template void BSTEventSource<DoBeforeNewOrLoadCompletedEvent>::Notify(DoBeforeNewOrLoadCompletedEvent const &);
template void BSTEventSource<PlayerUpdateEvent>::Notify(PlayerUpdateEvent const &);
template void BSTEventSource<MainStatus::StageEvent>::Notify(MainStatus::StageEvent const &);
template void BSTEventSource<HUDSubtitleDisplayEvent>::Notify(HUDSubtitleDisplayEvent const &);
template char const * BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const * BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const * BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTCommonMessageQueue<BSPackedTask>::Pop(BSPackedTask &);
template BSEventNotifyControl BSTValueEventSource<HUDSubtitleDisplayEvent>::ProcessEvent(BSTValueRequestEvent<HUDSubtitleDisplayEvent> const &, BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *);
template bool BSTCommonMessageQueue<BSPackedTask>::Push(BSPackedTask const &);
template void * BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<ActorEquipManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<ActorMediator>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<AnimationObjects>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSCreatedObjectManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSDecalManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSGrassManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSImpactManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::QBuffer();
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
template void * BSTSingletonSDMOpStaticBuffer<FavoritesManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<FlatScreenModel>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameUIModel>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameVM>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<HUDScreenModel>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<HelpMessageManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MainCullingCamera>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<Explosion::Manager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<Hazard::Manager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<Projectile::Manager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MenuControls>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MenuCursor>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MenuTopicManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MessageMenuManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager>::QBuffer();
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
template void * BSTSingletonSDMOpStaticBuffer<VATS>::QBuffer();
template RegSettingCollection & SettingT<RegSettingCollection>::QCollection();
template bool BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover, BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<Calendar, BSTSingletonSDMOpStaticBuffer<Calendar>>>::QInitialized();
template StageEventSource & BSTSingletonImplicit<StageEventSource>::QInstance();
template ActorMediator & BSTSingletonSDM<ActorMediator, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSFootstepManager & BSTSingletonSDM<BGSFootstepManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResourceReloadManager & BSTSingletonSDM<BSResourceReloadManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template CharacterCollisionHandler & BSTSingletonSDM<CharacterCollisionHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template MainCullingCamera & BSTSingletonSDM<MainCullingCamera, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template UI3DSceneManager & BSTSingletonSDM<UI3DSceneManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template ActorMediator & BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>::QInstance();
template BGSFootstepManager & BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>::QInstance();
template BSResourceReloadManager & BSTSingletonSDMBase<BSTSDMTraits<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>>>::QInstance();
template CharacterCollisionHandler & BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>::QInstance();
template MainCullingCamera & BSTSingletonSDMBase<BSTSDMTraits<MainCullingCamera, BSTSingletonSDMOpStaticBuffer<MainCullingCamera>>>::QInstance();
template UI3DSceneManager & BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>>>::QInstance();
template MovementControllerSetDescriptions *& BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions>>>::QInstancePtr();
template ActorMediator *& BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>::QInstancePtr();
template BGSFootstepManager *& BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>::QInstancePtr();
template BSCompanionAutodiscover *& BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover, BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>>>::QInstancePtr();
template BSGFxEventBuffer *& BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>>>::QInstancePtr();
template BSPathEventManager *& BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager, BSTSingletonSDMOpStaticBuffer<BSPathEventManager>>>::QInstancePtr();
template BSResourceReloadManager *& BSTSingletonSDMBase<BSTSDMTraits<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>>>::QInstancePtr();
template CharacterCollisionHandler *& BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>::QInstancePtr();
template MainCullingCamera *& BSTSingletonSDMBase<BSTSDMTraits<MainCullingCamera, BSTSingletonSDMOpStaticBuffer<MainCullingCamera>>>::QInstancePtr();
template UI3DSceneManager *& BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>>>::QInstancePtr();
template struct Emit<const NiPointer<TESObjectREFR> & (DialogueCameraState::*)() const, &DialogueCameraState::QListener>;
template unsigned int BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template struct Emit<const NiPointer<TESObjectREFR> & (DialogueCameraState::*)() const, &DialogueCameraState::QSpeaker>;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeFollowerInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, RangeLeaderInfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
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
template void NiPointer<BSParticleSystemManager>::Release(BSParticleSystemManager *);
template void NiPointer<SceneGraph>::Release(SceneGraph *);
template void BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, 8>::Swap(BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> *, BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> *);
template bool BSTCommonMessageQueue<BSPackedTask>::TryLock() const;
template bool BSTCommonMessageQueue<BSPackedTask>::TryPop(BSPackedTask &);
template bool BSTCommonMessageQueue<BSPackedTask>::TryPush(BSPackedTask const &);
template void BSTCommonMessageQueue<BSPackedTask>::Unlock() const;
template void BSTEventSource<BGSFootstepEvent>::UnregisterSink(BSTEventSink<BGSFootstepEvent> *);
template void BSTEventSource<MainStatus::StageEvent>::UnregisterSink(BSTEventSink<MainStatus::StageEvent> *);
template void BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *);
template BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *> BSTArray<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *> BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *> BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *> BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>> BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *> BSTArray<BSTEventSink<DoBeforeNewOrLoadCompletedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<PlayerUpdateEvent> *> BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<MainStatus::StageEvent> *> BSTArray<BSTEventSink<MainStatus::StageEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<HUDSubtitleDisplayEvent> *> BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>> BSTArray<BSTTuple<float, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::end();
template BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
// template BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(DebugProcessMemoryProblemOverlay *);
#ifndef BETAVERSION
template DebugProcessMemoryProblemOverlay * BSTSmartPointerIntrusiveRefCount<DebugProcessMemoryProblemOverlay>::Acquire(DebugProcessMemoryProblemOverlay *);
#endif
template bool BSStreamParser<char>::BeginParse();
#ifndef BETAVERSION
template int StackTrace::StackTraceCapture<StackTrace::PCPolicy>::CaptureCallStack(StackTrace::StackFrameDatum &, _CONTEXT *, int);
#endif
template void BSTObjectArena<BSTTuple<float, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template BSNavmeshRender * BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>::Create();
template BSOverlayManager * BSTSingletonSDMOpStaticBuffer<BSOverlayManager>::Create();
template BSPathingDebugManager * BSTSingletonSDMOpStaticBuffer<BSPathingDebugManager>::Create();
#ifndef BETAVERSION
template DebugMapCamera * BSTSingletonSDMOpStaticBuffer<DebugMapCamera>::Create();
#endif
#ifndef BETAVERSION
template DebugOverlayManager * BSTSingletonSDMOpStaticBuffer<DebugOverlayManager>::Create();
#endif
#ifndef BETAVERSION
template DebugProcessMemoryProblemOverlay * BSTSingletonSDMOpStaticBuffer<DebugProcessMemoryProblemOverlay>::Create();
#endif
template MainCullingCamera * BSTSingletonSDMOpStaticBuffer<MainCullingCamera>::Create();
#ifndef BETAVERSION
template MovementDebugManager * BSTSingletonSDMOpStaticBuffer<MovementDebugManager>::Create();
#endif
#ifndef BETAVERSION
template NavMeshRender * BSTSingletonSDMOpStaticBuffer<NavMeshRender>::Create();
#endif
#ifndef BETAVERSION
template NavmeshDebugManager * BSTSingletonSDMOpStaticBuffer<NavmeshDebugManager>::Create();
#endif
template void BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>::Destroy(BSNavmeshRender *);
template void BSTSingletonSDMOpStaticBuffer<BSOverlayManager>::Destroy(BSOverlayManager *);
template void BSTSingletonSDMOpStaticBuffer<BSPathingDebugManager>::Destroy(BSPathingDebugManager *);
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<DebugMapCamera>::Destroy(DebugMapCamera *);
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<DebugOverlayManager>::Destroy(DebugOverlayManager *);
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<DebugProcessMemoryProblemOverlay>::Destroy(DebugProcessMemoryProblemOverlay *);
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<MovementDebugManager>::Destroy(MovementDebugManager *);
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<NavMeshRender>::Destroy(NavMeshRender *);
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<NavmeshDebugManager>::Destroy(NavmeshDebugManager *);
#endif
template void BSTSingletonSDM<BSNavmeshRender, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSOverlayManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSPathingDebugManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#ifndef BETAVERSION
template void BSTSingletonSDM<DebugMapCamera, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<DebugOverlayManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<DebugProcessMemoryProblemOverlay, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
template void BSTSingletonSDM<MainCullingCamera, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#ifndef BETAVERSION
template void BSTSingletonSDM<MovementDebugManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<NavMeshRender, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<NavmeshDebugManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
template void BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSOverlayManager, BSTSingletonSDMOpStaticBuffer<BSOverlayManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPathingDebugManager, BSTSingletonSDMOpStaticBuffer<BSPathingDebugManager>>>::InitSDM();
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<DebugMapCamera, BSTSingletonSDMOpStaticBuffer<DebugMapCamera>>>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<DebugOverlayManager, BSTSingletonSDMOpStaticBuffer<DebugOverlayManager>>>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<DebugProcessMemoryProblemOverlay, BSTSingletonSDMOpStaticBuffer<DebugProcessMemoryProblemOverlay>>>::InitSDM();
#endif
template void BSTSingletonSDMBase<BSTSDMTraits<MainCullingCamera, BSTSingletonSDMOpStaticBuffer<MainCullingCamera>>>::InitSDM();
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<MovementDebugManager, BSTSingletonSDMOpStaticBuffer<MovementDebugManager>>>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<NavMeshRender, BSTSingletonSDMOpStaticBuffer<NavMeshRender>>>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<NavmeshDebugManager, BSTSingletonSDMOpStaticBuffer<NavmeshDebugManager>>>::InitSDM();
#endif
template void BSTSingletonSDM<BSNavmeshRender, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSOverlayManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSPathingDebugManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#ifndef BETAVERSION
template void BSTSingletonSDM<DebugMapCamera, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<DebugOverlayManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<DebugProcessMemoryProblemOverlay, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<MovementDebugManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<NavMeshRender, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<NavmeshDebugManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
template void BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSOverlayManager, BSTSingletonSDMOpStaticBuffer<BSOverlayManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPathingDebugManager, BSTSingletonSDMOpStaticBuffer<BSPathingDebugManager>>>::KillSDM();
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<DebugMapCamera, BSTSingletonSDMOpStaticBuffer<DebugMapCamera>>>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<DebugOverlayManager, BSTSingletonSDMOpStaticBuffer<DebugOverlayManager>>>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<DebugProcessMemoryProblemOverlay, BSTSingletonSDMOpStaticBuffer<DebugProcessMemoryProblemOverlay>>>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<MovementDebugManager, BSTSingletonSDMOpStaticBuffer<MovementDebugManager>>>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<NavMeshRender, BSTSingletonSDMOpStaticBuffer<NavMeshRender>>>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<NavmeshDebugManager, BSTSingletonSDMOpStaticBuffer<NavmeshDebugManager>>>::KillSDM();
#endif
template void * BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSOverlayManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSPathingDebugManager>::QBuffer();
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<DebugMapCamera>::QBuffer();
#endif
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<DebugOverlayManager>::QBuffer();
#endif
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<DebugProcessMemoryProblemOverlay>::QBuffer();
#endif
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<MovementDebugManager>::QBuffer();
#endif
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<NavMeshRender>::QBuffer();
#endif
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<NavmeshDebugManager>::QBuffer();
#endif
#ifndef BETAVERSION
template bool BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTraceWrite, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTraceWrite>>>::QInitialized();
#endif
#ifndef BETAVERSION
template StackTrace::StackTraceTranslate & BSTSingletonExplicit<StackTrace::StackTraceTranslate>::QInstance();
#endif
#ifndef BETAVERSION
template DebugProcessMemoryProblemOverlay & BSTSingletonSDM<DebugProcessMemoryProblemOverlay, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
#endif
#ifndef BETAVERSION
template StackTrace::MemoryTracker & BSTSingletonSDM<StackTrace::MemoryTracker, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
#endif
#ifndef BETAVERSION
template DebugProcessMemoryProblemOverlay & BSTSingletonSDMBase<BSTSDMTraits<DebugProcessMemoryProblemOverlay, BSTSingletonSDMOpStaticBuffer<DebugProcessMemoryProblemOverlay>>>::QInstance();
#endif
#ifndef BETAVERSION
template StackTrace::MemoryTracker & BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTracker, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTracker>>>::QInstance();
#endif
#ifndef BETAVERSION
template StackTrace::MemoryTracker *& BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTracker, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTracker>>>::QInstancePtr();
#endif
#ifndef BETAVERSION
template MovementDebugManager *& BSTSingletonSDMBase<BSTSDMTraits<MovementDebugManager, BSTSingletonSDMOpStaticBuffer<MovementDebugManager>>>::QInstancePtr();
#endif
template struct Emit<MEM_CONTEXT (*)(), &QMemContext>;
#ifndef BETAVERSION
template StackTrace::StackTraceTranslate *& BSTSingletonExplicit<StackTrace::StackTraceTranslate>::QinstancePtr();
#endif
template void NiTArray<NiParticleSystem *, NiTMallocInterface<NiParticleSystem *>>::RemoveAll();
#ifndef BETAVERSION
template void StackTrace::MemoryTrace<StackTrace::TranslatedData>::WritePRE();
#endif
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSCompoundFrustum::AutoAllocateFromCache(); }
void EmitCall2(void *p) { ::new (p) BGSImpactManager::ImpactDebugDataManager(); }
void EmitCall3(void *p) { ::new (p) Explosion::Manager(); }
void EmitCall4(void *p) { ::new (p) Hazard::Manager(); }
void EmitCall5(BSCompoundFrustum::AutoAllocateFromCache *p) { p->BSCompoundFrustum::AutoAllocateFromCache::~AutoAllocateFromCache(); }
void EmitCall6(BSTreeManager::IQueryCullingCamera *p) { p->BSTreeManager::IQueryCullingCamera::~IQueryCullingCamera(); }
void EmitCall7(Explosion::Manager *p) { p->Explosion::Manager::~Manager(); }
void EmitCall8(Hazard::Manager *p) { p->Hazard::Manager::~Manager(); }
void EmitCall9(NonActorMagicCaster::Manager *p) { p->NonActorMagicCaster::Manager::~Manager(); }
#ifdef BETAVERSION
void EmitCall10(void *p) { ::new (p) NiBinaryStream::BufferInfo(); }
void EmitCall11(NiBinaryStream::BufferInfo *p) { p->NiBinaryStream::BufferInfo::~BufferInfo(); }
#endif
#pragma inline_depth()
