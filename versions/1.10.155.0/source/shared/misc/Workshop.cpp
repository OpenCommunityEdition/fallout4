#include <float.h>
#include <intrin.h>
#include <math.h>
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/usereventdefines.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/uimessagedata.h"
#include "game/misc/main.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/query/collector/hknpallhitscollector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpanyhitcollector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpclosesthitcollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/ai/tescondition.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsnativeterminalform.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/enums.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/misc/workshop.h"
#include "shared/misc/workshop.local.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsnavmeshableobject.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/bgslocationreftype.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace Workshop { extern BSPointerHandle<TESObjectREFR> hPlacementItem; }
namespace Workshop { extern Workshop::PlacementStatusValue ExternalPlacementStatus; }
namespace Workshop { extern const TESForm *ppAssignmentCategoryActorValueFormsA[12]; }
namespace { extern SettingT<GameSettingCollection> fWorkshopExperienceBase; }
namespace { extern SettingT<GameSettingCollection> fWorkshopExperienceMax; }
namespace { extern SettingT<GameSettingCollection> fWorkshopExperienceMult; }
namespace Workshop { extern SettingT<INISettingCollection> fDropModeCastDist; }
namespace Workshop { extern SettingT<INISettingCollection> fPointInFrustumRadius; }
namespace PowerUtils { extern BGSDefaultObject PowerConnectionKeyword; }
namespace Workshop { extern BSPointerHandle<TESObjectREFR> hCurrentWorkshop; }
namespace Workshop { extern BSPointerHandle<TESObjectREFR> hFirstPowerConnection; }
namespace Workshop { extern BSPointerHandle<TESObjectREFR> hSnappedReference; }
namespace Workshop { extern SettingT<INISettingCollection> fItemRotationSpeed; }
namespace Workshop { extern bool bRotateOutsideUpdate; }
namespace Workshop { extern bool bSnapMode; }
namespace Workshop { extern float fItemZRotDelta; }
namespace Workshop { extern float fItemZRotation; }
namespace Workshop { extern unsigned int CurrentSnapCandidate; }
namespace Workshop { extern unsigned int SnapCandidateCount; }
namespace Workshop { extern BGSDefaultObject WorkshopAllowFreeBuild_DO; }
namespace Workshop { bool CanStoreRef(TESObjectREFR &arRef); }
namespace Workshop { extern SettingT<GameSettingCollection> sWorkshopStoreItemPrompt; }
namespace Workshop { extern SettingT<GameSettingCollection> sWorkshopWire; }
namespace Workshop { bool IsWorkshopItem(const TESObjectREFR &arRefr); }
namespace Workshop { bool WorkshopCanCreateRef(const TESObjectREFR *apWorkshop, const TESObjectREFR &arRef); }
namespace Workshop { bool ItemNeedsRepair(const TESObjectREFR *apItem); }
namespace Workshop { extern BGSDefaultObject WorkshopItemKeyword; }
namespace Workshop { extern BSPointerHandle<TESObjectREFR> hLastWorkshop; }
namespace Workshop { extern bool bEnabled; }
namespace Workshop { extern SettingT<INISettingCollection> uWorkshopBudgetDrawCount; }
namespace Workshop { extern SettingT<INISettingCollection> uWorkshopBudgetTriangleCount; }
namespace Workshop { namespace Budget { extern unsigned int DrawCount; } }
namespace Workshop { namespace Budget { extern unsigned int MaxDraws; } }
namespace Workshop { namespace Budget { extern unsigned int MaxTriangles; } }
namespace Workshop { namespace Budget { extern unsigned int TriangleCount; } }
namespace Workshop { bool WorkshopCanSelectRef(const TESObjectREFR &arRef); }
namespace Workshop { extern BSPointerHandle<TESObjectREFR> hSharedWorkshopContainer; }
namespace Workshop { void RefillSharedWorkshopContainer(); }
namespace Workshop { extern BSReadWriteLock RecalculateResourcesALock; }
namespace Workshop { extern BSTArray<BSPointerHandle<TESObjectREFR>> RecalculateResourcesA; }
namespace Workshop { extern SettingT<INISettingCollection> fRecalculateResourcesMaxTime; }
namespace Workshop { extern float RecalculateResourcesTimer; }
namespace Workshop { bool IsInventoryItem(const TESObjectREFR &arRefr); }
namespace Workshop { bool IsReferenceWithinBuildableArea(const TESObjectREFR &arWorkshop, const TESObjectREFR &arRef); }
namespace Workshop { bool WorkshopCanScrapRef(const TESObjectREFR &arRef, bool aIgnoreInventory); }
namespace Workshop { Actor *GetAshpileActor(TESObjectREFR *apItem); }
namespace Workshop { const Actor *IsTurret(const TESObjectREFR *apItem); }
namespace Workshop { extern bool PerformBedChecksG; }
namespace Workshop { void RecalculateResources(TESObjectREFR &arWorkshop); }
namespace Workshop { extern BSTSmartPointer<BSInputEnableLayer> spInputLayer; }
namespace Workshop { BGSConstructibleObject *GetRecipe(unsigned int aFormID); }
namespace Workshop { unsigned int GetStoredItemCount(const TESForm &arItem); }
namespace Workshop { extern BSTArray<Workshop::MovingStackedItem> MovingStackedItemsA; }
namespace Workshop { Workshop::WorkshopMenuNode *GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int &auiColumn); }
namespace Workshop { bool CanScrapPlacementRef(bool aExcludeSelectableItems); }
namespace Workshop { bool GetAvailableCount(unsigned int &auiTotalAvailable, unsigned int auiRow, unsigned int auiColumn); }
namespace Workshop { extern Workshop::PlacementItemData CurrentPlacementItemData; }
namespace Workshop { extern bool bEditMode; }
namespace Workshop { extern unsigned short uiCurrentRow; }
namespace Workshop { void ChangeVATSShaderBasedOnNewSelection(TESObjectCELL *apCell); }
namespace Workshop { void CreateNewReference(const Workshop::ContextData &arContext, bool abWire); }
namespace Workshop { void ClearItemRecipeMaps(); }
namespace Workshop { extern bool bMenuModeFlag; }
namespace Workshop { extern float BuildTimer; }
namespace Workshop { extern bool bConfirmingExit; }
namespace Workshop { extern bool bCurrentItemFloating; }
namespace Workshop { extern bool bCurrentItemIntersecting; }
namespace Workshop { extern bool bAllAttachedSplinesValid; }
extern BGSDefaultObject WorkshopEditorPowerGridKeywordObject;
namespace Workshop { extern WorkshopMenuNode RootNode; }
extern BGSDefaultObject WorkshopStackedItemParentObject;
namespace Workshop { void ProcessResourceRecalculations(); }
extern TESObjectSTAT *pSplineEndpointMarker;
extern SettingT<GameSettingCollection> sWireDisplayName;
namespace Workshop { extern bool ExitSignaled; }
namespace Workshop { extern bool AllowReentryOnExit; }
namespace Workshop { extern NiPoint3 PlacementItemTranslLS; }
namespace Workshop { extern bool ExpandActiveEditRequested; }
namespace { void ComputeBodyTransf(NiAVObject *, const NiTransform &, const bhkNPCollisionObject &, hkTransformf &); }
namespace TerminalUtils { BGSKeyword *GetTerminalLinkKeyword(const TESObjectREFR &); }
namespace Workshop { bool IsResourceObject(TESObjectREFR &); }
namespace Workshop { extern SettingT<GameSettingCollection> fWorkshopBuildResourceTimer; }
namespace Workshop { extern SettingT<GameSettingCollection> fWorkshopBuildBaseTimer; }
extern BGSDefaultObject WorkshopStacksWhenSnappedAV;
namespace TESHavokUtilities { TESObjectREFR *FindBodyIdRef(const hknpBSWorld &, hknpBodyId); }
namespace Workshop { float GetRestrictedBuildRadius(TESObjectREFR &); }
namespace Workshop { extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlacementItem; }
namespace Workshop { extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSharedWorkshopContainer; }
namespace Workshop { bool IsWorkshopItem(const TESObjectREFR &); }
namespace Workshop { bool IsMovingStackedItem(TESObjectREFR &); }
namespace Workshop { extern BGSDefaultObject WorkshopBlockInteractionKeyword; }
namespace Workshop { extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSnappedReference; }
namespace Workshop { void InitItemRecipeMaps(); }
extern BGSDefaultObject WorkshopNoScrapKeyword_DO;
namespace Workshop { unsigned int AdjustScrapComponentCount(TESBoundObject *, const TESForm &, unsigned int); }
namespace Workshop { extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentPowerConnection; }
namespace MainStatus { void RegisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace MainStatus { void UnregisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace Workshop { void HandleTurretLifeStateChange(TESObjectREFR &); }
namespace Workshop { extern SettingT<INISettingCollection> fItemHoldDistantSpeed; }
namespace Workshop { bool CheckFreeMovePosition(const ContextData &); }
namespace Workshop { WorkshopMenuNode *GetSelectedWorkshopMenuNode(unsigned int, unsigned int &); }
namespace Workshop { extern bool bActiveEdit; }
extern BGSDefaultObject WorkshopIconWire;
extern BGSDefaultObject WorkshopPopulation_DO;
extern BGSDefaultObject WorkshopHappiness_DO;
extern BGSDefaultObject WorkshopRatingHappinessTarget_DO;
namespace Workshop { BGSConstructibleObject *GetRecipe(unsigned int); }
extern BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AllWorkshopsA;
namespace Workshop { void StartWorkshop(TESObjectREFR *); }
extern Workshop::WorkshopReferenceEventSink kReferenceEventSink;
namespace TESObjectREFR_Events { void RegisterForOpenCloseEvent(BSTEventSink<TESOpenCloseEvent> *); }
namespace TESObjectREFR_Events { void RegisterForDestructionStageChanged(BSTEventSink<TESDestructionStageChangedEvent> *); }
namespace TESHarvestEvent { void RegisterSink(BSTEventSink<ItemHarvested> *); }
namespace LocationLinked { void RegisterSink(BSTEventSink<Event> *); }
namespace Bleedout { void RegisterSink(BSTEventSink<Event> *); }
namespace Workshop { extern BGSDefaultObject WorkshopHideHappinessBarAVObject; }
namespace { bool HasSnapPoints(const TESObjectREFR *apRefr); }
namespace SplineUtils { void AddPowerLink(TESObjectREFR &arParent, TESObjectREFR &arChild, unsigned int aLinkType); }
namespace SplineUtils { float GetSplineSlack(float afLengthSquared); }
namespace SplineUtils { void RebuildBendableSpline(TESObjectREFR &arSpline, bool aCreatePhysics, NiAVObject *apChildNode); }
namespace SplineUtils { bool GetLinkTypeForSnapPoint(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> &arSnapPoint, unsigned int &arLinkType); }
namespace SplineUtils { bool SnapPointMatchesLinkType(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> &arSnapPoint, unsigned int aLinkType); }
namespace SplineUtils { void GetSplineSnapPointLocation(const TESObjectREFR &arRefr, unsigned int aLinkType, NiPoint3 &arSnapLocationWS); }
namespace SplineUtils { bool GetClosestConnectionType(TESObjectREFR *apRef, const NiPoint3 &arContactPoint, unsigned int aPreviousLinkType, unsigned int &arLinkType, bool &arHasLinks); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
namespace SplineUtils { bool GetLinkTypes(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefrA, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefrB, unsigned int &arLinkTypeA, unsigned int &arLinkTypeB); }
namespace SplineUtils { bool HasSplineBetweenReferences(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefrA, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefrB, unsigned int aCheckLinkType); }
namespace SplineUtils { void GetEndPointsForSpline(const TESObjectREFR &arSpline, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arhSplineAttachPoint0, unsigned int &arLinkType0, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arhSplineAttachPoint1, unsigned int &arLinkType1); }
namespace Workshop { bool CheckSplineIntersections(const ContextData &arContext, TESObjectREFR &arSpline, TESObjectREFR *apEndpoint0, TESObjectREFR *apEndpoint1); }
namespace Workshop { bool IsSplineValid(const TESObjectREFR *apSpline); }
namespace SplineUtils { bool UpdateSpline(const Workshop::ContextData *apContext, TESObjectREFR &arSpline); }
namespace SplineUtils { bool UpdateSpline(const Workshop::ContextData *apContext, TESObjectREFR &arSpline, TESObjectREFR &arEndpoint0, unsigned int aLinkType0, TESObjectREFR &arEndpoint1, unsigned int aLinkType1); }
namespace Workshop { TESObjectREFR *GetWorkshop(TESObjectREFR &arRefr); }
namespace SplineUtils { void ConnectSpline(TESObjectREFR &arEndpoint0, unsigned int aLinkType0, TESObjectREFR &arEndpoint1, unsigned int aLinkType1, TESObjectREFR &arSpline); }
namespace SplineUtils { void DisconnectSpline(TESObjectREFR &arSpline); }
namespace PowerUtils { extern const BSFixedString SendPoweredOnC; }
namespace PowerUtils { extern const BSFixedString SendPoweredOffC; }
namespace PowerUtils { extern BGSDefaultObject WorkshopStartPoweredOnObject; }
namespace PowerUtils { extern BGSDefaultObject WorkshopStartPoweredOffObject; }
namespace PowerUtils { void SetInitialState(TESObjectREFR &arRefr, bool aPowered); }
extern BGSDefaultObject CanBePowered;
extern BGSDefaultObject CanBePoweredAV;
namespace PowerUtils { bool ItemCanBePowered(const TESObjectREFR &arRefr); }
namespace PowerUtils { bool ItemIsPowerConnection(const TESObjectREFR &arRefr); }
namespace PowerUtils { bool ItemGeneratesPower(const TESObjectREFR &arRefr); }
namespace PowerUtils { bool ItemRadiatesPower(const TESObjectREFR &arRefr); }
namespace PowerUtils { bool TransmitsPowerWhenSnapped(const TESObjectREFR &arItem); }
namespace PowerUtils { bool ItemIsPowerReceiver(const TESObjectREFR &arRefr); }
namespace Workshop { bool ItemNeedsRepair(const TESObjectREFR *apRefr); }
namespace PowerUtils { LOGIC_OPERATION_VALUE GetLogicOperation(TESObjectREFR *apRefr); }
namespace PowerUtils { bool IsConnectedToOutput(TESObjectREFR &arLogicGate, TESObjectREFR &arChild); }
namespace PowerUtils { TESObjectREFR *GetPoweredItemReference(unsigned int auiFormID); }
namespace Workshop { bool IsPowered(TESObjectREFR &arRefr); }
extern BGSSaveLoadGame *pSaveLoadGame;
extern BGSSaveLoadGame * pSaveLoadGame;
namespace PowerUtils { bool IsWithinRadiatorRange(TESObjectREFR &arRadiator, TESObjectREFR &arRefr); }
namespace PowerUtils { bool ItemInterruptsPower(TESObjectREFR &arRefr); }
namespace PowerUtils { void UpdatePowerOnItems(const BSTScrapSet<TESObjectREFR *> &arPowerItemBeforeSet, const BSTScrapSet<TESObjectREFR *> &arPowerItemAfterSet, TESObjectREFR *apActionRef); }
namespace PowerUtils { void UpdateReferencePower(TESObjectREFR &arReference, bool abDeactivated); }
namespace PowerUtils { void ConnectToRadiator(TESObjectREFR &arPowerRadiator, TESObjectREFR &arReceiver, Workshop::ExtraData &arExtra); }
namespace Workshop { void SetIsWorkshopItem(TESObjectREFR &arRefr, bool abValue, TESObjectREFR *apWorkshop); }
namespace PowerUtils { void MakeConnectionsForRadiator(TESObjectREFR &arPowerRadiator, const BSTScrapSet<TESObjectREFR *> &arPotentiallyPoweredSet, Workshop::ExtraData &arExtra); }
namespace PowerUtils { void GatherPotentialConnectionsAroundRadiator(TESObjectREFR &arPowerRadiator, BSTScrapSet<TESObjectREFR *> &arConnectionSet); }
namespace PowerUtils { void UpdateMovingWirelessItem(TESObjectREFR &arItem, Workshop::ExtraData &arExtra); }
namespace PowerUtils { unsigned int CheckLogicGate(LOGIC_OPERATION_VALUE aOp, unsigned int aInputCount, unsigned int aPoweredCount); }
namespace PowerUtils { bool CheckConnectionType(unsigned int aProposedLinkType, unsigned int aPreviousLinkType); }
namespace Workshop { namespace Budget { float GetFraction(); } }
namespace Workshop { void CollectLinkedWorkshopContainers(BSScrapArray<NiPointer<TESObjectREFR> > &arOutContainersA, bool aSkipPlayer); }
namespace Workshop { void CalculatePowerRating(const TESObjectREFR &arWorkshop); }
namespace Workshop { bool WorkshopCanShowRecipe(BGSConstructibleObject *apRecipe, BGSKeyword *apFilter); }
namespace Workshop { void GetWorkshopContainer(TESObjectREFR &arWorkShop, NiPointer<TESObjectREFR> &arspOutWorkshopCont); }
namespace Workshop { extern BGSDefaultObject WorkshopContainerLinkKeyword; }
namespace Workshop { void EnumerateLoadedWorkshops(BSTObjectArena<TESObjectREFR *> &arOUTWorkshopsA); }
namespace Workshop { bool IsWorkshopActi(const TESObjectREFR &arRefr); }
namespace Workshop { TESObjectREFR *FindNearestValidWorkshop(const TESObjectREFR &arRef); }
namespace Workshop { void FindAndRemoveHolotapeFromTerminal(TESObjectREFR &arRef); }
namespace Workshop { extern BGSDefaultObject WorkshopSplineObject; }
namespace Workshop { extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentWorkshop; }
extern TESObjectSTAT * pSplineEndpointMarker;
namespace Workshop { bool CheckSplineConnectionDistance(const TESObjectREFR &arRefr1, const TESObjectREFR &arRefr2); }
namespace Workshop { void HighlightPowerConnections(TESObjectCELL *apCell); }
namespace { void SetHightlightedItem(NiAVObject *apObject); }
namespace Workshop { extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFirstPowerConnection; }
namespace Workshop { void HighlightAssignedReferences(Actor &arOwnerActor); }
namespace Workshop { Workshop::AssignmentCategory GetAssignmentCategoryForActor(TESObjectREFR &arActor); }
namespace Workshop { extern BGSDefaultObject WorkshopResourceProvisionerAVObject; }
namespace Workshop { extern const TESForm * ppAssignmentCategoryActorValueFormsA[]; }
namespace Workshop { namespace { extern BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CreatedPhysicsA; } }
namespace Workshop { namespace { void RemovePhysicsForScrappableWorkshopReferences(); } }
namespace Workshop { void CopyLinkedContainerContents(TESObjectREFR &arRefr); }
namespace Workshop { TESObjectREFR *FindNearbyWorkshop(Workshop::StartWorkshopStatus &arStatus); }
namespace Workshop { void DestroyItem(const Workshop::ContextData &arContext, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > &arspRefr, bool aPreExisting, bool aRemovingAttachedWire, bool aBatch); }
namespace Workshop { void ScrapAll(unsigned int &arScrapped, unsigned int &arStored); }
namespace Workshop { void ScrapReference(const Workshop::ContextData &arContext, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > &arspScrapRef, BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> *apRewardsA); }
namespace Workshop { extern BGSDefaultObject WorkshopKeyword; }
namespace Workshop { unsigned int GetObjectCount(const TESForm &apForm); }
namespace Workshop { BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetMapMarkerFromWorkshop(const TESObjectREFR &arRefr); }
extern BGSDefaultObject MapMarkerRefType_DO;

SettingT<GameSettingCollection> sWorkshopMenuBuildText("sWorkshopMenuBuildText", "BUILD WITH");
SettingT<GameSettingCollection> sWorkshopMenuRepairText("sWorkshopMenuRepairText", "REPAIR WITH");
SettingT<GameSettingCollection> sWorkshopMenuComponentsText("sWorkshopMenuComponentsText", "COMPONENTS");
SettingT<GameSettingCollection> sWorkshopMenuScrapText("sWorkshopMenuScrapText", "SCRAP FOR");
SettingT<GameSettingCollection> sWorkshopMenuLogicText("sWorkshopMenuLogicText", "LOGIC GATE");
SettingT<GameSettingCollection> sWireDisplayName("sWireDisplayName", "Wire");
SettingT<GameSettingCollection> sIn("sIn", "In");
SettingT<GameSettingCollection> sOut("sOut", "Out");
SettingT<INISettingCollection> fCreatedScrapplePhysicsRadius("fCreatedScrapplePhysicsRadius:Havok", 64.0f);
SettingT<INISettingCollection> uWorkshopLogicGateLoopFailsafe("uWorkshopLogicGateLoopFailsafe:Workshop", 100u);
SettingT<INISettingCollection> uWorkshopSnapTargetOnlyThreshold("uWorkshopSnapTargetOnlyThreshold:Workshop", 75u);

BGSDefaultObject WorkshopArmorRackKeyword_DO("WorkshopArmorRackKeyword_DO", 4,
    "Workshop actors with this keyword are Armor Racks/Mannequins.");

BGSDefaultObject WorkshopAcousticSpaceKeyword_DO("WorkshopAcousticSpaceKeyword_DO", 4, "Keyword applied to AcousticSpace linked refs.");

BGSDefaultObject WorkshopAcousticSpaceAV_DO("WorkshopAcousticSpaceAV_DO", 98,
    "Actor Value used to indicate a workshop piece should create an Acoustic Space ref when placed.");

BGSDefaultObject WorkshopAcousticSpace_DO("WorkshopAcousticSpace_DO", 19,
    "Acoustic Space to place when workshop pieces indicate they should create one.");

namespace Workshop {

SettingT<GameSettingCollection> fWorkshopRepairComponentMult("fWorkshopRepairComponentMult", 0.1f);

bool IsDeadActor(const TESObjectREFR *apItem) {
    bool result = apItem && (apItem->GetFormTypeAsChar() == ACHR_ID ? apItem : 0) && const_cast<TESObjectREFR *>(apItem)->IsDead(true)
        && !IsTurret(apItem) && !apItem->QExtra().HasAlias() && !const_cast<TESObjectREFR *>(apItem)->HasAliasedObject();
    if (!result && apItem)
        result = GetAshpileActor(const_cast<TESObjectREFR *>(apItem)) != 0;
    return result;
}

BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> UpdatePositionItemsA;
BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> UpdatePositionAndMakeStaticItemsA;

void GetEmbeddedNavmesh(TESObjectREFR *apRef, BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &arspOUTEmbeddedNavmesh) {
    if (apRef && apRef->GetObjectReference()) {
        BGSNavmeshableObject *pAsNavmeshableObject = BGSNavmeshableObject::GetAsNavmeshableObject(apRef->GetObjectReference());
        if (pAsNavmeshableObject)
            pAsNavmeshableObject->GetEmbeddedNavmesh(arspOUTEmbeddedNavmesh);
    }
}

}  // namespace Workshop

BGSDefaultObject WorkshopStackedItemParentObject("WorkshopStackedItemParentObject", 4,
    "Items that are stacked on other items are linked with this keyword.");

namespace {

SettingT<GameSettingCollection> fWorkshopExperienceMult("fWorkshopExperienceMult", 0.5f);
SettingT<GameSettingCollection> fWorkshopExperienceBase("fWorkshopExperienceBase", 0.0f);
SettingT<GameSettingCollection> fWorkshopExperienceMax("fWorkshopExperienceMax", 200.0f);

void RewardWorkshopExperience(BGSConstructibleObject &arObject) {
    float fxp = fWorkshopExperienceMult.Float();
    float fBase = fWorkshopExperienceBase.Float();
    float fExperience = floorf(TESValueForm::GetFormValue(&arObject, 0) * fxp + fBase);
    float fReward = 0.0f;
    if (fExperience >= 0.0f)
        fReward = fExperience;
    float fCap = fWorkshopExperienceMax.Float();
    if (fReward >= fCap)
        fReward = fCap;
    pPlayer->RewardExperience(fReward, false, 0, 0);
}

void RemoveHavok(TESObjectREFR &arRefr, bool aDeleting) {
    bhkWorld::RemoveObjects(arRefr.Get3D(), true, aDeleting);
}

SettingT<INISettingCollection> fWireConnectEffectColorR("fWireConnectEffectColorR:Workshop", 0.8f);
SettingT<INISettingCollection> fWireConnectEffectColorG("fWireConnectEffectColorG:Workshop", 0.8f);
SettingT<INISettingCollection> fWireConnectEffectColorB("fWireConnectEffectColorB:Workshop", 0.9f);

bool IsValidSnapPoint(const BSTSmartPointer<BSConnectPoint::Parent> &arspItemConnectPoint) {
    static const BSFixedString parentNameStr("WorkshopConnectPoints");

    return arspItemConnectPoint != nullptr &&
           arspItemConnectPoint->QName() != FixedStrings::strOriginPointString &&
           arspItemConnectPoint->QName() != FixedStrings::strRotationPointString &&
           arspItemConnectPoint->QName() != FixedStrings::strSinkMaxPointString &&
           arspItemConnectPoint->QName() != FixedStrings::strForwardCastPointString &&
           arspItemConnectPoint->QName() != FixedStrings::strWorkshopSnapPointString &&
           arspItemConnectPoint->QName() != FixedStrings::strAttachLight &&
           arspItemConnectPoint->QParent() == parentNameStr;
}

BGSDefaultObject WorkshopAlwaysShowIcon("WorkshopAlwaysShowIcon", 4,
    "Icon should be shown even if it doesn't pass conditions, goes on Recipe/Constructable object");

SettingT<INISettingCollection> bWorkshopForceGreenDefaultShader("bWorkshopForceGreenDefaultShader:Workshop", false);
SettingT<INISettingCollection> bWorkshopShaderOutlineByDefault("bWorkshopShaderOutlineByDefault:Workshop", true);
SettingT<INISettingCollection> fWorkshopShaderOutlineBurstAmount("fWorkshopShaderOutlineBurstAmount:Workshop", -2.0f);
SettingT<INISettingCollection> fWorkshopShaderSolidBurstAmount("fWorkshopShaderSolidBurstAmount:Workshop", 0.0f);

void ClearHighlightedItem() {
    VatsEffectControl::Disable(true);
}

SettingT<INISettingCollection> fWorkshopDropProxyMaxZDelta("fWorkshopDropProxyMaxZDelta:Workshop", 1.0f);

void ComputeBodyTransf(const NiTransform &arCurTransf, const bhkNPCollisionObject &arBody, hkTransformf &arBodyTransfOUT) {
    TESObjectREFR *pReferenceFor3D = TESObjectREFR::FindReferenceFor3D(arBody.GetSceneGraphObject());
    if (pReferenceFor3D)
        ComputeBodyTransf(pReferenceFor3D->Get3D(), arCurTransf, arBody, arBodyTransfOUT);
}

bool ConnectPointNamesMatch(const BSFixedString *apParentName, const BSFixedString *apChildName) {
    bool bresult = false;

    if (apParentName && apChildName) {
        const char *pparentName = *apParentName;
        const char *pchildName = *apChildName;

        const char *pparentsuffix = BSstristr(pparentName, "-Dif2");
        const char *pchildsuffix = BSstristr(pchildName, "-Dif2");
        if (!pparentsuffix)
            pparentsuffix = BSstristr(pparentName, "-Dif");
        if (!pchildsuffix)
            pchildsuffix = BSstristr(pchildName, "-Dif");

        if (pparentsuffix || pchildsuffix) {
            unsigned int uiparentPreSuffixLength = pparentsuffix ? pparentsuffix - pparentName : BSstrlen(pparentName);
            unsigned int uichildPreSuffixLength = pchildsuffix ? pchildsuffix - pchildName : BSstrlen(pchildName);

            // The same variant does not connect to itself.
            if (BSstrcmp(pparentName, pchildName) != 0) {
                if (pparentsuffix)
                    bresult = BSstrncmp(pparentName, pchildName, uiparentPreSuffixLength) == 0 && uiparentPreSuffixLength == uichildPreSuffixLength;
                else
                    bresult = BSstrncmp(pchildName, pparentName, uichildPreSuffixLength) == 0 && uiparentPreSuffixLength == uichildPreSuffixLength;
            }
        } else {
            bresult = BSstrcmp(pparentName, pchildName) == 0;
        }
    }
    return bresult;
}

template <class Functor>
void ForEachConnectPoint(const TESObjectREFR *apReference, const Functor &arVisitor, bool abParents = true,
                         const BSFixedString *apParentNameFilter = nullptr) {
    NiAVObject *p3D = apReference ? apReference->Get3D() : nullptr;
    if (p3D) {
        if (!abParents) {
            const BSConnectPoint::Parents *pconPoints = BSConnectPoint::Parents::Find(p3D);
            if (pconPoints) {
                pconPoints->ForEach([&](const BSTSmartPointer<BSConnectPoint::Parent> &it) -> BSContainer::ForEachResult {
                    BSContainer::ForEachResult eresult = BSContainer::Continue;
                    if (it->QName() == FixedStrings::strWorkshopSnapPointString)
                        eresult = arVisitor(it);
                    return eresult;
                });
            }
        } else {
            const BSConnectPoint::Parents *pconParents = BSConnectPoint::Parents::Find(p3D);
            if (pconParents) {
                static const BSFixedString parentNameStr("WorkshopConnectPoints");
                pconParents->ForEach([&](const BSTSmartPointer<BSConnectPoint::Parent> &it) -> BSContainer::ForEachResult {
                    BSContainer::ForEachResult eresult = BSContainer::Continue;
                    if (apParentNameFilter && it->QParent() == parentNameStr && ConnectPointNamesMatch(apParentNameFilter, &it->QName()) ||
                        !apParentNameFilter)
                        eresult = arVisitor(it);
                    return eresult;
                });
            }
        }
    }
}

SnappedReferencePointStatus::SnappedReferencePointStatus() : Status(SRPS_COUNT) {}

bool HasSnapPoints(const TESObjectREFR *apRefr) {
    bool bresult = false;

    ForEachConnectPoint(apRefr, [&](const BSTSmartPointer<BSConnectPoint::Parent> &arspPoint) -> BSContainer::ForEachResult {
        bresult = IsValidSnapPoint(arspPoint);
        return bresult ? BSContainer::Stop : BSContainer::Continue;
    });
    return bresult;
}

SettingT<INISettingCollection> fWorkshopItemWouldBeSnappedDistance("fWorkshopItemWouldBeSnappedDistance:Workshop", 8.0f);

const char *GetFilterDisplayString(const BGSKeyword *apKeyword) {
    if (apKeyword)
        return TESFullName::GetFullName(apKeyword);
    return "Misc";
}

TESBoundObject *GetBaseObject(const TESObjectREFR &arRef) {
    if (arRef.GetFormTypeAsChar() == 65 ? &arRef : 0)
        return arRef.GetOriginalObjectReference();
    return arRef.GetObjectReference();
}

}  // namespace

SettingT<GameSettingCollection> fWorkshopWireMaxLength("fWorkshopWireMaxLength", 1100.0f);
SettingT<INISettingCollection> fWorkshopSplineMinSlack("fWorkshopSplineMinSlack:Workshop", 0.05f);
SettingT<INISettingCollection> fWorkshopSplineMaxSlack("fWorkshopSplineMaxSlack:Workshop", 0.15f);

namespace SplineUtils {

void AddPowerLink(TESObjectREFR &arParent, TESObjectREFR &arChild, unsigned int aLinkType) {
    arParent.QExtra().AddPowerLink(arChild, aLinkType);
    arParent.AddChange(CHANGE_REFR_EXTRA_WORKSHOP);
}

float GetSplineSlack(float afLengthSquared) {
    float fwireLength = fWorkshopWireMaxLength;
    float fmaxLength = fwireLength * fwireLength;
    float fcurrentLength = BSMIN(afLengthSquared, fmaxLength);
    float fmult = fmaxLength != 0.0f ? 1.0f - (fmaxLength - fcurrentLength) / fmaxLength : 1.0f;
    return static_cast<float>(fWorkshopSplineMinSlack) +
           (static_cast<float>(fWorkshopSplineMaxSlack) - static_cast<float>(fWorkshopSplineMinSlack)) * fmult;
}

void RebuildBendableSpline(TESObjectREFR &arSpline, bool aCreatePhysics, NiAVObject *apChildNode) {
    TaskQueueInterface::GetInstance()->QueueRebuildBendableSpline(arSpline, aCreatePhysics, apChildNode);
}

FindOtherEndpointFunc::FindOtherEndpointFunc(BSPointerHandle<TESObjectREFR> ahRef)
    : hRef(ahRef), hFoundRef(BSPointerHandle<TESObjectREFR>::hNull), FoundLinkType(0) {}

BSContainer::ForEachResult FindOtherEndpointFunc::operator()(BSPointerHandle<TESObjectREFR> ahRef, unsigned int aLinkType) {
    if (ahRef != hRef) {
        hFoundRef = ahRef;
        FoundLinkType = aLinkType;
    }
    return hFoundRef == BSPointerHandle<TESObjectREFR>::hNull ? BSContainer::Continue : BSContainer::Stop;
}

bool GetLinkTypeForSnapPoint(const BSTSmartPointer<BSConnectPoint::Parent> &arSnapPoint, unsigned int &arLinkType) {
    arLinkType = arSnapPoint->QName() == FixedStrings::strWorkshopPowerInputString ? 1 :
                 arSnapPoint->QName() == FixedStrings::strWorkshopPowerOutputString ? 2 : 0;
    return arLinkType != 0 || arSnapPoint->QName() == FixedStrings::strWorkshopSnapPointString;
}

bool SnapPointMatchesLinkType(const BSTSmartPointer<BSConnectPoint::Parent> &arSnapPoint, unsigned int aLinkType) {
    unsigned int snapPointLinkType = 0;
    bool isWireSnap = GetLinkTypeForSnapPoint(arSnapPoint, snapPointLinkType);
    return isWireSnap && snapPointLinkType == aLinkType;
}

void GetSplineSnapPointLocation(const TESObjectREFR &arRefr, unsigned int aLinkType, NiPoint3 &arSnapLocationWS) {
    arSnapLocationWS = arRefr.GetLocationOnReference();
    NiAVObject *p3d = arRefr.Get3D();
    if (p3d) {
        NiTransform transf;
        arRefr.GetTransform(transf);
        ForEachConnectPoint(&arRefr, [&](const BSTSmartPointer<BSConnectPoint::Parent> &snapPoint) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult result = BSContainer::Continue;
            if (SnapPointMatchesLinkType(snapPoint, aLinkType)) {
                NiNode *proot = p3d->IsNode();
                if (arRefr.IsActor() && proot) {
                    NiNode *pparent = snapPoint->FindParent(proot, snapPoint->QParent(), nullptr);
                    if (pparent)
                    arSnapLocationWS = pparent->GetWorldTransform() * snapPoint->QPos();
                } else {
                    arSnapLocationWS = transf * snapPoint->QPos();
                }
                result = BSContainer::Stop;
            }
            return result;
        });
    }
}

bool GetClosestConnectionType(TESObjectREFR *apRef, const NiPoint3 &arContactPoint, unsigned int aPreviousLinkType, unsigned int &arLinkType,
                              bool &arHasLinks) {
    bool found = false;
    NiAVObject *p3d = apRef ? apRef->Get3D() : nullptr;
    if (p3d) {
        NiTransform transf;
        apRef->GetTransform(transf);
        float closest = FLT_MAX;
        ForEachConnectPoint(apRef, [&](const BSTSmartPointer<BSConnectPoint::Parent> &snapPoint) -> BSContainer::ForEachResult {
            unsigned int linkType = 0;
            if (GetLinkTypeForSnapPoint(snapPoint, linkType)) {
                arHasLinks = true;

                NiPoint3 snapLocationWS;
                NiNode *proot = p3d->IsNode();
                if (apRef->IsActor() && proot) {
                    NiNode *pparent = snapPoint->FindParent(proot, snapPoint->QParent(), nullptr);
                    if (pparent)
                        snapLocationWS = pparent->GetWorldTransform() * snapPoint->QPos();
                } else {
                    snapLocationWS = transf * snapPoint->QPos();
                }

                NiPoint3 delta = arContactPoint - snapLocationWS;
                float distance = delta.SqrLength();
                if (distance < closest && PowerUtils::CheckConnectionType(linkType, aPreviousLinkType)) {
                    found = true;
                    arLinkType = linkType;
                    closest = distance;
                }
            }
            return BSContainer::Continue;
        });
    }
    return found;
}

GatherDirectlyConnectedSplines::GatherDirectlyConnectedSplines() {}

BSContainer::ForEachResult GatherDirectlyConnectedSplines::operator()(BSPointerHandle<TESObjectREFR> ahSplineRef, unsigned int) {
    TESObjectREFRPtr spwireSpline(ahSplineRef);
    if (spwireSpline)
        SplineA.Add(ahSplineRef);
    return BSContainer::Continue;
}

bool GetLinkTypes(BSPointerHandle<TESObjectREFR> ahRefrA, BSPointerHandle<TESObjectREFR> ahRefrB, unsigned int &arLinkTypeA,
                  unsigned int &arLinkTypeB) {
    bool connected = false;
    TESObjectREFRPtr sprefrA(ahRefrA);
    if (sprefrA) {
        sprefrA->QExtra().ForEachPowerLink([&](BSPointerHandle<TESObjectREFR> ahLink, unsigned int aLinkType) -> BSContainer::ForEachResult {
            TESObjectREFRPtr splinkRef(ahLink);
            if (splinkRef && splinkRef->IsSpline()) {
                FindOtherEndpointFunc wireEndFunc(ahRefrA);
                splinkRef->QExtra().ForEachPowerLink(wireEndFunc);
                if (wireEndFunc.hFoundRef == ahRefrB) {
                    arLinkTypeA = aLinkType;
                    arLinkTypeB = wireEndFunc.FoundLinkType;
                    connected = true;
                }
            }
            return connected ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return connected;
}

bool HasSplineBetweenReferences(BSPointerHandle<TESObjectREFR> ahRefrA, BSPointerHandle<TESObjectREFR> ahRefrB,
                                unsigned int aCheckLinkType) {
    unsigned int linkTypeA = 0;
    unsigned int linkTypeB = 0;
    bool result = false;
    if (GetLinkTypes(ahRefrA, ahRefrB, linkTypeA, linkTypeB))
        result = aCheckLinkType == 0 || linkTypeA == aCheckLinkType;
    return result;
}

void GetEndPointsForSpline(const TESObjectREFR &arSpline, BSPointerHandle<TESObjectREFR> &arhSplineAttachPoint0, unsigned int &arLinkType0,
                           BSPointerHandle<TESObjectREFR> &arhSplineAttachPoint1, unsigned int &arLinkType1) {
    arhSplineAttachPoint1 = BSPointerHandle<TESObjectREFR>::hNull;
    arhSplineAttachPoint0 = BSPointerHandle<TESObjectREFR>::hNull;
    auto fn = [&](BSPointerHandle<TESObjectREFR> ahRef, unsigned int aLinkType) -> BSContainer::ForEachResult {
        if (arhSplineAttachPoint0 == BSPointerHandle<TESObjectREFR>::hNull) {
            arhSplineAttachPoint0 = ahRef;
            arLinkType0 = aLinkType;
        } else if (arhSplineAttachPoint1 == BSPointerHandle<TESObjectREFR>::hNull) {
            arhSplineAttachPoint1 = ahRef;
            arLinkType1 = aLinkType;
        }
        return BSContainer::Continue;
    };
    const_cast<TESObjectREFR &>(arSpline).QExtra().ForEachPowerLink(fn);
}

bool UpdateSpline(const Workshop::ContextData *apContext, TESObjectREFR &arSpline, TESObjectREFR &arEndpoint0, unsigned int aLinkType0,
                  TESObjectREFR &arEndpoint1, unsigned int aLinkType1) {
    NiPoint3 endPos0, endPos1;
    GetSplineSnapPointLocation(arEndpoint0, aLinkType0, endPos0);
    GetSplineSnapPointLocation(arEndpoint1, aLinkType1, endPos1);

    NiPoint3 splineLoc = (endPos0 + endPos1) * 0.5f;
    arSpline.SetLocationOnReference(splineLoc);

    NiPoint3 delta = endPos1 - endPos0;
    NiPoint3 halfExtents3 = delta * 0.5f;
    float fslack = GetSplineSlack(delta.SqrLength());
    arSpline.QExtra().SetBendableSplineInfo(nullptr, &fslack, &halfExtents3, nullptr);
    RebuildBendableSpline(arSpline, true, nullptr);
    arSpline.AddChange(CHANGE_REFR_EXTRA_GAME_ONLY);

    return !(apContext && Workshop::CheckSplineIntersections(*apContext, arSpline, &arEndpoint0, &arEndpoint1)) && Workshop::IsSplineValid(&arSpline);
}

bool UpdateSpline(const Workshop::ContextData *apContext, TESObjectREFR &arSpline) {
    bool result = false;
    BSPointerHandle<TESObjectREFR> hendpoint1, hendpoint2;
    unsigned int linkType1 = 0;
    unsigned int linkType2 = 0;
    GetEndPointsForSpline(arSpline, hendpoint1, linkType1, hendpoint2, linkType2);
    TESObjectREFRPtr spendPoint1(hendpoint1), spendPoint2(hendpoint2);
    if (spendPoint1 && spendPoint2)
        result = UpdateSpline(apContext, arSpline, *spendPoint1, linkType1, *spendPoint2, linkType2);
    return result;
}

void ConnectSpline(TESObjectREFR &arEndpoint0, unsigned int aLinkType0, TESObjectREFR &arEndpoint1, unsigned int aLinkType1, TESObjectREFR &arSpline) {
    AddPowerLink(arEndpoint0, arSpline, aLinkType0);
    AddPowerLink(arEndpoint1, arSpline, aLinkType1);
    AddPowerLink(arSpline, arEndpoint0, aLinkType0);
    AddPowerLink(arSpline, arEndpoint1, aLinkType1);

    TESObjectREFR *pworkshop = Workshop::GetWorkshop(arEndpoint0);
    if (pworkshop)
        pworkshop->AddChange(CHANGE_REFR_EXTRA_WORKSHOP);
}

void DisconnectSpline(TESObjectREFR &arSpline) {
    arSpline.QExtra().ForEachPowerLink([&](BSPointerHandle<TESObjectREFR> ahRef, unsigned int) -> BSContainer::ForEachResult {
        TESObjectREFRPtr spref(ahRef);
        if (spref) {
            spref->QExtra().RemovePowerLink(arSpline);
            spref->AddChange(CHANGE_REFR_EXTRA_WORKSHOP);
        }
        return BSContainer::Continue;
    });

    arSpline.QExtra().RemoveExtra(EXTRA_POWER_LINKS);
    arSpline.AddChange(CHANGE_REFR_EXTRA_WORKSHOP);
    TESObjectREFR *pworkshop = Workshop::GetWorkshop(arSpline);
    if (pworkshop)
        pworkshop->AddChange(CHANGE_REFR_EXTRA_WORKSHOP);
}

}  // namespace SplineUtils

BGSDefaultObject CanBePowered("CanBePowered", 4, "Keyword to signify an object should receive power on/off events.");
BGSDefaultObject CanBePoweredAV("CanBePoweredAV", 98, "Actor Value to signify an object should receive power on/off events if nonzero.");
BGSDefaultObject WorkshopIconWire("WorkshopIconWire", 4, "Keyword for wire art object");

BGSDefaultObject WorkshopNewDLC05List("WorkshopNewDLC05_DO", 94,
    "Workshop category keywords that we want to indicate are new in DLC05, even if they originate in Fallout4.esm");

namespace PowerUtils {

BGSDefaultObject PowerConnectionKeyword("PowerConnection", 4, "Keyword to signify a wire from the workshop can be connect to the item.");
BGSDefaultObject GeneratesPower("GeneratesPower", 4, "Keyword to signify this object generates power.");
BGSDefaultObject RadiatesPower("RadiatesPower", 4, "Keyword to signify this object radiates power to objects in the vicinity.");
BGSDefaultObject PowerSparks("PowerSparks", 38, "Sparks which fire from the wire spline when running cable.");
BGSDefaultObject PowerLineCableStartSound("PowerLineCableStartSound", 132, "Default sound played when a power line is started");
BGSDefaultObject PowerLineCableStopSound("PowerLineCableStopSound", 132, "Default sound played when a power line is connected");

BGSDefaultObject WorkshopStartPoweredOnObject("WorkshopStartPoweredOnObject", 4,
    "Items with this keyword on them will start in a Powered On state when placed.");

BGSDefaultObject WorkshopStartPoweredOffObject("WorkshopStartPoweredOffObject", 4,
    "Items with this keyword on them will start in a Powered Off state when placed.");

void SetInitialState(TESObjectREFR &arRefr, bool aPowered) {
    if (aPowered)
        arRefr.NotifyAnimationGraph(SendPoweredOnC);
    else
        arRefr.NotifyAnimationGraph(SendPoweredOffC);
}

void SetInitialState(TESObjectREFR &arRefr) {
    const BGSKeyword *ppoweredOnKeyword = WorkshopStartPoweredOnObject.QFormT<BGSKeyword>();
    const BGSKeyword *ppoweredOffKeyword = WorkshopStartPoweredOffObject.QFormT<BGSKeyword>();
    if (ppoweredOffKeyword && ppoweredOnKeyword) {
        if (arRefr.HasKeywordDirect(ppoweredOnKeyword))
            SetInitialState(arRefr, true);
        else if (arRefr.HasKeywordDirect(ppoweredOffKeyword))
            SetInitialState(arRefr, false);
    }
}

bool ItemCanBePowered(const TESObjectREFR &arRefr) {
    bool result = arRefr.HasKeywordDirect(CanBePowered.QFormT<BGSKeyword>());
    if (!result) {
        const ActorValueInfo *pactorValue = CanBePoweredAV.QFormT<ActorValueInfo>();
        if (pactorValue)
            result = arRefr.GetActorValue(*pactorValue) != 0.0f;
    }
    return result;
}

bool ItemIsPowerConnection(const TESObjectREFR &arRefr) {
    return arRefr.GetActorValue(ActorValue::QWORKSHOP_POWER_CONNECTION()) != 0.0f ||
           arRefr.HasKeywordDirect(PowerConnectionKeyword.QFormT<BGSKeyword>());
}

bool ItemGeneratesPower(const TESObjectREFR &arRefr) {
    return arRefr.GetBaseActorValue(ActorValue::QPOWER_GENERATED()) > 0.0f;
}

bool ItemRadiatesPower(const TESObjectREFR &arRefr) {
    return arRefr.GetBaseActorValue(ActorValue::QPOWER_RADIATION()) > 0.0f;
}

bool TransmitsPowerWhenSnapped(const TESObjectREFR &arItem) {
    return arItem.GetActorValue(ActorValue::QWORKSHOP_SNAP_TRANSMITS_POWER()) != 0.0f;
}

bool ItemIsPowerReceiver(const TESObjectREFR &arRefr) {
    return ItemCanBePowered(arRefr) && !ItemIsPowerConnection(arRefr) && !ItemRadiatesPower(arRefr) && !TransmitsPowerWhenSnapped(arRefr);
}

bool ItemInterruptsPower(TESObjectREFR &arRefr) {
    return !ItemIsPowerReceiver(arRefr) &&
           (TESObjectACTI::IsSwitch(arRefr.GetObjectReference()) && BGSOpenCloseForm::GetOpenState(&arRefr) == BGSOpenCloseForm::OBJECT_OPEN ||
            Workshop::ItemNeedsRepair(&arRefr) ||
            static_cast<int>(arRefr.GetActorValue(ActorValue::QLOGIC_OPERATION())) && !(arRefr.GetActorValue(ActorValue::QLOGIC_OUTPUT()) > 0.0f));
}

LOGIC_OPERATION_VALUE GetLogicOperation(TESObjectREFR *apRefr) {
    return apRefr ? static_cast<LOGIC_OPERATION_VALUE>(static_cast<int>(apRefr->GetActorValue(ActorValue::QLOGIC_OPERATION()))) : LOGIC_NOOP;
}

bool IsConnectedToOutput(TESObjectREFR &arLogicGate, TESObjectREFR &arChild) {
    unsigned int linkTypeA = 0;
    unsigned int linkTypeB = 0;
    SplineUtils::GetLinkTypes(arLogicGate.GetHandle(), arChild.GetHandle(), linkTypeA, linkTypeB);

    return linkTypeA == 2;
}

TESObjectREFR *GetPoweredItemReference(unsigned int auiFormID) {
    return static_cast<TESObjectREFR *>(TESForm::GetFormByNumericID(auiFormID));
}

GridConnection::GridConnection() : uiConnection(0), uiConnector(0) {}

GridConnection::GridConnection(unsigned int auiConnection, unsigned int auiConnector) : uiConnection(auiConnection),
                               uiConnector(auiConnector) {}

TESObjectREFR *GridConnection::GetConnection() const {
    return static_cast<TESObjectREFR *>(TESForm::GetFormByNumericID(uiConnection));
}

TESObjectREFR *GridConnection::GetConnector() const {
    return static_cast<TESObjectREFR *>(TESForm::GetFormByNumericID(uiConnector));
}

bool GridConnection::operator==(const GridConnection &arCompare) const {
    return uiConnection == arCompare.uiConnection && uiConnector == arCompare.uiConnector;
}

GridAdjacencyMapNode::GridAdjacencyMapNode(unsigned int auiFormID,
                                           BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy> *apConnectionSet) :
                                           uiFormID(auiFormID), pConnectionSet(apConnectionSet) {}

unsigned int GridAdjacencyMapNode::QFormID() const {
    return uiFormID;
}

TESObjectREFR *GridAdjacencyMapNode::GetObjectReference() const {
    return GetPoweredItemReference(uiFormID);
}

BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy> *GridAdjacencyMapNode::QGridConnectionSet() const {
    return pConnectionSet;
}

void GridAdjacencyMapNode::ForEachGridConnection(const std::function<BSContainer::ForEachResult(const GridConnection &)> &arVisitor) const {
    if (pConnectionSet) {
        pConnectionSet->ForEach([&](const GridConnection &arGridConnection) -> BSContainer::ForEachResult {
            return arVisitor(arGridConnection);
        });
    }
}

GridSaveLoadData::GridSaveLoadData() : uiNode(0) {}

TraverseConnectionsOptions::TraverseConnectionsOptions() : IgnoreNode(0), WiredOnly(false), InputsOnly(false) {}

bool TraverseConnectionsOptions::CheckConnection(const unsigned int aRoot, const GridConnection &arConnection) const {
    bool result = false;
    if (InputsOnly && arConnection.uiConnector != 0) {
        TESObjectREFR *proot = GetPoweredItemReference(aRoot);
        TESObjectREFR *pconnection = GetPoweredItemReference(arConnection.uiConnection);
        if (proot && pconnection) {
            unsigned int linkTypeA = 0;
            unsigned int linkTypeB = 0;
            SplineUtils::GetLinkTypes(proot->GetHandle(), pconnection->GetHandle(), linkTypeA, linkTypeB);
            result = linkTypeA == 1;
        }
    } else if (WiredOnly) {
        result = arConnection.uiConnector != 0;
        if (!result) {
            TESObjectREFR *proot = GetPoweredItemReference(aRoot);
            if (proot && TransmitsPowerWhenSnapped(*proot)) {
                TESObjectREFR *pconnection = GetPoweredItemReference(arConnection.uiConnection);
                result = pconnection && TransmitsPowerWhenSnapped(*pconnection);
            }
        }
    } else {
        result = true;
    }
    return result;
}

PowerGrid::PowerGrid() : fCapacity(0.0f), fLoad(0.0f) {}

PowerGrid::~PowerGrid() {
    CurrentlyPoweredA.Clear(true);
    BSContainer::ClearHashMap(AdjacencyMap, false);
}

float PowerGrid::QCapacity() const {
    return fCapacity;
}

float PowerGrid::QLoad() const {
    return fLoad;
}

void PowerGrid::RemoveEdge(TESObjectREFR *apNode0, TESObjectREFR *apNode1, TESObjectREFR *apConnection) {
    if (apNode0 != apNode1) {
        RemoveEdgeFromNode(apNode0, apNode1, apConnection);
        RemoveEdgeFromNode(apNode1, apNode0, apConnection);
    }
}

void PowerGrid::AddEdge(TESObjectREFR *apNode0, TESObjectREFR *apNode1, TESObjectREFR *apConnection) {
    AddEdge(apNode0->GetFormID(), apNode1->GetFormID(), apConnection ? apConnection->GetFormID() : 0);
}

void PowerGrid::AddEdge(unsigned int aNode0, unsigned int aNode1, unsigned int aConnection) {
    if (aNode0 != aNode1) {
        AddEdgeToNode(aNode0, aNode1, aConnection);
        AddEdgeToNode(aNode1, aNode0, aConnection);
    }
}

void PowerGrid::Merge(PowerGrid &arGrid) {
    arGrid.ForEachNode([this](GridAdjacencyMapNode &arNode) -> BSContainer::ForEachResult {
        if (!AdjacencyMap.QContainsKey(arNode.QFormID()))
            AdjacencyMap.SetAt(arNode.QFormID(), arNode.QGridConnectionSet());

        return BSContainer::Continue;
    });
    arGrid.AdjacencyMap.Clear(false);
}

bool PowerGrid::NeedsSplitOnRemoval(TESObjectREFR *apNode, TESObjectREFR *apNode1, BSScrapArray<TESObjectREFR *> *apNodesAdjToAPostSplit) const {
    bool bsplitNeeded = false;
    BSTSet<GridConnection> *padjacencySet0;
    BSTSet<GridConnection> *padjacencySet1;
    if (!(AdjacencyMap.GetAt(apNode->GetFormID(), padjacencySet0) && AdjacencyMap.GetAt(apNode1->GetFormID(), padjacencySet1) && (padjacencySet0 && padjacencySet0->QSize() == 1 || padjacencySet1 && padjacencySet1->QSize() == 1))) {
        BSScrapArray<TESObjectREFR *> checkedNodesFrom0;
        BSScrapArray<TESObjectREFR *> *pcheckNodeA = apNodesAdjToAPostSplit ? apNodesAdjToAPostSplit : &checkedNodesFrom0;
        bsplitNeeded = !CollectNodesExcludingEdge(apNode, *pcheckNodeA, apNode, apNode1, true);
    }
    return bsplitNeeded;
}

bool PowerGrid::QEmpty() const {
    return AdjacencyMap.QSize() == 0;
}

bool PowerGrid::IsPowered(unsigned int aFormID) {
    bool powered = false;
    if (!CurrentlyPoweredA.QEmpty())
        powered = Find(CurrentlyPoweredA, aFormID) < 0xFFFFFFFF;
    return powered;
}

bool PowerGrid::IsPowered(TESObjectREFR &arRef) {
    return IsPowered(arRef.GetFormID());
}

void PowerGrid::CachePoweredItems(const BSTScrapSet<TESObjectREFR *> &arPoweredSet) {
    CurrentlyPoweredA.Clear(true);
    arPoweredSet.ForEach([this](TESObjectREFR *apItem) -> BSContainer::ForEachResult {
        if (apItem && ContainsNode(apItem))
            AddUnique(CurrentlyPoweredA, apItem->GetFormID());
        return BSContainer::Continue;
    });
}

bool PowerGrid::ContainsNode(TESObjectREFR *apNode) {
    if (pSaveLoadGame->GetSaveGameLoading())
        InitLoadGameData();
    return AdjacencyMap.QContainsKey(apNode->GetFormID());
}

bool PowerGrid::AreDirectlyConnected(const TESObjectREFR &arRefr0, const TESObjectREFR &arRefr1) {
    bool result = false;
    bool directConnection = TransmitsPowerWhenSnapped(arRefr0) && TransmitsPowerWhenSnapped(arRefr1);

    BSTSet<GridConnection> *padjacencySet;
    if (AdjacencyMap.GetAt(arRefr0.GetFormID(), padjacencySet) && padjacencySet) {
        padjacencySet->ForEach([&](const GridConnection &arGridConnection) -> BSContainer::ForEachResult {
            if (arGridConnection.uiConnection == arRefr1.GetFormID() && (directConnection || arGridConnection.uiConnector != 0))
                result = true;
            return result ? BSContainer::Stop : BSContainer::Continue;
        });
    }

    if (!result) {
        BSTSet<GridConnection> *padjacencySet;
        if (AdjacencyMap.GetAt(arRefr1.GetFormID(), padjacencySet) && padjacencySet) {
            padjacencySet->ForEach([&](const GridConnection &arGridConnection) -> BSContainer::ForEachResult {
                if (arGridConnection.uiConnection == arRefr0.GetFormID() && (directConnection || arGridConnection.uiConnector != 0))
                    result = true;
                return result ? BSContainer::Stop : BSContainer::Continue;
            });
        }
    }
    return result;
}

bool PowerGrid::GatherDirectlyConnected(unsigned int aNode, BSScrapArray<GridConnection> &arAdjacentAndConnectionA) const {
    BSTSet<GridConnection> *padjacencySet = nullptr;
    bool result = AdjacencyMap.GetAt(aNode, padjacencySet) && padjacencySet;
    if (result) {
        padjacencySet->ForEach([&](const GridConnection &arGridConnection) -> BSContainer::ForEachResult {
            arAdjacentAndConnectionA.Add(arGridConnection);
            return BSContainer::Continue;
        });
    }
    return result && !arAdjacentAndConnectionA.QEmpty();
}

void PowerGrid::GatherAndCachePowered(BSTScrapSet<TESObjectREFR *> &arPoweredItemSet) {
    ClearLogicGateOuput();
    GatherPowered(arPoweredItemSet, nullptr, false);
    CachePoweredItems(arPoweredItemSet);
}

void PowerGrid::GatherCurrentlyPowered(BSTScrapSet<TESObjectREFR *> &arPoweredItemSet) {
    for (unsigned int uiFormID : CurrentlyPoweredA) {
        TESObjectREFR *pitem = GetPoweredItemReference(uiFormID);
        if (pitem)
            arPoweredItemSet.AddElement(pitem);
    }
}

TESObjectREFR *PowerGrid::FindRadiatorToPowerItem(TESObjectREFR &arRefr) {
    TESObjectREFR *presult = nullptr;
    ForEachNode([&](GridAdjacencyMapNode &arNode) -> BSContainer::ForEachResult {
        TESObjectREFR *prefr = arNode.GetObjectReference();
        if (prefr && IsWithinRadiatorRange(*prefr, arRefr) && IsPowered(*prefr))
            presult = prefr;

        return presult ? BSContainer::Stop : BSContainer::Continue;
    });
    return presult;
}

bool PowerGrid::UpdateDetectionForWirelessPower(TESObjectREFR &arRefr, TESObjectREFR **apPowerRadiator) {
    bool bvalid = false;
    TESObjectREFR *pfoundPowerRadiator = nullptr;
    BSTSet<GridConnection> *padjacencySet = nullptr;
    if (AdjacencyMap.GetAt(arRefr.GetFormID(), padjacencySet) && padjacencySet && !ItemInterruptsPower(arRefr)) {
        padjacencySet->ForEach([&](const GridConnection &arGridConnection) -> BSContainer::ForEachResult {
            pfoundPowerRadiator = arGridConnection.GetConnection();
            return pfoundPowerRadiator ? BSContainer::Stop : BSContainer::Continue;
        });
        bvalid = pfoundPowerRadiator && !ItemInterruptsPower(*pfoundPowerRadiator) && IsWithinRadiatorRange(*pfoundPowerRadiator, arRefr);
    }

    if (apPowerRadiator)
        *apPowerRadiator = pfoundPowerRadiator;

    if (!bvalid) {
        unsigned int index = Find(CurrentlyPoweredA, arRefr.GetFormID());
        if (index < 0xFFFFFFFF)
            CurrentlyPoweredA.Remove(index);
    }
    return bvalid;
}

float PowerGrid::GetConditionalCapacity(const TESObjectREFR &arGenerator) {
    float capacity = 0.0f;
    ForEachNode([&](GridAdjacencyMapNode &arNode) -> BSContainer::ForEachResult {
        TESObjectREFR *prefr = arNode.GetObjectReference();
        if (prefr && (prefr->GetFormID() == arGenerator.GetFormID() ||
                      prefr->GetBaseActorValue(ActorValue::QPOWER_GENERATED()) > 0.0f && !ItemInterruptsPower(*prefr)))
            capacity += prefr->GetBaseActorValue(ActorValue::QPOWER_GENERATED());
        return BSContainer::Continue;
    });
    return capacity;
}

void PowerGrid::ClearLogicGateOuput() {
    ForEachNode([](GridAdjacencyMapNode &arNode) -> BSContainer::ForEachResult {
        TESObjectREFR *prefr = arNode.GetObjectReference();
        if (prefr && static_cast<int>(prefr->GetActorValue(ActorValue::QLOGIC_OPERATION())))
            prefr->SetActorValue(ActorValue::QLOGIC_OUTPUT(), -1.0f);
        return BSContainer::Continue;
    });
}

void PowerGrid::CalculateCapacityAndLoad() {
    fCapacity = 0.0f;
    fLoad = 0.0f;
    ForEachNode([this](GridAdjacencyMapNode &arNode) -> BSContainer::ForEachResult {
        TESObjectREFR *prefr = arNode.GetObjectReference();
        if (prefr && !ItemInterruptsPower(*prefr)) {
            fCapacity += prefr->GetBaseActorValue(ActorValue::QPOWER_GENERATED());
            if (ItemCanBePowered(*prefr))
                fLoad += prefr->GetBaseActorValue(ActorValue::QPOWER_REQUIRED());
        }
        return BSContainer::Continue;
    });
}

void PowerGrid::ForEachNode(const std::function<BSContainer::ForEachResult(GridAdjacencyMapNode &)> &arVisitor) const {
    AdjacencyMap.ForEach([&](unsigned int auiFormID, BSTSet<GridConnection> *apConnectionSet) -> BSContainer::ForEachResult {
        GridAdjacencyMapNode knode(auiFormID, apConnectionSet);
        return arVisitor(knode);
    });
}

void PowerGrid::CollectGridSaveArray(BSTObjectArena<GridSaveLoadData, BSTObjectArenaScrapAlloc, 32> &arOutArray) {
    ForEachNode([&](GridAdjacencyMapNode &arNode) -> BSContainer::ForEachResult {
        arNode.ForEachGridConnection([&](const GridConnection &arGridConnection) -> BSContainer::ForEachResult {
            GridSaveLoadData edgeAndConnectionSaveData;
            edgeAndConnectionSaveData.uiNode = arNode.QFormID();
            edgeAndConnectionSaveData.kConnection.uiConnection = arGridConnection.uiConnection;
            edgeAndConnectionSaveData.kConnection.uiConnector = arGridConnection.uiConnector;
            AddUnique(arOutArray, edgeAndConnectionSaveData, [](const GridSaveLoadData &arLeft, const GridSaveLoadData &arRight) {
                return arLeft.uiNode == arRight.uiNode && arLeft.kConnection.uiConnection == arRight.kConnection.uiConnection ||
                       arLeft.uiNode == arRight.kConnection.uiConnection && arLeft.kConnection.uiConnection == arRight.uiNode;
            });
            return BSContainer::Continue;
        });
        return BSContainer::Continue;
    });
}

}  // namespace PowerUtils

void PowerUtils::PowerGrid::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    unsigned int uiedgeASize = 0;
    apLoadGameBuffer->LoadData(&uiedgeASize, 4);
    LoadGameDataA.SetSize(uiedgeASize);
    for (unsigned int ui = 0; ui < uiedgeASize; ++ui) {
        apLoadGameBuffer->LoadFormID((&LoadGameDataA.GetFirst())[ui].uiNode);
        apLoadGameBuffer->LoadFormID((&LoadGameDataA.GetFirst())[ui].kConnection.uiConnection);
        apLoadGameBuffer->LoadFormID((&LoadGameDataA.GetFirst())[ui].kConnection.uiConnector);
    }
    apLoadGameBuffer->LoadData(&fCapacity, 4);
    apLoadGameBuffer->LoadData(&fLoad, 4);
    if (apLoadGameBuffer->GetVersion() >= 55) {
        unsigned int saveGameArrayCount = apLoadGameBuffer->LoadVariableSizedValue();
        CurrentlyPoweredA.SetSize(saveGameArrayCount);
        for (unsigned int arrayLoop = 0; arrayLoop < saveGameArrayCount; ++arrayLoop)
            apLoadGameBuffer->LoadFormID((&CurrentlyPoweredA.GetFirst())[arrayLoop]);
    }
}

void PowerUtils::PowerGrid::LoadGrid(TESFile *apFile) {
    unsigned int edgeCount = 0;
    apFile->GetChunkData(&edgeCount, 4);
    LoadGameDataA.Clear(true);
    if (edgeCount)
        LoadGameDataA.SetSize(edgeCount);
    LoadElement = 0;
}

void PowerUtils::PowerGrid::LoadNode(TESFile *apFile) {
    unsigned int index = LoadElement;
    GridSaveLoadData *slot = &(&LoadGameDataA.GetFirst())[index];
    apFile->GetChunkData(slot, 12);
    ++LoadElement;
}

namespace PowerUtils {

bool PowerGrid::CollectNodesExcludingEdge(TESObjectREFR *apNode, BSScrapArray<TESObjectREFR *> &arCollectedNodeA, TESObjectREFR *apEdgeNode0,
                                          TESObjectREFR *apEdgeNode1, bool abStopOnNode1Add) const {
    bool bfoundNode1 = false;

    if (apNode && Find(arCollectedNodeA, apNode) == 0xFFFFFFFF) {
        arCollectedNodeA.Add(apNode);
        bfoundNode1 = apNode == apEdgeNode1;
        if (!bfoundNode1 || !abStopOnNode1Add) {
            BSTSet<GridConnection> *padjacencySet;
            if (AdjacencyMap.GetAt(apNode->GetFormID(), padjacencySet) && padjacencySet) {
                padjacencySet->ForEach([&](const GridConnection &arGridConnection) -> BSContainer::ForEachResult {
                    TESObjectREFR *pconnection = arGridConnection.GetConnection();
                    if (apNode != apEdgeNode0 || pconnection != apEdgeNode1)
                        bfoundNode1 = CollectNodesExcludingEdge(pconnection, arCollectedNodeA, apEdgeNode0, apEdgeNode1, abStopOnNode1Add);

                    return bfoundNode1 ? BSContainer::Stop : BSContainer::Continue;
                });
            }
        }
    }
    return bfoundNode1 && abStopOnNode1Add;
}

void UpdatePowerOnItems(const BSTScrapSet<TESObjectREFR *> &arPowerItemBeforeSet, const BSTScrapSet<TESObjectREFR *> &arPowerItemAfterSet, TESObjectREFR *apActionRef) {
    arPowerItemBeforeSet.ForEach([&](TESObjectREFR *apRefr) -> BSContainer::ForEachResult {
        if (apRefr && !arPowerItemAfterSet.GetIsElement(apRefr) && apRefr != apActionRef)
            UpdateReferencePower(*apRefr, true);
        return BSContainer::Continue;
    });

    arPowerItemAfterSet.ForEach([&](TESObjectREFR *apRefr) -> BSContainer::ForEachResult {
        if (apRefr && !arPowerItemBeforeSet.GetIsElement(apRefr) && apRefr != apActionRef)
            UpdateReferencePower(*apRefr, false);
        return BSContainer::Continue;
    });
}

void ConnectToRadiator(TESObjectREFR &arPowerRadiator, TESObjectREFR &arReceiver, Workshop::ExtraData &arExtra) {
    if (ItemRadiatesPower(arPowerRadiator) && ItemIsPowerReceiver(arReceiver) && !Workshop::IsPowered(arReceiver)) {
        if (!Workshop::IsWorkshopItem(arReceiver))
            Workshop::SetIsWorkshopItem(arReceiver, true, Workshop::GetWorkshop(arPowerRadiator));

        arExtra.AddConnection(arPowerRadiator, arReceiver, nullptr);
    }
}

void MakeConnectionsForRadiator(TESObjectREFR &arPowerRadiator, const BSTScrapSet<TESObjectREFR *> &arPotentiallyPoweredSet, Workshop::ExtraData &arExtra) {
    arPotentiallyPoweredSet.ForEach([&](TESObjectREFR *apRefr) -> BSContainer::ForEachResult {
        ConnectToRadiator(arPowerRadiator, *apRefr, arExtra);
        return BSContainer::Continue;
    });
}

void UpdateMovingWirelessItem(TESObjectREFR &arItem, Workshop::ExtraData &arExtra) {
    if (ItemRadiatesPower(arItem)) {
        PowerGrid *pgrid;
        do {
            pgrid = arExtra.GetPowerGrid(arItem);
        } while (0);
        if (pgrid) {
            BSScrapArray<GridConnection> myGridConnectionsA;
            pgrid->GatherDirectlyConnected(arItem.GetFormID(), myGridConnectionsA);
            BSTScrapSet<TESObjectREFR *> couldBePoweredSet;
            GatherPotentialConnectionsAroundRadiator(arItem, couldBePoweredSet);

            // what is out of range now goes
            BSTScrapSet<TESObjectREFR *> deferredRemovalSet;
            for (const GridConnection &rconnection : myGridConnectionsA) {
                TESObjectREFR *prefr = rconnection.GetConnection();
                if (prefr && !rconnection.GetConnector() && !couldBePoweredSet.GetIsElement(prefr) && !prefr->IsSpline() &&
                    ItemIsPowerReceiver(*prefr) && !IsWithinRadiatorRange(arItem, *prefr))
                    deferredRemovalSet.AddElement(prefr);
            }

            BSTScrapSet<TESObjectREFR *> deferredAdditionSet;
            couldBePoweredSet.ForEach([&](TESObjectREFR *apRefr) -> BSContainer::ForEachResult {
                if (apRefr) {
                    GridConnection connection(apRefr->GetFormID(), 0);
                    if (Find(myGridConnectionsA, connection) == 0xFFFFFFFF)
                        deferredAdditionSet.AddElement(apRefr);
                }
                return BSContainer::Continue;
            });

            deferredRemovalSet.ForEach([&](TESObjectREFR *apRefr) -> BSContainer::ForEachResult {
                if (apRefr)
                    arExtra.RemoveConnection(arItem, *apRefr, nullptr, true);
                return BSContainer::Continue;
            });
            MakeConnectionsForRadiator(arItem, deferredAdditionSet, arExtra);
        }
    }

    if (ItemIsPowerReceiver(arItem)) {
        PowerGrid *pgrid = arExtra.GetPowerGrid(arItem);
        if (pgrid) {
            TESObjectREFR *ppowerRadiator = nullptr;
            if (!pgrid->UpdateDetectionForWirelessPower(arItem, &ppowerRadiator) || !pgrid->IsPowered(arItem)) {
                bool bconnected = false;
                if (ppowerRadiator) {
                    arExtra.RemoveConnection(arItem, *ppowerRadiator, nullptr, false);
                    bconnected = arExtra.UpdateWirelessConnection(arItem);
                }
                if (!bconnected)
                    UpdateReferencePower(arItem, true);
            }
        } else {
            arExtra.UpdateWirelessConnection(arItem);
        }
    }
}

unsigned int CheckLogicGate(LOGIC_OPERATION_VALUE aOp, unsigned int aInputCount, unsigned int aPoweredCount) {
    unsigned int result = 0;
    switch (aOp) {
    case LOGIC_AND:
        result = aInputCount == aPoweredCount;
        break;
    case LOGIC_OR:
        result = aPoweredCount >= 1;
        break;
    case LOGIC_NAND:
        result = aInputCount != aPoweredCount;
        break;
    case LOGIC_NOR:
        result = aPoweredCount == 0;
        break;
    case LOGIC_XOR:
        result = aPoweredCount == 1;
        break;
    case LOGIC_XNOR:
        result = aPoweredCount == 0 || aPoweredCount == aInputCount;
        break;
    }
    return result;
}

bool CheckConnectionType(unsigned int aProposedLinkType, unsigned int aPreviousLinkType) {
    return aProposedLinkType == 0 || aProposedLinkType != aPreviousLinkType;
}

}  // namespace PowerUtils

SettingT<GameSettingCollection> sTerminalLinkKeywordPrefix("sTerminalLinkKeywordPrefix", "LinkTerminal");

namespace TerminalUtils {

bool IsTerminalLink(const TESObjectREFR &arRefr) {
    BGSNativeTerminalForm *pcomponent = arRefr.GetObjectReference()->GetFormComponentT<BGSNativeTerminalForm>();
    if (pcomponent) {
        if (pcomponent->QTerminal())
            return true;
    }
    return false;
}

bool IsTerminal(const TESObjectREFR &arRefr) {
    return arRefr.GetObjectReference()->GetFormTypeAsChar() == 55;
}

void LinkToTerminal(TESObjectREFR &arTerminal, TESObjectREFR &arTerminalLink) {
    BGSKeyword *pTerminalLinkKeyword = GetTerminalLinkKeyword(arTerminalLink);
    if (arTerminal.GetObjectReference()->GetFormTypeAsChar() == 55 && pTerminalLinkKeyword)
        arTerminalLink.SetLinkedRef(&arTerminal, pTerminalLinkKeyword);
}

void UnlinkFromTerminal(TESObjectREFR &arTerminalLink) {
    BGSKeyword *pTerminalLinkKeyword = GetTerminalLinkKeyword(arTerminalLink);
    if (pTerminalLinkKeyword)
        arTerminalLink.SetLinkedRef(0, pTerminalLinkKeyword);
}

}  // namespace TerminalUtils

BGSDefaultObject WorkshopScrappableKeyword("WorkshopScrappableKeyword", 4,
    "Keyword indicating a constructible object represents a scrap list.");

BGSDefaultObject WorkshopNoRepairKeyword_DO("WorkshopNoRepairKeyword_DO", 4, "Keyword indicating that this reference cannot be repaired.");
BGSDefaultObject WorkshopNoScrapKeyword_DO("WorkshopNoScrapKeyword_DO", 4, "Keyword indicating that this reference cannot be scrapped.");

BGSDefaultObject WorkshopOverrideXYBoundAV("WorkshopOverrideXYBoundAV", 98,
    "Actor Value used to override BOTH the XY bound of an item being snapped, for use in the intersection test.");

BGSDefaultObject WorkshopOverrideXBoundMinAV("WorkshopOverrideXBoundMinAV", 98,
    "Actor Value used to override ONLY the minimum X bound of an item being snapped, for use in the intersection test.");

BGSDefaultObject WorkshopOverrideXBoundMaxAV("WorkshopOverrideXBoundMaxAV", 98,
    "Actor Value used to override ONLY the maximum X bound of an item being snapped, for use in the intersection test.");

BGSDefaultObject WorkshopOverrideYBoundMinAV("WorkshopOverrideYBoundMinAV", 98,
    "Actor Value used to override ONLY the minimum Y bound of an item being snapped, for use in the intersection test.");

BGSDefaultObject WorkshopOverrideYBoundMaxAV("WorkshopOverrideYBoundMaxAV", 98,
    "Actor Value used to override ONLY the maximum Y bound of an item being snapped, for use in the intersection test.");

BGSDefaultObject WorkshopOverrideZBoundMinAV("WorkshopOverrideZBoundMinAV", 98,
    "Actor Value used to override ONLY the minimum Z bound of an item being snapped, for use in the intersection test.");

BGSDefaultObject WorkshopOverrideZBoundMaxAV("WorkshopOverrideZBoundMaxAV", 98,
    "Actor Value used to override ONLY the maximum Z bound of an item being snapped, for use in the intersection test.");

BGSDefaultObject WorkshopIgnoreNonRefOccupiedSnapPoint("WorkshopIgnoreNonRefOccupiedSnapPoint", 98,
    "If nonzero, when we check the reference for occupied snap points ignore non-reference collisions.");

BGSDefaultObject MustSnapObject("WorkshopItemMustSnap_DO", 4,
    "Workshop items with this keyword cannot be placed in the world unless they are validly snapped.");

BGSDefaultObject WorkshopStacksWhenSnappedAV("WorkshopStacksWhenSnappedAV", 98,
    "If nonzero, a workshop item with this actor value stacks onto the reference it snaps to.");

BGSDefaultObject MustSnapAVObject("WorkshopItemMustSnapAV_DO", 98,
    "Workshop items with this actor value nonzero cannot be placed in the world unless they are validly snapped.");

namespace Workshop {

hkAabb EditItemAABB;
SettingT<INISettingCollection> fWorkshopItemConnectPointQueryRadius("fWorkshopItemConnectPointQueryRadius:Workshop", 48.0f);
SettingT<INISettingCollection> fWorkshopSnapIntersectTolerance("fWorkshopSnapIntersectTolerance:Workshop", 15.0f);
SettingT<INISettingCollection> fWorkshopSnapIntersectOffset("fWorkshopSnapIntersectOffset:Workshop", 32.0f);
SettingT<INISettingCollection> fMinIntersectToleranceMult("fMinIntersectToleranceMult:Workshop", 0.5f);
SettingT<INISettingCollection> fPointInFrustumRadius("fPointInFrustumRadius:Workshop", 32.0f);
SettingT<GameSettingCollection> fMaxPushAwayDistance("fMaxPushAwayDistance", 1024.0f);
SettingT<GameSettingCollection> fWorkshopBuildBaseTimer("fWorkshopBuildBaseTimer", 0.1f);
SettingT<GameSettingCollection> fWorkshopBuildResourceTimer("fWorkshopBuildResourceTimer", 0.4f);

void StartBuildTimer(TESObjectREFR &arBuiltItem) {
    if (IsResourceObject(arBuiltItem))
        BuildTimer = fWorkshopBuildResourceTimer.Float();
    else
        BuildTimer = fWorkshopBuildBaseTimer.Float();
}

bool CheckBuildTimer() {
    return BuildTimer <= 0.0f;
}

bool ItemStacksWhenSnapped(TESObjectREFR &arRef) {
    return WorkshopStacksWhenSnappedAV.QForm() &&
        arRef.GetActorValue(*static_cast<const ActorValueInfo *>(WorkshopStacksWhenSnappedAV.QForm())) != 0.0f;
}

PlacementItemData::PlacementItemData() {
    Clear();
}

PlacementItemData::PlacementItemData(TESObjectREFR &arPlacementItem) {
    Set(arPlacementItem);
}

Workshop::PlacementItemData CurrentPlacementItemData;
SettingT<INISettingCollection> fItemRotationSpeed("fItemRotationSpeed:Workshop", 5.0f);
SettingT<INISettingCollection> fItemHoldDistantSpeed("fItemHoldDistantSpeed:Workshop", 10.0f);
SettingT<INISettingCollection> fSnapVerticalUnits("fSnapVerticalUnits:Workshop", 32.0f);
SettingT<INISettingCollection> fSnapHorizontalUnits("fSnapHorizontalUnits:Workshop", 32.0f);
SettingT<INISettingCollection> fSnapRotationDegrees("fSnapRotationDegrees:Workshop", 45.0f);
SettingT<INISettingCollection> bUseDropProxy("bUseDropProxy:Workshop", true);
SettingT<INISettingCollection> fDropModeCastDist("fDropModeCastDist:Workshop", 1.0f);
SettingT<INISettingCollection> bUseAutoDrop("bUseAutoDrop:Workshop", true);
SettingT<INISettingCollection> fItemPlacementRadius("fItemPlacementRadius:Workshop", 5000.0f);
SettingT<INISettingCollection> bInfiniteItems("bInfiniteItems:Workshop", false);
BGSDefaultObject WorkshopKeyword("Workshop", 4, "Keyword to signify workshop activator.");
BGSDefaultObject WorkshopItemKeyword("WorkshopItem", 4, "Keyword to signify a placed workshop item.");

BGSDefaultObject WorkshopItemDeleteOnlyList("WorkshopItemDeleteOnlyList", 94,
    "FormList of items whose refs can only be deleted in workshop edit mode.");

BGSDefaultObject WorkshopLocationLinkKeyword("WorkshopLocationLink", 4, "Keyword to link a location with a workshop.");
BGSDefaultObject WorkshopContainerLinkKeyword("WorkshopContainerLink", 4, "Keyword to link a workshop to its container of components.");
SettingT<GameSettingCollection> fWorkshopRestrictedBuildMaxFloraRadius("fWorkshopRestrictedBuildMaxFloraRadius", 50.0f);
SettingT<GameSettingCollection> fWorkshopRestrictedBuildMaxTurretRadius("fWorkshopRestrictedBuildMaxTurretRadius", 70.0f);
SettingT<GameSettingCollection> fWorkshopRestrictedBuildMaxKeywordRadius("fWorkshopRestrictedBuildMaxKeywordRadius", 50.0f);
SettingT<GameSettingCollection> fWorkshopRestrictedBuildSpacing("fWorkshopRestrictedBuildSpacing", 32.0f);

BGSDefaultObject WorkshopUseMinimumBuildRadiusKW("WorkshopUseMinimumBuildRadiusKW", 4,
    "Items having this keyword cannot be built within a minimum distance other radius-restricted items.");

BGSDefaultObject WorkshopResourceObjectAV("WorkshopResourceObjectAV", 98,
    "Actor Value used to indicate an item is a Workshop Resource Object.");

BGSDefaultObject WorkshopPlacementWaterOnlyAV("WorkshopPlacementWaterOnlyAV", 98,
    "Actor Value to indicate a workshop item can only be placed in water.");

BGSDefaultObject WorkshopPlacementWaterAllowedAV("WorkshopPlacementWaterAllowedAV", 98,
    "Actor Value to indicate a workshop item may be placed in water. Absence of this or WorkshopPlacementWaterOnly means it may not be placed in water.");

BGSDefaultObject WorkshopPlacementWaterOnlyTerrainAV("WorkshopPlacementTerrainOnlyAV", 98,
    "Actor Value to indicate a workshop item can only be placed on terrain.");

BGSDefaultObject MaterialTypeTerrain("MaterialTypeTerrain", 94, "List of material types to indicate terrain.");

BGSDefaultObject WorkshopPenetrationMaterialTypes("WorkshopPenetrationMaterialTypes", 94,
    "List of material types that workshop items with a Sink Depth can sink into.");

BGSDefaultObject WorkshopWallMaterialTypes("WorkshopWallMaterialTypes", 94,
    "FormList of materials that are associated with walls, posts, or other vertical elements.");

BGSDefaultObject WorkshopLocationShareResourcesKeyword("WorkshopLocationShareResourcesKeyword", 4,
    "Keyword to link a location to another one so that their workshop containers share resources.");

BGSDefaultObject WorkshopLinkedPrimitiveKeyword("WorkshopLinkedPrimitiveKeyword", 4,
    "Link one or more Primitive references to a workshop reference using this keyword to define the extents of the workshop.");

BGSDefaultObject WorkshopRatingFood("WorkshopRatingFoodKey", 4, "Keyword to link workshop food rating with a location.");
SettingT<GameSettingCollection> sWorkshopRatingFood("sWorkshopRatingFood", "Food");
BGSDefaultObject WorkshopRatingHappiness("WorkshopRatingHappinessKey", 4, "Keyword to link workshop happiness rating with a location.");
SettingT<GameSettingCollection> sWorkshopRatingHappiness("sWorkshopRatingHappiness", "Happiness");
BGSDefaultObject WorkshopRatingPopulation("WorkshopRatingPopulationKey", 4, "Keyword to link workshop population rating with a location.");
SettingT<GameSettingCollection> sWorkshopRatingPopulation("sWorkshopRatingPopulation", "Population");
BGSDefaultObject WorkshopRatingSafety("WorkshopRatingSafetyKey", 4, "Keyword to link workshop safety rating with a location.");
SettingT<GameSettingCollection> sWorkshopRatingSafety("sWorkshopRatingSafety", "Safety");
BGSDefaultObject WorkshopRatingWater("WorkshopRatingWaterKey", 4, "Keyword to link workshop water rating with a location.");
SettingT<GameSettingCollection> sWorkshopRatingWater("sWorkshopRatingWater", "Water");
BGSDefaultObject WorkshopRatingPower("WorkshopRatingPowerKey", 4, "Keyword to link workshop power rating with a location.");
SettingT<GameSettingCollection> sWorkshopRatingPower("sWorkshopRatingPower", "Power");
BGSDefaultObject WorkshopRatingBeds("WorkshopRatingBedsKey", 4, "Keyword to link workshop beds rating with a location.");
SettingT<GameSettingCollection> sWorkshopRatingBeds("sWorkshopRatingBeds", "Beds");
BGSDefaultObject ObjectTypeWaterKeyword_DO("ObjectTypeWaterKeyword_DO", 4, "Keyword used to designate an object type of Water.");

SettingT<GameSettingCollection> sWorkshopContainerContentsTransferred("sWorkshopContainerContentsTransferred",
    "Contents transferred to the Workbench.");

SettingT<GameSettingCollection> sWorkshopItemStored("sWorkshopItemStored", "Item stored in the Workbench.");
SettingT<GameSettingCollection> sWorkshopWallItemsStored("sWorkshopWallItemsStored", "Clamped items were stored in the Workbench.");
SettingT<GameSettingCollection> sWorkshopItemsUsed("sWorkshopItemsUsed", "Workshop Items Used:");
SettingT<GameSettingCollection> sWorkshopRedundantWiresRemoved("sWorkshopRedundantWiresRemoved", "Redundant wires removed.");
BGSDefaultObject WorkshopItemPlaceFailSound("WorkshopItemPlaceFailSound", 132, "Default sound played when an item can not be placed.");
BGSDefaultObject ConnectPointArt("WorkshopConnectPointArt", 129, "Art used to display Connect Points in Workshop.");
BGSDefaultObject WorkshopSplineObject("WorkshopSplineObject", 53, "The Bendable Spline used as wire for Workshop.");

BGSDefaultObject WorkshopMissingFoodAVObject("WorkshopMissingFoodAVObject", 98,
    "Actor Value used to indicate a Workshop has missing food resources.");

BGSDefaultObject WorkshopMissingWaterAVObject("WorkshopMissingWaterAVObject", 98,
    "Actor Value used to indicate a Workshop has missing water resources.");

BGSDefaultObject WorkshopMissingSafetyAVObject("WorkshopMissingSafetyAVObject", 98,
    "Actor Value used to indicate a Workshop has missing safety resources.");

BGSDefaultObject WorkshopHideHappinessBarAVObject("WorkshopHideHappinessBarAVObject", 98,
    "Actor Value used on Workshop references to hide the Happiness bar if nonzero.");

BGSDefaultObject WorkshopResourceProvisionerAVObject("WorkshopResourceProvisionerAVObject", 98,
    "Actor Value used for a provisioner in Workshop.");

BGSDefaultObject WorkshopResourceScavengerAVObject("WorkshopResourceScavengerAVObject", 98,
    "Actor Value used for a scavenger in Workshop.");

BGSDefaultObject WorkshopResourceVendorGeneralAVObject("WorkshopResourceVendorGeneralAVObject", 98,
    "Actor Value used for a general vendor in Workshop.");

BGSDefaultObject WorkshopResourceVendorClinicAVObject("WorkshopResourceVendorClinicAVObject", 98,
    "Actor Value used for a clinic vendor in Workshop.");

BGSDefaultObject WorkshopResourceVendorClothingAVObject("WorkshopResourceVendorClothingAVObject", 98,
    "Actor Value used for a clothing vendor in Workshop.");

BGSDefaultObject WorkshopResourceVendorArmorAVObject("WorkshopResourceVendorArmorAVObject", 98,
    "Actor Value used for an armor vendor in Workshop.");

BGSDefaultObject WorkshopResourceVendorWeaponsAVObject("WorkshopResourceVendorWeaponsAVObject", 98,
    "Actor Value used for a weapons vendor in Workshop.");

BGSDefaultObject WorkshopResourceVendorBarAVObject("WorkshopResourceVendorBarAVObject", 98,
    "Actor Value used for a bar vendor in Workshop.");

SettingT<INISettingCollection> uWorkshopBudgetTriangleCount("uWorkshopBudgetTriangleCount:Workshop", 10000000u);
SettingT<INISettingCollection> uWorkshopBudgetDrawCount("uWorkshopBudgetDrawCount:Workshop", 10000u);

}  // namespace Workshop

namespace Workshop { namespace Budget {

unsigned int MaxDraws = uWorkshopBudgetDrawCount.UInt();
unsigned int MaxTriangles = uWorkshopBudgetTriangleCount.UInt();
SettingT<INISettingCollection> fEffectShaderDrawCountPerGeometry("fEffectShaderDrawCountPerGeometry:Workshop", 0.75f);

void Initialize(TESObjectREFR &arWorkshop) {
    unsigned int first = static_cast<unsigned int>(arWorkshop.GetActorValue(ActorValue::QWORKSHOP_MAX_DRAWS()));
    if (!first)
        first = Workshop::uWorkshopBudgetDrawCount.uValue.i;
    MaxDraws = first;
    unsigned int second = static_cast<unsigned int>(arWorkshop.GetActorValue(ActorValue::QWORKSHOP_MAX_TRIANGLES()));
    if (!second)
        second = Workshop::uWorkshopBudgetTriangleCount.uValue.i;
    MaxTriangles = second;
    DrawCount = static_cast<unsigned int>(arWorkshop.GetActorValue(ActorValue::QWORKSHOP_CURRENT_DRAWS()));
    TriangleCount = static_cast<unsigned int>(arWorkshop.GetActorValue(ActorValue::QWORKSHOP_CURRENT_TRIANGLES()));
}

float GetFraction() {
    return BSMAX(static_cast<float>(DrawCount) / static_cast<float>(MaxDraws), static_cast<float>(TriangleCount) / static_cast<float>(MaxTriangles));
}

}}  // namespace Workshop::Budget

namespace Workshop {

void StackItem(TESObjectREFR &arChild, TESObjectREFR &arParent) {
    if (WorkshopStackedItemParentObject.QForm())
        arChild.SetLinkedRef(&arParent, static_cast<BGSKeyword *>(WorkshopStackedItemParentObject.QForm()));
}

void UnstackItem(TESObjectREFR &arChild) {
    if (WorkshopStackedItemParentObject.QForm())
        arChild.SetLinkedRef(0, static_cast<BGSKeyword *>(WorkshopStackedItemParentObject.QForm()));
}

void CheckBuildRadiusCollector::addHit(const hknpCollisionResult &arHit) {
    TESObjectREFR *pBodyIdRef = TESHavokUtilities::FindBodyIdRef(*pPhysicsWorld, arHit.m_hitBodyInfo.m_bodyId);
    if (pBodyIdRef && pBodyIdRef != pIgnoreRef && GetRestrictedBuildRadius(*pBodyIdRef) != 0.0f)
        hknpAnyHitCollector::addHit(arHit);
}

void GroundInfo::Initialize() {
    GroundHeight = -FLT_MAX;
    GroundHeightAtCenter = -FLT_MAX;
    DepthSunk = -FLT_MAX;
    SinkValid = true;
    IsGround = false;
    Unsupported = false;
    Intersects = false;
    pSettledRef = 0;
    BoundHeight = 0.0f;
    BoundMaxZ = 0.0f;
    SettledBody = 0x7FFFFFFF;
    pCeilingRef = 0;
    CeilingHeight = -FLT_MAX;
    CeilingBody = 0x7FFFFFFF;
}

void GroundInfo::CorrectZLocation(const PlacementItemData &arItemData, float &arfZLocation) {
    if (!arItemData.ClampUp) {
        if (arItemData.SinkDepth != 0.0f && IsGround) {
            if (GroundHeight > -FLT_MAX && !SinkValid && BoundMaxZ - BoundHeight <= GroundHeight) {
                arfZLocation = GroundHeight - arItemData.SinkDepth + arItemData.ZOffset;
                SinkValid = true;
            }
        } else if (GroundHeight > -FLT_MAX && arfZLocation - arItemData.ZOffset < GroundHeight)
            arfZLocation = arItemData.ZOffset + GroundHeight;
    }
}

}  // namespace Workshop

bool Workshop::GroundInfo::ClampToGround(const Workshop::PlacementItemData &arItemData, NiPoint3 &arLocation, bool aAlwaysDrop) {
    static const float fHk2BSScaleSC = 69.99125f;
    if (arItemData.ClampUp) {
        if (arLocation.z - arItemData.ZOffset >= GroundHeight)
            return false;
        arLocation.z = GroundHeight + arItemData.ZOffset;
        return false;
    }
    if (arItemData.SinkDepth != 0.0f && SinkValid)
        return false;
    if (GroundHeight > -FLT_MAX) {
        if (!aAlwaysDrop && arLocation.z - arItemData.ZOffset - GroundHeight > fHk2BSScaleSC * Workshop::fDropModeCastDist.uValue.f)
            return false;
        NiPoint3 newLocation;
        newLocation.z = GroundHeight + arItemData.ZOffset;
        newLocation.x = arLocation.x;
        newLocation.y = arLocation.y;
        if (aAlwaysDrop || fabsf(arLocation.z - newLocation.z) < 10.0f || PointInFrustum(newLocation, Main::WorldRootCamera(),
            Workshop::fPointInFrustumRadius.uValue.f)) {
            if (!arItemData.ForwardCast || newLocation.z > arLocation.z) {
                arLocation.z = newLocation.z;
                return true;
            }
        }
    }
    return false;
}

namespace Workshop {

bool GroundInfo::AtGroundHeight(const PlacementItemData &arItemData, const NiPoint3 &arLocation) {
    return fabsf(arLocation.z - arItemData.ZOffset - GroundHeight) < 0.1f;
}

bool GroundInfo::QUnsupported() const {
    return Unsupported;
}

bool GroundInfo::QIntersects() const {
    return Intersects;
}

bool GroundInfo::QValidSink(const PlacementItemData &arItemData) const {
    return 0.0f == arItemData.SinkDepth || SinkValid;
}

GroundInfo &GroundInfo::operator=(const GroundInfo &arSource) {
    GroundHeight = arSource.GroundHeight;
    GroundHeightAtCenter = arSource.GroundHeightAtCenter;
    DepthSunk = arSource.DepthSunk;
    SinkValid = arSource.SinkValid;
    IsGround = arSource.IsGround;
    BoundHeight = arSource.BoundHeight;
    BoundMaxZ = arSource.BoundMaxZ;
    SettledBody = arSource.SettledBody;
    pSettledRef = arSource.pSettledRef;
    Unsupported = arSource.Unsupported;
    Intersects = arSource.Intersects;
    CeilingHeight = arSource.CeilingHeight;
    pCeilingRef = arSource.pCeilingRef;
    CeilingBody = arSource.CeilingBody;
    arSource.SupportingRefsA.CopyTo(SupportingRefsA);
    return *this;
}

BGSKeyword *GetWorkshopLinkedRefKeyword() {
    return static_cast<BGSKeyword *>(WorkshopItemKeyword.QForm());
}

bool QCurrentItemFloating() {
    return bCurrentItemFloating;
}

bool QCurrentItemIntersecting() {
    return bCurrentItemIntersecting;
}

bool QAllAttachedSplinesValid() {
    return bAllAttachedSplinesValid;
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetWorkshopPickRef() {
    return hPlacementItem;
}

BGSDefaultObject WorkshopAllowFreeBuild_DO("WorkshopAllowFreeBuild_DO", 4,
    "Keyword to indicate that the Workshop where this keyword is found allows for free building.");

bool FreeBuild() {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spworkshop(hCurrentWorkshop);
    return WorkshopAllowFreeBuild_DO.QForm() && spworkshop
        && spworkshop->HasKeywordDirect(static_cast<const BGSKeyword *>(WorkshopAllowFreeBuild_DO.QForm()));
}

void RefillSharedWorkshopContainer() {
    TESObjectREFRPtr spsharedContainer(hSharedWorkshopContainer);
    if (spsharedContainer) {
        spsharedContainer->RemoveAllItems(nullptr, IRR_NONE);
        BSScrapArray<NiPointer<TESObjectREFR> > sharedcontA;
        CollectLinkedWorkshopContainers(sharedcontA, false);

        if (!sharedcontA.QEmpty()) {
            sharedcontA.ForEach([&](const NiPointer<TESObjectREFR> &arspContainer) -> BSContainer::ForEachResult {
                if (arspContainer)
                    arspContainer->CopyInventoryList(spsharedContainer, false, true);
                return BSContainer::Continue;
            });
        }
    }
}

void CreateSharedWorkshopContainer(const TESObjectREFR &arWorkshop) {
    TESObjectREFR *pcontainer = new TESObjectREFR;
    pcontainer->SetTemporary();
    pcontainer->SetObjectReference(arWorkshop.GetObjectReference());
    hSharedWorkshopContainer = pcontainer->GetHandle();
    RefillSharedWorkshopContainer();
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QSharedWorkshopContainer() {
    return hSharedWorkshopContainer;
}

BSReadWriteLock RecalculateResourcesALock;
BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> RecalculateResourcesA;
SettingT<INISettingCollection> fRecalculateResourcesMaxTime("fRecalculateResourcesMaxTime:Workshop", 0.5f);

void QueueResourceRecalculation(TESObjectREFR &arWorkshop) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(RecalculateResourcesALock);
    if (RecalculateResourcesA.QEmpty())
        RecalculateResourcesTimer = fRecalculateResourcesMaxTime.uValue.f;
    AddUnique<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<>>, BSTArrayHeapAllocator>(RecalculateResourcesA,
        arWorkshop.GetHandle());
}

BSSpinLock UnsupportedItemsALock;
BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> DropUnsupportedItemsA;
BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator> MovingStackedItemsA;
BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> MovingStackedWiresA;

bool IsMovingStackedItemVisitor::operator()(const MovingStackedItem &arEditItem,
                                          BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const {
    return arEditItem.hRef == ahRef;
}

void ClearMovingStackedItems() {
    MovingStackedItemsA.Clear(true);
}

bool IsMovingItem(TESObjectREFR &arItem) {
    return bEnabled && IsWorkshopItem(arItem) && hPlacementItem != BSUntypedPointerHandle<21, 5>::hNull &&
        (arItem.GetHandle() == hPlacementItem || IsMovingStackedItem(arItem));
}

BGSDefaultObject WorkshopBlockInteractionKeyword("WorkshopBlockInteractionKeyword", 4,
    "Keyword to indicate that player interaction with the item in Workshop is blocked.");

bool IsInteractionBlocked(const TESObjectREFR &arRefr) {
    return WorkshopBlockInteractionKeyword.QForm() &&
        arRefr.HasKeyword(static_cast<const BGSKeyword *>(WorkshopBlockInteractionKeyword.QForm()), 0);
}

void SetSnapInfo(TESObjectREFR &arSnappedRef, const BSTSmartPointer<BSConnectPoint::Parent,
                 BSTSmartPointerIntrusiveRefCount> &arspSnappedToPoint,
                 const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> &arspSnappedFromPoint) {
    hSnappedReference = arSnappedRef.GetHandle();
}

void ClearSnapInfo() {
    hSnappedReference = BSUntypedPointerHandle<21, 5>::hNull;
}

RecalculateResourcesLinkedRefChildVisitor::RecalculateResourcesLinkedRefChildVisitor(TESObjectREFR &arWorkshop) : rWorkshop(arWorkshop) {}

void CalculatePowerRating(const TESObjectREFR &arWorkshop) {
    bool allReceiversPowered = true;
    float gridExcessOrOverload = 0.0f;
    ExtraData *pworkbenchExtra = static_cast<ExtraData *>(arWorkshop.GetExtraData(EXTRA_WORKSHOP));
    if (pworkbenchExtra) {
        pworkbenchExtra->ForEachPowerGrid([&](const PowerUtils::PowerGrid *apGrid) -> BSContainer::ForEachResult {
            if (apGrid)
                gridExcessOrOverload += apGrid->QCapacity() - apGrid->QLoad();

            return gridExcessOrOverload > 0.0f ? BSContainer::Continue : BSContainer::Stop;
        });

        if (gridExcessOrOverload >= 0.0f) {
            arWorkshop.QExtra().ForEachLinkedRefChild([&allReceiversPowered, &pworkbenchExtra](const BSPointerHandle<TESObjectREFR> &arhItem) -> BSContainer::ForEachResult {
                TESObjectREFRPtr spitem(arhItem);
                if (spitem != nullptr && PowerUtils::ItemCanBePowered(*spitem)) {
                    float requiredPower = spitem->GetBaseActorValue(ActorValue::QPOWER_REQUIRED());
                    if (requiredPower > 0.0f) {
                        bool belongsToGrid = pworkbenchExtra->GetPowerGrid(*spitem) != nullptr;
                        allReceiversPowered &= belongsToGrid;
                    }
                }
                return allReceiversPowered ? BSContainer::Continue : BSContainer::Stop;
            }, WorkshopItemKeyword.QFormT<BGSKeyword>());
        }

        pworkbenchExtra->SetPowerRating(static_cast<int>(gridExcessOrOverload));
        pworkbenchExtra->SetOffGridItems(!allReceiversPowered);
    }
}

}  // namespace Workshop

void Workshop::hknpCheckShelterHitsCollector::addHit(const hknpCollisionResult &arHit) {
    hkPadSpu<unsigned int> hitKey = arHit.m_queryBodyInfo.m_shapeKey;
    if (VisitedKeys.GetIsElement(hitKey.val()))
        return;
    VisitedKeys.AddElement(hitKey.val());
    hknpAllHitsCollector::addHit(arHit);
}

namespace Workshop {

SettingT<INISettingCollection> fWorkshopShelterCheckHeight("fWorkshopShelterCheckHeight:Workshop", 500.0f);

RunBedChecksLinkedRefChildVisitor::RunBedChecksLinkedRefChildVisitor() {}

void RunBedChecks(TESObjectREFR *apWorkshop) {
    if (apWorkshop) {
        if (PerformBedChecksG) {
            RunBedChecksLinkedRefChildVisitor kLocal;
            apWorkshop->QExtra().ForEachLinkedRefChild(kLocal, static_cast<BGSKeyword *>(WorkshopItemKeyword.QForm()));
            RecalculateResources(*apWorkshop);
            PerformBedChecksG = false;
        }
    }
}

BGSDefaultObject WorkshopMenuRootFormList("WorkshopMenuRootFormList_DO", 94,
    "Formatted form list of keywords and other lists used to build the workshop menu keyword hierarchy.");

}  // namespace Workshop

void Workshop::WorkshopMenuNode::Clear() {
    pFilterKeyword = 0;
    pParent = 0;
    pRecipe = 0;
    uiRow = 0;
    uiColumn = 0;
    bSelected = false;
    if (ChildA.QSize() <= 0)
        return;
    ClearArray(ChildA, true);
}

namespace Workshop {

void WorkshopMenuNode::RenumberWorkshopNodes(unsigned short auiRow) {
    for (unsigned short i = 0; i < ChildA.QSize(); ++i) {
        ChildA[i]->RenumberWorkshopNodes(auiRow + 1);
        ChildA[i]->uiRow = auiRow;
        ChildA[i]->uiColumn = i;
    }
}

bool WorkshopMenuNode::CheckForValidChildren(BGSListForm *apList) {
    bool bretVal = false;
    apList->ForEachInList([&](TESForm *apForm) -> BSContainer::ForEachResult {
        if (apForm) {
            switch (apForm->GetFormType()) {
            case FLST_ID: {
                BGSListForm *plist = static_cast<BGSListForm *>(apForm);
                bretVal |= CheckForValidChildren(plist);
                break;
            }
            case KYWD_ID:
                if (apForm != pFilterKeyword) {
                    TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, [&](TESForm *apCObjForm) -> BSContainer::ForEachResult {
                        if (apForm && !apForm->GetDeleted()) {
                            if (WorkshopCanShowRecipe(static_cast<BGSConstructibleObject *>(apCObjForm),
                                                      BGSDefaultObjectManager::GetDefaultObject(DO_WORKSHOP_MISC) == apForm ? nullptr : static_cast<BGSKeyword *>(apForm)))
                                bretVal = true;
                        }
                        return BSContainer::Continue;
                    });
                }
                break;
            }
        }
        return bretVal ? BSContainer::Stop : BSContainer::Continue;
    });
    return bretVal;
}

Workshop::WorkshopMenuNode RootNode;
Workshop::WorkshopMenuNode WireNode;

}  // namespace Workshop

bool Workshop::WorkshopMenuNode::FindLocation(unsigned int aUniqueID, unsigned short &aOUTRow, unsigned short &aOUTColumn) {
    bool found = false;
    if (uiUniqueID == aUniqueID) {
        aOUTRow = uiRow;
        aOUTColumn = uiColumn;
        found = true;
    } else {
        for (unsigned short uiindex = 0; !found && uiindex < ChildA.QSize(); ++uiindex)
            found = (&ChildA.GetFirst())[uiindex]->FindLocation(aUniqueID, aOUTRow, aOUTColumn);
    }
    return found;
}

namespace Workshop {

const WorkshopMenuNode &GetRootMenuNode() {
    return RootNode;
}

void GetWorkshopContainer(TESObjectREFR &arWorkShop, NiPointer<TESObjectREFR> &arspOutWorkshopCont) {
    if (arWorkShop.GetObjectReference()->GetFormType() == CONT_ID)
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arWorkShop.GetHandle(), arspOutWorkshopCont);
    else
        arspOutWorkshopCont = arWorkShop.GetLinkedRef(WorkshopContainerLinkKeyword.QFormT<BGSKeyword>());
}

AutoItemRecipeMaps::AutoItemRecipeMaps() {
    InitItemRecipeMaps();
}

AutoItemRecipeMaps::~AutoItemRecipeMaps() {
    ClearItemRecipeMaps();
}

void EnumerateLoadedWorkshops(BSTObjectArena<TESObjectREFR *> &arOUTWorkshopsA) {
    auto findAllWorkshopsFunctor = [&](TESObjectREFR *apRef) -> BSContainer::ForEachResult {
        if (IsWorkshopActi(*apRef))
            arOUTWorkshopsA.Add(apRef);
        return BSContainer::Continue;
    };

    tes->ForEachLoadedCell([&](TESObjectCELL &arLoadedCell) -> BSContainer::ForEachResult {
        arLoadedCell.ForEachReference(findAllWorkshopsFunctor);
        return BSContainer::Continue;
    });
}

TESObjectREFR *FindNearestValidWorkshop(const TESObjectREFR &arRef) {
    TESObjectREFR *pnearestWorkshop = nullptr;
    TESObjectCELL *prefCell = arRef.GetParentCell();
    if (prefCell) {
        NiPoint3 refPosition = arRef.GetLocationOnReference();
        float nearestDistance2 = FLT_MAX;
        auto findNearestWorkshopFunctor = [&](TESObjectREFR *apTestWorkshopRef) -> BSContainer::ForEachResult {
            if (IsWorkshopActi(*apTestWorkshopRef)) {
                float distance2 = (apTestWorkshopRef->GetLocationOnReference() - refPosition).SqrLength();
                if (distance2 < nearestDistance2 && IsReferenceWithinBuildableArea(*apTestWorkshopRef, arRef)) {
                    nearestDistance2 = distance2;
                    pnearestWorkshop = apTestWorkshopRef;
                }
            }
            return BSContainer::Continue;
        };

        tes->ForEachLoadedCell([&](TESObjectCELL &arLoadedCell) -> BSContainer::ForEachResult {
            if (arLoadedCell.GetWorldSpace() == prefCell->GetWorldSpace())
                arLoadedCell.ForEachReference(findNearestWorkshopFunctor);
            return BSContainer::Continue;
        });
    }
    return pnearestWorkshop;
}

bool IsScrappingBlocked(const TESObjectREFR &arRef) {
    if (WorkshopNoScrapKeyword_DO.QForm())
        return arRef.HasKeyword(static_cast<const BGSKeyword *>(WorkshopNoScrapKeyword_DO.QForm()), 0);
    return false;
}

void FindAndRemoveHolotapeFromTerminal(TESObjectREFR &arRef) {
    if (arRef.GetObjectReference()->GetFormType() == TERM_ID) {
        TESBoundObject *pterminalHolotape = nullptr;
        arRef.ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            if (arItem.QObject() && arItem.QObject()->GetFormType() == NOTE_ID)
                pterminalHolotape = arItem.QObject();
            return BSContainer::Stop;
        });

        if (pterminalHolotape) {
            BSTSmartPointer<ExtraDataList> spextra;
            pPlayer->AddInventoryItem(pterminalHolotape, spextra, 1, nullptr, nullptr, nullptr);
        }
    }
}

unsigned int AdjustScrapComponentCount(const TESObjectREFR &arRef, const TESForm &arRewardItem, unsigned int aCount) {
    return AdjustScrapComponentCount((arRef.GetFormTypeAsChar() == 65 ? &arRef : 0) ? arRef.GetOriginalObjectReference() :
        arRef.GetObjectReference(), arRewardItem, aCount);
}

bool HasRecipe(const TESObjectREFR &arRef) {
    return ((arRef.GetFormTypeAsChar() == ACHR_ID ? &arRef : 0) ? arRef.GetOriginalObjectReference() : arRef.GetObjectReference())->CheckInGameFormFlags(1);
}

bool CanSelectPlacementRef() {
    NiPointer<TESObjectREFR> reference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hPlacementItem, reference);
    const TESObjectREFR *resolved = reference;
    return resolved && WorkshopCanSelectRef(*resolved);
}

bool WorkshopCanCreateRef(const TESObjectREFR *apWorkshop, const TESObjectREFR &arRef) {
    bool bvalid = false;
    bool projectileCheck = !arRef.IsProjectile();
    if (!TESContainer::ContainerCanHoldForm(arRef.GetObjectReference()) || !projectileCheck) {
        TESBoundObject *pbase = (arRef.GetFormTypeAsChar() == ACHR_ID ? &arRef : 0) ? arRef.GetOriginalObjectReference() : arRef.GetObjectReference();
        if (pbase) {
            BGSConstructibleObject *precipe = GetRecipe(((arRef.GetFormTypeAsChar() == ACHR_ID ? &arRef : 0) ? arRef.GetOriginalObjectReference() : arRef.GetObjectReference())->GetFormID());
            if (precipe && !precipe->CheckFormFlags(0x20) && precipe->QCreatedItem() && (!apWorkshop
                || apWorkshop->HasKeyword(precipe->QBenchKeyword(), 0)) && (GetStoredItemCount(*pbase)
                || precipe->QConditions().IsTrue(pPlayer, pPlayer))) {
                TESForm *createdItem = precipe->QCreatedItem();
                bvalid = pbase == createdItem;
                if (!bvalid && createdItem && createdItem->GetFormTypeAsChar() == FLST_ID)
                    bvalid = static_cast<BGSListForm *>(createdItem)->ContainsItem(pbase);
            }
        }
    }
    return bvalid;
}

bool IsActiveExplosive(TESObjectREFR &arRef) {
    bool isExploding = false;
    Projectile *pactivatedProjectile = arRef.IsProjectile();
    if (pactivatedProjectile) {
        float timer = !pactivatedProjectile->GetProjectileBase()->GetExplosion() ? 0.0f : pactivatedProjectile->GetExplosionTimer();
        if (timer > 0.0f && timer < FLT_MAX)
            isExploding = true;
    }
    if (!isExploding) {
        BGSDestructibleObjectForm *pdof = BGSDestructibleObjectForm::GetDestructionForm(arRef.GetObjectReference());
        if (pdof && pdof->GetData()) {
            float healthPerc = arRef.QExtra().GetObjectHealth();
            if (pdof->CalculateDangerousExplosionTerminalTime(static_cast<int>(healthPerc / pdof->GetMaxHealth(&arRef) * 100.0f), 0.0f,
                0.0f, 0, 0) > 0.0f)
                isExploding = true;
        }
    }
    return isExploding;
}

SettingT<GameSettingCollection> sWorkshopScrapItemPrompt("sWorkshopScrapItemPrompt", "Scrap %s?");
SettingT<GameSettingCollection> sWorkshopScrapPrompt("sWorkshopScrapPrompt", "Scrap?");
SettingT<GameSettingCollection> sWorkshopStoreItemPrompt("sWorkshopStoreItemPrompt", "Store %s in the Workshop?");
SettingT<GameSettingCollection> sWorkshopWire("sWorkshopWire", "Wire");

void RequestStorePlacementItem(const ContextData &arContext) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spitem(hPlacementItem);
    if (spitem && CanStoreRef(*spitem)) {
        char cmessage[256];
        BSsprintf(cmessage, 256, sWorkshopStoreItemPrompt.String(),
            spitem->IsSpline() ? sWorkshopWire.String() : spitem->GetDisplayFullName());
        MessageMenuManager::QInstance().CreateYesNoMessage("", cmessage, new RequestStoreCallback(*spitem, arContext),
            WARN_INGAME_MESSAGE, false, false);
    }
}

SettingT<INISettingCollection> bWorkshopShowItemsUsedMessage("bWorkshopShowItemsUsedMessage:Workshop", false);

RequestRepairCallback::RequestRepairCallback(TESObjectREFR &arRepairRef, BGSConstructibleObject *apRecipe) {
    hRepairRef = arRepairRef.GetHandle();
    pRecipe = apRecipe;
}

SettingT<GameSettingCollection> sWorkshopRepairItemPrompt("sWorkshopRepairItemPrompt", "Repair %s for:");

SettingT<GameSettingCollection> sWorkshopCannotRepairItemPrompt("sWorkshopCannotRepairItemPrompt",
    "You do not have components to repair %s:");

}  // namespace Workshop

