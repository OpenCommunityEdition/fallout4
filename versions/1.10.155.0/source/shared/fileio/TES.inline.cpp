// The inline functions and templates of headers that the original's compiler wrote out for TES.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPerformanceTimer;
namespace LoadingStatusChanged { struct __declspec(dllexport) Event; }
class __declspec(dllexport) NiPoint2;
class __declspec(dllexport) LoadedAreaBound;
class __declspec(dllexport) Setting;
class __declspec(dllexport) TES;
class __declspec(dllexport) GridArray;
class __declspec(dllexport) AddCellGrassTask;
class __declspec(dllexport) TESWaterSystem;
class __declspec(dllexport) BGSTerrainManager;
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) NiCullingProcess;
class __declspec(dllexport) TESObjectLIGH;
class __declspec(dllexport) NiNode;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) TESWorldSpace;
class __declspec(dllexport) Sky;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) NiCamera;
class __declspec(dllexport) TESObjectLAND;
class __declspec(dllexport) BGSDefaultObject;
class __declspec(dllexport) IOManager;
class __declspec(dllexport) BGSLocation;
class __declspec(dllexport) BGSAddonNode;
namespace BSGraphics { class __declspec(dllexport) State; }
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) ExteriorCellSingleton;
class __declspec(dllexport) BGSGrassManager;
class __declspec(dllexport) MainMenu;
class __declspec(dllexport) BSSystemUtility;
class __declspec(dllexport) BSMultiBoundNode;
namespace BSDeferredDecal { class __declspec(dllexport) BSDFDecal; }
namespace BSPrecomputedVisibility { class __declspec(dllexport) MultiCellVisibilityData; }
class __declspec(dllexport) ShadowSceneNode;
class __declspec(dllexport) BSCullingProcess;
class __declspec(dllexport) bhkPickData;
class __declspec(dllexport) BSPortalGraphEntry;
class __declspec(dllexport) BSMultiBound;
class __declspec(dllexport) BSPortal;
struct __declspec(dllexport) PositionPlayerEvent;
class __declspec(dllexport) BSPortalGraph;
class __declspec(dllexport) BGSPreloadable;
class __declspec(dllexport) BSMultiBoundShape;
class __declspec(dllexport) BSOcclusionShape;
class __declspec(dllexport) bhkWorld;
class __declspec(dllexport) NiObjectNET;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) bhkNPCollisionObjectBase;
class __declspec(dllexport) BSTaskThread;
class __declspec(dllexport) BSRangeNode;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) NiPoint3;
struct __declspec(dllexport) hknpRayCastQueryResult;
#ifdef BETAVERSION
class __declspec(dllexport) BSTempNode;
class __declspec(dllexport) BSTempNodeManager;
class __declspec(dllexport) NiFrustumPlanes;
struct __declspec(dllexport) PLAYER_TARGET_LOC;
namespace TACEvents { class __declspec(dllexport) TACEvent; }
class __declspec(dllexport) BSPrecisionTimer;
class __declspec(dllexport) BSLight;
class __declspec(dllexport) NiTexture;
class __declspec(dllexport) Actor;
class __declspec(dllexport) ActorState;
namespace BSResource { class __declspec(dllexport) Stream; }
namespace BSResource { class __declspec(dllexport) StreamBase; }
struct __declspec(dllexport) BSSysMonFrameCaptured;
class __declspec(dllexport) BSTreeManager;
namespace BSGraphics { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) BSTriShape;
class __declspec(dllexport) Main;
class __declspec(dllexport) CombatController;
#endif

