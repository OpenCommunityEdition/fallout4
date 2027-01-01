#include <float.h>
#include <math.h>
#include "bsanimation/bsanimationgraphmanager.h"
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/misc/bgsimpactmanager.h"
#include "game/misc/taskqueueinterface.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptinventoryobj.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bindings/bgstesobjectrefrbindings.local.h"
#include "game/script/eventhandlers/bgsgamescriptanimcallbackmgr.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorcause.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/extradata/teleportdata.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/workshop.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/teskey.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/bgslocationreftype.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

extern SettingT<GameSettingCollection> sMapMarkerAdded;
namespace SendHUDMessage { void ShowHUDMessage(const char *apcMessageA, const char *apcSoundA, bool abThrottle, bool abWarning); }
namespace TravelMarkerStateChange { void NotifyOfChange(const BSPointerHandle<TESObjectREFR> &ahMarkerRef, const MapMarkerData *apData, unsigned int aSelectedMarkerIndex, bool Discovered); }
namespace GameScript { namespace { bool DropObjectHelper(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, TESForm *apItemForm, unsigned int auiQty, bool abInitiallyDisabled); } }
namespace Workshop { bool IsWorkshopActi(const TESObjectREFR &arRefr); }
namespace Workshop { float GetWorkshopResourceDamage(TESObjectREFR &arWorkshop, const ActorValueInfo &arResource); }
namespace RadioManager { float GetPlayerDistanceToTransmitter(BSPointerHandle<TESObjectREFR> aTransmitterRef); }
namespace GameScript { namespace { void LogOPError(const ActorValueInfo *apInfo, const char *asError, const BSScript::IVirtualMachine *apVM, unsigned int auiStackID); } }
namespace GameScript { namespace { bool FindInventoryObj(const TESObjectREFR &arContainer, unsigned short ausUniqueID, TESBoundObject *&arpBoundObj, unsigned int &aruiStackID); } }
namespace SendUIMessage { void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR> &ahInventoryRef, const TESBoundObject *apUpdateObj); }
namespace DeferredDeleter { void Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &); }
extern TES *tes;
namespace GameScript { bool SaveObjectReferenceHandle(BSStorage &, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &); }
namespace BGSMotorAction { bool SetOn(TESObjectREFR &, bool); }
namespace BGSMotorAction { bool IsOn(TESObjectREFR &); }
namespace BGSConveyorBelt { bool SetOn(TESObjectREFR &, bool); }
namespace BGSConveyorBelt { bool IsOn(TESObjectREFR &); }
namespace BGSConveyorBelt { bool SetReverse(TESObjectREFR &, bool); }
namespace GameScript { namespace { bool ModifyInventoryItemMod(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESForm *, BGSMod::Attachment::Mod *, bool); } }
namespace GameScript { namespace { void AttachRefHelper(TESObjectREFR &, TESObjectREFR &); } }
namespace GameScript { void LogFormError(const TESForm *, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
namespace Workshop { bool CanProduce(TESObjectREFR &); }
namespace GameScript { namespace { bool DisableImpl(TESObjectREFR *, bool, bool, BSScript::IVirtualMachine *, unsigned int); } }
namespace GameScript { namespace { bool DropObjectHelper(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESForm *, unsigned int, bool); } }
namespace GameScript { namespace { bool EnableImpl(TESObjectREFR *, bool, bool, BSScript::IVirtualMachine *, unsigned int); } }
namespace TravelMarkerStateChange { void NotifyOfChange(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const MapMarkerData *, unsigned int, bool); }
namespace GameScript { namespace { unsigned int GetItemCount(TESObjectREFR *, TESForm *, bool, BSScript::IVirtualMachine *, unsigned int); } }
namespace TESHavokUtilities { float GetSceneGraphMass(NiAVObject *); }
namespace RadioManager { float QInvalidStation(); }
namespace GameScript { namespace { bool RecursiveParentSearch(unsigned int, TESObjectREFR *); } }
namespace Workshop { bool IsPowered(TESObjectREFR &); }
namespace GameScript { namespace { void SayTopic(TESObjectREFR *, TESTopic *, TESTopicInfo *, Actor *, TESObjectREFR *, bool); } }
namespace Workshop { bool IsWorkshopActi(const TESObjectREFR &); }
namespace Workshop { bool QEnabled(); }
extern NiPointer<PlayerCharacter> pPlayer;
namespace Workshop { void ToggleWorkshopMode(const ContextData &, TESObjectREFR *); }
namespace Workshop { BGSConstructibleObject *GetRecipe(unsigned int); }
namespace Workshop { void AddStoredItem(TESObjectREFR *, const TESForm *, unsigned int); }
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESObjectREFRBindings.cpp"
namespace GameScript { namespace { bool mem_ObjectReference_Activate(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *, bool); }}
namespace GameScript { namespace { bool mem_ObjectReference_AddDependentAnimatedObjectReference(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_AddItem(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, FormOrInventoryObj, unsigned int, bool); }}
namespace GameScript { namespace { void mem_ObjectReference_AddKeyword(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, const BGSKeyword *); }}
namespace GameScript { namespace { void mem_ObjectReference_AddTextReplacementData(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, const BSFixedString &, TESForm *); }}
namespace GameScript { namespace { void mem_ObjectReference_ApplyConveyorBelt(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const BSFixedString &, float, float, float, bool, bool); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_ApplyHavokImpulse(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, float, float, float, float); }}
namespace GameScript { namespace { void mem_ObjectReference_ApplyFanMotor(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const BSFixedString &, float, float, float, float, bool); }}
namespace GameScript { namespace { bool mem_ObjectReference_AttachMod(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, BGSMod::Attachment::Mod *, unsigned int); }}
namespace GameScript { namespace { void mem_ObjectReference_BlockActivation(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, bool, bool); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_ClearDestruction(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { int mem_ObjectReference_CountActorsLinkedToMe(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, BGSKeyword *); }}
namespace GameScript { namespace { unsigned int mem_ObjectReference_CountLinkedRefChain(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, unsigned int); }}
namespace GameScript { namespace { int mem_ObjectReference_CountRefsLinkedToMe(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, BGSKeyword *); }}
namespace GameScript { namespace { void mem_ObjectReference_CreateDetectionEvent(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, Actor *, unsigned int); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_DamageObject(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, float); }}
namespace GameScript { namespace { void mem_ObjectReference_DamageValue(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const ActorValueInfo *, float); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_Delete(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ObjectReference_DisableLinkChain(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, bool); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_Drop(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, bool); }}
namespace GameScript { namespace { void mem_ObjectReference_EnableLinkChain(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, bool); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<TESObjectREFR *> mem_ObjectReference_FindAllReferencesOfType(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESForm *, float); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<TESObjectREFR *> mem_ObjectReference_FindAllReferencesWithKeyword(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESForm *, float); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_ForceAddRagdollToWorld(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_ForceRemoveRagdollFromWorld(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { TESNPC *mem_ObjectReference_GetActorOwner(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *); }}
namespace GameScript { namespace { Actor *mem_ObjectReference_GetActorRefOwner(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<Actor *> mem_ObjectReference_GetActorsLinkedToMe(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, BGSKeyword *); }}
namespace GameScript { namespace { float mem_ObjectReference_GetAngleX(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { float mem_ObjectReference_GetAngleY(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { float mem_ObjectReference_GetAngleZ(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { TESForm *mem_ObjectReference_GetBaseObject(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *); }}
namespace GameScript { namespace { TESFaction *mem_ObjectReference_GetFactionOwner(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *); }}
namespace GameScript { namespace { float mem_ObjectReference_GetHeadingAngle(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<TESObjectREFR *> mem_ObjectReference_GetLinkedRefChain(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, unsigned int); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<TESObjectREFR *> mem_ObjectReference_GetLinkedRefChildren(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<BGSLocationRefType *> mem_ObjectReference_GetLocRefTypes(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<TESObjectREFR *> mem_ObjectReference_GetRefsLinkedToMe(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, BGSKeyword *); }}
namespace GameScript { namespace { float mem_ObjectReference_GetResourceDamage(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const ActorValueInfo *); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<float> mem_ObjectReference_GetSafePosition(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, float, float); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<TESObjectREFR *> mem_ObjectReference_GetWorkshopOwnedObjects(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, Actor *); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<TESObjectREFR *> mem_ObjectReference_GetWorkshopResourceObjects(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const ActorValueInfo *, unsigned int); }}
namespace GameScript { namespace { float mem_ObjectReference_GetValue(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const ActorValueInfo *); }}
namespace GameScript { namespace { float mem_ObjectReference_GetValuePercentage(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const ActorValueInfo *); }}
namespace GameScript { namespace { bool mem_ObjectReference_HasActorRefOwner(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *); }}
namespace GameScript { namespace { bool mem_ObjectReference_HasDirectLOS(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *, const BSFixedString &, const BSFixedString &); }}
namespace GameScript { namespace { bool mem_ObjectReference_HasKeyword(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, BGSKeyword *); }}
namespace GameScript { namespace { bool mem_ObjectReference_HasKeywordInFormList(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, BGSListForm *); }}
namespace GameScript { namespace { bool mem_ObjectReference_HasNode(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const BSFixedString &); }}
namespace GameScript { namespace { bool mem_ObjectReference_HasLocRefType(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSLocationRefType *); }}
namespace GameScript { namespace { bool mem_ObjectReference_HasSharedPowerGrid(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ObjectReference_InterruptCast(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { bool mem_ObjectReference_Is3DLoaded(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *); }}
namespace GameScript { namespace { bool mem_ObjectReference_IsFurnitureInUse(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, bool); }}
namespace GameScript { namespace { bool mem_ObjectReference_IsInDialogueWithPlayer(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { bool mem_ObjectReference_IsLocked(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { bool mem_ObjectReference_IsQuestItem(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *); }}
namespace GameScript { namespace { bool mem_ObjectReference_IsRefInTransitionCell(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *); }}
namespace GameScript { namespace { bool mem_ObjectReference_IsTeleportAreaLoaded(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { bool mem_ObjectReference_IsWithinBuildableArea(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ObjectReference_Lock(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, bool, bool); }}
namespace GameScript { namespace { void mem_ObjectReference_MakeTransmitterRepeater(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *, float, float, bool); }}
namespace GameScript { namespace { void mem_ObjectReference_ModValue(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const ActorValueInfo *, float); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_MoveTo(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, RefrOrInventoryObj, float, float, float, bool); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_MoveToMyEditorLocation(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_MoveToNearestNavmeshLocation(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_MoveToNode(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, TESObjectREFR *, const BSFixedString &, const BSFixedString &); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_OpenWorkshopSettlementMenu(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, BGSMessage *, BGSLocation *); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_OpenWorkshopSettlementMenuEx(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, BGSMessage *, BGSLocation *, BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool); }}
namespace GameScript { namespace { unsigned int mem_ObjectReference_RaidTargetsAvailable(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, BGSMessage *, BGSLocation *, BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool); }}
namespace GameScript { namespace { TESObjectREFR *mem_ObjectReference_PlaceAtMe(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, TESForm *, unsigned int, bool, bool, bool); }}
namespace GameScript { namespace { Actor *mem_ObjectReference_PlaceActorAtMe(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, TESNPC *, unsigned int, BGSEncounterZone *); }}
namespace GameScript { namespace { TESObjectREFR *mem_ObjectReference_PlaceAtNode(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const BSFixedString &, TESForm *, unsigned int, bool, bool, bool, bool); }}
namespace GameScript { namespace { bool mem_ObjectReference_PlayAnimation(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const BSFixedString &); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_PlayAnimationAndWait(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const BSFixedString &, const BSFixedString &); }}
namespace GameScript { namespace { bool mem_ObjectReference_PlayGamebryoAnimation(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const BSFixedString &, bool, float); }}
namespace GameScript { namespace { bool mem_ObjectReference_PlaySyncedAnimationSS(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const BSFixedString &, TESObjectREFR *, const BSFixedString &); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_PlaySyncedAnimationAndWaitSS(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const BSFixedString &, const BSFixedString &, TESObjectREFR *, const BSFixedString &, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ObjectReference_PlayTerrainEffect(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const BSFixedString &, const BSFixedString &); }}
namespace GameScript { namespace { void mem_ObjectReference_PreloadExteriorCell(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ObjectReference_PreloadTargetArea(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ObjectReference_ProcessTrapHit(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *, float, float, float, float, float, float, float, float, int, float); }}
namespace GameScript { namespace { void mem_ObjectReference_PushActorAway(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, Actor *, float); }}
namespace GameScript { namespace { void mem_ObjectReference_RecalculateResources(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ObjectReference_RemoveAllItems(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *, bool); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_RemoveComponents(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSComponent *, unsigned int, bool); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_RemoveItem(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, FormOrInventoryObj, int, bool, TESObjectREFR *); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_RemoveItemByComponent(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESForm *, unsigned int, bool, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ObjectReference_RemoveKeyword(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, const BGSKeyword *); }}
namespace GameScript { namespace { void mem_ObjectReference_RemoveAllMods(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *); }}
namespace GameScript { namespace { void mem_ObjectReference_RemoveMod(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, BGSMod::Attachment::Mod *); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_Reset(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ObjectReference_ResetKeyword(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, const BGSKeyword *); }}
namespace GameScript { namespace { void mem_ObjectReference_SayCustom(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, Actor *, bool, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ObjectReference_SendStealAlarm(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, Actor *); }}
namespace GameScript { namespace { void mem_ObjectReference_SetActorOwner(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, TESNPC *, bool); }}
namespace GameScript { namespace { void mem_ObjectReference_SetActorRefOwner(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, Actor *, bool); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_SetAngle(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, float, float, float); }}
namespace GameScript { namespace { void mem_ObjectReference_SetConveyorBeltVelocity(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, float, float, float); }}
namespace GameScript { namespace { void mem_ObjectReference_SetDirectAtTarget(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_SetScale(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, float); }}
namespace GameScript { namespace { void mem_ObjectReference_SetFactionOwner(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, TESFaction *, bool); }}
namespace GameScript { namespace { void mem_ObjectReference_SetLockLevel(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, unsigned int); }}
namespace GameScript { namespace { void mem_ObjectReference_SetLocRefType(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSLocation *, BGSLocationRefType *); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_SetMotionType(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, unsigned int, bool); }}
namespace GameScript { namespace { void mem_ObjectReference_SetPlayerHasTaken(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, bool); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_SetPosition(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *, float, float, float); }}
namespace GameScript { namespace { void mem_ObjectReference_SetValue(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const ActorValueInfo *, float); }}
namespace GameScript { namespace { void mem_ObjectReference_SplineTranslateTo(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, float, float, float, float, float, float, float, float, float); }}
namespace GameScript { namespace { void mem_ObjectReference_SplineTranslateToRefNode(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, TESObjectREFR *, const BSFixedString &, float, float, float); }}
namespace GameScript { namespace { void mem_ObjectReference_StopTranslation(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_ObjectReference_TranslateTo(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, float, float, float, float, float, float, float, float); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_WaitFor3DLoad(BSScript::IVirtualMachine *, unsigned int, RefrOrInventoryObj *); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_WaitForAnimationEvent(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, const BSFixedString &); }}
namespace GameScript { namespace { bool latentMem_ObjectReference_WaitForWorkshopResourceRecalc(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *); }}

namespace {

SettingT<INISettingCollection> fMinPlayerMoveToDistForLoadScreen("fMinPlayerMoveToDistForLoadScreen:General", 128.0f);

}  // namespace

namespace GameScript { namespace {

void DeleteRefr(TESObjectREFR *apObjToDelete) {
    if (apObjToDelete && !apObjToDelete->GetRefPersists())
        DeferredDeleter::Add(apObjToDelete->GetHandle());
}

UniqueIDCompareFunctor::UniqueIDCompareFunctor(unsigned short ausTargetID) : TargetID(ausTargetID) {}

void AddInventoryRefItem(TESObjectREFR *apTarget, TESObjectREFR *apSourceContainer, unsigned short ausSourceUniqueID, bool abSilent,
    unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
    if (apTarget->HasContainer()) {
        PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(abSilent, false);
        if (apSourceContainer != apTarget) {
            TESBoundObject *pboundObj = 0;
            unsigned int uistackID = 0;
            if (FindInventoryObj(*apSourceContainer, ausSourceUniqueID, pboundObj, uistackID)) {
                TESObjectREFR::RemoveItemData data(pboundObj, 1, IRR_STORE_IN_CONTAINER, uistackID, apTarget, 0, 0);
                apSourceContainer->RemoveItem(data);
                SendUIMessage::SendInventoryUpdateMessage(apTarget->GetHandle(), 0);
            }
        }
    } else {
        GameScript::LogFormError(apTarget, "is not a container", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

bool AddItemFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType AddItemFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_ADD_ITEM;
}

GameScript::ConcreteDelayFunctorFactory<AddItemFunctor, 19> sAddItemFunctorFactory;

bool RemoveItemFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType RemoveItemFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_REMOVE_ITEM;
}

GameScript::ConcreteDelayFunctorFactory<RemoveItemFunctor, 23> sRemoveItemFunctorFactory;

bool RemoveComponentFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType RemoveComponentFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_REMOVE_COMPONENT;
}

GameScript::ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29> sRemoveComponentFunctorFactory;

bool IsRefLoadedOrWontLoad(TESObjectREFR &aObj) {
    return aObj.Get3D() || !tes->IsCellLoaded(aObj.GetParentCell(), false) || !TESObjectCELL::CheckRefWants3D(aObj.GetParentCell(), &aObj);
}

bool DropRefFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType DropRefFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DROP_REF;
}

GameScript::ConcreteDelayFunctorFactory<DropRefFunctor, 30> sDropRefFunctorFactory;

bool MoveToBaseFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType MoveToFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_MOVE_TO;
}

GameScript::ConcreteDelayFunctorFactory<MoveToFunctor, 0> sMoveToFunctorFactory;

DelayFunctor::FunctorType MoveToOwnEditorLocFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_MOVE_TO_OWN_EDITOR_LOC;
}

GameScript::ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1> sMoveToOwnEditorLocFunctorFactory;

bool MoveToOwnEditorLocFunctor::SaveImpl(BSStorage &arStorage) const {
    return SaveBaseData(arStorage);
}

DelayFunctor::FunctorType MoveToNearestNavmeshLocFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_MOVE_TO_NEAREST_NAVMESH;
}

bool MoveToNearestNavmeshLocFunctor::SaveImpl(BSStorage &arStorage) const {
    return SaveBaseData(arStorage);
}

bool MoveToNearestNavmeshLocFunctor::LoadImpl(const BSStorage &arStorage, unsigned int auiValue, bool &arValue) {
    return LoadBaseData(arStorage);
}

GameScript::ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26> sMoveToNearestNavmeshLocFunctorFactory;

bool DamageObjectFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType DamageObjectFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DAMAGE_OBJECT;
}

GameScript::ConcreteDelayFunctorFactory<DamageObjectFunctor, 2> sDamageObjectFunctorFactory;
BSSpinLock kFadeStatusLock;
BSTArray<FadeStatus, BSTArrayHeapAllocator> kItemsFading;

bool EnableFunctor::WantsRequeue() const {
    return (ucFlags & FLAG_WAITING_FOR_FADE) != 0 || (ucFlags & FLAG_WAITING_FOR_3D) != 0;
}

DelayFunctor::FunctorType EnableFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_ENABLE;
}

bool EnableFunctor::QWaitingForFade() const {
    return (ucFlags & 1) != 0;
}

bool EnableFunctor::QWaitingFor3D() const {
    return ((ucFlags >> 2) & 1) != 0;
}

GameScript::ConcreteDelayFunctorFactory<EnableFunctor, 3> sEnableFunctorFactory;

bool DisableFunctor::WantsRequeue() const {
    return (ucFlags & FLAG_WAITING_FOR_FADE) != 0 || (ucFlags & FLAG_WAITING_FOR_DISABLE) != 0;
}

DelayFunctor::FunctorType DisableFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DISABLE;
}

bool DisableFunctor::QWaitingForFade() const {
    return (ucFlags & 1) != 0;
}

bool DisableFunctor::QWaitingForDisable() const {
    return ((ucFlags >> 2) & 1) != 0;
}

void DisableFunctor::SetWaitingForDisable(bool aValue) {
    if (aValue)
        ucFlags |= FLAG_WAITING_FOR_DISABLE;
    else
        ucFlags &= ~FLAG_WAITING_FOR_DISABLE;
}

GameScript::ConcreteDelayFunctorFactory<DisableFunctor, 4> sDisableFunctorFactory;

bool DeleteFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType DeleteFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DELETE;
}

GameScript::ConcreteDelayFunctorFactory<DeleteFunctor, 5> sDeleteFunctorFactory;

bool DeleteFunctor::SaveImpl(BSStorage &arStorage) const {
    return SaveObjectReferenceHandle(arStorage, hkObjectToDelete);
}

bool NonLatentDeleteFunctor::IsLatent() const {
    return false;
}

DelayFunctor::FunctorType NonLatentDeleteFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_NON_LATENT_DELETE;
}

GameScript::ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9> sNonLatentDeleteFunctorFactory;

DelayFunctor::FunctorType SetPositionFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SET_POSITION;
}

GameScript::ConcreteDelayFunctorFactory<SetPositionFunctor, 6> sSetPositionFunctorFactory;

DelayFunctor::FunctorType SetAngleFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SET_ANGLE;
}

GameScript::ConcreteDelayFunctorFactory<SetAngleFunctor, 7> sSetAngleFunctorFactory;

bool DropObjectFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType DropObjectFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DROP_OBJECT;
}

GameScript::ConcreteDelayFunctorFactory<DropObjectFunctor, 12> sDropObjectFunctorFactory;

bool ForceAddRemoveRagdollFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ForceAddRemoveRagdollFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_ADD_REMOVE_RAGDOLL;
}

GameScript::ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15> sForceAddRemoveRagdollFunctorFactory;

bool ApplyHavokImpulseFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ApplyHavokImpulseFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_APPLY_HAVOK_IMPULSE;
}

GameScript::ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16> sApplyHavokImpulseFunctorFactory;

bool ResetFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ResetFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_RESET_REFR;
}

GameScript::ConcreteDelayFunctorFactory<ResetFunctor, 17> sResetFunctorFactory;

bool ResetFunctor::SaveImpl(BSStorage &arStorage) const {
    return SaveObjectReferenceHandle(arStorage, hkObjectToReset) && SaveObjectReferenceHandle(arStorage, hkTargetObject);
}

bool WaitFor3DFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType WaitFor3DFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_WAIT_FOR_3D;
}

GameScript::ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24> sWaitFor3DFunctorFactory;

bool WaitForResourceRecalcFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType WaitForResourceRecalcFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_WAIT_FOR_RESOURCE_RECALC;
}

GameScript::ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28> sWaitForResourceRecalcFunctorFactory;

bool ClearDestructionFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ClearDestructionFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_CLEAR_DESTRUCTION;
}

GameScript::ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27> sClearDestructionFunctorFactory;

bool ClearDestructionFunctor::SaveImpl(BSStorage &arStorage) const {
    return SaveObjectReferenceHandle(arStorage, ObjectToClear);
}

void mem_ObjectReference_AddToMap(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    if (apSelf->GetMapMarkerData()) {
        MapMarkerData *pData = apSelf->GetMapMarkerData();
        bool markerAdded = !pData->GetVisible() || pData->GetHidden();
        pData->SetVisible(true);
        pData->SetHidden(false);
        apSelf->AddChange(-2147483648);
        if (arg1) {
            markerAdded |= !pData->GetTravelLoc();
            apSelf->GetMapMarkerData()->SetTravelLoc(true);
        }
        if (markerAdded) {
            char mapAdded[260];
            BSsprintf(mapAdded, 260, sMapMarkerAdded.String(), pData->GetLocationName());
            SendHUDMessage::ShowHUDMessage(mapAdded, 0, true, true);
        }
        TravelMarkerStateChange::NotifyOfChange(apSelf->GetHandle(), pData, 0, markerAdded);
    } else {
        GameScript::LogFormError(apSelf, "is not a map marker", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ObjectReference_FanMotorOn(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    BGSMotorAction::SetOn(*apSelf, arg1);
}

bool mem_ObjectReference_IsFanMotorOn(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return BGSMotorAction::IsOn(*apSelf);
}

void mem_ObjectReference_ConveyorBeltOn(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    BGSConveyorBelt::SetOn(*apSelf, arg1);
}

bool mem_ObjectReference_IsConveyorBeltOn(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return BGSConveyorBelt::IsOn(*apSelf);
}

void mem_ObjectReference_ReverseConveyorBelt(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    BGSConveyorBelt::SetReverse(*apSelf, arg1);
}

bool mem_ObjectReference_AttachModToInventoryItem(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                                  TESForm *arg1, BGSMod::Attachment::Mod *arg2) {
    return ModifyInventoryItemMod(apVM, auiStackID, apSelf, arg1, arg2, true);
}

void mem_ObjectReference_AttachTo(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, TESObjectREFR *arg1) {
    if (arg1) {
        if (apSelf->IsCreated())
            AttachRefHelper(*arg1, *apSelf);
        else
            LogFormError(apSelf, "is not a created ref and so cannot be attached to another ref", apVM, auiStackID,
                BSScript::ErrorLogger::ERR_ERROR);
    } else {
        LogFormError(apSelf, "cannot be attached to a None reference", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

unsigned int mem_ObjectReference_CalculateEncounterLevel(BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
    TESObjectREFR *apSelf, unsigned int arg1) {
    float level = floorf(apSelf->GetCalcLevel(false) * ExtraLevCreaModifier::GetMultiplier(static_cast<LEV_CREA_MODIFIER>(arg1)));
    return static_cast<unsigned int>(!(level >= 1.0f) ? 1.0f : level);
}

bool mem_ObjectReference_CanFastTravelToMarker(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    MapMarkerData *pMapMarkerData = apSelf->GetMapMarkerData();
    if (pMapMarkerData)
        return pMapMarkerData->GetTravelLoc();
    LogFormError(apSelf, "is not a marker", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return false;
}

bool mem_ObjectReference_CanProduceForWorkshop(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return Workshop::CanProduce(*apSelf);
}

void mem_ObjectReference_ClearFromOldLocations(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    if (apSelf->IsCreated())
        BGSLocation::RemoveNewRefFromInvalidLocations(*apSelf);
    else
        LogFormError(apSelf, "was not created in-game and thus cannot have changed locations", apVM, auiStackID,
            BSScript::ErrorLogger::ERR_ERROR);
}

bool latentMem_ObjectReference_Disable(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    return DisableImpl(apSelf, arg1, true, apVM, auiStackID);
}

void mem_ObjectReference_DisableNoWait(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    DisableImpl(apSelf, arg1, false, apVM, auiStackID);
}

bool latentMem_ObjectReference_DropFirstObject(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    const BGSInventoryItem *pfirstItem = apSelf->GetInventoryItemAt(0);
    unsigned int inumToDrop = 1;
    TESForm *form;
    if (pfirstItem) {
        form = pfirstItem->QObject();
        bool bResult = form && form->GetFormTypeAsChar() == AMMO_ID;
        if (bResult)
            inumToDrop = pfirstItem->QTopStack().QCount();
    } else {
        form = 0;
    }
    return DropObjectHelper(apVM, auiStackID, apSelf, form, inumToDrop, arg1);
}

bool latentMem_ObjectReference_DropObject(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, TESForm *arg1,
                                          unsigned int arg2) {
    return DropObjectHelper(apVM, auiStackID, apSelf, arg1, arg2, false);
}

bool latentMem_ObjectReference_Enable(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    return EnableImpl(apSelf, arg1, true, apVM, auiStackID);
}

void mem_ObjectReference_EnableFastTravel(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    if (apSelf->GetMapMarkerData()) {
        apSelf->GetMapMarkerData()->SetTravelLoc(arg1);
        apSelf->AddChange(-2147483648);
        TravelMarkerStateChange::NotifyOfChange(apSelf->GetHandle(), apSelf->GetMapMarkerData(), 0, false);
    } else {
        LogFormError(apSelf, "is not a map marker", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ObjectReference_EnableNoWait(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    EnableImpl(apSelf, arg1, false, apVM, auiStackID);
}

bool mem_ObjectReference_GetAnimationVariableBool(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    const BSFixedString &arg1) {
    char smessageBuffer[1024];
    bool bret = false;
    if (!apSelf->GetGraphVariable(arg1, bret)) {
        BSsprintf(smessageBuffer, 1024, "cannot fetch variable named %s of type bool, returning false", arg1.QString());
        GameScript::LogFormError(apSelf, smessageBuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    return bret;
}

int mem_ObjectReference_GetAnimationVariableInt(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    const BSFixedString &arg1) {
    int iret = 0;
    if (!apSelf->GetGraphVariable(arg1, iret)) {
        char smessageBuffer[1024];
        BSsprintf(smessageBuffer, 1024, "cannot fetch variable named %s of type int, returning 0", arg1.QString());
        GameScript::LogFormError(apSelf, smessageBuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    return iret;
}

float mem_ObjectReference_GetAnimationVariableFloat(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    const BSFixedString &arg1) {
    float fret = 0.0f;
    if (!apSelf->GetGraphVariable(arg1, fret)) {
        char smessageBuffer[1024];
        BSsprintf(smessageBuffer, 1024, "cannot fetch variable named %s of type float, returning 0.0", arg1.QString());
        GameScript::LogFormError(apSelf, smessageBuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    return fret;
}

float mem_ObjectReference_GetBaseValue(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    const ActorValueInfo *arg1) {
    if (arg1) {
        return apSelf->GetBaseActorValue(*arg1);
    } else {
        apVM->PostErrorToLogger("Cannot GetBaseValue with None ActorValue", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        return 0.0f;
    }
}

int mem_ObjectReference_GetCurrentDestructionStage(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return BGSDestructibleObjectForm::CalcDestructionStage(apSelf);
}

float mem_ObjectReference_GetDistance(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    TESObjectREFR *arg1) {
    if (arg1) {
        return apSelf->GetDistanceFromReference(arg1, true, false);
    } else {
        apVM->PostErrorToLogger("Cannot calculate distance between and object and None", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        return FLT_MAX;
    }
}

float mem_ObjectReference_GetHeight(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return apSelf->GetBoundMax().z - apSelf->GetBoundMin().z;
}

unsigned int mem_ObjectReference_GetItemCount(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                              TESForm *arg1) {
    return GetItemCount(apSelf, arg1, false, apVM, auiStackID);
}

unsigned int mem_ObjectReference_GetComponentCount(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                                   TESForm *arg1) {
    return GetItemCount(apSelf, arg1, true, apVM, auiStackID);
}

TESObjectREFR *mem_ObjectReference_GetContainer(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, RefrOrInventoryObj *apSelf) {
    return apSelf->QContainer();
}

TESKey *mem_ObjectReference_GetKey(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    REFR_LOCK *pLock = apSelf->GetLock();
    if (pLock)
        return pLock->pKey;
    return 0;
}

float mem_ObjectReference_GetLength(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return apSelf->GetBoundMax().y - apSelf->GetBoundMin().y;
}

int mem_ObjectReference_GetLockLevel(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    REFR_LOCK *pLock = apSelf->GetLock();
    if (pLock)
        return pLock->GetLevel(apSelf);
    return 0;
}

float mem_ObjectReference_GetMass(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return TESHavokUtilities::GetSceneGraphMass(apSelf->Get3D());
}

TESObjectREFR *mem_ObjectReference_GetNthLinkedRef(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    unsigned int arg1, BGSKeyword *arg2) {
    TESObjectREFR *pcurrent = apSelf;
    TESObjectREFR *presult = apSelf;
    for (unsigned int uicurRef = 0; uicurRef < arg1; ++uicurRef) {
        if (!presult)
            break;
        presult = presult->GetLinkedRef(arg2);
        if (presult)
            pcurrent = presult;
    }
    return pcurrent;
}

unsigned int mem_ObjectReference_GetOpenState(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return BGSOpenCloseForm::GetOpenState(apSelf);
}

float mem_ObjectReference_GetPositionX(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return apSelf->GetLocationOnReference().x;
}

float mem_ObjectReference_GetPositionY(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return apSelf->GetLocationOnReference().y;
}

float mem_ObjectReference_GetPositionZ(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return apSelf->GetLocationOnReference().z;
}

float mem_ObjectReference_GetRadioFrequency(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    float fInvalidStation = RadioManager::QInvalidStation();
    TESObjectACTIDefs::RadioReceiverData kRadioReceiverData;
    if (apSelf->GetCurrentReceiverData(kRadioReceiverData))
        return kRadioReceiverData.fFrequency;
    LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return fInvalidStation;
}

float mem_ObjectReference_GetRadioVolume(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    TESObjectACTIDefs::RadioReceiverData kRadioReceiverData;
    if (apSelf->GetCurrentReceiverData(kRadioReceiverData))
        return kRadioReceiverData.fVolume;
    LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return 0.0f;
}

float mem_ObjectReference_GetWorkshopResourceDamage(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    const ActorValueInfo *arg1) {
    if (Workshop::IsWorkshopActi(*apSelf)) {
        if (arg1) {
            float fresult = Workshop::GetWorkshopResourceDamage(*apSelf, *arg1);
            return fresult;
        }
        apVM->PostErrorToLogger("No Resource Actor Value passed to GetWorkshopResourceDamage", auiStackID,
            BSScript::ErrorLogger::ERR_ERROR);
    } else {
        GameScript::LogFormError(apSelf, "is not Workshop activator", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    return 0.0f;
}

TESObjectCELL *mem_ObjectReference_GetTeleportCell(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    if (apSelf->GetTeleport())
        return apSelf->GetTeleport()->GetTeleportCell();
    LogFormError(apSelf, "is not a teleport door", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return 0;
}

TESObjectCELL *mem_ObjectReference_GetTransitionCell(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    if (apSelf->GetTeleport())
        return apSelf->GetTeleport()->QTransitionCell();
    LogFormError(apSelf, "is not a teleport door", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return 0;
}

float mem_ObjectReference_GetTransmitterDistance(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    bool has = false;
    {
        ExtraDataList *extra = &apSelf->QExtra();
        has = extra->HasExtra(EXTRA_RADIO_DATA);
    }
    if (!has) {
        {
            ExtraDataList *pExtraDataList = &apSelf->QExtra();
            has = pExtraDataList->HasExtra(EXTRA_RADIO_REPEATER);
        }
        if (!has) {
            GameScript::LogFormError(apSelf, "is not a radio transmitter", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            return FLT_MAX;
        }
    }
    return RadioManager::GetPlayerDistanceToTransmitter(apSelf->GetHandle());
}

float mem_ObjectReference_GetWidth(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return apSelf->GetBoundMax().x - apSelf->GetBoundMin().x;
}

void mem_ObjectReference_IgnoreFriendlyHits(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    apSelf->SetIgnoreFriendlyHits(arg1);
    apSelf->AddChange(1);
}

bool mem_ObjectReference_IsActivateChild(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                         TESObjectREFR *arg1) {
    if (arg1)
        return RecursiveParentSearch(apSelf->GetFormID(), arg1);
    return false;
}

bool mem_ObjectReference_IsActivationBlocked(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return apSelf->IsActivationBlocked();
}

bool mem_ObjectReference_IsFurnitureMarkerInUse(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                                unsigned int arg1, bool arg2) {
    return apSelf->IsFurniture() && apSelf->GetMarkerUsed(arg1, arg2);
}

bool mem_ObjectReference_IsLockBroken(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    REFR_LOCK *pLock = apSelf->GetLock();
    if (pLock)
        return pLock->IsBroken();
    return false;
}

bool mem_ObjectReference_IsMapMarkerVisible(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    MapMarkerData *pMapMarkerData = apSelf->GetMapMarkerData();
    if (pMapMarkerData)
        return pMapMarkerData->GetVisible();
    LogFormError(apSelf, "is not a marker", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return false;
}

bool mem_ObjectReference_IsOwnedBy(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, Actor *arg1) {
    return apSelf->IsAnOwner(arg1, true, true);
}

bool mem_ObjectReference_IsPowered(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    return Workshop::IsPowered(*apSelf);
}

bool mem_ObjectReference_IsRadioOn(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    TESObjectACTIDefs::RadioReceiverData kRadioReceiverData;
    if (apSelf->GetCurrentReceiverData(kRadioReceiverData))
        return kRadioReceiverData.bActive;
    LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return false;
}

void mem_ObjectReference_KnockAreaEffect(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, float arg1,
                                         float arg2) {
    BGSImpactManager::QInstance().KnockAreaEffect(apSelf, arg1, arg2);
}

bool CanBeMovedByScript(TESObjectREFR &apREFR) {
    return apREFR.CanBeMoved() && apREFR.GetObjectReference()->GetFormTypeAsChar() != 90;
}

bool mem_ObjectReference_PlayImpactEffect(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    BGSImpactDataSet *arg1, const BSFixedString &arg2, float arg3, float arg4, float arg5, float arg6, bool arg7, bool arg8) {
    bool breturn = apSelf->GetParentCell() && apSelf->GetParentCell()->GetbhkWorld();
    if (breturn) {
        if (arg1) {
            NiPoint3A pickDirection = NiPoint3(arg3, arg4, arg5);
            return BGSImpactManager::QInstance().PlayImpactEffect(apSelf, arg1, arg2, pickDirection, arg6, arg7, arg8);
        }
        GameScript::LogFormError(apSelf, "cannot play a None impact effect", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        return false;
    }
    GameScript::LogFormError(apSelf, "has no parent cell or world space", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return false;
}

bool mem_ObjectReference_RemoveDependentAnimatedObjectReference(BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
    TESObjectREFR *apSelf, TESObjectREFR *arg1) {
    BSTSmartPointer<BSAnimationGraphManager> spselfManager;
    BSTSmartPointer<BSAnimationGraphManager> spdependentManager;
    bool breturn = false;
    if (apSelf->GetAnimationGraphManager(spselfManager)) {
        if (arg1) {
            if (arg1->GetAnimationGraphManager(spdependentManager)) {
                breturn = spselfManager->RemoveDependentManager(spdependentManager);
                apSelf->QExtra().RemoveScriptedAnimDependentRefr(*arg1);
            } else {
                GameScript::LogFormError(arg1, "Cannot remove unanimated object from being dependent.", apVM, auiStackID,
                    BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            apVM->PostErrorToLogger("Cannot remove none object from being dependent.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        GameScript::LogFormError(apSelf, "Cannot remove dependent object from an unanimated self.", apVM, auiStackID,
            BSScript::ErrorLogger::ERR_ERROR);
    }
    return breturn;
}

void mem_ObjectReference_RemoveAllModsFromInventoryItem(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                                        TESForm *arg1) {
    ModifyInventoryItemMod(apVM, auiStackID, apSelf, arg1, 0, false);
}

void mem_ObjectReference_RemoveModFromInventoryItem(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                                    TESForm *arg1, BGSMod::Attachment::Mod *arg2) {
    ModifyInventoryItemMod(apVM, auiStackID, apSelf, arg1, arg2, false);
}

void mem_ObjectReference_Repair(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf) {
    TaskQueueInterface::GetInstance()->QueueRepairWorkshopObject(*apSelf);
}

void mem_ObjectReference_RestoreValue(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    const ActorValueInfo *arg1, float arg2) {
    if (arg1) {
        if (!arg1->IsFlagSet(ActorValue::NO_SCRIPT_MODAV))
            apSelf->RestoreActorValue(*arg1, arg2);
        else
            LogOPError(arg1, "cannot be modified in scripts", apVM, auiStackID);
    } else {
        apVM->PostErrorToLogger("Cannot RestoreValue with None ActorValue", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ObjectReference_Say(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, TESTopic *arg1, Actor *arg2,
                             bool arg3, TESObjectREFR *arg4) {
    if (arg1)
        SayTopic(apSelf, arg1, 0, arg2, arg4, arg3);
    else
        LogFormError(apSelf, "cannot speak a None topic info", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

void mem_ObjectReference_SetActivateTextOverride(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    BGSMessage *arg1) {
    apSelf->QExtra().SetActivateText(arg1);
    apSelf->AddChange(-2147483648);
}

void mem_ObjectReference_SetActorCause(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, Actor *arg1) {
    apSelf->SetActorCause(arg1 ? new ActorCause(arg1) : 0);
}

void mem_ObjectReference_SetAnimationVariableBool(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    const BSFixedString &arg1, bool arg2) {
    if (!apSelf->SetGraphVariable(arg1, arg2)) {
        char smessageBuffer[1024];
        BSsprintf(smessageBuffer, 1024, "cannot find variable named %s", arg1.QString());
        GameScript::LogFormError(apSelf, smessageBuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ObjectReference_SetAnimationVariableFloat(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    const BSFixedString &arg1, float arg2) {
    if (!apSelf->SetGraphVariable(arg1, arg2)) {
        char smessageBuffer[1024];
        BSsprintf(smessageBuffer, 1024, "cannot find variable named %s", arg1.QString());
        GameScript::LogFormError(apSelf, smessageBuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ObjectReference_SetAnimationVariableInt(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
    const BSFixedString &arg1, int arg2) {
    if (!apSelf->SetGraphVariable(arg1, arg2)) {
        char smessageBuffer[1024];
        BSsprintf(smessageBuffer, 1024, "cannot find variable named %s", arg1.QString());
        GameScript::LogFormError(apSelf, smessageBuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ObjectReference_SetAttractionActive(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                             BGSKeyword *arg1, bool arg2) {
    if (arg1)
        apSelf->SetAttractionActive(arg1, arg2);
    else
        LogFormError(apSelf, "No keyword specified.", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

bool SetScaleFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType SetScaleFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SET_SCALE;
}

GameScript::ConcreteDelayFunctorFactory<SetScaleFunctor, 11> sSetScaleFunctorFactory;

void mem_ObjectReference_SetHarvested(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    if (!TESProduceForm::SetHarvested(apSelf, arg1))
        LogFormError(apSelf, "is not a Produce form", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

bool SetMotionTypeFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType SetMotionTypeFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SET_MOTION_TYPE;
}

GameScript::ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8> sSetMotionTypeFunctorFactory;

void mem_ObjectReference_SetOpen(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    BGSOpenCloseForm::OPEN_STATE eopenState = BGSOpenCloseForm::GetOpenState(apSelf);
    if (arg1) {
        bool bResult = eopenState == BGSOpenCloseForm::OBJECT_CLOSED || eopenState == BGSOpenCloseForm::OBJECT_CLOSING;
        if (bResult)
            apSelf->ActivateRef(0, 0, 1, false, false, false);
        apSelf->SetLastFinishedSequence("Open");
    } else {
        if (eopenState == BGSOpenCloseForm::OBJECT_OPEN || eopenState == BGSOpenCloseForm::OBJECT_OPENING)
            apSelf->ActivateRef(0, 0, 1, false, false, false);
        apSelf->SetLastFinishedSequence("Close");
    }
    apSelf->QExtra().RemoveSavedAnimation();
}

void mem_ObjectReference_SetPersistLoc(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, BGSLocation *arg1) {
    if (apSelf->IsCreated()) {
        if (arg1)
            arg1->AddNewUnloadedRef(apSelf);
        else
            apVM->PostErrorToLogger("Cannot set None persist loc on a ref", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    } else {
        GameScript::LogFormError(apSelf, "was not created in-game and thus cannot change persist location", apVM, auiStackID,
            BSScript::ErrorLogger::ERR_ERROR);
    }
}

void mem_ObjectReference_SetRadioOn(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    if (!apSelf->SetReceiverActive(arg1))
        LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    else
        BGSOpenCloseForm::SetOpenState(apSelf, arg1, false);
}

void mem_ObjectReference_SetRadioFrequency(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, float arg1) {
    if (!apSelf->SetReceiverFrequency(arg1))
        LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

void mem_ObjectReference_SetRadioVolume(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, float arg1) {
    if (!apSelf->SetReceiverVolume(arg1))
        LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

void mem_ObjectReference_StartWorkshop(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf, bool arg1) {
    if (Workshop::IsWorkshopActi(*apSelf)) {
        if (arg1 != Workshop::QEnabled()) {
            Workshop::ContextData kContextData(*pPlayer);
            Workshop::ToggleWorkshopMode(kContextData, apSelf);
        }
    } else {
        LogFormError(apSelf, "StartWorkshop called on non-workshop reference.", apVM, auiStackID, BSScript::ErrorLogger::ERR_WARNING);
    }
}

void mem_ObjectReference_StoreInWorkshop(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESObjectREFR *apSelf,
                                         const TESForm *arg1, unsigned int arg2) {
    if (Workshop::IsWorkshopActi(*apSelf)) {
        if (arg1) {
            if (arg2 > 0) {
                if (!Workshop::GetRecipe(arg1->GetFormID()))
                    LogFormError(apSelf, "StoreInWorkshop called with a form that has no recipe.", apVM, auiStackID,
                        BSScript::ErrorLogger::ERR_WARNING);
                else
                    Workshop::AddStoredItem(apSelf, arg1, arg2);
            } else {
                LogFormError(apSelf, "StoreInWorkshop called with an invalid count: must be greater than 0.", apVM, auiStackID,
                    BSScript::ErrorLogger::ERR_WARNING);
            }
        } else {
            LogFormError(apSelf, "StoreInWorkshop called with a none Base Object.", apVM, auiStackID, BSScript::ErrorLogger::ERR_WARNING);
        }
    } else {
        LogFormError(apSelf, "StoreInWorkshop called on non-workshop reference.", apVM, auiStackID, BSScript::ErrorLogger::ERR_WARNING);
    }
}

}}  // namespace GameScript

namespace GameScript {

void BindTESObjectREFRTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESObjectREFR::uiTypeID, "ObjectReference");
}

void BindTESObjectREFRToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 9248);

    AnimCallbackMgr::InitSDM();
    BIND_MEM(2, TESObjectREFR, ObjectReference, Activate, bool, TESObjectREFR *, bool);
    BIND_MEM(1, TESObjectREFR, ObjectReference, AddDependentAnimatedObjectReference, bool, TESObjectREFR *);
    BIND_LATENT_MEM(3, TESObjectREFR, ObjectReference, AddItem, void, FormOrInventoryObj, unsigned int, bool);
    apVM->SetCallableFromTasklets("ObjectReference", "AddItem", true);
    BIND_MEM(1, RefrOrInventoryObj, ObjectReference, AddKeyword, void, const BGSKeyword *);
    apVM->SetCallableFromTasklets("ObjectReference", "AddKeyword", true);
    BIND_MEM(2, RefrOrInventoryObj, ObjectReference, AddTextReplacementData, void, const BSFixedString &, TESForm *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, AddToMap, void, bool);
    BIND_MEM(6, TESObjectREFR, ObjectReference, ApplyConveyorBelt, void, const BSFixedString &, float, float, float, bool, bool);
    BIND_LATENT_MEM(4, TESObjectREFR, ObjectReference, ApplyHavokImpulse, void, float, float, float, float);
    BIND_MEM(6, TESObjectREFR, ObjectReference, ApplyFanMotor, void, const BSFixedString &, float, float, float, float, bool);
    BIND_MEM(0, TESObjectREFR, ObjectReference, IsFanMotorOn, bool);
    BIND_MEM(1, TESObjectREFR, ObjectReference, FanMotorOn, void, bool);
    BIND_MEM(2, RefrOrInventoryObj, ObjectReference, AttachMod, bool, BGSMod::Attachment::Mod *, unsigned int);
    BIND_MEM(2, TESObjectREFR, ObjectReference, AttachModToInventoryItem, bool, TESForm *, BGSMod::Attachment::Mod *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, AttachTo, void, TESObjectREFR *);
    BIND_MEM(2, TESObjectREFR, ObjectReference, BlockActivation, void, bool, bool);
    BIND_MEM(1, TESObjectREFR, ObjectReference, CalculateEncounterLevel, unsigned int, unsigned int);
    BIND_MEM(0, TESObjectREFR, ObjectReference, CanFastTravelToMarker, bool);
    BIND_MEM(0, TESObjectREFR, ObjectReference, CanProduceForWorkshop, bool);
    apVM->SetCallableFromTasklets("ObjectReference", "CanProduceForWorkshop", true);
    BIND_LATENT_MEM(0, TESObjectREFR, ObjectReference, ClearDestruction, void);
    apVM->SetCallableFromTasklets("ObjectReference", "ClearDestruction", true);
    BIND_MEM(0, TESObjectREFR, ObjectReference, ClearFromOldLocations, void);
    BIND_MEM(1, TESObjectREFR, ObjectReference, ConveyorBeltOn, void, bool);
    BIND_MEM(2, TESObjectREFR, ObjectReference, CountActorsLinkedToMe, int, BGSKeyword *, BGSKeyword *);
    BIND_MEM(2, TESObjectREFR, ObjectReference, CountLinkedRefChain, unsigned int, BGSKeyword *, unsigned int);
    BIND_MEM(2, TESObjectREFR, ObjectReference, CountRefsLinkedToMe, int, BGSKeyword *, BGSKeyword *);
    BIND_MEM(2, TESObjectREFR, ObjectReference, CreateDetectionEvent, void, Actor *, unsigned int);
    BIND_LATENT_MEM(1, TESObjectREFR, ObjectReference, DamageObject, void, float);
    BIND_MEM(2, TESObjectREFR, ObjectReference, DamageValue, void, const ActorValueInfo *, float);
    BIND_LATENT_MEM(0, TESObjectREFR, ObjectReference, Delete, void);
    BIND_LATENT_MEM(1, TESObjectREFR, ObjectReference, Disable, void, bool);
    apVM->SetCallableFromTasklets("ObjectReference", "Disable", true);
    BIND_MEM(2, TESObjectREFR, ObjectReference, DisableLinkChain, void, BGSKeyword *, bool);
    BIND_MEM(1, TESObjectREFR, ObjectReference, DisableNoWait, void, bool);
    apVM->SetCallableFromTasklets("ObjectReference", "DisableNoWait", true);
    BIND_LATENT_MEM(1, RefrOrInventoryObj, ObjectReference, Drop, void, bool);
    apVM->SetCallableFromTasklets("ObjectReference", "Drop", true);
    BIND_LATENT_MEM(1, TESObjectREFR, ObjectReference, DropFirstObject, TESObjectREFR *, bool);
    BIND_LATENT_MEM(2, TESObjectREFR, ObjectReference, DropObject, TESObjectREFR *, TESForm *, unsigned int);
    BIND_LATENT_MEM(1, TESObjectREFR, ObjectReference, Enable, void, bool);
    apVM->SetCallableFromTasklets("ObjectReference", "Enable", true);
    BIND_MEM(1, TESObjectREFR, ObjectReference, EnableFastTravel, void, bool);
    BIND_MEM(2, TESObjectREFR, ObjectReference, EnableLinkChain, void, BGSKeyword *, bool);
    BIND_MEM(1, TESObjectREFR, ObjectReference, EnableNoWait, void, bool);
    apVM->SetCallableFromTasklets("ObjectReference", "EnableNoWait", true);
    BIND_MEM(2, TESObjectREFR, ObjectReference, FindAllReferencesOfType, BSScript::ArrayWrapper<TESObjectREFR *>, TESForm *, float);
    BIND_MEM(2, TESObjectREFR, ObjectReference, FindAllReferencesWithKeyword, BSScript::ArrayWrapper<TESObjectREFR *>, TESForm *, float);
    BIND_LATENT_MEM(0, TESObjectREFR, ObjectReference, ForceAddRagdollToWorld, void);
    BIND_LATENT_MEM(0, TESObjectREFR, ObjectReference, ForceRemoveRagdollFromWorld, void);
    BIND_MEM(0, RefrOrInventoryObj, ObjectReference, GetActorOwner, TESNPC *);
    BIND_MEM(0, RefrOrInventoryObj, ObjectReference, GetActorRefOwner, Actor *);
    apVM->SetCallableFromTasklets("ObjectReference", "GetActorRefOwner", true);
    BIND_MEM(2, TESObjectREFR, ObjectReference, GetActorsLinkedToMe, BSScript::ArrayWrapper<Actor *>, BGSKeyword *, BGSKeyword *);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetAngleX, float);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetAngleY, float);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetAngleZ, float);
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetAnimationVariableBool, bool, const BSFixedString &);
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetAnimationVariableInt, int, const BSFixedString &);
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetAnimationVariableFloat, float, const BSFixedString &);
    BIND_MEM(0, RefrOrInventoryObj, ObjectReference, GetBaseObject, TESForm *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetBaseValue, float, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("ObjectReference", "GetBaseValue", true);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetCurrentDestructionStage, int);
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, GetCurrentLocation, BGSLocation *, return apSelf->GetCurrentLocation());
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, GetCurrentScene, BGSScene *, return apSelf->GetCurrentScene());
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetDistance, float, TESObjectREFR *);
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, GetEditorLocation, BGSLocation *, return apSelf->GetEditorLocation());
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, GetEncounterZone, BGSEncounterZone *, return apSelf->GetEncounterZone());
    BIND_MEM(0, RefrOrInventoryObj, ObjectReference, GetFactionOwner, TESFaction *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetHeadingAngle, float, TESObjectREFR *);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetHeight, float);
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, GetInventoryValue, int, return apSelf->GetInventoryValue());
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetItemCount, unsigned int, TESForm *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetComponentCount, unsigned int, TESForm *);
    BIND_MEM(0, RefrOrInventoryObj, ObjectReference, GetContainer, TESObjectREFR *);
    apVM->SetCallableFromTasklets("ObjectReference", "GetContainer", true);
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, GetItemHealthPercent, float, return apSelf->GetItemHealthPercent());
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetKey, TESKey *);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetLength, float);
    BIND_INLINE_MEM_1(TESObjectREFR, ObjectReference, GetLinkedRef, TESObjectREFR *, BGSKeyword *, return apSelf->GetLinkedRef(arg1));
    BIND_MEM(2, TESObjectREFR, ObjectReference, GetLinkedRefChain, BSScript::ArrayWrapper<TESObjectREFR *>, BGSKeyword *, unsigned int);
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetLinkedRefChildren, BSScript::ArrayWrapper<TESObjectREFR *>, BGSKeyword *);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetLockLevel, int);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetLocRefTypes, BSScript::ArrayWrapper<BGSLocationRefType *>);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetMass, float);
    BIND_MEM(2, TESObjectREFR, ObjectReference, GetNthLinkedRef, TESObjectREFR *, unsigned int, BGSKeyword *);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetOpenState, unsigned int);
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, GetParentCell, TESObjectCELL *, return apSelf->GetParentCell());
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetPositionX, float);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetPositionY, float);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetPositionZ, float);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetRadioFrequency, float);
    apVM->SetCallableFromTasklets("ObjectReference", "GetRadioFrequency", true);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetRadioVolume, float);
    apVM->SetCallableFromTasklets("ObjectReference", "GetRadioVolume", true);
    BIND_MEM(2, TESObjectREFR, ObjectReference, GetRefsLinkedToMe, BSScript::ArrayWrapper<TESObjectREFR *>, BGSKeyword *, BGSKeyword *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetResourceDamage, float, const ActorValueInfo *);
    BIND_MEM(2, TESObjectREFR, ObjectReference, GetSafePosition, BSScript::ArrayWrapper<float>, float, float);
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetWorkshopOwnedObjects, BSScript::ArrayWrapper<TESObjectREFR *>, Actor *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetWorkshopResourceDamage, float, const ActorValueInfo *);
    BIND_MEM(2, TESObjectREFR, ObjectReference, GetWorkshopResourceObjects, BSScript::ArrayWrapper<TESObjectREFR *>,
             const ActorValueInfo *, unsigned int);
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, GetScale, float, return apSelf->GetScale());
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, GetTriggerObjectCount, unsigned int, return apSelf->GetObjectsInZone());
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetTeleportCell, TESObjectCELL *);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetTransitionCell, TESObjectCELL *);
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetTransmitterDistance, float);
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetValue, float, const ActorValueInfo *);
    apVM->SetCallableFromTasklets("ObjectReference", "GetValue", true);
    BIND_MEM(1, TESObjectREFR, ObjectReference, GetValuePercentage, float, const ActorValueInfo *);
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, GetVoiceType, BGSVoiceType *, return apSelf->GetVoiceType());
    BIND_MEM(0, TESObjectREFR, ObjectReference, GetWidth, float);
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, GetWorldSpace, TESWorldSpace *, return apSelf->GetWorldSpace());
    BIND_MEM(0, RefrOrInventoryObj, ObjectReference, HasActorRefOwner, bool);
    BIND_MEM(3, TESObjectREFR, ObjectReference, HasDirectLOS, bool, TESObjectREFR *, const BSFixedString &, const BSFixedString &);
    BIND_INLINE_MEM_1(TESObjectREFR, ObjectReference, HasEffectKeyword, bool, BGSKeyword *, return apSelf->HasEffectKeyword(arg1));
    BIND_MEM(1, RefrOrInventoryObj, ObjectReference, HasKeyword, bool, BGSKeyword *);
    apVM->SetCallableFromTasklets("ObjectReference", "HasKeyword", true);
    BIND_MEM(1, RefrOrInventoryObj, ObjectReference, HasKeywordInFormList, bool, BGSListForm *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, HasNode, bool, const BSFixedString &);
    BIND_MEM(1, TESObjectREFR, ObjectReference, HasLocRefType, bool, BGSLocationRefType *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, HasSharedPowerGrid, bool, TESObjectREFR *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, IgnoreFriendlyHits, void, bool);
    BIND_MEM(0, TESObjectREFR, ObjectReference, InterruptCast, void);
    BIND_MEM(0, RefrOrInventoryObj, ObjectReference, Is3DLoaded, bool);
    BIND_MEM(1, TESObjectREFR, ObjectReference, IsActivateChild, bool, TESObjectREFR *);
    BIND_MEM(0, TESObjectREFR, ObjectReference, IsActivationBlocked, bool);
    BIND_MEM(0, TESObjectREFR, ObjectReference, IsConveyorBeltOn, bool);
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, IsCreated, bool, return apSelf->IsCreated());
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, IsDeleted, bool, return apSelf->GetDelete());
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, IsDestroyed, bool, return apSelf->GetDestroyed());
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, IsDisabled, bool, return apSelf->GetDisabled());
    BIND_MEM(1, TESObjectREFR, ObjectReference, IsFurnitureInUse, bool, bool);
    BIND_MEM(2, TESObjectREFR, ObjectReference, IsFurnitureMarkerInUse, bool, unsigned int, bool);
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, IsIgnoringFriendlyHits, bool, return apSelf->GetIgnoreFriendlyHits());
    BIND_MEM(0, TESObjectREFR, ObjectReference, IsInDialogueWithPlayer, bool);
    BIND_MEM(0, TESObjectREFR, ObjectReference, IsLockBroken, bool);
    BIND_MEM(0, TESObjectREFR, ObjectReference, IsLocked, bool);
    BIND_MEM(0, TESObjectREFR, ObjectReference, IsMapMarkerVisible, bool);
    BIND_MEM(1, TESObjectREFR, ObjectReference, IsOwnedBy, bool, Actor *);
    BIND_MEM(0, TESObjectREFR, ObjectReference, IsPowered, bool);
    BIND_MEM(0, RefrOrInventoryObj, ObjectReference, IsQuestItem, bool);
    BIND_MEM(0, TESObjectREFR, ObjectReference, IsRadioOn, bool);
    apVM->SetCallableFromTasklets("ObjectReference", "IsRadioOn", true);
    BIND_MEM(1, TESObjectREFR, ObjectReference, IsRefInTransitionCell, bool, TESObjectREFR *);
    BIND_MEM(0, TESObjectREFR, ObjectReference, IsTeleportAreaLoaded, bool);
    BIND_MEM(1, TESObjectREFR, ObjectReference, IsWithinBuildableArea, bool, TESObjectREFR *);
    BIND_MEM(2, TESObjectREFR, ObjectReference, KnockAreaEffect, void, float, float);
    BIND_MEM(2, TESObjectREFR, ObjectReference, Lock, void, bool, bool);
    BIND_INLINE_MEM_5(TESObjectREFR, ObjectReference, MakeRadioReceiver, void, float, float, BGSSoundOutput *, bool, bool,
                      apSelf->MakeReceiver(arg1, arg2, arg3, arg4, arg5));
    BIND_MEM(4, TESObjectREFR, ObjectReference, MakeTransmitterRepeater, void, TESObjectREFR *, float, float, bool);
    BIND_MEM(2, TESObjectREFR, ObjectReference, ModValue, void, const ActorValueInfo *, float);
    BIND_LATENT_MEM(5, RefrOrInventoryObj, ObjectReference, MoveTo, void, RefrOrInventoryObj, float, float, float, bool);
    BIND_LATENT_MEM(0, RefrOrInventoryObj, ObjectReference, MoveToMyEditorLocation, void);
    BIND_LATENT_MEM(0, RefrOrInventoryObj, ObjectReference, MoveToNearestNavmeshLocation, void);
    BIND_LATENT_MEM(3, RefrOrInventoryObj, ObjectReference, MoveToNode, void, TESObjectREFR *, const BSFixedString &,
                    const BSFixedString &);
    BIND_LATENT_MEM(3, TESObjectREFR, ObjectReference, OpenWorkshopSettlementMenu, BGSLocation *, BGSKeyword *, BGSMessage *,
                    BGSLocation *);
    BIND_LATENT_MEM(10, TESObjectREFR, ObjectReference, OpenWorkshopSettlementMenuEx, BGSLocation *, BGSKeyword *, BGSMessage *,
                    BGSLocation *, BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool);
    BIND_MEM(10, TESObjectREFR, ObjectReference, RaidTargetsAvailable, unsigned int, BGSKeyword *, BGSMessage *, BGSLocation *,
             BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool);
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, PauseAudio, void, apSelf->PauseCurrentDialogue());
    BIND_INLINE_MEM_0(TESObjectREFR, ObjectReference, ResumeAudio, void, apSelf->ResumeCurrentDialogue());
    BIND_MEM(5, RefrOrInventoryObj, ObjectReference, PlaceAtMe, TESObjectREFR *, TESForm *, unsigned int, bool, bool, bool);
    BIND_MEM(3, RefrOrInventoryObj, ObjectReference, PlaceActorAtMe, Actor *, TESNPC *, unsigned int, BGSEncounterZone *);
    BIND_MEM(7, TESObjectREFR, ObjectReference, PlaceAtNode, TESObjectREFR *, const BSFixedString &, TESForm *, unsigned int, bool, bool,
             bool, bool);
    BIND_MEM(1, TESObjectREFR, ObjectReference, PlayAnimation, bool, const BSFixedString &);
    BIND_LATENT_MEM(2, TESObjectREFR, ObjectReference, PlayAnimationAndWait, bool, const BSFixedString &, const BSFixedString &);
    BIND_MEM(3, TESObjectREFR, ObjectReference, PlayGamebryoAnimation, bool, const BSFixedString &, bool, float);
    BIND_MEM(8, TESObjectREFR, ObjectReference, PlayImpactEffect, bool, BGSImpactDataSet *, const BSFixedString &, float, float, float,
             float, bool, bool);
    BIND_MEM(3, TESObjectREFR, ObjectReference, PlaySyncedAnimationSS, bool, const BSFixedString &, TESObjectREFR *, const BSFixedString &);
    BIND_LATENT_MEM(5, TESObjectREFR, ObjectReference, PlaySyncedAnimationAndWaitSS, bool, const BSFixedString &, const BSFixedString &,
                    TESObjectREFR *, const BSFixedString &, const BSFixedString &);
    BIND_MEM(2, TESObjectREFR, ObjectReference, PlayTerrainEffect, void, const BSFixedString &, const BSFixedString &);
    BIND_MEM(0, TESObjectREFR, ObjectReference, PreloadExteriorCell, void);
    BIND_MEM(0, TESObjectREFR, ObjectReference, PreloadTargetArea, void);
    BIND_MEM(11, TESObjectREFR, ObjectReference, ProcessTrapHit, void, TESObjectREFR *, float, float, float, float, float, float, float,
             float, int, float);
    BIND_MEM(2, RefrOrInventoryObj, ObjectReference, PushActorAway, void, Actor *, float);
    BIND_MEM(0, TESObjectREFR, ObjectReference, RecalculateResources, void);
    BIND_MEM(2, TESObjectREFR, ObjectReference, RemoveAllItems, void, TESObjectREFR *, bool);
    BIND_LATENT_MEM(3, TESObjectREFR, ObjectReference, RemoveComponents, void, BGSComponent *, unsigned int, bool);
    BIND_MEM(1, TESObjectREFR, ObjectReference, RemoveDependentAnimatedObjectReference, bool, TESObjectREFR *);
    BIND_LATENT_MEM(4, TESObjectREFR, ObjectReference, RemoveItem, void, FormOrInventoryObj, int, bool, TESObjectREFR *);
    BIND_LATENT_MEM(4, TESObjectREFR, ObjectReference, RemoveItemByComponent, void, TESForm *, unsigned int, bool, TESObjectREFR *);
    BIND_MEM(1, RefrOrInventoryObj, ObjectReference, RemoveKeyword, void, const BGSKeyword *);
    apVM->SetCallableFromTasklets("ObjectReference", "RemoveKeyword", true);
    BIND_MEM(0, RefrOrInventoryObj, ObjectReference, RemoveAllMods, void);
    BIND_MEM(1, TESObjectREFR, ObjectReference, RemoveAllModsFromInventoryItem, void, TESForm *);
    BIND_MEM(1, RefrOrInventoryObj, ObjectReference, RemoveMod, void, BGSMod::Attachment::Mod *);
    BIND_MEM(2, TESObjectREFR, ObjectReference, RemoveModFromInventoryItem, void, TESForm *, BGSMod::Attachment::Mod *);
    BIND_MEM(0, TESObjectREFR, ObjectReference, Repair, void);
    BIND_LATENT_MEM(1, TESObjectREFR, ObjectReference, Reset, void, TESObjectREFR *);
    BIND_MEM(1, RefrOrInventoryObj, ObjectReference, ResetKeyword, void, const BGSKeyword *);
    apVM->SetCallableFromTasklets("ObjectReference", "ResetKeyword", true);
    BIND_MEM(2, TESObjectREFR, ObjectReference, RestoreValue, void, const ActorValueInfo *, float);
    BIND_MEM(1, TESObjectREFR, ObjectReference, ReverseConveyorBelt, void, bool);
    BIND_MEM(4, TESObjectREFR, ObjectReference, Say, void, TESTopic *, Actor *, bool, TESObjectREFR *);
    BIND_MEM(4, TESObjectREFR, ObjectReference, SayCustom, void, BGSKeyword *, Actor *, bool, TESObjectREFR *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, SendStealAlarm, void, Actor *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, SetActivateTextOverride, void, BGSMessage *);
    BIND_MEM(1, TESObjectREFR, ObjectReference, SetActorCause, void, Actor *);
    BIND_MEM(2, RefrOrInventoryObj, ObjectReference, SetActorOwner, void, TESNPC *, bool);
    BIND_MEM(2, RefrOrInventoryObj, ObjectReference, SetActorRefOwner, void, Actor *, bool);
    BIND_LATENT_MEM(3, RefrOrInventoryObj, ObjectReference, SetAngle, void, float, float, float);
    BIND_MEM(2, TESObjectREFR, ObjectReference, SetAnimationVariableBool, void, const BSFixedString &, bool);
    BIND_MEM(2, TESObjectREFR, ObjectReference, SetAnimationVariableFloat, void, const BSFixedString &, float);
    BIND_MEM(2, TESObjectREFR, ObjectReference, SetAnimationVariableInt, void, const BSFixedString &, int);
    BIND_MEM(2, TESObjectREFR, ObjectReference, SetAttractionActive, void, BGSKeyword *, bool);
    BIND_MEM(3, TESObjectREFR, ObjectReference, SetConveyorBeltVelocity, void, float, float, float);
    BIND_INLINE_MEM_1(TESObjectREFR, ObjectReference, SetDestroyed, void, bool, apSelf->SetDestroyed(arg1));
    BIND_MEM(1, TESObjectREFR, ObjectReference, SetDirectAtTarget, void, TESObjectREFR *);
    BIND_LATENT_MEM(1, TESObjectREFR, ObjectReference, SetScale, void, float);
    BIND_MEM(2, RefrOrInventoryObj, ObjectReference, SetFactionOwner, void, TESFaction *, bool);
    BIND_MEM(1, TESObjectREFR, ObjectReference, SetHarvested, void, bool);
    BIND_INLINE_MEM_2(TESObjectREFR, ObjectReference, SetLinkedRef, void, TESObjectREFR *, BGSKeyword *, apSelf->SetLinkedRef(arg1, arg2));
    BIND_MEM(1, TESObjectREFR, ObjectReference, SetLockLevel, void, unsigned int);
    BIND_MEM(2, TESObjectREFR, ObjectReference, SetLocRefType, void, BGSLocation *, BGSLocationRefType *);
    BIND_LATENT_MEM(2, TESObjectREFR, ObjectReference, SetMotionType, void, unsigned int, bool);
    BIND_INLINE_MEM_1(TESObjectREFR, ObjectReference, SetNoFavorAllowed, void, bool, apSelf->SetNoFavorAllowed(arg1));
    BIND_MEM(1, TESObjectREFR, ObjectReference, SetOpen, void, bool);
    BIND_MEM(1, TESObjectREFR, ObjectReference, SetPersistLoc, void, BGSLocation *);
    BIND_MEM(1, RefrOrInventoryObj, ObjectReference, SetPlayerHasTaken, void, bool);
    BIND_LATENT_MEM(3, RefrOrInventoryObj, ObjectReference, SetPosition, void, float, float, float);
    BIND_MEM(1, TESObjectREFR, ObjectReference, SetRadioOn, void, bool);
    apVM->SetCallableFromTasklets("ObjectReference", "SetRadioOn", true);
    BIND_MEM(1, TESObjectREFR, ObjectReference, SetRadioFrequency, void, float);
    apVM->SetCallableFromTasklets("ObjectReference", "SetRadioFrequency", true);
    BIND_MEM(1, TESObjectREFR, ObjectReference, SetRadioVolume, void, float);
    apVM->SetCallableFromTasklets("ObjectReference", "SetRadioVolume", true);
    BIND_MEM(2, TESObjectREFR, ObjectReference, SetValue, void, const ActorValueInfo *, float);
    BIND_MEM(9, TESObjectREFR, ObjectReference, SplineTranslateTo, void, float, float, float, float, float, float, float, float, float);
    BIND_MEM(5, TESObjectREFR, ObjectReference, SplineTranslateToRefNode, void, TESObjectREFR *, const BSFixedString &, float, float,
             float);
    BIND_MEM(1, TESObjectREFR, ObjectReference, StartWorkshop, void, bool);
    BIND_MEM(0, TESObjectREFR, ObjectReference, StopTranslation, void);
    BIND_MEM(2, TESObjectREFR, ObjectReference, StoreInWorkshop, void, const TESForm *, unsigned int);
    BIND_MEM(8, TESObjectREFR, ObjectReference, TranslateTo, void, float, float, float, float, float, float, float, float);
    BIND_LATENT_MEM(0, RefrOrInventoryObj, ObjectReference, WaitFor3DLoad, bool);
    BIND_LATENT_MEM(1, TESObjectREFR, ObjectReference, WaitForAnimationEvent, bool, const BSFixedString &);
    BIND_LATENT_MEM(0, TESObjectREFR, ObjectReference, WaitForWorkshopResourceRecalc, void);
    apVM->SetCallableFromTasklets("ObjectReference", "WaitForWorkshopResourceRecalc", true);
}

}  // namespace GameScript