bool Workshop::FindWorkshopEditItem::IsValid(TESObjectREFR &arRefr) const {
    NiPointer<TESObjectREFR> raw;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop::hCurrentWorkshop, raw);
    bool result = Workshop::IsWorkshopItem(arRefr);
    const TESObjectREFR *spworkshop = raw;
    bool bResult;
    if ((result || (arRefr.IsWorkshopNPC() && !arRefr.IsDead(true)) || ((Workshop::WorkshopCanScrapRef(arRefr, false)
        || Workshop::WorkshopCanCreateRef(spworkshop, arRefr) || Workshop::CanStoreRef(arRefr) || Workshop::IsInventoryItem(arRefr))
        && Workshop::IsReferenceWithinBuildableArea(*spworkshop, arRefr))) && !arRefr.HasUsedMarker())
        bResult = true;
    else
        bResult = false;
    return bResult;
}

namespace Workshop {

float FindWorkshopEditItem::QCastDistance() const {
    return 600.0f;
}

}  // namespace Workshop

bool Workshop::FindCurrentPowerGenerator::IsValid(TESObjectREFR &arRefr) const {
    bool result = arRefr.GetActorValue(ActorValue::QWORKSHOP_POWER_CONNECTION()) != 0.0f
        || arRefr.HasKeyword(static_cast<const BGSKeyword *>(PowerUtils::PowerConnectionKeyword.QForm()), 0);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spplacementItem(Workshop::hPlacementItem);
    if (result && spplacementItem && spplacementItem->IsSpline()) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,
            HandleManager> > spotherEnd(Workshop::hFirstPowerConnection);
        if (spotherEnd && spotherEnd != &arRefr) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,
                HandleManager> > spworkshop(Workshop::hCurrentWorkshop);
            if (spworkshop) {
                ExtraData *pextra = static_cast<ExtraData *>(spworkshop->GetExtraData(191));
                if (pextra && pextra->AreDirectlyConnected(arRefr, *spotherEnd))
                    result = false;
            }
        }
    }
    return result;
}