#include <new>
#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsperformancetimer.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstintrusiverbtree.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bhkworldm.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsportal.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsrangenode.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/bsutilities.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/uimessagequeue.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourcearchive2.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderdata.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/shadowscenenode.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/ai/aiprocess.h"
#include "game/ai/bgsplayerevents.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menucontrols.h"
#include "game/interface/menus/mainmenu.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/subtitlemanager.h"
#include "game/magic/referenceeffect.h"
#include "game/misc/calendar.h"
#include "game/misc/memorylevelmanager.h"
#include "game/savegame/bgssaveloadgame.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlist.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "shared/animation/animationsystemfileloadutils.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/facegen/bsfacegendb.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tes.local.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesmodeldb.h"
#include "shared/formcomponents/bgspreloadable.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/havok/exteriorcellsingleton.h"
#include "shared/havok/focollisionlistener.h"
#include "shared/havok/loadedareabound.h"
#include "shared/misc/bgsgrassmanager.h"
#include "shared/misc/gridarray.h"
#include "shared/misc/gridcell.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"
#include "shared/sky/sky.h"
#include "shared/sky/sun.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"
#include "shared/water/bgsautowater.h"
#include "shared/water/teswater.h"
#ifdef BETAVERSION
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bspointerhandle.h"
#include "bsresource/bsresourcestreambase.h"
#include "bsshader/bslight.h"
#include "bsshader/bstreenode.h"
#include "bssystem/bsfixedstring.h"
#include "bssystemmonitor/bssystemmonitor.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "shared/regions/tesregion.h"
#include "shared/speedtree/bstreemanager.h"
#include "shared/tesforms/world/bgslightingtemplate.h"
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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template BSContainer::ForEachResult ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>>>::operator()<TESObjectCELL>(TESObjectCELL &) const;
template BSContainer::ForEachResult ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>>>::operator()<TESObjectCELL>(TESObjectCELL *) const;
template BSContainer::ForEachResult ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>>>::operator()<TESObjectCELL>(TESObjectCELL &) const;
template BSContainer::ForEachResult ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>>>::operator()<TESObjectCELL>(TESObjectCELL *) const;
template BSContainer::ForEachResult ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>>>::operator()<TESObjectCELL>(TESObjectCELL &) const;
template BSContainer::ForEachResult ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>>>::operator()<TESObjectCELL>(TESObjectCELL *) const;
template BSContainer::ForEachResult ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>>>::operator()<TESObjectCELL>(TESObjectCELL &) const;
template BSContainer::ForEachResult ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>>>::operator()<TESObjectCELL>(TESObjectCELL *) const;
template BSContainer::ForEachResult ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>>>::operator()<TESObjectCELL>(TESObjectCELL &) const;
template BSContainer::ForEachResult ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>>>::operator()<TESObjectCELL>(TESObjectCELL *) const;
template BSContainer::ForEachResult ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>>>::operator()<TESObjectCELL>(TESObjectCELL &) const;
template BSContainer::ForEachResult ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>>>::operator()<TESObjectCELL>(TESObjectCELL *) const;
template BSContainer::ForEachResult ForEachReferenceFunc<GatherQueuedRefFunctor>::operator()<TESObjectCELL>(TESObjectCELL &) const;
template unsigned int BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::Add<TESActorBase *, unsigned short>(TESActorBase *, unsigned short);
template unsigned int AddUnique<TESObjectCELL *, BSScrapArrayAllocator>(BSTArray<TESObjectCELL *, BSScrapArrayAllocator> &, TESObjectCELL *const &);
template __int64 BSAbs<__int64>(__int64);
template void BSSwap<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *>(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&);
template void BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<CellAttachDetachEvent> *const &>(unsigned int, unsigned int, BSTEventSink<CellAttachDetachEvent> *const &);
template void BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<LoadingStatusChanged::Event> *const &>(unsigned int, unsigned int, BSTEventSink<LoadingStatusChanged::Event> *const &);
template void BSTArray<TESObjectCELL *, BSScrapArrayAllocator>::ConstructItems<TESObjectCELL *const &>(unsigned int, unsigned int, TESObjectCELL *const &);
template void BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::ConstructItems<TESObjectREFR *const &>(unsigned int, unsigned int, TESObjectREFR *const &);
template void BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::ConstructItems<NiPointer<TESObjectREFR> const &>(unsigned int, unsigned int, NiPointer<TESObjectREFR> const &);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::ConstructItems<TESActorBase *, unsigned short>(unsigned int, unsigned int, TESActorBase *, unsigned short);
template unsigned int Find<BSTEventSink<CellAttachDetachEvent> *, ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent> *, BSTEventSink<CellAttachDetachEvent> *>, BSTArrayHeapAllocator, BSTEventSink<CellAttachDetachEvent> *>(BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<CellAttachDetachEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent> *, BSTEventSink<CellAttachDetachEvent> *> const &);
template unsigned int Find<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator, BSTEventSink<CellAttachDetachEvent> *>(BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<CellAttachDetachEvent> *const &);
template unsigned int Find<BSTEventSink<LoadingStatusChanged::Event> *, ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event> *, BSTEventSink<LoadingStatusChanged::Event> *>, BSTArrayHeapAllocator, BSTEventSink<LoadingStatusChanged::Event> *>(BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LoadingStatusChanged::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event> *, BSTEventSink<LoadingStatusChanged::Event> *> const &);
template unsigned int Find<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator, BSTEventSink<LoadingStatusChanged::Event> *>(BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LoadingStatusChanged::Event> *const &);
template unsigned int Find<TESBoundObject *, ArrayEqualFunctor<TESBoundObject *, TESBoundObject *>, BSScrapArrayAllocator, TESBoundObject *>(BSTArray<TESBoundObject *, BSScrapArrayAllocator> const &, TESBoundObject *const &, unsigned int, ArrayEqualFunctor<TESBoundObject *, TESBoundObject *> const &);
template unsigned int Find<TESBoundObject *, BSScrapArrayAllocator, TESBoundObject *>(BSTArray<TESBoundObject *, BSScrapArrayAllocator> const &, TESBoundObject *const &);
template unsigned int Find<TESObjectCELL *, ArrayEqualFunctor<TESObjectCELL *, TESObjectCELL *>, BSScrapArrayAllocator, TESObjectCELL *>(BSTArray<TESObjectCELL *, BSScrapArrayAllocator> const &, TESObjectCELL *const &, unsigned int, ArrayEqualFunctor<TESObjectCELL *, TESObjectCELL *> const &);
template unsigned int Find<TESObjectCELL *, ArrayEqualFunctor<TESObjectCELL *, TESObjectCELL *>, BSTArrayHeapAllocator, TESObjectCELL *>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> const &, TESObjectCELL *const &, unsigned int, ArrayEqualFunctor<TESObjectCELL *, TESObjectCELL *> const &);
template unsigned int Find<TESObjectCELL *, BSScrapArrayAllocator, TESObjectCELL *>(BSTArray<TESObjectCELL *, BSScrapArrayAllocator> const &, TESObjectCELL *const &);
template unsigned int Find<TESObjectCELL *, BSTArrayHeapAllocator, TESObjectCELL *>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> const &, TESObjectCELL *const &);
template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>>>>>(TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>>>> const &, TESObjectCELL *);
template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>>>>>(TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>>>> const &, TESObjectCELL *);
template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>>>>>(TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>>>> const &, TESObjectCELL *);
template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>>>>>(TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>>>> const &, TESObjectCELL *);
template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>>>>>(TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>>>> const &, TESObjectCELL *);
template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>>>>>(TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>>>> const &, TESObjectCELL *);
template BSContainer::ForEachResult GridCellArray::ForEachAttachedCell<ForEachReferenceFunc<GatherQueuedRefFunctor>>(ForEachReferenceFunc<GatherQueuedRefFunctor> const &, TESObjectCELL *);
template void TESDataHandler::ForEachFormOfType<RunCellTestFunctor>(ENUM_FORM_ID, RunCellTestFunctor &);
template BSContainer::ForEachResult TES::ForEachLoadedReferenceWithinRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>>(FilterReferencesForAllKeywordsOfSet<CollectReferences> const &, NiPoint3 const &, float, bool, bool) const;
template BSContainer::ForEachResult TES::ForEachLoadedReferenceWithinRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>>(FilterReferencesForAllKeywordsOfSet<FindClosestReference> const &, NiPoint3 const &, float, bool, bool) const;
template BSContainer::ForEachResult TES::ForEachLoadedReferenceWithinRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>>(FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> const &, NiPoint3 const &, float, bool, bool) const;
template BSContainer::ForEachResult TES::ForEachLoadedReferenceWithinRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>>(FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference> const &, NiPoint3 const &, float, bool, bool) const;
template BSContainer::ForEachResult TES::ForEachLoadedReferenceWithinRadius<FilterReferencesOfBaseObject<CollectReferences>>(FilterReferencesOfBaseObject<CollectReferences> const &, NiPoint3 const &, float, bool, bool) const;
template BSContainer::ForEachResult TES::ForEachLoadedReferenceWithinRadius<FilterReferencesOfBaseObject<FindClosestReference>>(FilterReferencesOfBaseObject<FindClosestReference> const &, NiPoint3 const &, float, bool, bool) const;
template BSContainer::ForEachResult TESObjectCELL::ForEachReference<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>>>(TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>> const &);
template BSContainer::ForEachResult TESObjectCELL::ForEachReference<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>>>(TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>> const &);
template BSContainer::ForEachResult TESObjectCELL::ForEachReference<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>>>(TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>> const &);
template BSContainer::ForEachResult TESObjectCELL::ForEachReference<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>>>(TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>> const &);
template BSContainer::ForEachResult TESObjectCELL::ForEachReference<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>>>(TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>> const &);
template BSContainer::ForEachResult TESObjectCELL::ForEachReference<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>>>(TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>> const &);
template BSContainer::ForEachResult TESObjectCELL::ForEachReference<SetCullMarkersFunctor>(SetCullMarkersFunctor &);
template bool IsInArray<BSTEventSink<CellAttachDetachEvent> *, ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent> *, BSTEventSink<CellAttachDetachEvent> *>, BSTArrayHeapAllocator, BSTEventSink<CellAttachDetachEvent> *>(BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<CellAttachDetachEvent> *const &, ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent> *, BSTEventSink<CellAttachDetachEvent> *> const &);
template bool IsInArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator, BSTEventSink<CellAttachDetachEvent> *>(BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<CellAttachDetachEvent> *const &);
template bool IsInArray<BSTEventSink<LoadingStatusChanged::Event> *, ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event> *, BSTEventSink<LoadingStatusChanged::Event> *>, BSTArrayHeapAllocator, BSTEventSink<LoadingStatusChanged::Event> *>(BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LoadingStatusChanged::Event> *const &, ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event> *, BSTEventSink<LoadingStatusChanged::Event> *> const &);
template bool IsInArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator, BSTEventSink<LoadingStatusChanged::Event> *>(BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LoadingStatusChanged::Event> *const &);
template bool IsInArray<TESObjectCELL *, ArrayEqualFunctor<TESObjectCELL *, TESObjectCELL *>, BSTArrayHeapAllocator, TESObjectCELL *>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> const &, TESObjectCELL *const &, ArrayEqualFunctor<TESObjectCELL *, TESObjectCELL *> const &);
template bool IsInArray<TESObjectCELL *, BSTArrayHeapAllocator, TESObjectCELL *>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> const &, TESObjectCELL *const &);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest * BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::Iterate<BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::LeftRight>(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template bool BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::LeftRight>(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&);
template bool BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::RightLeft>(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&);
template bool RemoveFirstEqualFast<TESObjectCELL *, ArrayEqualFunctor<TESObjectCELL *, TESObjectCELL *>, BSTArrayHeapAllocator, TESObjectCELL *>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &, TESObjectCELL *const &, ArrayEqualFunctor<TESObjectCELL *, TESObjectCELL *> const &);
template bool RemoveFirstEqualFast<TESObjectCELL *, BSTArrayHeapAllocator, TESObjectCELL *>(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &, TESObjectCELL *const &);
template bool BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::LeftRight>(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template bool BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::RightLeft>(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template void BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::Rotate<BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::LeftRight>(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template void BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::Rotate<BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::RightLeft>(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template BSResource::EntryCacheTryReleaseResult BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::TryRelease<bool (BSResource::ID const &, BGSDistantObjectBlock *const &)>(BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs> *, bool (&)(BSResource::ID const &, BGSDistantObjectBlock *const &), bool);
template BSResource::EntryCacheTryReleaseResult BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::TryRelease<bool (BSResource::ID const &, BGSDistantTreeBlock *const &)>(BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs> *, bool (&)(BSResource::ID const &, BGSDistantTreeBlock *const &), bool);
template BSResource::EntryCacheTryReleaseResult BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::TryRelease<bool (BSResource::ID const &, BGSTerrainChunk *const &)>(BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs> *, bool (&)(BSResource::ID const &, BGSTerrainChunk *const &), bool);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&& std::move<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&>(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&);
template TESObjectCELL *&& std::move<TESObjectCELL *&>(TESObjectCELL *&);
template BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>::BSAutoQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *);
template BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>::BSAutoQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *);
template BSScrapArray<TESObjectCELL *>::BSScrapArray(unsigned int);
template BSScrapArray<NiPointer<TESObjectREFR>>::BSScrapArray(unsigned int);
template BSScrapArray<NiPointer<TESObjectREFR>>::BSScrapArray();
template BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::BSSimpleList();
template BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TESObjectCELL *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<CellAttachDetachEvent> *>::BSTArrayConstIterator(BSTEventSink<CellAttachDetachEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<LoadingStatusChanged::Event> *>::BSTArrayConstIterator(BSTEventSink<LoadingStatusChanged::Event> *const *);
template BSTArrayConstIterator<TESObjectCELL *>::BSTArrayConstIterator(TESObjectCELL *const *);
template BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>>::BSTArrayConstIterator(BSTTuple<TESActorBase *, unsigned short> const *);
template BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>> const &);
template BSTArrayConstIterator<NiPointer<BSDeferredDecal::BSDFDecal>>::BSTArrayConstIterator(NiPointer<BSDeferredDecal::BSDFDecal> const *);
template BSTArrayIterator<BSTEventSink<CellAttachDetachEvent> *>::BSTArrayIterator(BSTEventSink<CellAttachDetachEvent> **);
template BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *>::BSTArrayIterator(BSTEventSink<LoadingStatusChanged::Event> **);
template BSTArrayIterator<TESObjectCELL *>::BSTArrayIterator(TESObjectCELL **);
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>::BSTArrayIterator(BSTTuple<TESActorBase *, unsigned short> *);
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> const &);
template BSTArrayIterator<NiPointer<BSDeferredDecal::BSDFDecal>>::BSTArrayIterator(NiPointer<BSDeferredDecal::BSDFDecal> *);
template BSTEventSink<PositionPlayerEvent>::BSTEventSink();
template BSTEventSink<BSResource::Archive2::StreamOpenedEvent>::BSTEventSink();
template BSTEventSource<CellAttachDetachEvent>::BSTEventSource();
template BSTEventSource<LoadingStatusChanged::Event>::BSTEventSource();
template BSTSingletonImplicit<CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton>::BSTSingletonImplicit();
template BSTSmartPointer<AnimationSystemUtils::TESModelAndAnimationHandles, ::BSTSmartPointerGamebryoRefCount>::BSTSmartPointer(AnimationSystemUtils::TESModelAndAnimationHandles *);
template BSTSmartPointer<TESModelDB::TESQueuedHandles, ::BSTSmartPointerGamebryoRefCount>::BSTSmartPointer(TESModelDB::TESQueuedHandles *);
template BSTTuple<TESActorBase *, unsigned short>::BSTTuple(TESActorBase *const &, unsigned short const &);
template BSTTuple<TESActorBase *, unsigned short>::BSTTuple();
template TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>>>>::FilterCellByAABB(NiPoint3 const &, NiPoint3 const &, ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>>> const &);
template TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>>>>::FilterCellByAABB(NiPoint3 const &, NiPoint3 const &, ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>>> const &);
template TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>>>>::FilterCellByAABB(NiPoint3 const &, NiPoint3 const &, ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>>> const &);
template TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>>>>::FilterCellByAABB(NiPoint3 const &, NiPoint3 const &, ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>>> const &);
template TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>>>>::FilterCellByAABB(NiPoint3 const &, NiPoint3 const &, ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>>> const &);
template TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>>>>::FilterCellByAABB(NiPoint3 const &, NiPoint3 const &, ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>>> const &);
template TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>>::FilterRefsByRadius(NiPoint3 const &, float, FilterReferencesForAllKeywordsOfSet<CollectReferences> const &, bool, bool);
template TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>>::FilterRefsByRadius(NiPoint3 const &, float, FilterReferencesForAllKeywordsOfSet<FindClosestReference> const &, bool, bool);
template TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>>::FilterRefsByRadius(NiPoint3 const &, float, FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> const &, bool, bool);
template TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>>::FilterRefsByRadius(NiPoint3 const &, float, FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference> const &, bool, bool);
template TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>>::FilterRefsByRadius(NiPoint3 const &, float, FilterReferencesOfBaseObject<CollectReferences> const &, bool, bool);
template TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>>::FilterRefsByRadius(NiPoint3 const &, float, FilterReferencesOfBaseObject<FindClosestReference> const &, bool, bool);
template ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>>>::ForEachReferenceFunc(TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>> const &);
template ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>>>::ForEachReferenceFunc(TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>> const &);
template ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>>>::ForEachReferenceFunc(TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>> const &);
template ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>>>::ForEachReferenceFunc(TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>> const &);
template ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>>>::ForEachReferenceFunc(TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>> const &);
template ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>>>::ForEachReferenceFunc(TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>> const &);
template ForEachReferenceFunc<GatherQueuedRefFunctor>::ForEachReferenceFunc(GatherQueuedRefFunctor const &);
template NiPointer<BSFadeNode>::NiPointer(BSFadeNode *);
template NiPointer<ImageSpaceModifierInstance>::NiPointer(ImageSpaceModifierInstance *);
template NiPointer<LoadedAreaBound>::NiPointer();
template NiPointer<NiAVObject>::NiPointer(NiAVObject *);
template NiPointer<NiDirectionalLight>::NiPointer(NiPointer<NiDirectionalLight> const &);
template NiPointer<NiDirectionalLight>::NiPointer(NiDirectionalLight *);
template NiPointer<NiTexture>::NiPointer(NiTexture *);
template NiPointer<NiTexture>::NiPointer();
template NiPointer<QueuedFile>::NiPointer();
template BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>::RHandleType(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *);
template SettingT<INIPrefSettingCollection>::SettingT(char const *, float);
template SettingT<INISettingCollection>::SettingT(char const *, int);
template SettingT<INISettingCollection>::SettingT(char const *, unsigned int);
template BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs::CArgs();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits>>, 512>::StreamRequest::StreamRequest();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBttDB::DBTraits>>, 1024>::StreamRequest::StreamRequest();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits>>, 512>::StreamRequest::StreamRequest();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest::StreamRequest();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey::StreamRequestKey(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey const &);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey::StreamRequestKey(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *);
template BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>::~BSAutoQueuedResourceCollection();
template BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::~BSSimpleList();
template BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TESObjectCELL *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<CellAttachDetachEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<LoadingStatusChanged::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESObjectCELL *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<BSDeferredDecal::BSDFDecal>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<CellAttachDetachEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<TESObjectCELL *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<BSDeferredDecal::BSDFDecal>>::~BSTArrayIterator();
template BSTEventSink<PositionPlayerEvent>::~BSTEventSink();
template BSTEventSink<BSResource::Archive2::StreamOpenedEvent>::~BSTEventSink();
template BSTEventSource<CellAttachDetachEvent>::~BSTEventSource();
template BSTSingletonImplicit<CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton>::~BSTSingletonImplicit();
template BSTSmartPointer<TESModelDB::TESQueuedHandles, ::BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer();
template BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs>::~Entry();
template BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>::~Entry();
template BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs>::~Entry();
template NiPointer<BSFadeNode>::~NiPointer();
template NiPointer<ImageSpaceModifierInstance>::~NiPointer();
template NiPointer<LoadedAreaBound>::~NiPointer();
template NiPointer<NiDirectionalLight>::~NiPointer();
template NiPointer<NiTexture>::~NiPointer();
template SettingT<INIPrefSettingCollection>::~SettingT();
template BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs::~CArgs();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits>>, 512>::StreamRequest::~StreamRequest();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBttDB::DBTraits>>, 1024>::StreamRequest::~StreamRequest();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits>>, 512>::StreamRequest::~StreamRequest();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest::~StreamRequest();
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> const & BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>::operator=(BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> const &);
template BSTSmartPointer<TESModelDB::TESQueuedHandles, ::BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<TESModelDB::TESQueuedHandles, ::BSTSmartPointerGamebryoRefCount>::operator=(TESModelDB::TESQueuedHandles *);
template NiPointer<BSFadeNode> & NiPointer<BSFadeNode>::operator=(BSFadeNode *);
template NiPointer<ImageSpaceModifierInstance> & NiPointer<ImageSpaceModifierInstance>::operator=(NiPointer<ImageSpaceModifierInstance> const &);
template NiPointer<LoadedAreaBound> & NiPointer<LoadedAreaBound>::operator=(LoadedAreaBound *);
template NiPointer<NiAVObject> & NiPointer<NiAVObject>::operator=(NiPointer<NiAVObject> const &);
template NiPointer<NiTexture> & NiPointer<NiTexture>::operator=(NiTexture *);
template SettingT<INIPrefSettingCollection> const & SettingT<INIPrefSettingCollection>::operator=(unsigned int);
template BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs const & BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs::operator=(BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs const &);
template bool BSTSmartPointer<TESModelDB::TESQueuedHandles, ::BSTSmartPointerGamebryoRefCount>::operator!() const;
template bool NiPointer<NiAVObject>::operator==(NiAVObject *) const;
template bool BSTArrayConstIterator<BSTEventSink<CellAttachDetachEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<CellAttachDetachEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<LoadingStatusChanged::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<LoadingStatusChanged::Event> *> const &) const;
template bool BSTArrayConstIterator<TESObjectCELL *>::operator!=(BSTArrayConstIterator<TESObjectCELL *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>>::operator!=(BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>> const &) const;
template bool BSTArrayConstIterator<NiPointer<BSDeferredDecal::BSDFDecal>>::operator!=(BSTArrayConstIterator<NiPointer<BSDeferredDecal::BSDFDecal>> const &) const;
template bool NiPointer<LoadedAreaBound>::operator!=(LoadedAreaBound *) const;
template BSTEventSink<CellAttachDetachEvent> *const & BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<LoadingStatusChanged::Event> *const & BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESBoundObject *const & BSTArray<TESBoundObject *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template TESObjectCELL *& BSTArray<TESObjectCELL *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESObjectCELL *const & BSTArray<TESObjectCELL *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template TESObjectCELL *const & BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESObjectREFR *& BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<TESActorBase *, unsigned short> & BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<BSMultiBoundRoom> const & BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<TESObjectREFR> & BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::operator[](unsigned int);
template NiPointer<TESObjectREFR> & BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<NiPointer<AddCellGrassTask>, AddCellGrassTask *>;
template struct EmitConversion<NiPointer<BSDeferredDecal::BSDFDecal>, BSDeferredDecal::BSDFDecal *>;
template struct EmitConversion<NiPointer<BSFadeNode>, BSFadeNode *>;
template struct EmitConversion<NiPointer<BSMultiBoundNode>, BSMultiBoundNode *>;
template struct EmitConversion<NiPointer<BSMultiBoundShape>, BSMultiBoundShape *>;
template struct EmitConversion<NiPointer<BSPortalSharedNode>, BSPortalSharedNode *>;
template struct EmitConversion<NiPointer<LoadedAreaBound>, LoadedAreaBound *>;
template struct EmitConversion<NiPointer<NiDirectionalLight>, NiDirectionalLight *>;
template struct EmitConversion<NiPointer<NiTexture>, NiTexture *>;
template struct EmitConversion<NiPointer<bhkWorldM>, bhkWorldM *>;
template BSTSmartPointer<TESModelDB::TESQueuedHandles, ::BSTSmartPointerGamebryoRefCount> const & BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>::operator->();
template TESModelDB::TESQueuedHandles * BSTSmartPointer<TESModelDB::TESQueuedHandles, ::BSTSmartPointerGamebryoRefCount>::operator->() const;
template BSFadeNode * NiPointer<BSFadeNode>::operator->() const;
template BSMultiBoundRoom * NiPointer<BSMultiBoundRoom>::operator->() const;
template LoadedAreaBound * NiPointer<LoadedAreaBound>::operator->() const;
template TESObjectCELL *const & BSTArrayConstIterator<TESObjectCELL *>::operator*() const;
template BSTEventSink<CellAttachDetachEvent> *& BSTArrayIterator<BSTEventSink<CellAttachDetachEvent> *>::operator*() const;
template BSTEventSink<LoadingStatusChanged::Event> *& BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *>::operator*() const;
template TESObjectCELL *& BSTArrayIterator<TESObjectCELL *>::operator*() const;
template BSTTuple<TESActorBase *, unsigned short> & BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>::operator*() const;
template NiPointer<BSDeferredDecal::BSDFDecal> & BSTArrayIterator<NiPointer<BSDeferredDecal::BSDFDecal>>::operator*() const;
template BSTArrayConstIterator<TESObjectCELL *> & BSTArrayConstIterator<TESObjectCELL *>::operator++();
template BSTArrayIterator<BSTEventSink<CellAttachDetachEvent> *> & BSTArrayIterator<BSTEventSink<CellAttachDetachEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *> & BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *>::operator++();
template BSTArrayIterator<TESObjectCELL *> & BSTArrayIterator<TESObjectCELL *>::operator++();
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> & BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>::operator++();
template BSTArrayIterator<NiPointer<BSDeferredDecal::BSDFDecal>> & BSTArrayIterator<NiPointer<BSDeferredDecal::BSDFDecal>>::operator++();
template bool BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey::operator<(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey const &) const;
template bool BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey::operator>(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey const &) const;
template bool ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent> *, BSTEventSink<CellAttachDetachEvent> *>::operator()(BSTEventSink<CellAttachDetachEvent> *const &, BSTEventSink<CellAttachDetachEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event> *, BSTEventSink<LoadingStatusChanged::Event> *>::operator()(BSTEventSink<LoadingStatusChanged::Event> *const &, BSTEventSink<LoadingStatusChanged::Event> *const &) const;
template bool ArrayEqualFunctor<TESBoundObject *, TESBoundObject *>::operator()(TESBoundObject *const &, TESBoundObject *const &) const;
template bool ArrayEqualFunctor<TESObjectCELL *, TESObjectCELL *>::operator()(TESObjectCELL *const &, TESObjectCELL *const &) const;
template BSContainer::ForEachResult TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<CollectReferences>>>>::operator()(TESObjectCELL &) const;
template BSContainer::ForEachResult TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesForAllKeywordsOfSet<FindClosestReference>>>>::operator()(TESObjectCELL &) const;
template BSContainer::ForEachResult TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences>>>>::operator()(TESObjectCELL &) const;
template BSContainer::ForEachResult TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>>>>::operator()(TESObjectCELL &) const;
template BSContainer::ForEachResult TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>>>>::operator()(TESObjectCELL &) const;
template BSContainer::ForEachResult TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>>>>::operator()(TESObjectCELL &) const;
template BSContainer::ForEachResult TES::FilterRefsByRadius<FilterReferencesOfBaseObject<CollectReferences>>::operator()(TESObjectREFR *) const;
template TESModelDB::TESQueuedHandles * BSTSmartPointerGamebryoRefCount<TESModelDB::TESQueuedHandles>::Acquire(TESModelDB::TESQueuedHandles *);
template BSFadeNode * NiPointer<BSFadeNode>::Acquire(BSFadeNode *);
template ImageSpaceModifierInstance * NiPointer<ImageSpaceModifierInstance>::Acquire(ImageSpaceModifierInstance *);
template LoadedAreaBound * NiPointer<LoadedAreaBound>::Acquire(LoadedAreaBound *);
template NiDirectionalLight * NiPointer<NiDirectionalLight>::Acquire(NiDirectionalLight *);
template NiTexture * NiPointer<NiTexture>::Acquire(NiTexture *);
template BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> * BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>::Acquire(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *const &);
template BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> * BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::AcquireEntry(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs &);
template unsigned int BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<CellAttachDetachEvent> *const &);
template unsigned int BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<LoadingStatusChanged::Event> *const &);
template unsigned int BSTArray<TESObjectCELL *, BSScrapArrayAllocator>::Add(TESObjectCELL *const &);
template unsigned int BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::Add(TESObjectREFR *const &);
template unsigned int BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::Add(NiPointer<TESObjectREFR> const &);
template void BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, 16384, 0>::Add(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template unsigned int BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESObjectCELL *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::AddUninitialized();
template struct Emit<unsigned __int64 (*)(volatile unsigned __int64 *, unsigned __int64, unsigned __int64), &BSAtomicCompareExchange>;
template struct Emit<__int64 (*)(__int64, __int64), &BSMIN>;
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>>::CallFactoryCreate(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &, char const *, BSMaterialDB::DBTraits::ArgsType const &, BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *, BSIntToType<0>);
template void BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESObjectCELL *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, 16384, 0>, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, 8192, 0>::Consume();
template bool BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::ConsumeToSchedule(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest **);
template BGSAutoWater * BSTSingletonSDMOpStaticBuffer<BGSAutoWater>::Create();
template ModelLoader * BSTSingletonSDMOpStaticBuffer<ModelLoader>::Create();
template TESDataHandler * BSTSingletonSDMOpStaticBuffer<TESDataHandler>::Create();
template TESIdleManager * BSTSingletonSDMOpStaticBuffer<TESIdleManager>::Create();
template TESWaterSystem * BSTSingletonSDMOpStaticBuffer<TESWaterSystem>::Create();
template void BSTSingletonSDMOpStaticBuffer<BGSAutoWater>::Destroy(BGSAutoWater *);
template void BSTSingletonSDMOpStaticBuffer<ModelLoader>::Destroy(ModelLoader *);
template void BSTSingletonSDMOpStaticBuffer<TESDataHandler>::Destroy(TESDataHandler *);
template void BSTSingletonSDMOpStaticBuffer<TESIdleManager>::Destroy(TESIdleManager *);
template void BSTSingletonSDMOpStaticBuffer<TESWaterSystem>::Destroy(TESWaterSystem *);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::Destroy(BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs> *);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::Destroy(BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs> *);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::Destroy(BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs> *);
template void BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESObjectCELL *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESObjectREFR *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::EntryToTableIndex(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> const *);
template struct Emit<int (*)(float), &FloatToInt>;
template struct Emit<int (*)(float), &FloatToIntTruncate>;
template BSResource::ErrorCode BSResource::EntryDB<BSMaterialDB::DBTraits>::Force(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> const &);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>>::ForceLoadEntry(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, 16384, 0>, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, 8192, 0>::FreeObject(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template struct Emit<unsigned int (TESDataHandler::*)(), &TESDataHandler::GetAddonNodeCount>;
template unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::GetEffectiveSize() const;
template void * NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::GetHeadPos() const;
template void * NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::GetHeadPos() const;
template void * NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound>>::GetHeadPos() const;
template unsigned int BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>);
template BSOcclusionShape *const & NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::GetNext(void *&) const;
template BSPortal *const & NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::GetNext(void *&) const;
template NiPointer<BSMultiBound> const & NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound>>::GetNext(void *&) const;
template struct Emit<const NiTPointerList<BSOcclusionShape *> & (BSMultiBoundRoom::*)(), &BSMultiBoundRoom::GetOccluders>;
template struct Emit<bool (BGSSaveLoadGame::*)() const, &BGSSaveLoadGame::GetPositioningPlayerCharacter>;
template struct Emit<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> * (*)(const BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits> > &), &BSResource::GetPtr>;
template unsigned int NiTArray<BGSAddonNode *, NiTMallocInterface<BGSAddonNode *>>::GetSize() const;
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest * BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::GetSuccessor(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template struct Emit<const NiPointer<NiDirectionalLight> & (Sun::*)() const, &Sun::GetSunLight>;
template struct Emit<bool (BGSSaveLoadGame::*)() const, &BGSSaveLoadGame::GetThreadAllowChanges>;
template void SettingT<INIPrefSettingCollection>::InitCollection();
template void BSTSingletonSDM<BGSAutoWater, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<ModelLoader, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<TESDataHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<TESIdleManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<TESWaterSystem, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ModelLoader, BSTSingletonSDMOpStaticBuffer<ModelLoader>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<TESIdleManager, BSTSingletonSDMOpStaticBuffer<TESIdleManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem, BSTSingletonSDMOpStaticBuffer<TESWaterSystem>>>::InitSDM();
template bool BSTArray<TESObjectCELL *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::Insert(unsigned int, TESObjectCELL *&&);
template void BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::Insert(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&);
template bool BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::IsBlack(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *);
template bool NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound>>::IsEmpty() const;
template bool BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::IsRed(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *);
template void BSTSingletonSDM<BGSAutoWater, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<ModelLoader, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<TESDataHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<TESIdleManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<TESWaterSystem, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ModelLoader, BSTSingletonSDMOpStaticBuffer<ModelLoader>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<TESIdleManager, BSTSingletonSDMOpStaticBuffer<TESIdleManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem, BSTSingletonSDMOpStaticBuffer<TESWaterSystem>>>::KillSDM();
template bool BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>>::LoadEntryFromQueue(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs const &, bool);
template void BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::MaybePrefetch(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::MaybePrefetch(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *, unsigned int, BSIntToType<0>);
template void BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>, 1024>::MaybePrefetch(BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>, 1024>::MaybePrefetch(BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *, unsigned int, BSIntToType<0>);
template void BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest * BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, 16384, 0>::Next();
template void BSTEventSource<CellAttachDetachEvent>::Notify(CellAttachDetachEvent const &);
template void BSTEventSource<LoadingStatusChanged::Event>::Notify(LoadingStatusChanged::Event const &);
template BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> * BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::PopMatchingEntry(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> const *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs &);
template void BSResource::EntryQueue<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs>>::Push(BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs> *);
template void BSResource::EntryQueue<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>>::Push(BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs> *);
template void BSResource::EntryQueue<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs>>::Push(BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs> *);
template void BSResource::EntryBucketQueue<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs>, 128>::PushAbsolute(BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::EntryBucketQueue<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>, 128>::PushAbsolute(BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::EntryBucketQueue<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs>, 128>::PushAbsolute(BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs> *, unsigned int);
template void * BSTSingletonSDMOpStaticBuffer<BGSAutoWater>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<ModelLoader>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<TESDataHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<TESIdleManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<TESWaterSystem>::QBuffer();
template INIPrefSettingCollection & SettingT<INIPrefSettingCollection>::QCollection();
template bool BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::QInitialized();
template ExteriorCellSingleton & BSTSingletonExplicit<ExteriorCellSingleton>::QInstance();
template CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton & BSTSingletonImplicit<CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton>::QInstance();
template BGSAutoWater & BSTSingletonSDM<BGSAutoWater, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSGrassManager & BSTSingletonSDM<BGSGrassManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template Calendar & BSTSingletonSDM<Calendar, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template FOCollisionListener & BSTSingletonSDM<FOCollisionListener, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template MenuControls & BSTSingletonSDM<MenuControls, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template MessageMenuManager & BSTSingletonSDM<MessageMenuManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSPrecomputedVisibility::MultiCellVisibilityData & BSTSingletonSDM<BSPrecomputedVisibility::MultiCellVisibilityData, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template NavMeshObstacleManager & BSTSingletonSDM<NavMeshObstacleManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template PipboyDataManager & BSTSingletonSDM<PipboyDataManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template SubtitleManager & BSTSingletonSDM<SubtitleManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template TESWaterSystem & BSTSingletonSDM<TESWaterSystem, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template UIMessageQueue & BSTSingletonSDM<UIMessageQueue, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSAutoWater & BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>::QInstance();
template BGSGrassManager & BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager, BSTSingletonSDMOpStaticBuffer<BGSGrassManager>>>::QInstance();
template Calendar & BSTSingletonSDMBase<BSTSDMTraits<Calendar, BSTSingletonSDMOpStaticBuffer<Calendar>>>::QInstance();
template FOCollisionListener & BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener, BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>::QInstance();
template MenuControls & BSTSingletonSDMBase<BSTSDMTraits<MenuControls, BSTSingletonSDMOpStaticBuffer<MenuControls>>>::QInstance();
template MessageMenuManager & BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::QInstance();
template BSPrecomputedVisibility::MultiCellVisibilityData & BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>>>::QInstance();
template NavMeshObstacleManager & BSTSingletonSDMBase<BSTSDMTraits<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager>>>::QInstance();
template PipboyDataManager & BSTSingletonSDMBase<BSTSDMTraits<PipboyDataManager, BSTSingletonSDMOpStaticBuffer<PipboyDataManager>>>::QInstance();
template SubtitleManager & BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager, BSTSingletonSDMOpStaticBuffer<SubtitleManager>>>::QInstance();
template TESWaterSystem & BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem, BSTSingletonSDMOpStaticBuffer<TESWaterSystem>>>::QInstance();
template UIMessageQueue & BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue, BSTSingletonSDMOpStaticBuffer<UIMessageQueue>>>::QInstance();
template BGSAutoWater *& BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>::QInstancePtr();
template BGSGrassManager *& BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager, BSTSingletonSDMOpStaticBuffer<BGSGrassManager>>>::QInstancePtr();
template Calendar *& BSTSingletonSDMBase<BSTSDMTraits<Calendar, BSTSingletonSDMOpStaticBuffer<Calendar>>>::QInstancePtr();
template FOCollisionListener *& BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener, BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>::QInstancePtr();
template MenuControls *& BSTSingletonSDMBase<BSTSDMTraits<MenuControls, BSTSingletonSDMOpStaticBuffer<MenuControls>>>::QInstancePtr();
template MessageMenuManager *& BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::QInstancePtr();
template BSPrecomputedVisibility::MultiCellVisibilityData *& BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>>>::QInstancePtr();
template NavMeshObstacleManager *& BSTSingletonSDMBase<BSTSDMTraits<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager>>>::QInstancePtr();
template PipboyDataManager *& BSTSingletonSDMBase<BSTSDMTraits<PipboyDataManager, BSTSingletonSDMOpStaticBuffer<PipboyDataManager>>>::QInstancePtr();
template SubtitleManager *& BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager, BSTSingletonSDMOpStaticBuffer<SubtitleManager>>>::QInstancePtr();
template TESIdleManager *& BSTSingletonSDMBase<BSTSDMTraits<TESIdleManager, BSTSingletonSDMOpStaticBuffer<TESIdleManager>>>::QInstancePtr();
template TESWaterSystem *& BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem, BSTSingletonSDMOpStaticBuffer<TESWaterSystem>>>::QInstancePtr();
template UIMessageQueue *& BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue, BSTSingletonSDMOpStaticBuffer<UIMessageQueue>>>::QInstancePtr();
template struct Emit<NiTPointerList<NiPointer<BSMultiBound> > & (BSMultiBoundRoom::*)(), &BSMultiBoundRoom::QJoinedMultiBoundList>;
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey const BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::QKey(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest * BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::QLeftChild(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::QMaxKeyValue();
template struct Emit<TES::ParticleObjectCache * (TES::ParticleObjectCache::*)(), &TES::ParticleObjectCache::QNext>;
template unsigned int BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, 16384, 0>, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, 8192, 0>::QObjectIndex(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *) const;
template struct Emit<NiTPointerList<BSOcclusionShape *> & (BSPortalGraph::*)(), &BSPortalGraph::QOccluderList>;
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest * BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::LeftRight::QOtherSide(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest * BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::RightLeft::QOtherSide(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest * BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::QParent(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *);
template struct Emit<NiTPointerList<BSPortal *> & (BSMultiBoundRoom::*)(), &BSMultiBoundRoom::QPortalList>;
template unsigned int BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest::QPriority() const;
template unsigned int BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>, 1024>::StreamRequest::QPriority() const;
template bool BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::QProcessed(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> const *);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest * BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::QRightChild(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *);
template struct Emit<const BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> & (BSPortalGraph::*)(), &BSPortalGraph::QRooms>;
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest ** BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::QRootPtr(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest * BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::LeftRight::QThisSide(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest * BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::RightLeft::QThisSide(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest const *);
template BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs> * BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::QTombstone();
template BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs> * BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::QTombstone();
template BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs> * BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::QTombstone();
template ExteriorCellSingleton *& BSTSingletonExplicit<ExteriorCellSingleton>::QinstancePtr();
template void BSTEventSource<CellAttachDetachEvent>::RegisterSink(BSTEventSink<CellAttachDetachEvent> *);
template void BSTEventSource<LoadingStatusChanged::Event>::RegisterSink(BSTEventSink<LoadingStatusChanged::Event> *);
template void BSTSmartPointerGamebryoRefCount<TESModelDB::TESQueuedHandles>::Release(TESModelDB::TESQueuedHandles *);
template void NiPointer<BSFadeNode>::Release(BSFadeNode *);
template void NiPointer<ImageSpaceModifierInstance>::Release(ImageSpaceModifierInstance *);
template void NiPointer<LoadedAreaBound>::Release(LoadedAreaBound *);
template void NiPointer<NiDirectionalLight>::Release(NiDirectionalLight *);
template void NiPointer<NiTexture>::Release(NiTexture *);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>>::ReleaseEntry(BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>>::ReleaseEntry(BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>>::ReleaseEntry(BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::ReleaseRequest(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template void BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::ReleaseRequestList(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *&);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::ReleaseWriteCtrl();
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::ReleaseWriteCtrl();
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::ReleaseWriteCtrl();
template void BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::Remove(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template void BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::RemoveAll(void (*)(BSSimpleList<NiPointer<ImageSpaceModifierInstance>> *, void *), void *);
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>);
template void BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSResource::EntryDB<BSMaterialDB::DBTraits>::Reschedule(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> const &, unsigned int);
template void BSResource::EntryDB<BSTextureDB::DBTraits>::Reschedule(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> const &, unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>>::RescheduleEntry(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>>::RescheduleEntry(BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RescheduleEntry(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>, 1024>::RescheduleEntry(BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::ScheduleRequest(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template void BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::SetBlack(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *, bool);
template struct Emit<void (TESDataHandler::*)(bool), &TESDataHandler::SetClearingData>;
template struct Emit<void (BGSSaveLoadGame::*)(bool), &BGSSaveLoadGame::SetDeferInitForms>;
template void BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::SetLeftChild(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template struct Emit<bool (BGSSaveLoadGame::*)(bool), &BGSSaveLoadGame::SetLoadingSaveData>;
template struct Emit<void (TES::ParticleObjectCache::*)(TES::ParticleObjectCache *), &TES::ParticleObjectCache::SetNext>;
template void BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::LeftRight::SetOtherSide(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template void BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::RightLeft::SetOtherSide(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template void BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::SetParent(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template void BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest::SetPriority(unsigned int);
template void BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>, 1024>::StreamRequest::SetPriority(unsigned int);
template void BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::SetRed(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *, bool);
template void BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::SetRightChild(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template void BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess::SetRootPtr(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest **);
template bool BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::LeftRight::SetThisSide(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template void BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequestKey, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::RBTNodeAccess>::RightLeft::SetThisSide(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template struct Emit<bool (BGSSaveLoadGame::*)(bool), &BGSSaveLoadGame::SetThreadAllowChanges>;
template void BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest, 16384, 0>::Sync(BSIntToType<0>);
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest * BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::TableFind(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> const *);
template void BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::TableInsert(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template void BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::TableRemove(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template void BSTEventSource<CellAttachDetachEvent>::UnregisterSink(BSTEventSink<CellAttachDetachEvent> *);
template void BSTEventSource<LoadingStatusChanged::Event>::UnregisterSink(BSTEventSink<LoadingStatusChanged::Event> *);
template void BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::UnscheduleRequest(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>, 8192>::StreamRequest *);
template struct Emit<int (*)(int), &WorldToCellCoordInt>;
template struct Emit<unsigned __int64 (*)(volatile unsigned __int64 *, unsigned __int64, unsigned __int64), &_InterlockedCompareExchange>;
template struct Emit<__int64 (*)(__int64), &abs>;
template BSTArrayIterator<BSTEventSink<CellAttachDetachEvent> *> BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *> BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESObjectCELL *> BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<TESObjectCELL *> BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<BSDeferredDecal::BSDFDecal>> BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<CellAttachDetachEvent> *> BSTArray<BSTEventSink<CellAttachDetachEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *> BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<TESObjectCELL *> BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<TESObjectCELL *> BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiPointer<BSDeferredDecal::BSDFDecal>> BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::end();
template NiTexture * NiPointer<NiTexture>::getPtr() const;

#ifdef BETAVERSION
template void BSTArray<BSTEventSink<TACEvents::TACEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<TACEvents::TACEvent> *const &>(unsigned int, unsigned int, BSTEventSink<TACEvents::TACEvent> *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSFixedString const &)>(void (&)(unsigned int const &, BSFixedString const &), bool);
template FileLoadData && std::move<FileLoadData &>(FileLoadData &);
template BSTArray<BSTEventSink<TACEvents::TACEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<FileLoadData, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSTEventSink<TACEvents::TACEvent> *>::BSTArrayConstIterator(BSTEventSink<TACEvents::TACEvent> *const *);
template BSTArrayIterator<BSTEventSink<TACEvents::TACEvent> *>::BSTArrayIterator(BSTEventSink<TACEvents::TACEvent> **);
template BSTDefaultScrapScatterTable<unsigned int, BSFixedString>::BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, unsigned int>::BSTDefaultScrapScatterTable();
template BSTEventSource<TACEvents::TACEvent>::BSTEventSource();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScrapScatterTable<unsigned int, BSFixedString>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned int, BSFixedString>::BSTScatterTableDefaultKVStorage(unsigned int const &, BSFixedString const &);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, BSFixedString>::BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, unsigned int>::BSTScrapHashMap();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTArray<BSTEventSink<TACEvents::TACEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<FileLoadData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<TACEvents::TACEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<TACEvents::TACEvent> *>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<unsigned int, BSFixedString>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, unsigned int>::~BSTDefaultScrapScatterTable();
template BSTEventSink<BSSysMonFrameCaptured>::~BSTEventSink();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScrapScatterTable<unsigned int, BSFixedString>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned int, BSFixedString>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, unsigned int>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, BSFixedString>::~BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, unsigned int>::~BSTScrapHashMap();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template bool BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTArrayConstIterator<BSTEventSink<TACEvents::TACEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<TACEvents::TACEvent> *> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSTEventSink<TACEvents::TACEvent> *const & BSTArray<BSTEventSink<TACEvents::TACEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<TESWaterObject> & BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<NiPointer<BSTreeNode>, BSTreeNode *>;
template struct EmitConversion<NiPointer<NiLight>, NiLight *>;
template TESWaterObject * NiPointer<TESWaterObject>::operator->() const;
template BSTEventSink<TACEvents::TACEvent> *& BSTArrayIterator<BSTEventSink<TACEvents::TACEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<TACEvents::TACEvent> *> & BSTArrayIterator<BSTEventSink<TACEvents::TACEvent> *>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSContainer::ForEachResult TES::FilterRefsByRadius<FilterReferencesOfBaseObject<FindClosestReference>>::operator()(TESObjectREFR *) const;
template unsigned int BSTArray<BSTEventSink<TACEvents::TACEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<TACEvents::TACEvent> *const &);
template unsigned int BSTArray<FileLoadData, BSTArrayHeapAllocator>::Add(FileLoadData &&);
template unsigned int BSTArray<BSTEventSink<TACEvents::TACEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<FileLoadData, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template struct Emit<unsigned int (*)(unsigned short, unsigned int), &BSMAX>;
template struct Emit<short (*)(short, short), &BSMIN>;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template void BSTArray<BSTEventSink<TACEvents::TACEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<FileLoadData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, unsigned int const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<TACEvents::TACEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<FileLoadData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::End();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template FileLoadData const & BSTArray<FileLoadData, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<BSTreeNode> const & BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSFixedString const & BSTArray<BSFixedString, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScrapScatterTable<unsigned int, BSFixedString>>>::GetAt(unsigned int const &, BSFixedString &) const;
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSFixedString &, unsigned int &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::GetAt(BSFixedString const &, unsigned int &) const;
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template TESObjectCELL *const & NiTArray<TESObjectCELL *, NiTMallocInterface<TESObjectCELL *>>::GetAt(unsigned int) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, BSFixedString &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSFixedString &, unsigned int &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, unsigned int &) const;
template struct Emit<Sky::SKY_MODE (Sky::*)() const, &Sky::GetMode>;
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const *);
template struct Emit<NiNode * (Sky::*)() const, &Sky::GetRoot>;
template unsigned int NiTArray<TESObjectCELL *, NiTMallocInterface<TESObjectCELL *>>::GetSize() const;
template struct Emit<Sun * (Sky::*)() const, &Sky::GetSun>;
template struct Emit<float (Sky::*)() const, &Sky::GetWindAngle>;
template struct Emit<float (Sky::*)() const, &Sky::GetWindSpeed>;
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<FileLoadData, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::IsEmpty() const;
template bool BSSimpleList<TESRegion *>::IsInList(TESRegion *const &) const;
template void BSTArray<BSTEventSink<TACEvents::TACEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, unsigned int const &);
template void BSTEventSource<TACEvents::TACEvent>::Notify(TACEvents::TACEvent const &);
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BSFixedString>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, unsigned int>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSFixedString const & BSTScatterTableDefaultKVStorage<unsigned int, BSFixedString>::QValue() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<BSFixedString, unsigned int>::QValue() const;
template BSFixedString const & BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTEventSource<TACEvents::TACEvent>::RegisterSink(BSTEventSink<TACEvents::TACEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::RemoveAll();
template void BSTArray<BSTEventSink<TACEvents::TACEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScrapScatterTable<unsigned int, BSFixedString>>>::SetAt(unsigned int const &, BSFixedString const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::SetAt(BSFixedString const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, BSFixedString const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, unsigned int const &);
template struct Emit<void (Sky::*)(BGSLightingTemplate *), &Sky::SetExtLightingTemplate>;
template struct Emit<void (Sky::*)(bool), &Sky::SetHideSky>;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, BSFixedString>::SetValue(BSFixedString const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>::SetValue(BSFixedString const &);
template void BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTEventSource<TACEvents::TACEvent>::UnregisterSink(BSTEventSink<TACEvents::TACEvent> *);
template BSTArrayIterator<BSTEventSink<TACEvents::TACEvent> *> BSTArray<BSTEventSink<TACEvents::TACEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<TACEvents::TACEvent> *> BSTArray<BSTEventSink<TACEvents::TACEvent> *, BSTArrayHeapAllocator>::end();
template NiAVObject * NiPointer<NiAVObject>::getPtr() const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSMaterialDB::DBTraits::ArgsType(); }
void EmitCall2(void *p, GridCellArray & a0) { ::new (p) GridCellArray::AutoDisableQueuedCellAttachDetach(a0); }
void EmitCall3(void *p) { ::new (p) TES::ParticleObjectCache(); }
void EmitCall4(GridCellArray::AutoDisableQueuedCellAttachDetach *p) { p->GridCellArray::AutoDisableQueuedCellAttachDetach::~AutoDisableQueuedCellAttachDetach(); }
void EmitCall5(TES::ParticleObjectCache *p) { p->TES::ParticleObjectCache::~ParticleObjectCache(); }
#pragma inline_depth()