namespace Workshop {

float FindCurrentPowerGenerator::QCastDistance() const {
    return 600.0f;
}

FindMagnetismRefrenceAlongLook::FindMagnetismRefrenceAlongLook() : hMagRefr(BSUntypedPointerHandle<21, 5>::hNull) {}

}  // namespace Workshop

bool Workshop::FindMagnetismRefrenceAlongLook::IsValid(TESObjectREFR &arRefr) const {
    bool bvalid = false;
    if (arRefr.GetHandle() != Workshop::hPlacementItem) {
        NiPointer<TESObjectREFR> spWorkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop::hCurrentWorkshop, spWorkshop);
        bvalid = Workshop::IsWorkshopItem(arRefr) || Workshop::WorkshopCanCreateRef(spWorkshop, arRefr);
    }
    return bvalid;
}

namespace Workshop {

void FindMagnetismRefrenceAlongLook::operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aPointerHandle,
                                              const NiPoint3 &arPoint3) {
    hMagRefr = aPointerHandle;
}

float FindMagnetismRefrenceAlongLook::QCastDistance() const {
    return 500.0f;
}

UpdateAllSplinesFunc::UpdateAllSplinesFunc(const ContextData &arContext,
                                           BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) : rContext(arContext),
                                           hRef(ahRef), bAllSplinesValid(true) {}

bool UpdateAllSplinesFunc::QAllSplinesValid() const {
    return bAllSplinesValid;
}

SettingT<INISettingCollection> fWorkshopShapeCastMinNormal("fWorkshopShapeCastMinNormal:Workshop", 0.8f);

hknpWorkshopCastCollector::~hknpWorkshopCastCollector() {}

TESObjectREFR *hknpWorkshopCastCollector::QSettledRef() const {
    return pSettledRef;
}

const hknpBodyId hknpWorkshopCastCollector::QSettledCombinedObjectBody() const {
    return SettledCombinedObjectBody;
}

unsigned int hknpClosestConnectPointCollector::GetCandidateCount() const {
    if (FLT_MAX != ClosestConnectPoint.fDistance)
        return CandidatesA.QSize() + 1;
    return 0;
}

const MatchingConnectPoint *hknpClosestConnectPointCollector::GetBestMatchingConnectPoint(unsigned int aCandidateIndex) const {
    if (FLT_MAX != ClosestConnectPoint.fDistance) {
        if (aCandidateIndex != 0 && aCandidateIndex <= CandidatesA.QSize())
            return CandidatesA[aCandidateIndex + -1];
        return &ClosestConnectPoint;
    }
    return 0;
}

unsigned int hknpCountIntersectingRefsCollector::QCount() const {
    return uiCount;
}

void SetPowerConnectionItem(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    hCurrentPowerConnection = ahRef;
}

unsigned int GetStoredItemCount(const TESForm &arItem) {
    unsigned int uicount = 0;
    TESObjectREFRPtr spworkshop(hCurrentWorkshop);
    if (spworkshop) {
        ExtraData *pextra = static_cast<ExtraData *>(spworkshop->GetExtraData(EXTRA_WORKSHOP));
        if (pextra) {
            const TESForm *pbuildForm = &arItem == pSplineEndpointMarker ? WorkshopSplineObject.QForm() : &arItem;
            unsigned int uiBuildFormID = pbuildForm ? pbuildForm->GetFormID() : arItem.GetFormID();
            pextra->ForEachDeletedItem([&](const DeletedItemInfo *apInfo) -> BSContainer::ForEachResult {
                if (apInfo && apInfo->uiFormID == uiBuildFormID)
                    uicount = apInfo->uiCount;
                return uicount ? BSContainer::Stop : BSContainer::Continue;
            });
        }
    }
    return uicount;
}

void ToggleSnapMode() {
    bSnapMode = !bSnapMode;
}

void HighlightPowerConnections(TESObjectCELL *apCell) {
    TESObjectREFRPtr sproot(hFirstPowerConnection);
    auto highlightConnectionsFunc = [&](TESObjectREFR *apRefr) -> BSContainer::ForEachResult {
        if (apRefr && PowerUtils::ItemIsPowerConnection(*apRefr) && apRefr->Get3D()) {
            if (sproot != apRefr && (!sproot || CheckSplineConnectionDistance(*sproot, *apRefr)))
                SetHightlightedItem(apRefr->Get3D());
        }
        return BSContainer::Continue;
    };

    if (apCell && apCell->GetInterior()) {
        apCell->ForEachReference(highlightConnectionsFunc);
    } else {
        tes->GetGridCellA()->ForEachAttachedCell([&](TESObjectCELL &arCell) -> BSContainer::ForEachResult {
            arCell.ForEachReference(highlightConnectionsFunc);
            return BSContainer::Continue;
        });
    }
}

void HighlightAssignedReferences(Actor &arOwnerActor) {
    if (!pPlayer->QPlayerHasActorDoingCommand()) {
        TESObjectREFR *pworkbench = GetWorkshop(arOwnerActor);
        if (pworkbench) {
            ExtraLinkedRefChildren *pchildrenExtra = static_cast<ExtraLinkedRefChildren *>(pworkbench->GetExtraData(EXTRA_LINKED_REF_CHILDREN));
            if (pchildrenExtra) {
                pchildrenExtra->LinkedChildrenA.ForEach([&](ExtraLinkedRefChildren::LinkedRefChild &arChild) -> BSContainer::ForEachResult {
                    TESObjectREFRPtr spitem(arChild.hREFR);
                    if (spitem != nullptr && arChild.pKeyword == WorkshopItemKeyword.QForm() && &arOwnerActor == spitem->QExtra().GetOwnerAsRef()) {
                        NiAVObject *pref3D = spitem->Get3D();
                        if (pref3D)
                            SetHightlightedItem(pref3D);
                    }
                    return BSContainer::Continue;
                });
            }
        }
    }
}

void ForwardCastCollector::addHit(const hknpCollisionResult &arHit) {
    TESObjectREFR *pBodyIdRef = TESHavokUtilities::FindBodyIdRef(*pPhysicsWorld, arHit.m_hitBodyInfo.m_bodyId);
    if (!pBodyIdRef || !pBodyIdRef->IsSpline())
        hknpClosestHitCollector::addHit(arHit);
}

SettingT<INISettingCollection> fWorkshopForwardCastMaxXYBound("fWorkshopForwardCastMaxXYBound:Workshop", 0.75f);

IsLocationValidPrimitiveVisitor::IsLocationValidPrimitiveVisitor(const NiPoint3 &arLocation) : kLocation(arLocation), uiPrimitiveCount(0),
                                                                 bValid(false) {
    kLocation.z += 3.0f;
}

bool IsLocationValidPrimitiveVisitor::QValid() const {
    return bValid;
}

unsigned int IsLocationValidPrimitiveVisitor::QPrimitiveCount() const {
    return uiPrimitiveCount;
}

SettingT<INISettingCollection> fWorkshopSupportedItemRayCastStart("fWorkshopSupportedItemRayCastStart:Workshop", 16.0f);
SettingT<INISettingCollection> fWorkshopSupportedItemRayCastLength("fWorkshopSupportedItemRayCastLength:Workshop", 64.0f);
SettingT<INISettingCollection> fWorkshopSupportedItemBoundsMult("fWorkshopSupportedItemBoundsMult:Workshop", 0.9f);
SettingT<INISettingCollection> fWorkshopThinItemCeilingCheckHeight("fWorkshopThinItemCeilingCheckHeight:Workshop", 16.0f);

void InitAssignmentCategoryActorValuePointers() {
    ppAssignmentCategoryActorValueFormsA[1] = &ActorValue::QRESOURCE_FOOD();
    ppAssignmentCategoryActorValueFormsA[2] = &ActorValue::QRESOURCE_SAFETY();
}

MainStatusHandler::MainStatusHandler() {
    MainStatus::RegisterForStageEvents(this);
}

MainStatusHandler::~MainStatusHandler() {
    MainStatus::UnregisterForStageEvents(this);
}

Workshop::MainStatusHandler StatusHandler;

AssignmentCategory GetAssignmentCategoryForActor(TESObjectREFR &arActor) {
    AssignmentCategory category = UNASSIGNED;
    const ActorValueInfo *pprovisionerAV = WorkshopResourceProvisionerAVObject.QFormT<ActorValueInfo>();
    if (pprovisionerAV && arActor.GetActorValue(*pprovisionerAV) > 0.0f) {
        category = PROVISIONER;
    } else {
        TESObjectREFR *pworkbench = GetWorkshop(arActor);
        if (pworkbench) {
            ExtraLinkedRefChildren *pchildrenExtra = static_cast<ExtraLinkedRefChildren *>(pworkbench->GetExtraData(EXTRA_LINKED_REF_CHILDREN));
            if (pchildrenExtra) {
                pchildrenExtra->LinkedChildrenA.ForEach([&](ExtraLinkedRefChildren::LinkedRefChild &arChild) -> BSContainer::ForEachResult {
                    TESObjectREFRPtr spitem(arChild.hREFR);
                    if (spitem != nullptr && arChild.pKeyword == WorkshopItemKeyword.QForm()) {
                        // Beds are not an assignment.
                        if (spitem->GetBaseActorValue(ActorValue::QRESOURCE_BED()) == 0.0f && &arActor == spitem->QExtra().GetOwnerAsRef()) {
                            for (unsigned int i = 0; (category == UNASSIGNED || category == MISCELLANEOUS) && i < COUNT; ++i) {
                                const TESForm *pavForm = ppAssignmentCategoryActorValueFormsA[i];
                                const ActorValueInfo *pav = nullptr;
                                if (pavForm)
                                    pav = pavForm->GetFormType() == AVIF_ID ? static_cast<const ActorValueInfo *>(pavForm)
                                                                            : static_cast<const BGSDefaultObject *>(pavForm)->QFormT<ActorValueInfo>();
                                if (pav && spitem->GetBaseActorValue(*pav) > 0.0f)
                                    category = static_cast<AssignmentCategory>(i);
                            }
                            if (category == UNASSIGNED)
                                category = MISCELLANEOUS;
                        }
                    }
                    return category == UNASSIGNED || category == MISCELLANEOUS ? BSContainer::Continue : BSContainer::Stop;
                });
            }
        }
    }
    return category;
}

SettingT<GameSettingCollection> fPlayerOutsideBuildAreaTimerDuration("fPlayerOutsideBuildAreaTimerDuration", 5.0f);

BGSDefaultObject WorkshopLinkedBuildAreaEdgeKeyword("WorkshopLinkedBuildAreaEdgeKeyword", 4,
    "Buildable area edge references are linked to a workshop using this keyword.");

WorkshopReferenceEventSink::WorkshopReferenceEventSink() {}

WorkshopReferenceEventSink::~WorkshopReferenceEventSink() {}

}  // namespace Workshop

BSEventNotifyControl Workshop::WorkshopReferenceEventSink::ProcessEvent(const TESHarvestEvent::ItemHarvested &arEvt,
    BSTEventSource<TESHarvestEvent::ItemHarvested> *) {
    TESObjectREFR *pworkshop = arEvt.pReferenceHarvested;
    if (!pworkshop)
        return Continue;
    if (!pworkshop->QExtra().GetLinkedRef(static_cast<BGSKeyword *>(Workshop::WorkshopItemKeyword.QForm()), true))
        return Continue;
    if (!Workshop::bEnabled)
        return Continue;
    VatsEffectControl::Disable(true);
    return Continue;
}

BSEventNotifyControl Workshop::WorkshopReferenceEventSink::ProcessEvent(const TESOpenCloseEvent &arEvt,
    BSTEventSource<TESOpenCloseEvent> *) {
    NiPointer<TESObjectREFR> spactivated = arEvt.pRef;
    if (arEvt.pRef) {
        TESObjectREFR *pworkshop = arEvt.pRef->QExtra().GetLinkedRef(static_cast<BGSKeyword *>(Workshop::WorkshopItemKeyword.QForm()),
            true);
        if (pworkshop && TESObjectACTI::IsSwitch(arEvt.pRef->GetObjectReference()) && !Workshop::ItemNeedsRepair(arEvt.pRef))
            TaskQueueInterface::GetInstance()->QueueProcessWorkshopSwitchEvent(*pworkshop, *spactivated, arEvt.bOpened);
    }
    return Continue;
}

namespace Workshop {

BSEventNotifyControl WorkshopReferenceEventSink::ProcessEvent(const Bleedout::Event &arEvent,
                                                              BSTEventSource<Bleedout::Event> *apTEventSource) {
    if (arEvent.pActorBleedingOut)
        HandleTurretLifeStateChange(*arEvent.pActorBleedingOut);
    return Continue;
}

}  // namespace Workshop

BSEventNotifyControl Workshop::WorkshopReferenceEventSink::ProcessEvent(const TESDestructionStageChangedEvent &arEvt,
    BSTEventSource<TESDestructionStageChangedEvent> *) {
    NiPointer<TESObjectREFR> spdamaged = arEvt.hObject;
    if (spdamaged) {
        TESObjectREFR *pworkshop = spdamaged->QExtra().GetLinkedRef(static_cast<BGSKeyword *>(Workshop::WorkshopItemKeyword.QForm()), true);
        if (pworkshop) {
            bool brepaired = Workshop::ItemNeedsRepair(spdamaged);
            bool bdestroyed = !arEvt.uiEndingStage && arEvt.uiStartingStage > 0;
            if (brepaired || bdestroyed)
                TaskQueueInterface::GetInstance()->QueueProcessWorkshopDestructionEvent(*pworkshop, *spdamaged, brepaired, bdestroyed);
        }
    }
    return Continue;
}

namespace Workshop { namespace {

BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CreatedPhysicsA;

void RemovePhysicsForScrappableWorkshopReferences() {
    CreatedPhysicsA.ForEach([](const NiPointer<bhkNPCollisionObject> &aspCol) -> BSContainer::ForEachResult {
        aspCol->RemoveFromWorld();
        aspCol->ReleaseSystemInstance();
        NiAVObject *psceneGraph = aspCol->GetSceneGraphObject();
        if (psceneGraph) {
            psceneGraph->SetCollisionObject(nullptr);
            aspCol->SetSceneGraphObject(nullptr);
        }
        return BSContainer::Continue;
    });
    CreatedPhysicsA.Clear(true);
}

}}  // namespace Workshop

namespace Workshop {

void RequestExitWorkshop(bool aAllowReentry) {
    ExitSignaled = true;
    AllowReentryOnExit = aAllowReentry;
}

void UpdateItemZRot(bool abClockwiseRotation, float afGain, bool aJump) {
    if (hSnappedReference != BSUntypedPointerHandle<>::hNull) {
        unsigned int count = SnapCandidateCount;
        if (count > 1) {
            if (aJump) {
                unsigned int index = CurrentSnapCandidate + (abClockwiseRotation ? 1 : -1);
                if (static_cast<int>(index) < 0) {
                    bRotateOutsideUpdate = false;
                    CurrentSnapCandidate = count - 1;
                    return;
                }
                CurrentSnapCandidate = static_cast<int>(index) < static_cast<int>(count) ? index : 0;
            }
            bRotateOutsideUpdate = false;
            return;
        }
    }
    if (afGain > 1.0f) {
        afGain = 1.0f;
    } else if (afGain < 0.0f)
        afGain = 0.0f;
    if (bSnapMode)
        afGain = 1.0f;
    float fRotMod = DEG_TO_RAD * fItemRotationSpeed.uValue.f;
    if (!abClockwiseRotation)
        fRotMod = -fRotMod;
    float fangle = fRotMod * afGain;
    fItemZRotDelta = fangle;
    float angle = fmodf(fItemZRotation + fangle, DEG_360);
    if (angle < 0.0f)
        angle += DEG_360;
    fItemZRotation = angle;
    bRotateOutsideUpdate = true;
}

void SetFurnitureUsed(TESObjectREFR &arFurniture, bool aUsed) {
    if (!arFurniture.IsFurniture())
        return;
    arFurniture.FreeUpAllMarkers();
    TESObjectREFR *resolved = arFurniture.GetFormTypeAsChar() == ACHR_ID ? &arFurniture : 0;
    TESBoundObject *sub;
    if (resolved)
        sub = arFurniture.GetOriginalObjectReference();
    else
        sub = arFurniture.GetObjectReference();
    for (unsigned int i = 0; i < static_cast<TESFurniture *>(sub)->QNumMarkers(); ++i)
        arFurniture.SetMarkerUsed(i, *pPlayer, aUsed, true);
}

void ExpandActiveEdit() {
    ExpandActiveEditRequested = true;
}

void UpdateItemPanDistance(const ContextData &arContext, bool abLeft, float afGain) {
    float fX = PlacementItemTranslLS.x;
    PlacementItemTranslLS.x = (!abLeft ? -(fItemHoldDistantSpeed.Float() * afGain) : fItemHoldDistantSpeed.Float() * afGain) + fX;
    if (!CheckFreeMovePosition(arContext))
        PlacementItemTranslLS.x = fX;
}

void UpdateItemVerticalDistance(const ContextData &arContext, bool abUp, float afGain) {
    float fZ = PlacementItemTranslLS.z;
    PlacementItemTranslLS.z = (!abUp ? -(fItemHoldDistantSpeed.Float() * afGain) : fItemHoldDistantSpeed.Float() * afGain) + fZ;
    if (!CheckFreeMovePosition(arContext))
        PlacementItemTranslLS.z = fZ;
}

void ResetItemLocalSpaceTransl() {
    float fZ = NiPoint3::ZERO.z;
    PlacementItemTranslLS.x = NiPoint3::ZERO.x;
    PlacementItemTranslLS.z = fZ;
    PlacementItemTranslLS.y = 300.0f;
}

bool CanGoUp() {
    unsigned int uiValue = 0;
    return GetSelectedWorkshopMenuNode(uiCurrentRow + 1, uiValue) != 0;
}

bool CanGoLeft() {
    unsigned int uiValue = 0;
    return GetSelectedWorkshopMenuNode(uiCurrentRow, uiValue) && uiValue > 0;
}

bool CanGoRight() {
    unsigned int uiValue = 0;
    WorkshopMenuNode *pSelectedWorkshopMenuNode = GetSelectedWorkshopMenuNode(uiCurrentRow, uiValue);
    return pSelectedWorkshopMenuNode && uiValue < pSelectedWorkshopMenuNode->pParent->ChildA.QSize() - 1;
}

bool ChangeFocusedRowSelection(bool aRight, const ContextData &arContext) {
    bool canBuild = false;
    unsigned int column = 0;
    WorkshopMenuNode *pnode = GetSelectedWorkshopMenuNode(uiCurrentRow, column);
    if (pnode) {
        if ((!aRight && column < pnode->pParent->ChildA.QSize() - 1) || (aRight && column)) {
            canBuild = true;
            unsigned int total = column + (aRight ? -1 : 1);
            pnode->bSelected = false;
            (&pnode->pParent->ChildA.GetFirst())[total]->bSelected = true;
            CurrentPlacementItemData.Clear();
            column = 0;
            bool bHasAvailable = GetAvailableCount(column, uiCurrentRow, total) && column > 0;
            if (!bEditMode && bHasAvailable)
                CreateNewReference(arContext, false);
            if (hPlacementItem != BSUntypedPointerHandle<>::hNull && (bHasAvailable || !CanScrapPlacementRef(true)))
                ChangeVATSShaderBasedOnNewSelection(arContext.pParentCell);
        }
    }
    return canBuild;
}

bool HasActiveEditItem() {
    return hPlacementItem != BSUntypedPointerHandle<21, 5>::hNull && bActiveEdit;
}

bool IsActiveEditItem(TESObjectREFR &arRefr) {
    return bActiveEdit && hPlacementItem != BSUntypedPointerHandle<21, 5>::hNull && hPlacementItem == arRefr.GetHandle();
}

bool HasPlacementItem() {
    return hPlacementItem != BSUntypedPointerHandle<21, 5>::hNull;
}

bool IsNewWorkshopItem(TESObjectREFR &arItem) {
    return !bEditMode && bEnabled && arItem.GetHandle() == hPlacementItem;
}

bool IsPlacementItem(TESObjectREFR &arItem) {
    return bEnabled && arItem.GetHandle() == hPlacementItem && (!bEditMode || bActiveEdit);
}

bool QConfirmingExit() {
    return bConfirmingExit;
}

bool CheckWire(BGSConstructibleObject *apObj) {
    TESForm *pForm = apObj ? apObj->QCreatedItem() : 0;
    return pForm && pForm == pSplineEndpointMarker;
}

bool GetIsWireArt(BGSArtObject *apArtObj) {
    if (apArtObj)
        return apArtObj->HasKeyword(static_cast<const BGSKeyword *>(WorkshopIconWire.QForm()), 0);
    return false;
}

bool CanPlaceItem() {
    NiPointer<TESObjectREFR> kPointer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hPlacementItem, kPointer);
    bool bvalidPlacement = false;
    if (kPointer)
        bvalidPlacement = ExternalPlacementStatus == VALID_PLACEMENT;
    return bvalidPlacement;
}

unsigned int GetPopulation(const TESObjectREFR &arWorkshop) {
    if (WorkshopPopulation_DO.QForm())
        return static_cast<int>(arWorkshop.GetBaseActorValue(*static_cast<const ActorValueInfo *>(WorkshopPopulation_DO.QForm())));
    return 0;
}

unsigned int GetHappiness(const TESObjectREFR &arWorkshop) {
    if (WorkshopHappiness_DO.QForm())
        return static_cast<int>(arWorkshop.GetActorValue(*static_cast<const ActorValueInfo *>(WorkshopHappiness_DO.QForm())));
    return 0;
}

unsigned int GetHappinessRatingTarget(const TESObjectREFR &arWorkshop) {
    if (WorkshopRatingHappinessTarget_DO.QForm())
        return static_cast<int>(arWorkshop.GetActorValue(*static_cast<const ActorValueInfo *>(WorkshopRatingHappinessTarget_DO.QForm())));
    return 0;
}

int GetPowerRating(const TESObjectREFR &arWorkshop) {
    BSExtraData *pExtra = 0;
    {
        pExtra = arWorkshop.QExtra().GetExtraData(EXTRA_WORKSHOP);
    }
    return pExtra ? static_cast<ExtraData *>(pExtra)->QPowerRating() : 0;
}

BGSConstructibleObject *GetRecipe(const TESObjectREFR &arItem) {
    if (arItem.GetFormTypeAsChar() == 65 ? &arItem : 0)
        return GetRecipe(arItem.GetOriginalObjectReference()->GetFormID());
    return GetRecipe(arItem.GetObjectReference()->GetFormID());
}

bool GetSelectedNodeInRowHasChildren(unsigned int auiRow) {
    unsigned int uiValue = 0;
    WorkshopMenuNode *pSelectedWorkshopMenuNode = GetSelectedWorkshopMenuNode(auiRow, uiValue);
    return pSelectedWorkshopMenuNode && pSelectedWorkshopMenuNode->ChildA.QSize() > 0;
}

const char *GetRecipeDisplayName(const BGSConstructibleObject &arRecipe) {
    if (pSplineEndpointMarker != arRecipe.QCreatedItem())
        return TESFullName::GetFullName(arRecipe.QCreatedItem());
    return sWireDisplayName.String();
}

BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AllWorkshopsA;

const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> &QAllWorkshopsArray() {
    return AllWorkshopsA;
}

void IncrementSelectedNodeFormListSelection() {}

void CopyLinkedContainerContents(TESObjectREFR &arRefr) {
    NiPointer<TESObjectREFR> spcont;
    GetWorkshopContainer(arRefr, spcont);

    arRefr.QExtra().ForEachLinkedRefChild([&](BSPointerHandle<TESObjectREFR> arhItem) -> BSContainer::ForEachResult {
        TESObjectREFRPtr spitem(arhItem);
        if (spitem != nullptr && spitem->GetObjectReference()->GetFormType() == FURN_ID) {
            TESFurniture *pfurn = static_cast<TESFurniture *>(spitem->GetObjectReference());
            if (pfurn->IsWorkbench(nullptr))
                spitem->RemoveAllItems(spcont, IRR_NONE);
        }
        return BSContainer::Continue;
    }, WorkshopItemKeyword.QFormT<BGSKeyword>());
}

ItemPlacedEvent::ItemPlacedEvent(TESObjectREFR *apWorkshop, TESObjectREFR *apRefr) : spWorkshop(apWorkshop), spPlacedItem(apRefr) {}

ItemRepairedEvent::ItemRepairedEvent(TESObjectREFR *apWorkshop, TESObjectREFR *apRefr) : spWorkshop(apWorkshop), spRepairedItem(apRefr) {}

ItemMovedEvent::ItemMovedEvent(TESObjectREFR *apWorkshop, TESObjectREFR *apRefr) : spWorkshop(apWorkshop), spMovedItem(apRefr) {}

ItemDestroyedEvent::ItemDestroyedEvent(TESObjectREFR *apWorkshop, TESObjectREFR *apObjDestroyed) : spWorkshop(apWorkshop),
                                       spObjectDestroyed(apObjDestroyed) {}

ItemGrabbedEvent::ItemGrabbedEvent(TESObjectREFR *apWorkshop, TESObjectREFR *apObjGrabbed) : spWorkshop(apWorkshop),
                                   spGrabbedItem(apObjGrabbed) {}

PowerOnEvent::PowerOnEvent(TESObjectREFR *apItem, TESObjectREFR *apPowerSource) : spItem(apItem), spPowerSource(apPowerSource) {}

PowerOffEvent::PowerOffEvent(TESObjectREFR *apItem) : spItem(apItem) {}

ContextData::ContextData(const NiPoint3 &arLookPos, const NiPoint3 &arLookDir, float afZAngle, TESObjectCELL *apParentCell,
                         TESWorldSpace *apWorldSpace) : LookPos(arLookPos), LookDir(arLookDir), fZAngle(afZAngle),
                         pParentCell(apParentCell), pWorldSpace(apWorldSpace) {}

ContextData::ContextData(const ContextData &arActor) : LookPos(arActor.LookPos), LookDir(arActor.LookDir), fZAngle(arActor.fZAngle),
                         pParentCell(arActor.pParentCell), pWorldSpace(arActor.pWorldSpace) {}

ContextData::ContextData(const Actor &arActor)
    : LookPos(NiPoint3::ZERO), LookDir(NiPoint3::UNIT_Y), fZAngle(arActor.GetAngleOnReference().z), pParentCell(arActor.GetParentCell()),
      pWorldSpace(arActor.GetWorldSpace()) {
    arActor.GetEyeVector(LookPos, LookDir, false);
}

TESObjectREFR *FindNearbyWorkshop(StartWorkshopStatus &arStatus) {
    arStatus = NO_NEARBY_WORKSHOP;
    TESObjectREFR *pworkshop = FindNearestValidWorkshop(*pPlayer);
    if (pworkshop) {
        if (bEnabled)
            arStatus = ALREADY_IN_WORKSHOP_MODE;
        else if (pworkshop->IsActivationBlocked() && !PlayerCharacter::IsGodMode())
            arStatus = ACTIVATION_BLOCKED;
        else
            arStatus = OK;
    }
    return pworkshop;
}

void ToggleWorkshopMode(const ContextData &arContext, TESObjectREFR *apWorkshopRefr) {
    if (!bEnabled) {
        StartWorkshop(apWorkshopRefr);
    } else {
        ExitSignaled = true;
        AllowReentryOnExit = true;
    }
}

void SetWorkshopAdjustInputMode(bool abFlag) {
    bool disabled = !abFlag;
    spInputLayer->EnableUserEvent(1, disabled, UserEvents::SENDER_MENU);
    spInputLayer->EnableUserEvent(2, disabled, UserEvents::SENDER_MENU);
}

bool QEnabled() {
    return bEnabled;
}

void ScrapAll(unsigned int &arScrapped, unsigned int &arStored) {
    arScrapped = 0;
    arStored = 0;

    bool wasActive = bEnabled;
    if (!wasActive) {
        StartWorkshopStatus status;
        TESObjectREFR *pworkshop = FindNearbyWorkshop(status);
        if (pworkshop)
            hCurrentWorkshop = pworkshop->GetHandle();
    }

    ContextData context(*pPlayer);
    TESObjectREFRPtr spworkshop(hCurrentWorkshop);
    tes->ForEachLoadedReference([&](TESObjectREFR *apRef) -> BSContainer::ForEachResult {
        if (apRef && !apRef->GetDeleted()) {
            if (WorkshopCanScrapRef(*apRef, false)) {
                bool inBuildableArea = spworkshop && IsReferenceWithinBuildableArea(*spworkshop, *apRef);
                if (inBuildableArea) {
                    TESObjectREFRPtr spref(apRef->GetHandle());
                    ScrapReference(context, spref, nullptr);
                    ++arScrapped;
                }
            } else if (CanStoreRef(*apRef)) {
                TESObjectREFRPtr spref(apRef->GetHandle());
                DestroyItem(context, spref, true, false, false);
                ++arStored;
            }
        }
        return BSContainer::Continue;
    });

    if (!wasActive)
        hCurrentWorkshop = BSPointerHandle<TESObjectREFR>::hNull;
}

bool IsWorkshopActi(const TESObjectREFR &arRefr) {
    return WorkshopKeyword.QForm() && arRefr.HasKeywordDirect(WorkshopKeyword.QFormT<BGSKeyword>());
}

bool DumpPowerGrids(TESObjectREFR &arRefr) {
    return false;
}

}  // namespace Workshop

SettingT<INISettingCollection> bWorkshopItemCastSphere("bWorkshopItemCastSphere:Workshop", false);
SettingT<INISettingCollection> bWorkshopEnableGridBasedSnapping("bWorkshopEnableGridBasedSnapping:Workshop", false);

namespace Workshop {

void UpdateOffline() {
    if (!bEnabled)
        ProcessResourceRecalculations();
}

unsigned int GetObjectCount(const TESForm &apForm) {
    unsigned int count = 0;
    TESObjectREFRPtr spworkshop(hCurrentWorkshop);
    if (spworkshop != nullptr) {
        spworkshop->QExtra().ForEachLinkedRefChild([&](const BSPointerHandle<TESObjectREFR> arhItem) -> BSContainer::ForEachResult {
            if (arhItem != BSPointerHandle<TESObjectREFR>::hNull) {
                TESObjectREFRPtr spitem(arhItem);
                if (spitem && spitem->GetObjectReference() == &apForm)
                    ++count;
            }
            return BSContainer::Continue;
        }, WorkshopItemKeyword.QFormT<BGSKeyword>());
    }
    return count;
}

}  // namespace Workshop

SettingT<INISettingCollection> fWorkshopSnapIntersectAdjust("fWorkshopSnapIntersectAdjust:Workshop", 8.0f);

namespace Workshop {

bool IsPowered(TESObjectREFR &arRefr) {
    TESObjectREFR *pworkshop = GetWorkshop(arRefr);
    ExtraData *pworkshopExtra = pworkshop ? static_cast<ExtraData *>(pworkshop->GetExtraData(EXTRA_WORKSHOP)) : nullptr;
    return pworkshopExtra && pworkshopExtra->IsPowered(arRefr);
}

bool QIsInEditMode() {
    return bMenuModeFlag;
}

void InitSDM() {
    TESObjectREFR_Events::RegisterForOpenCloseEvent(&kReferenceEventSink);
    TESObjectREFR_Events::RegisterForDestructionStageChanged(&kReferenceEventSink);
    TESHarvestEvent::RegisterSink(&kReferenceEventSink);
    LocationLinked::RegisterSink(&kReferenceEventSink);
    InitItemRecipeMaps();
    Bleedout::RegisterSink(&kReferenceEventSink);
}

bool IsSelectedWorkshopItem(TESObjectREFR &arRefr) {
    return arRefr.GetHandle() == hPlacementItem;
}

bool IsWorkshopItem(const TESObjectREFR &arRefr) {
    bool result = true;
    if (arRefr.IsActor())
        result = !arRefr.IsDead(true);
    if (result) {
        TESObjectREFR *plinkref = arRefr.QExtra().GetLinkedRef(WorkshopItemKeyword.QFormT<BGSKeyword>(), true);
        result = plinkref && IsWorkshopActi(*plinkref);
    }
    return result;
}

TESObjectREFR *GetWorkshop(TESObjectREFR &arRefr) {
    return arRefr.QExtra().GetLinkedRef(WorkshopItemKeyword.QFormT<BGSKeyword>(), true);
}

bool ShouldHideHappinessBar(TESObjectREFR &arWorkshop) {
    return WorkshopHideHappinessBarAVObject.QForm() &&
        arWorkshop.GetActorValue(*static_cast<const ActorValueInfo *>(WorkshopHideHappinessBarAVObject.QForm())) != 0.0f;
}

void SetIsWorkshopItem(TESObjectREFR &arRefr, bool abValue, TESObjectREFR *apWorkshop) {
    if (abValue && apWorkshop)
        arRefr.SetLinkedRef(apWorkshop, WorkshopItemKeyword.QFormT<BGSKeyword>());
    else
        arRefr.SetLinkedRef(nullptr, WorkshopItemKeyword.QFormT<BGSKeyword>());

    if (apWorkshop) {
        BGSLocationRefType *plocRefType = arRefr.GetBaseLocationRefType();
        if (plocRefType)
            apWorkshop->GetCurrentLocation()->AddNewSpecialRef(&arRefr, abValue ? plocRefType : nullptr);
    }
}

BSPointerHandle<TESObjectREFR> GetMapMarkerFromWorkshop(const TESObjectREFR &arRefr) {
    BGSLocation *pworkshopLocation = arRefr.GetCurrentLocation();
    BSPointerHandle<TESObjectREFR> hmapMarker;
    if (pworkshopLocation && IsWorkshopActi(arRefr)) {
        auto findMapMarkerFunc = [&](const SpecialRefData &arData) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult result = BSContainer::Continue;
            if (MapMarkerRefType_DO.QForm() && arData.pType == MapMarkerRefType_DO.QForm()) {
                TESForm *pform = TESForm::GetFormByNumericID(arData.RefData.iRefID);
                if (pform && pform->GetFormType() == REFR_ID)
                    hmapMarker = static_cast<TESObjectREFR *>(pform)->GetHandle();
                result = BSContainer::Stop;
            }
            return result;
        };
        pworkshopLocation->ForEachSpecialRef(findMapMarkerFunc);
    }
    return hmapMarker;
}

}  // namespace Workshop

BGSDefaultObject WorkshopEditorPowerGridKeywordObject("WorkshopEditorPowerGridLink", 4,
    "Keyword used to link Workshop Power Connectors together in the editor.");

namespace {

BGSKeyword *GetEditorPowerGridKeyword() {
    return static_cast<BGSKeyword *>(WorkshopEditorPowerGridKeywordObject.QForm());
}

}  // namespace

namespace Workshop {

PowerUtils::PowerGrid *ExtraData::GetPowerGrid(TESObjectREFR &arRefr) {
    PowerUtils::PowerGrid *presult = nullptr;
    for (PowerUtils::PowerGrid *apGrid : PowerGridA) {
        if (apGrid && apGrid->ContainsNode(&arRefr)) {
            presult = apGrid;
            break;
        }
    }
    return presult;
}

const PowerUtils::PowerGrid *const ExtraData::GetPowerGrid(TESObjectREFR &arRefr) const {
    const PowerUtils::PowerGrid *presult = nullptr;
    for (PowerUtils::PowerGrid *apGrid : PowerGridA) {
        if (apGrid && apGrid->ContainsNode(&arRefr)) {
            presult = apGrid;
            break;
        }
    }
    return presult;
}

void ExtraData::AddDeletedItem(const TESObjectREFR &arRefr) {
    AddDeletedItem(((arRefr.GetFormTypeAsChar() == 65 ? &arRefr : 0) ? arRefr.GetOriginalObjectReference() :
        arRefr.GetObjectReference())->GetFormID(), 1);
}

}  // namespace Workshop

void Workshop::ExtraData::Revert() {
    Workshop::hLastWorkshop = BSUntypedPointerHandle<>::hNull;
    ClearArray(PowerGridA, true);
    ClearArray(DeletedItemA, true);
}
