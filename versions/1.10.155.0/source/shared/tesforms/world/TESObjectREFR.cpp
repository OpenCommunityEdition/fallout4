#include <float.h>
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoremessage.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/memorymanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsutilities.h"
#include "bsmain/bsvaluenode.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmeshmath.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorvaluestorage.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/playercharacter.h"
#include "game/magic/magictarget.h"
#include "game/magic/magicutilities.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nicollision/nicollisiongroup.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/package.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/havok/bgszonetargetlistener.h"
#include "shared/havok/testraplistener.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr.local.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"
#include "shared/tesforms/world/tesworldspace.h"
#include "shared/water/teswater.h"
#ifdef BETAVERSION
#include <functional>
#include "bsshader/bsshaderutil.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/ai/packagedatapatrol.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/extradata/multiboundmarkerdata.h"
#include "shared/extradata/teleportdata.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/teshealthform.h"
#include "shared/misc/bgsjsonutil.h"
#include "shared/misc/bgsprimitive.h"
#include "shared/tesforms/gameplay/bgscollisionlayer.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"
#include "shared/tesforms/objects/teskey.h"
#include "shared/tesforms/objects/teslevitem.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslightingtemplate.h"
#include "shared/tesforms/world/bgslocationreftype.h"
#include "shared/tesforms/world/tesimagespace.h"
#endif

namespace BSPreCulledObjects { void UpdateIDto3DMap(unsigned int auiID, NiAVObject *ap3D); }
extern SettingT<INISettingCollection> bPreventHavokAddAll;
extern SettingT<INISettingCollection> bPreventHavokAddClutter;
namespace Activation { namespace { BSTEventSource<Activation::Event> &QEventSource(); } }
extern TESObjectDOOR *pJailMarker;
namespace ActorUtils { bool IsImmobile(const TESObjectREFR &arRef); }
namespace TESAudio { void RegisterRepeaterRef(TESObjectREFR &arMarkerRef); }
namespace TESAudio { void UnregisterRepeaterRef(TESObjectREFR &arMarkerRef); }
namespace { extern SettingT<INISettingCollection> uiParentedMarkerSoundFadeTimeMS; }
namespace { void StartLoopingSoundOnRefr(TESObjectREFR &arRef, unsigned short aFadeMS); }
namespace { void StopLoopingSoundOnRefr(TESObjectREFR &arRef, unsigned short aFadeMS); }
namespace BSPreCulledObjects { bool QEnabled(); }
extern BGSDefaultObject IsAshPile_DO;
namespace { bool DoAttachedModsHavePhysicsRec(NiAVObject &, bool); }
#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\World\\TESObjectREFR.cpp"
namespace DeferTransChange { extern __declspec(thread) BSScrapArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> > *pCallbackCmdA; }
extern BGSSaveLoadGame *pSaveLoadGame;
void CullChildMarkersOn3D(NiAVObject *, bool);
extern TES *tes;
extern BGSDefaultObject WNPC_Command_KW;
extern BGSDefaultObject WNPC_Caravan_KW;
extern BGSDefaultObject WNPC_Move_KW;
namespace TESAudio { void LockAcousticSpace(bool); }
namespace TESObjectREFR_Events { void SendContainerChanged(unsigned int, unsigned int, unsigned int, int, unsigned int, unsigned short); }
namespace PowerArmor { bool QActorInPowerArmor(const Actor &); }
namespace PowerArmor { void ResetActorInPowerArmor(Actor &, bool); }
extern BGSDefaultObject FlightAvoidAreaObjDO;
namespace { ActorValueStorage *CreateActorValueStorage(TESObjectREFR &); }
namespace AnimationUtils { bool CullBoneHelper(TESObjectREFR &, const BSFixedString &, bool, BSFixedString &); }
namespace  {
extern SettingT<INISettingCollection> uiDefaultReferenceSoundFadeTimeMS;
}
namespace  {
void StartLoopingSoundOnRefr(TESObjectREFR &arRef, unsigned short aFadeMS);
}
namespace BGSInventoryItemUtils {
int GetInventoryValue(TESBoundObject *apObject, const ExtraDataList &arExtra);
}
extern TESObjectSTAT *pPlaneMarker;
extern TESObjectSTAT *pPortalMarker;
extern TESObjectSTAT *pCollisionMarker;
extern TESObjectSTAT *pWaterCurrentZoneMarker;
extern TESObjectSTAT *pLightBoxMarker;
extern TESObjectSTAT *pLODClipVolume;
extern SettingT<INISettingCollection> fPrimitiveAlphaActivator;
extern SettingT<INISettingCollection> fPrimitiveAlphaMultibound;
extern SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace;
extern SettingT<INISettingCollection> fPrimitiveAlphaSoundEmitter;
extern SettingT<INISettingCollection> fPrimitiveAlphaOcclusion;
extern SettingT<INISettingCollection> fPrimitiveAlphaPortal;
extern SettingT<INISettingCollection> fPrimitiveAlphaRoom;
extern SettingT<INISettingCollection> fPrimitiveAlphaCollision;
extern SettingT<INISettingCollection> fPrimitiveAlphaCurrent;
extern SettingT<INISettingCollection> fPrimitiveAlphaLight;
extern SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume;
extern SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume;
extern SettingT<INISettingCollection> fPrimitiveAlphaMultiplier;
extern BGSDefaultObject LODLinkDO;
namespace TESHavokUtilities {
bool Should3DRagDoll(const TESObjectREFR *apRef, NiAVObject *ap3D);
}
namespace Workshop {
bool HasRecipe(const TESObjectREFR &arRef);
}
namespace Workshop {
TESObjectREFR *FindNearestValidWorkshop(const TESObjectREFR &arRef);
}
extern SettingT<GameSettingCollection> fSubtitleSpeechDelay;
namespace TESObjectREFR_Events { void SendUniqueIDChange(unsigned short ausOldUniqueID, unsigned int auiOldBaseID, unsigned short ausNewUniqueID, unsigned int auiNewBaseID, unsigned int auiObjectID); }

#ifdef BETAVERSION
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
extern const char *pLevCreaModNames[5];
extern SettingT<GameSettingCollection> *pLockLevelNames[9];
extern TESObjectSTAT *pMapMarker;
extern TESObjectSTAT *pXMarker;
namespace BGSJSONUtil {
Json::Value &AddDependency(Json::Value &arType, const char *apName, bool abInverse);
Json::Value &AddGroup(Json::Value &arType, const char *apName);
Json::Value &AttachHelpData(Json::Value &arType, const char *apName, const char *apHelp);
Json::Value &CreateBoolType(Json::Value &arType);
Json::Value &CreateBoundObjectType(Json::Value &arType);
Json::Value &CreateColorType(Json::Value &arType);
Json::Value &CreateEnumeratedType(Json::Value &arType, const char **apNames, unsigned int auiCount);
Json::Value &CreateFloatType(Json::Value &arType);
Json::Value &CreateFormType(Json::Value &arType, ENUM_FORM_ID aeFormType);
Json::Value &CreateSignedIntType(Json::Value &arType);
Json::Value &CreateStringType(Json::Value &arType);
Json::Value &CreateTupleArrayType(Json::Value &arType, Json::Value &arFirst, Json::Value &arSecond);
Json::Value &CreateUnsignedIntType(Json::Value &arType);
extern const char *ELEMENT_DELETED_JSON_NAME;
extern const char *ELEMENT_SHARED_JSON_NAME;
extern const char *TUPLE_FIRST_JSON_NAME;
extern const char *TUPLE_SECOND_JSON_NAME;
}
namespace MapMarkerDataUtils {
extern const char *pMarkerTypeNamesA[];
}
namespace TESObjectREFRJSON { namespace {
const char *GROUP_BASE_DATA_NAME = "Base Data";
const char *BASE_OBJECT_JSON_NAME = "pBaseObject";
const char *LAYER_JSON_NAME = "pRefLayer";
const char *ENCOUNTER_ZONE_JSON_NAME = "pEncounterZone";
const char *COMMENTS_JSON_NAME = "sComments";
const char *MATERIAL_COUNT_JSON_NAME = "uMaterialCount";
const char *GROUP_FLAGS_NAME = "Flags";
const char *TURN_OFF_FIRE_JSON_NAME = "bTurnOffFire";
const char *NO_AI_ACQUIRE_JSON_NAME = "bNoAIAcquire";
const char *INITIALLY_DISABLED_JSON_NAME = "bInitiallyDisabled";
const char *HIDDEN_FROM_LOCAL_MAP_JSON_NAME = "bHiddenFromLocalMap";
const char *INACCESSIBLE_JSON_NAME = "bInaccessible";
const char *OPEN_BY_DEFAULT_JSON_NAME = "bOpenByDefault";
const char *MOTION_BLUR_JSON_NAME = "bMotionBlur";
const char *STARTS_DEAD_JSON_NAME = "bStartsDead";
const char *RESPAWNS_JSON_NAME = "bRespawns";
const char *REFLECTED_BY_AUTOWATER_JSON_NAME = "bReflectedByAutowater";
const char *IGNORED_BY_SANDBOX_JSON_NAME = "bIgnoredBySandbox";
const char *IS_FULL_LOD_JSON_NAME = "bIsFullLOD";
const char *DONT_HAVOK_SETTLE_JSON_NAME = "bDontHavokSettle";
const char *GROUND_PIECE_JSON_NAME = "bIsGroundPiece";
const char *LOD_RESPECTS_ENABLE_STATE_JSON_NAME = "bLODRespectsEnableState";
const char *GROUP_3D_DATA_NAME = "3D Data";
const char *POSX_JSON_NAME = "fPosX";
const char *POSY_JSON_NAME = "fPosY";
const char *POSZ_JSON_NAME = "fPosZ";
const char *ROTX_JSON_NAME = "fRotX";
const char *ROTY_JSON_NAME = "fRotY";
const char *ROTZ_JSON_NAME = "fRotZ";
const char *SCALE_JSON_NAME = "fScale";
const char *TEST_RADIUS_JSON_NAME = "fTestRadius";
const char *GROUP_PRIMITIVE_NAME = "Primitive Data";
const char *PRIMITIVE_COLOR_JSON_NAME = "cPrimitiveColor";
const char *PRIMITIVE_COLLISION_LAYER_JSON_NAME = "uPrimitiveCollisionLayer";
const char *PRIMITIVE_PLAYER_ACTIVATION_NAME = "bPlayerActivation";
const char *PRIMITIVE_BOUNDS_X_JSON_NAME = "fPrimitiveBoundsX";
const char *PRIMITIVE_BOUNDS_Y_JSON_NAME = "fPrimitiveBoundsY";
const char *PRIMITIVE_BOUNDS_Z_JSON_NAME = "fPrimitiveBoundsZ";
const char *GROUP_EXTRA_DATA_NAME = "Extra Data";
const char *COUNT_JSON_NAME = "uCount";
const char *HEALTH_JSON_NAME = "fHealth";
const char *AMMO_COUNT_JSON_NAME = "uAmmoCount";
const char *TIME_LEFT_JSON_NAME = "fTimeLeft";
const char *ALPHA_CUTOFF_JSON_NAME = "uAlphaCutoff";
const char *RADIATION_JSON_NAME = "fRadiation";
const char *RADIUS_JSON_NAME = "fRadius";
const char *HEAD_TRACKING_WEIGHT_JSON_NAME = "fHeadTrackingWeight";
const char *FAVOR_COST_JSON_NAME = "fFavorCost";
const char *MATERIAL_SWAP_JSON_NAME = "pMaterialSwap";
const char *SKY_MARKER_JSON_NAME = "bSkyMarker";
const char *GROUP_EMITTANCE_NAME = "Emittance Data";
const char *INTERIOR_LIGHT_JSON_NAME = "pInteriorLight";
const char *EXTERIOR_LIGHT_JSON_NAME = "pExteriorLight";
const char *GROUP_LIGHT_NAME = "Light Data";
const char *FOV_JSON_NAME = "fFOV";
const char *FADE_JSON_NAME = "fFade";
const char *NEAR_CLIP_JSON_NAME = "fNearClip";
const char *END_DISTANCE_CAP_JSON_NAME = "fEndDistanceCap";
const char *SHADOW_DEPTH_BIAS_JSON_NAME = "fShadowDepthBias";
const char *DOESNT_LIGHT_LANDSCAPE_JSON_NAME = "bDoesntLightLandscape";
const char *NEVER_FADES_JSON_NAME = "bNeverFades";
const char *DOESNT_LIGHT_WATER_JSON_NAME = "bDoesntLightWater";
const char *GROUP_LEVELED_DATA_NAME = "Leveled Data";
const char *LEVELED_CREATURE_LEVEL_MODIFIER_JSON_NAME = "eLeveledCreatureModifier";
const char *LEVELED_ITEM_BASE_OBJECT_JSON_NAME = "pLeveledItemBaseObject";
const char *GROUP_LOCATION_ITEM_NAME = "Leveled Item Data";
const char *PERSISTENCE_LOCATION_JSON_NAME = "pPersistenceLocation";
const char *GROUP_LOCK_NAME = "Lock Data";
const char *LOCKED_JSON_NAME = "bLocked";
const char *LOCK_LEVEL_JSON_NAME = "eLockLevel";
const char *LOCK_LEVELED_JSON_NAME = "bLockLeveled";
const char *KEY_JSON_NAME = "pKey";
const char *GROUP_LOCATION_NAME = "Location Data";
const char *LOCATION_REFERENCE_TYPE_JSON_NAME = "pLocationReferenceType";
const char *GROUP_MAP_MARKER_NAME = "Map Marker Data";
const char *MAP_MARKER_DATA_JSON_NAME = "bMapMarker";
const char *MAP_MARKER_NAME_JSON_NAME = "sMapMarkerName";
const char *MAP_MARKER_TYPE_JSON_NAME = "eMapMarkerType";
const char *MAP_MARKER_VISIBLE_JSON_NAME = "bMapMarkerVisible";
const char *MAP_MARKER_CAN_TRAVEL_TO_JSON_NAME = "bMapMarkerCanTravelTo";
const char *MAP_MARKER_USE_LOC_NAME_JSON_NAME = "bMapMarkerUseLocName";
const char *MAP_MARKER_SHOW_ALL_HIDDEN_JSON_NAME = "bMapMarkerShowAllHidden";
const char *GROUP_MULTIBOUND_NAME = "Multibound Data";
const char *MULTIBOUND_HALFEXTENTS_X_JSON_NAME = "fMultiboundHalfExtentsX";
const char *MULTIBOUND_HALFEXTENTS_Y_JSON_NAME = "fMultiboundHalfExtentsY";
const char *MULTIBOUND_HALFEXTENTS_Z_JSON_NAME = "fMultiboundHalfExtentsZ";
const char *GROUP_NAVMESH_GENERATION_IMPORT_OPTIONS_NAME = "Navmesh Generation Import Options";
const char *NAVMESH_IMPORT_TYPE_JSON_NAME = "eNavmeshImportType";
const char *GROUP_OWNER_NAME = "Owner";
const char *OWNER_NPC_JSON_NAME = "pOwnerNPC";
const char *OWNER_FACTION_JSON_NAME = "pOwnerFaction";
const char *OWNER_REQUIRED_RANK_JSON_NAME = "eRequiredRank";
const char *GROUP_PATROL_NAME = "Patrol Data";
const char *PATROL_DATA_JSON_NAME = "bPatrolData";
const char *PATROL_IDLE_TIME_JSON_NAME = "fPatrolIdleTime";
const char *GROUP_PROJECTED_DECAL_NAME = "Projected Decal";
const char *PROJECTED_DECAL_WIDTH_JSON_NAME = "fProjectedDecalWidth";
const char *PROJECTED_DECAL_HEIGHT_JSON_NAME = "fProjectedDecalHeight";
const char *GROUP_RADIO_NAME = "Radio Data";
const char *RADIO_STATION_JSON_NAME = "fRadioStation";
const char *RADIO_IGNORES_DISTANCE_CHECKS_JSON_NAME = "bIgnoresDistanceChecks";
const char *RADIO_MIN_WEAK_DISTANCE_JSON_NAME = "fRadioMinWeakDistance";
const char *RADIO_MAX_WEAK_DISTANCE_JSON_NAME = "fRadioMinWeakDistance";
const char *GROUP_ROOM_NAME = "Room Data";
const char *ROOM_IMAGE_SPACE_JSON_NAME = "pRoomImageSpace";
const char *ROOM_LIGHTING_TEMPLATE_JSON_NAME = "pRoomLightingTemplate";
const char *GROUP_SPLINE_NAME = "Spline Data";
const char *SPLINE_THICKNESS_JSON_NAME = "fSplineThickness";
const char *SPLINE_SLACK_JSON_NAME = "fSplineSlack";
const char *SPLINE_FLEXIBILITY_JSON_NAME = "fSplineFlexibility";
const char *SPLINE_WIND_SENSIBILITY_JSON_NAME = "fSplineWindSensibility";
const char *SPLINE_DETACHED_END_JSON_NAME = "bSplineDetachedEnd";
const char *GROUP_TELEPORT_NAME = "Teleport";
const char *TELEPORT_DATA_JSON_NAME = "bTeleportData";
const char *LINKED_DOOR_JSON_NAME = "pLinkedDoor";
const char *NO_ALARM_JSON_NAME = "bNoAlarm";
const char *TELEPORT_LOC_NAME_JSON_NAME = "pTeleportLocName";
const char *GROUP_WATER_CURRENT_DATA_NAME = "Water Current";
const char *WATER_CURRENT_LINEARX_JSON_NAME = "fLinearX";
const char *WATER_CURRENT_LINEARY_JSON_NAME = "fLinearY";
const char *WATER_CURRENT_LINEARZ_JSON_NAME = "fLinearZ";
const char *WATER_CURRENT_ANGULARX_JSON_NAME = "fAngularX";
const char *WATER_CURRENT_ANGULARY_JSON_NAME = "fAngularY";
const char *WATER_CURRENT_ANGULARZ_JSON_NAME = "fAngularZ";
const char *GROUP_ASSOCIATED_REFERENCES_NAME = "Associated References";
const char *ATTACH_REFERENCE_JSON_NAME = "pAttachReference";
const char *ENABLE_STATE_PARENT_JSON_NAME = "pEnableStateParent";
const char *ENABLE_STATE_OPPOSITE_JSON_NAME = "bEnableStateOpposite";
const char *LINKED_REFERENCE_JSON_NAME = "pLinkedReference";
const char *KEYWORD_LINKED_REFERENCES_JSON_NAME = "atKeywordLinkedReferences";
const char *ACTIVATE_PARENTS_JSON_NAME = "atActivateParents";
const char *ACTIVATE_PARENT_ONLY_JSON_NAME = "bActivateParentOnly";
const char *RANDOM_MARKER_JSON_NAME = "pRandomMarker";
const char *MULTIBOUND_REF_JSON_NAME = "pMultiboundRef";
const char *SPAWN_CONTAINER_JSON_NAME = "pSpawnContainer";
const char *ACOUSTIC_PARENT_JSON_NAME = "pAcousticParent";
const char *STARTS_UNCONSCIOUS_JSON_NAME = "bStartUnconscious";
}}
#endif

BGSDefaultObject LODLinkDO("LODLinkDO", 4, "Multiref LOD Object");
BGSDefaultObject BobbleheadKeyword_DO("BobbleheadKeyword_DO", 4, "Keyword designating a bobblehead");
BGSDefaultObject FlightAvoidAreaObjDO("FlightAvoidAreaObj_DO", 27, "Activator whose primitive should be used as a flight avoidance area.");

const char *TESObjectREFRFactory::GetFormName() const {
    return "Reference";
}

ENUM_FORM_ID TESObjectREFRFactory::GetFormID() const {
    return REFR_ID;
}

namespace {

BSFixedString cWaterfallCollisionNodeName("WaterfallCollisionNode");
SettingT<INISettingCollection> uiDefaultReferenceSoundFadeTimeMS("uiDefaultReferenceSoundFadeTimeMS:Audio", 1000u);
SettingT<INISettingCollection> uiParentedMarkerSoundFadeTimeMS("uiParentedMarkerSoundFadeTimeMS:Audio", 500u);

}  // namespace

namespace Activation {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace Activation

SettingT<INISettingCollection> fPrimitiveAlphaActivator("fPrimitiveAlphaActivator:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaMultibound("fPrimitiveAlphaMultibound:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace("fPrimitiveAlphaAcousticSpace:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaSoundEmitter("fPrimitiveAlphaSoundEmitter:Graphics", 1.0f);
SettingT<INISettingCollection> fPrimitiveAlphaOcclusion("fPrimitiveAlphaOcclusion:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaPortal("fPrimitiveAlphaPortal:Graphics", 0.25f);
SettingT<INISettingCollection> fPrimitiveAlphaRoom("fPrimitiveAlphaRoom:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaCollision("fPrimitiveAlphaCollision:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaCurrent("fPrimitiveAlphaCurrent:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaLight("fPrimitiveAlphaLight:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume("fPrimitiveAlphaLODClipVolume:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume("fPrimitiveAlphaDecalVolume:General", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaMultiplier("fPrimitiveAlphaMultiplier:General", 2.0f);
SettingT<INISettingCollection> bPreventHavokAddClutter("bPreventHavokAddClutter:HAVOK", false);
SettingT<INISettingCollection> bPreventHavokAddAll("bPreventHavokAddAll:HAVOK", false);
SettingT<INISettingCollection> TESObjectREFR::bPrimitivesOn("bPrimitivesOn", false);
SettingT<INISettingCollection> fDefaultWaterfallCurrentVelocity("fDefaultWaterfallCurrentVelocity:HAVOK", 6.0f);
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotX("fDogmeatAttachWEAPRotX", 0.0f);
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotY("fDogmeatAttachWEAPRotY", 90.0f);
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotZ("fDogmeatAttachWEAPRotZ", 90.0f);
SettingT<GameSettingCollection> bDogmeatDropNonCarryItem("bDogmeatDropNonCarryItem", true);
BGSDefaultObject LegendaryNPCKeyword("LegendaryNPCKeyword_DO", 4, "This NPC is Legendary.");

BGSDefaultObject PersistAllLocation("PersistAllLocation_DO", 107,
    "All actors tagged to persist in this location will be flagged as persistent and thus persist in all locations. Should be used only for actors that travle from one location to another.");

BGSDefaultObject VirtualLocation("VirtualLocation_DO", 107,
    "Actors tagged to this location do not need to actually be inside it in the editor. Should be used for actors we need to be able to find for radiant story but which do not otherwise have a specific location.");

BGSDefaultObject DogmeatKeyword("DogmeatKeyword_DO", 4, "This actor is Dogmeat.");
BGSDefaultObject DogmeatCanNotCarryKeyword("DogmeatCanNotCarryKeyword_DO", 4, "Don't let Dogmeat carry this object.");
BGSDefaultObject DogmeatCanNotRetrieveKeyword("DogmeatCanNotRetrieveKeyword_DO", 4, "Don't let Dogmeat retrieve this object.");
BGSDefaultObject MustPersistKeyword("MustPersistKeyword_DO", 4, "Refs to base objects with this keyword will be forced to persist.");

BGSDefaultObject NoLiveDismemberKeyword("NoLiveDismemberKeyword_DO", 4,
    "This actor cannot be dismembered while alive regardless of race setting.");

BGSDefaultObject WorkShopObject_DO("WorkShopObject_DO", 4, "Keyword used to flag a ref that an actor can use in workshop command mode");
BGSDefaultObject WNPC_Command_KW("WNPC_Command_DO", 4, "This actor is may be commanded during workshop mode.");
BGSDefaultObject WNPC_Caravan_KW("WNPC_Caravan_KW", 4, "This actor is may be told to lead a caravan during workshop mode.");
BGSDefaultObject WNPC_Move_KW("WNPC_Move_KW", 4, "This actor is may be told to move between settlements during workshop mode.");

BGSDefaultObject WorkshopAssignCaravan_DO("WorkshopAssignCaravan_DO", 4,
    "Keyword passed to script to signify that we want to assign a caravan to a location.");

BGSDefaultObject WorkshopAssignHome_DO("WorkshopAssignHome_DO", 4,
    "Keyword passed to script to signify that we want to set a new home for a WNPC to a location.");

BGSDefaultObject WorkshopLocalLeaderPerk_DO("WorkshopLocalLeaderPerk_DO", 95,
    "Perk that enables/disables certain workshop functionalities.");

BGSDefaultObject FeaturedItem_DO("FeaturedItem_DO", 4,
    "Keyword to indicate a reference is a featured item, triggering the inspect menu the first time the player activates it.");

BGSDefaultObject IsAshPile_DO("IsAshPile_DO", 4, "Keyword on base object to indicate a reference is an AshPile.");

LOADED_REF_DATA::LOADED_REF_DATA()
    : pCurrentWaterType(nullptr), fRelevantWaterHeight(-FLT_MAX), fCachedRadius(-1.0f), iFlags(0), iUnderwaterCount(0) {}

void TESObjectREFR::PreModelLoaderQueueing() {
}

TESContainer *TESObjectREFR::HasContainer() const {
    TESContainer *pcont = nullptr;
    if (GetObjectReference())
        pcont = GetObjectReference()->GetFormComponentT<TESContainer>();
    return pcont;
}

bool TESObjectREFR::MakeInventoryChanges() {
    if (!pInventoryList) {
        TESContainer *pcont = HasContainer();
        if (pcont)
            CreateInventoryList(pcont);
    }
    return pInventoryList != nullptr;
}

void TESObjectREFR::RemoveInventoryChanges() {
    DestroyInventoryList();
}

void TESObjectREFR::DestroyInventoryList() {
    if (pInventoryList) {
        pInventoryList->UnregisterSink(this);
        delete pInventoryList;
        pInventoryList = 0;
    }
}

bool TESObjectREFR::GetIsOfType(TESBoundObject *apObj) {
    TESBoundObject *pbase = QExtra().GetLevCreaOriginalBase();
    TESBoundObject *ptemplate = QExtra().GetLevCreaTemplate(0);
    if (data.pObjectReference != apObj) {
        if (pbase != apObj) {
            if (ptemplate != apObj)
                return false;
        }
    }
    return true;
}

void TESObjectREFR::SetAltered(bool altered) {
    unsigned char bit = GetFormFlags() >> 14;
    if (!(bit & 1) && altered) {
        TESObjectCELL *pCell = GetSaveParentCell();
        if (pCell)
            pCell->SetAltered(true);
    }
    TESForm::SetAltered(altered);
}

const char *TESObjectREFR::GetFormEditorID() const {
    if (!GetFormEditorIDLength() && data.pObjectReference && &TESDataHandler::QInstance()
        && !TESDataHandler::QInstance().GetClearingData()) {
        const char *pbaseid = data.pObjectReference->GetFormEditorID();
        if (!pbaseid || !*pbaseid) {
            TESActorBase *pbase = QExtra().GetLevCreaOriginalBase();
            if (pbase)
                pbaseid = pbase->GetFormEditorID();
        }
        return pbaseid;
    }
    return "";
}

FindTextDataFunctor::FindTextDataFunctor(TESObjectREFR &arExtraRef)
    : rExtraRef(arExtraRef), pExtraTextDisplayData(nullptr), eResult(BSContainer::Continue) {}

BSContainer::ForEachResult FindTextDataFunctor::operator()(const ExtraDataList &arExtra) {
    if (arExtra.GetOriginalReferenceHandle() == rExtraRef.GetHandle()) {
        pExtraTextDisplayData = arExtra.GetTextData();
        eResult = BSContainer::Stop;
    }
    return eResult;
}

BSContainer::ForEachResult FindTextDataFunctor::operator()(const BGSInventoryItem &arItem) {
    arItem.ForEachExtraList(*this);
    return eResult;
}

ExtraTextDisplayData *FindTextDataFunctor::QExtra() const {
    return pExtraTextDisplayData;
}

bool TESObjectREFR::GetActivateText(BSStringT<char, -1, DynamicMemoryManagementPol> &arstrResultString) {
    ExtraActivateText *pExtraData = static_cast<ExtraActivateText *>(QExtra().GetExtraData(EXTRA_ACTIVATE_TEXT));
    if (pExtraData && pExtraData->pActivateText) {
        arstrResultString.SPrintF("%s\n%s", GetDisplayFullName(), pExtraData->pActivateText->GetFullName());
        return true;
    }
    return data.pObjectReference->GetActivateText(this, arstrResultString);
}

const char *TESObjectREFR::GetBaseFullName() const {
    return TESFullName::GetFullName(data.pObjectReference);
}

void TESObjectREFR::SetNoCollision(bool abNoCollide) {
    if (pLoadedData) {
        if (abNoCollide)
            pLoadedData->iFlags |= 0x800;
        else
            pLoadedData->iFlags &= ~0x800;
    }
}

void TESObjectREFR::UpdateCachedAttractFormFlag() {
    bool battract = false;
    BSScrapArray<const BGSKeyword *> keywordA(32);
    CollectAllKeywords(keywordA, nullptr);
    keywordA.ForEach([&battract](const BGSKeyword *apKey) -> BSContainer::ForEachResult {
        battract = apKey && apKey->CheckInGameFormFlags(32);
        return battract ? BSContainer::Stop : BSContainer::Continue;
    });
    if (CheckInGameFormFlags(32) != battract)
        SetInGameFormFlags(32, battract);
}

bool TESObjectREFR::BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly) {
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString) {
        TESObjectCELL *pparentcell = GetSaveParentCell();
        switch (apGroupFORM->iFormID) {
        case 6:
            if (!abAllowParentGroups) {
                bretval = false;
                break;
            }
        case 8:
        case 9:
            if (pparentcell->FormIDMatchesWithoutIndex(apGroupFORM->flags)) {
                if (!abCurrentOnly || apGroupFORM->iFormID == 6) {
                    bretval = true;
                } else if (CheckFormFlags(0x400)) {
                    if (apGroupFORM->iFormID == 8)
                        bretval = true;
                } else if (apGroupFORM->iFormID == 9)
                    bretval = true;
            }
            break;
        default:
            if (abAllowParentGroups)
                bretval = pparentcell->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            break;
        }
    }
    return bretval;
}

bool TESObjectREFR::MoveToEditorLocation(TESForm *apLocationForm, bool abAllowUnloadedMove) {
    NiPoint3 editorLoc;
    NiPoint3 editorAngle;
    TESForm *peditorLocationForm = 0;
    if (GetEditorLocation(editorLoc, editorAngle, peditorLocationForm, apLocationForm)) {
        TESObjectCELL *pcell = 0;
        TESWorldSpace *pworld = 0;
        GetLocationCellOrWorld(peditorLocationForm, pcell, pworld);
        if (pworld)
            pcell = pworld->GetCellFromWorldCoord(editorLoc);
        if (abAllowUnloadedMove || CheckFormFlags(0x400) || (pcell && tes->IsCellLoaded(pcell, false))) {
            SetLocationOnReference(editorLoc);
            SetAngleOnReference(editorAngle);
            if (pParentCell ? pParentCell->IsSkyCell() : false) {
                TESObjectREFR *pActor = GetFormTypeAsChar() == ACHR_ID ? this : 0;
                if (pActor) {
                    TESWorldSpace *pworldSpace = GetWorldSpace();
                    if (pworldSpace)
                        pworldSpace->RemoveFromSky(this);
                }
            }
            if (pcell && pcell->GetInterior())
                MoveRefToNewSpace(this, pcell, 0);
            else
                MoveRefToNewSpace(this, 0, pworld);
            Update3DPosition(true);
            return true;
        }
    }
    return false;
}

void TESObjectREFR::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    // The changes that the extra data of a reference saves.
    const int iextraFlags = CHANGE_REFR_EXTRA_OWNERSHIP | CHANGE_REFR_EXTRA_LINK_REF | CHANGE_REFR_EXTRA_WORKSHOP | CHANGE_REFR_EXTRA_GAME_ONLY |
                            CHANGE_REFR_EXTRA_ENCOUNTER_ZONE | CHANGE_REFR_EXTRA_ACTIVATING_CHILDREN | CHANGE_REFR_PROMOTED;
    const int iactorExtraFlags = iextraFlags | CHANGE_ACTOR_EXTRA_PACKAGE_DATA | CHANGE_ACTOR_EXTRA_MERCHANT_CONTAINER |
                                 CHANGE_ACTOR_EXTRA_LEVELED_ACTOR | CHANGE_ACTOR_EXTRA_DISMEMBERED_LIMBS;
    const int iobjectExtraFlags = iextraFlags | CHANGE_OBJECT_EXTRA_ITEM_DATA | CHANGE_OBJECT_EXTRA_AMMO | CHANGE_OBJECT_EXTRA_LOCK |
                                  CHANGE_DOOR_EXTRA_TELEPORT;

    TESForm::SaveGame(apSaveGameBuffer);

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_REFR_BASEOBJECT))
        apSaveGameBuffer->SaveFormID(data.pObjectReference, 0);

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_REFR_SCALE)) {
        float fscale = ConvertScale(usRefScale);
        apSaveGameBuffer->SaveData(&fscale, sizeof(fscale), 0);
    }

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(IsActor() ? iactorExtraFlags : iobjectExtraFlags))
        QExtra().SaveGame(apSaveGameBuffer);

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_REFR_INVENTORY | CHANGE_REFR_LEVELED_INVENTORY)) {
        BSASSERT(2542, pInventoryList, "Should not be possible for inventory flags to be set but have no inventory");
        pInventoryList->SaveGame(apSaveGameBuffer);
    }

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_REFR_ANIMATION)) {
        BGSLoadGameSubBuffer *psavedAnimation = QExtra().GetSavedAnimation();
        if (!psavedAnimation) {
            BSASSERT(2551, Get3D(), "Should be impossible for CHANGE_REFR_ANIMATION to be set, but have no 3d and no saved animation.");
            unsigned char ucversion = apSaveGameBuffer->GetVersion();
            apSaveGameBuffer->SaveData(&ucversion, sizeof(ucversion), 0);
            unsigned int isizePosition = apSaveGameBuffer->StartVariableSizedValue();
            unsigned int iposition1 = apSaveGameBuffer->GetBufferPosition();
            SaveAnimation(apSaveGameBuffer);
            apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->GetBufferPosition() - iposition1, isizePosition);
        } else {
            psavedAnimation->SaveGame(apSaveGameBuffer);
        }
    }
}

void TESObjectREFR::UnregisterInventoryEventSink(BSTEventSink<BGSInventoryListEvent::Event> *apSink) {
    if (pInventoryList)
        pInventoryList->UnregisterSink(apSink);
}

namespace {

ColObjSaveLoad::ColObjSaveLoad(bhkNPCollisionObject &arColObj)
    : LinVel(NiPoint3::ZERO), AngVel(NiPoint3::ZERO), pColObj(&arColObj), ActiveBody(false), RestoreSetLocal(false), PrevSetLocal(false),
      ForceNoSync(false) {}

void GatherHavokSaveData(const TESObjectREFR &arRefr, BGSHavokSaveData &arHavokSaveData) {
    NiAVObject *pobj3D = arRefr.Get3D();
    if (pobj3D) {
        arHavokSaveData.pRef = &arRefr;
        arHavokSaveData.pObj3D = pobj3D;
        arHavokSaveData.pCollisionRoot = bhkNPCollisionObject::GetbhkNPCollisionObject(pobj3D);
        NiAVObject *pdismemberedLimbsRoot = nullptr;
        unsigned int numPhysicsBodiesBehaviorTargets = 0;

        auto gatherColObjSaveData = [&](bhkNPCollisionObject &arColObj) {
            if (arColObj.GetBodyId().isValid()) {
                arHavokSaveData.TraversedCollisionObjectsA.Add(&arColObj);
                const hknpBody *pbody = arColObj.GetBody();
                if (&arColObj == arHavokSaveData.pCollisionRoot)
                    arHavokSaveData.Flags |= HAVOK_DATA_SKIPPED_ROOT_POSITION;
                if (pbody->isActive())
                    ++arHavokSaveData.ActiveBodyCount;
                else
                    ++arHavokSaveData.InactiveBodyCount;
                if (pbody->isKeyframed())
                    ++arHavokSaveData.KeyframedBodyCount;
                if (arColObj.QAnimTargeted())
                    ++numPhysicsBodiesBehaviorTargets;
            }
        };

        BSVisit::TraverseScenegraphAVObjects(pobj3D, [&](NiAVObject *apObj) -> BSVisit::BSVisitControl {
            BSVisit::BSVisitControl econtrol = BSVisit::Continue;
            if (apObj->GetName() == FixedStrings::QSeveredLimbsNode()) {
                pdismemberedLimbsRoot = apObj;
                econtrol = BSVisit::SkipChildren;
            } else {
                bhkNPCollisionObject *pcolObj = bhkNPCollisionObject::GetbhkNPCollisionObject(apObj);
                if (pcolObj)
                    gatherColObjSaveData(*pcolObj);
            }
            return econtrol;
        });

        BSVisit::TraverseScenegraphNPCollision(pdismemberedLimbsRoot, [&](bhkNPCollisionObject *apColObj) -> BSVisit::BSVisitControl {
            if (apColObj) {
                gatherColObjSaveData(*apColObj);
                ++arHavokSaveData.DismemberedBodyCount;
            }
            return BSVisit::Continue;
        });

        if (arHavokSaveData.ActiveBodyCount && arHavokSaveData.InactiveBodyCount)
            arHavokSaveData.Flags |= HAVOK_DATA_SAVED_BONE_FLAGS;
        else if (arHavokSaveData.ActiveBodyCount)
            arHavokSaveData.Flags |= HAVOK_DATA_SAVED_VELOCITIES;

        if (arHavokSaveData.KeyframedBodyCount || numPhysicsBodiesBehaviorTargets)
            arHavokSaveData.Flags |= HAVOK_DATA_SAVED_BONE_FLAGS;

        if (arHavokSaveData.DismemberedBodyCount > 0)
            arHavokSaveData.Flags |= HAVOK_DATA_CONTAINS_DISMEMBERED_BODIES;

        const Actor *pact = static_cast<const Actor *>(arRefr.IsActor());
        if (pact && pact->GetCharController())
            arHavokSaveData.Flags |= HAVOK_DATA_PITCH_ROLL_SAVED;
    }
}

void SequenceLoadGame(NiControllerSequence &arSequence, BGSLoadGameBuffer *apLoadGameBuffer, float afTime) {
    float foffset = 0.0f;
    apLoadGameBuffer->LoadData(&foffset, 4);
    unsigned char cstate = 0;
    arSequence.SetOffset(foffset - afTime);
    apLoadGameBuffer->LoadData(&cstate, 1);
    float fweightedLastTime;
    apLoadGameBuffer->LoadData(&fweightedLastTime, 4);
    float flastTime;
    apLoadGameBuffer->LoadData(&flastTime, 4);
    float fdestFrame;
    apLoadGameBuffer->LoadData(&fdestFrame, 4);
    if (afTime > -FLT_MAX) {
        NiControllerSequence::AnimState state = static_cast<NiControllerSequence::AnimState>(cstate);
        arSequence.SetupSequenceFromLoadedData(afTime, fweightedLastTime, flastTime, fdestFrame, state);
    }
}

}  // namespace

ENUM_FORM_ID TESObjectREFR::GetSavedFormType() const {
    return GetRefSavedFormTypeForBaseObject(data.pObjectReference);
}

bool TESObjectREFR::IsReferenceFormType(ENUM_FORM_ID aeFormType) {
    switch (aeFormType) {
    case REFR_ID:
    case ACHR_ID:
    case PMIS_ID:
    case PARW_ID:
    case PGRE_ID:
    case PBEA_ID:
    case PFLA_ID:
    case PCON_ID:
    case PBAR_ID:
    case PHZD_ID:
        return true;
    default:
        return false;
    }
}

namespace {

ClearOriginalReferenceFunctor::ClearOriginalReferenceFunctor() {}

void ClearOriginalReferenceFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().SetOriginalReferenceHandle(BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle<>::hNull));
}

}  // namespace

void TESObjectREFR::SetDelete(bool abDeleted) {
    if (abDeleted && TESDataHandler::QInitialized() && !GetPersistentFlag() && !TESDataHandler::QInstance().GetClearingData() &&
        TESDataHandler::QInstance().IsFormIDCreated(GetFormID()) && !GetTemporary() && !pSaveLoadGame->GetSaveGameLoading()) {
        pSaveLoadGame->RemoveChanges(this);

        // The item that stands for this reference in a container forgets it.
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcontref(
            QExtra().GetContainerReferenceHandle());
        if (spcontref && spcontref->HasInventoryChanges()) {
            BSPointerHandle<TESObjectREFR> hthis = GetHandle();
            unsigned int foundstack = 0xFFFFFFFF;
            spcontref->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                if (arItem.QObject() == GetObjectReference()) {
                    unsigned int stackindex = 0;
                    arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                        if (arStack.QExtra().GetOriginalReferenceHandle() == hthis)
                            foundstack = stackindex;
                        else
                            ++stackindex;
                        return foundstack == 0xFFFFFFFF ? BSContainer::Continue : BSContainer::Stop;
                    });
                }
                return foundstack == 0xFFFFFFFF ? BSContainer::Continue : BSContainer::Stop;
            });

            if (foundstack != 0xFFFFFFFF) {
                BGSInventoryItem::CheckStackIDFunctor comparefunc(foundstack);
                ClearOriginalReferenceFunctor writefunc;
                spcontref->pInventoryList->FindAndWriteStackDataForItem(GetObjectReference(), comparefunc, writefunc,
                                                                          &BGSInventoryList::StandardObjectCompareCallbackFn, false);
            }
        }
    }
    TESForm::SetDelete(abDeleted);
}

bool TESObjectREFR::GetCastShadows() const {
    if (data.pObjectReference->GetFormTypeAsChar() != LIGH_ID)
        return false;
    return CheckFormFlags(0x200);
}

bool TESObjectREFR::GetNeverFades() const {
    bool bret = false;
    if (GetObjectReference()->GetFormType() == LIGH_ID)
        bret = CheckFormFlags(0x10000);
    return bret;
}

void TESObjectREFR::SetNeverFades(bool abVal) {
    if (GetObjectReference()->GetFormType() == LIGH_ID)
        SetFormFlags(0x10000, abVal);
}

bool TESObjectREFR::GetVolumetric() const {
    if (data.pObjectReference->GetFormTypeAsChar() == LIGH_ID)
        return CheckFormFlags(0x40000);
    return false;
}

bool TESObjectREFR::GetMotionBlur() const {
    if (data.pObjectReference->GetFormTypeAsChar() != MSTT_ID)
        return false;
    return CheckFormFlags(0x200);
}

void TESObjectREFR::SetMotionBlur(bool abVal) {
    if (GetObjectReference()->GetFormType() == MSTT_ID)
        SetFormFlags(0x200, abVal);
}

bool TESObjectREFR::GetEditorDead() const {
    bool hasFlag = false;
    const TESObjectREFR *typed = GetFormTypeAsChar() == ACHR_ID ? this : 0;
    if (typed)
        hasFlag = CheckFormFlags(0x200);
    return hasFlag;
}

void TESObjectREFR::SetEditorDead(bool abVal) {
    if (IsActor())
        SetFormFlags(0x200, abVal);
}

void TESObjectREFR::SetEditorUnconscious(bool abVal) {
    if (IsActor())
        SetFormFlags(0x2000, abVal);
}

bool TESObjectREFR::GetEditorUnconscious() const {
    bool bretval = false;
    if (IsActor())
        bretval = CheckFormFlags(0x2000);
    return bretval;
}

bool TESObjectREFR::GetDangerous() const {
    return data.pObjectReference->GetDangerous();
}

bool TESObjectREFR::GetObstacle() const {
    bool bObstacle = true;
    if (!GetNoAIAcquire()) {
        if (!data.pObjectReference || !data.pObjectReference->GetObstacle())
            bObstacle = false;
    }
    return bObstacle;
}

bool TESObjectREFR::GetTargeted() {
    return (GetFormFlags() & 0x40000) ? true : false;
}

void TESObjectREFR::SetTargeted(bool abVal) {
    unsigned int mask = 0x40000;
    SetFormFlags(mask, abVal);
}

bool TESObjectREFR::GetBypassHavokSettleOnLoad() const {
    int iflags = GetFormFlags();
    return (iflags & 0x20000000) != 0;
}

void TESObjectREFR::SetBypassHavokSettleOnLoad(bool abVal) {
    SetFormFlags(0x20000000, abVal);
}

bool TESObjectREFR::HasTemp3D() {
    return (GetFormFlags() & 0x80000) ? true : false;
}

bool TESObjectREFR::IsPromoted() const {
    ExtraPromotedRef *pExtraData = static_cast<ExtraPromotedRef *>(QExtra().GetExtraData(EXTRA_PROMOTED_REF));
    return pExtraData && pExtraData->QOwnerCount() != 0;
}

bool TESObjectREFR::GetAllowPromoteToPersistent() const {
    return true;
}

bool TESObjectREFR::IsSelectableJailRef(TESObjectREFR *apRef, __int64) {
    bool aflag = false;
    if (apRef) {
        unsigned int f = apRef->GetFormFlags();
        if (!apRef->CheckFormFlags(0x20) && !apRef->GetTemporary()) {
            if (apRef->data.pObjectReference == pJailMarker)
                aflag = true;
        }
    }
    return aflag;
}

bool TESObjectREFR::IsContainerRef(TESObjectREFR *apRef, __int64) {
    bool bresult = false;
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        if (apRef->GetObjectReference()->GetFormType() == CONT_ID)
            bresult = true;
    }
    return bresult;
}

bool TESObjectREFR::IsActorRef(TESObjectREFR *apRef, __int64) {
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        TESBoundObject *pobject = apRef->GetObjectReference();
        if (pobject) {
            switch (pobject->GetFormType()) {
            case TACT_ID:
            case NPC__ID:
                return true;
            }
        }
    }
    return false;
}

bool TESObjectREFR::IsRefType(TESObjectREFR *apRef, __int64 aiFilterData) {
    bool bresult = false;
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        if (apRef->GetObjectReference() && apRef->GetObjectReference()->GetFormType() == static_cast<ENUM_FORM_ID>(aiFilterData)) {
            switch (apRef->GetObjectReference()->GetFormType()) {
            case TREE_ID:
            case FLOR_ID:
                break;
            default:
                bresult = true;
                break;
            }
        }
    }
    return bresult;
}

bool TESObjectREFR::IsNonContainerRef(TESObjectREFR *apRef, __int64) {
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        TESBoundObject *pobject = apRef->GetObjectReference();
        if (!pobject || pobject->GetFormType() != CONT_ID) {
            switch (pobject->GetFormType()) {
            case TREE_ID:
            case FLOR_ID:
                return false;
            default:
                return true;
            }
        }
    }
    return false;
}

bool TESObjectREFR::IsNotMultiBoundRef(TESObjectREFR *apRef, __int64) {
    if (!apRef || apRef->GetDelete() || apRef->GetTemporary())
        return false;
    switch (apRef->GetObjectReference()->GetFormType()) {
    case TREE_ID:
    case FLOR_ID:
        return false;
    }
    return !apRef->IsMultiBoundRef();
}

bool TESObjectREFR::IsWater() const {
    if (data.pObjectReference)
        return data.pObjectReference->IsWater();
    return false;
}

bool TESObjectREFR::IsSpline() const {
    return data.pObjectReference && data.pObjectReference->GetFormTypeAsChar() == 53;
}

bool TESObjectREFR::IsNotWaterRef(TESObjectREFR *apRef, __int64 aiFilterData) {
    if (!apRef || apRef->GetDelete())
        return false;
    if (apRef->GetParentCell() != reinterpret_cast<TESObjectCELL *>(aiFilterData))
        return false;
    TESBoundObject *pobject = apRef->GetObjectReference();
    if (pobject && pobject->GetFormType() == ACTI_ID && static_cast<TESObjectACTI *>(pobject)->GetWaterType())
        return false;
    return true;
}

bool TESObjectREFR::GetRefPersists() const {
    return (GetFormFlags() & 0x400) ? true : false;
}

bool TESObjectREFR::GetPersistFlagValue() const {
    return (GetFormFlags() & 0x400) ? true : false;
}

bool TESObjectREFR::GetPermanentlyPersistent() const {
    return GetRefOriginalPersistent();
}

void TESObjectREFR::SetRefPersists(bool abVal) {
    TESObjectCELL *pcell = GetSaveParentCell();
    SetPersistentFlag(abVal);
    if (abVal) {
        if (pcell && !pcell->GetInterior() && !pcell->GetPersistentCell())
            pcell->GetWorldSpace()->AddPersistentRef(this);
    } else if (pcell && pcell->GetPersistentCell()) {
        pcell->GetWorldSpace()->RemovePersistentRef(this);
        SetAltered(true);
    }
}

bool TESObjectREFR::IsMultiBoundRef(TESObjectREFR *apRef, __int64 aiFilterData) {
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        if (apRef->IsMultiBoundRef()) {
            if (apRef != reinterpret_cast<TESObjectREFR *>(aiFilterData))
                return true;
        }
    }
    return false;
}

namespace {

bool CheckTimeControllers(NiTimeController *apCont, bool abExcludeManagerControlled) {
    bool bvalid = false;
    if (apCont) {
        if (abExcludeManagerControlled && (apCont->GetManagerControlledBit() || apCont->IsNiControllerManager()))
            bvalid = CheckTimeControllers(apCont->GetNext(), abExcludeManagerControlled);
        else
            bvalid = true;
    }
    return bvalid;
}

}  // namespace

bool TESObjectREFR::HasTimeControllers(NiAVObject *ap3D, bool abExcludeManagerControlled) {
    bool bretval = false;
    if (ap3D) {
        if (CheckTimeControllers(ap3D->GetControllers(), abExcludeManagerControlled))
            bretval = true;
        else if (NiIsExactKindOf(NiBillboardNode, ap3D))
            bretval = true;

        BSGeometry *pgeom = ap3D->IsGeometry();
        if (!bretval && pgeom) {
            if (pgeom->QShaderProperty())
                bretval = CheckTimeControllers(pgeom->QShaderProperty()->GetControllers(), abExcludeManagerControlled);
            if (!bretval && pgeom->QAlphaProperty())
                bretval = CheckTimeControllers(pgeom->QAlphaProperty()->GetControllers(), abExcludeManagerControlled);
        }

        if (!bretval) {
            NiNode *pnode = ap3D->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount; ++i) {
                    if (HasTimeControllers(pnode->GetAt(i), false)) {
                        bretval = true;
                        break;
                    }
                }
            }
        }
    }
    return bretval;
}

bool TESObjectREFR::IsHavokStillActive(NiAVObject *ap3D) {
    bool bActive = false;
    if (ap3D) {
        bhkNPCollisionObject *pcol = bhkNPCollisionObject::GetbhkNPCollisionObject(ap3D);
        if (pcol && pcol->IsActive()) {
            bActive = true;
        } else {
            NiNode *pnode = ap3D->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount; ++i) {
                    if (IsHavokStillActive(pnode->GetAt(i))) {
                        bActive = true;
                        break;
                    }
                }
            }
        }
    }
    return bActive;
}

bool TESObjectREFR::GetQuestObject() const {
    return QExtra().HasQuestObjectAlias();
}

bool TESObjectREFR::IsEditorMarker() const {
    return false;
}

float TESObjectREFR::GetScale() const {
    float fscale = usRefScale * 0.01f;
    TESBoundObject *pbobj = GetObjectReference();
    if (pbobj && pbobj->IsActorBase())
        fscale *= static_cast<TESNPC *>(pbobj)->GetHeight(*this, const_cast<TESObjectREFR *>(this)->GetVisualsRace());
    return fscale;
}

void TESObjectREFR::AdjustQueuePriority(IO_TASK_PRIORITY &aerPriority) {}

namespace {

BSTextureExtra::BSTextureExtra(NiTexture *apTexture) : spTexture(apTexture) {}

bool BSTextureExtra::IsStreamable() const {
    return false;
}

bool BSTextureExtra::IsCloneable() const {
    return false;
}

}  // namespace

void TESObjectREFR::AttachEmbeddedWeapons(NiAVObject *apRef3D) {
    if (IsActor() && apRef3D && MakeInventoryChanges()) {
        QInventoryList()->ForEach([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            if (arItem.QObject()->GetFormType() == WEAP_ID) {
                TESObjectWEAP *pweap = static_cast<TESObjectWEAP *>(arItem.QObject());
                if (pweap->IsEmbeddedWeapon() && pweap->QEmbeddedWeaponMod())
                    AttachEmbeddedWeapon(pweap, apRef3D);
            }
            return BSContainer::Continue;
        });
    }
}

static const char *GetNodeSuffix(const char *apNodeName) {
    const char *psuffix = strrchr(apNodeName, '|');
    if (psuffix) {
        ++psuffix;
        if (psuffix && psuffix[0] && !psuffix[1]) {
            char *pend = nullptr;
            _strtoui64(psuffix, &pend, 10);
            if (!pend || *pend)
                psuffix = nullptr;
        }
    }
    return psuffix;
}

void TESObjectREFR::AttachEmbeddedWeapon(TESObjectWEAP *apWeapon, NiAVObject *apRef3D) {
    if (IsActor()) {
        BGSBodyPartData *ppartdata = static_cast<TESNPC *>(GetObjectReference())->GetFormRace()->GetBodyPartData();
        if (ppartdata && apWeapon && apWeapon->QEmbeddedWeaponMod() && apRef3D) {
            BGSBodyPart *ppart = ppartdata->GetBodyPart(apWeapon->GetEquipSlot(nullptr));
            BSFadeNode *pfn = apRef3D->QTopFadeNode() ? apRef3D->IsFadeNode() : nullptr;
            if (pfn) {
                BGSMod::Attachment::Mod &rmod = *apWeapon->QEmbeddedWeaponMod();
                const char *psuffix = ppart ? GetNodeSuffix(ppart->GetNodeName()) : nullptr;
                if (!BGSObjectInstanceExtra::AlreadyAttached(*pfn, rmod, psuffix))
                    rmod.TryAttach3DRecurse(pfn, psuffix, nullptr);
            }
        }
    }
}

void TESObjectREFR::DetachEmbeddedWeapon(TESObjectWEAP *apWeapon, NiAVObject *apRef3D) {
    if (IsActor()) {
        BGSBodyPartData *ppartdata = static_cast<TESNPC *>(GetObjectReference())->GetRace()->GetBodyPartData();
        if (ppartdata && apWeapon && apWeapon->QEmbeddedWeaponMod() && apRef3D) {
            BGSBodyPart *ppart = ppartdata->GetBodyPart(apWeapon->GetEquipSlot(nullptr));
            const char *psuffix = ppart ? GetNodeSuffix(ppart->GetNodeName()) : nullptr;
            unsigned char ucattachmentIndex = psuffix ? static_cast<unsigned char>(atoi(psuffix)) : 0xFF;

            apRef3D->IsNode()->ForEachChild([&](NiAVObject *apObject) -> BSContainer::ForEachResult {
                BSContainer::ForEachResult eresult = BSContainer::Continue;
                if (apObject && apObject->IsGeometry()) {
                    const BSConnectPoint::ChildOrigin *porigin = BSConnectPoint::ChildOrigin::Find(apObject);
                    if (porigin && porigin->QID() && (ucattachmentIndex == 0xFF || porigin->QIndex() == ucattachmentIndex)) {
                        BGSMod::Attachment::Mod *pmod = BGSObjectInstanceExtra::GetModFromID(porigin->QID());
                        if (pmod == apWeapon->QEmbeddedWeaponMod()) {
                            TaskQueueInterface::GetInstance()->QueueBiped3DDetach(GetHandle(), apObject, true);
                            apRef3D->SetWorldBoundChange(false);
                            eresult = BSContainer::Stop;
                        }
                    }
                }
                return eresult;
            });
        }
    }
}

namespace {

CurrentPlaneCollector::CurrentPlaneCollector(NiAVObject *apObject) : spRoot(apObject) {}

BSVisit::BSVisitControl CurrentPlaneCollector::operator()(NiAVObject *apObject) {
    if (apObject->GetName() == cCurrentPlaneID) {
        PlanesA.Add(apObject);
        return BSVisit::SkipChildren;
    }
    return BSVisit::Continue;
}

BSFixedString CurrentPlaneCollector::cCurrentPlaneID("CurrentPlane");

}  // namespace

NiAVObject *TESObjectREFR::Get3D() const {
    if (this == pBackgroundLoadingRef)
        return pBackgroundLoading3D;
    if (pLoadedData)
        return pLoadedData->m_spData3D;
    return 0;
}

bool TESObjectREFR::Get3D(BSScrapArray<NiAVObject *> &ar3DA) const {
    return PopulateGraphNodesToTarget(ar3DA);
}

bool TESObjectREFR::GetRandomAnim() const {
    return data.pObjectReference->GetRandomAnim();
}

void TESObjectREFR::InitCollisionObject(NiNode *apNode, bool abValue, NiCollisionGroup *apCollisionGroup) {
    if (data.pObjectReference->GetFormTypeAsChar() == 34) {
        TESModel *pTESModel = GetTESModel();
        if (pTESModel)
            pTESModel->QModelAsFixedString().QLength();
    }
}

TESObjectREFR *TESObjectREFR::FindReferenceFor3D(NiAVObject *apAVObjectIn) {
    TESObjectREFR *pretref = 0;
    NiAVObject *p1stPerson = 0;
    if (pPlayer)
        p1stPerson = pPlayer->Get3D(true);
    for (; apAVObjectIn && !pretref; apAVObjectIn = apAVObjectIn->GetParent()) {
        if (apAVObjectIn == p1stPerson)
            return pPlayer;
        if (apAVObjectIn->QTopFadeNode()) {
            BSFadeNode *pfadenode = apAVObjectIn->IsFadeNode();
            if (pfadenode) {
                pretref = reinterpret_cast<TESObjectREFR *>(pfadenode->QUserData());
                if (pretref) {
                    if (pretref->GetObjectReference() && pretref->GetObjectReference()->GetFormTypeAsChar() == AMMO_ID) {
                        TESObjectREFR *pparentref = FindReferenceFor3D(apAVObjectIn->GetParent());
                        if (pparentref)
                            pretref = pparentref;
                    }
                    return pretref;
                }
            }
        }
    }
    return pretref;
}

NiMatrix3 &TESObjectREFR::GetOrientation(NiMatrix3 &arRot) const {
    if (GetFormTypeAsChar() == ACHR_ID ? this : 0) {
        bool bUseFull = ActorUtils::IsImmobile(*this);
        if (!bUseFull) {
            const TESObjectREFR *pActor = GetFormTypeAsChar() == ACHR_ID ? this : 0;
            if (pActor)
                bUseFull = CheckFormFlags(0x200);
        }
        if (bUseFull)
            arRot.FromEulerAnglesZXY(data.Angle.z, data.Angle.x, data.Angle.y);
        else
            arRot.FromEulerAnglesZXY(data.Angle.z, 0.0f, 0.0f);
    } else {
        arRot.FromEulerAnglesXYZ(data.Angle.x, data.Angle.y, data.Angle.z);
    }
    return arRot;
}

void TESObjectREFR::SetOrientation(const NiMatrix3 &arRot) {
    if (GetFormTypeAsChar() == 65 ? this : 0)
        arRot.ToEulerAnglesZXY(data.Angle.z, data.Angle.x, data.Angle.y);
    else
        arRot.ToEulerAnglesXYZ(data.Angle.x, data.Angle.y, data.Angle.z);
}

void TESObjectREFR::SetOrientationSlow(const NiMatrix3 &arRot) {
    if (GetFormTypeAsChar() == 65 ? this : 0)
        arRot.SlowToEulerAngleZXY(data.Angle);
    else
        arRot.SlowToEulerAngleXYZ(data.Angle);
}

void TESObjectREFR::GetTransform(NiTransform &arOutTransform) const {
    GetOrientation(arOutTransform.m_Rotate);
    arOutTransform.m_Translate.x = data.Location.x;
    arOutTransform.m_Translate.y = data.Location.y;
    arOutTransform.m_Translate.z = data.Location.z;
    arOutTransform.m_fScale = GetScale();
}

void TESObjectREFR::SetWantsDelete(bool abVal) {
    SetInGameFormFlags(1, abVal);
    if (abVal && IsCreated())
        BGSLocation::ClearCreatedRef(*this);
}

bool TESObjectREFR::ShouldBackgroundClone() const {
    return tes->IsCellLoaded(pParentCell, false);
}

bool TESObjectREFR::IsReadyForAttach(const IO_TASK_PRIORITY &arIO_TASK_PRIORITY) const {
    return true;
}

unsigned int TESObjectREFR::GetModelLength() const {
    TESModel *pTESModel = GetTESModel();
    if (pTESModel)
        return pTESModel->QModelAsFixedString().QLength();
    return 0;
}

float TESObjectREFR::GetModelBoundSize() const {
    if (data.pObjectReference)
        return data.pObjectReference->GetBoundSize();
    return 1.0f;
}

float TESObjectREFR::GetModelBoundXYSize() const {
    if (data.pObjectReference)
        return data.pObjectReference->GetBoundXYSize();
    return 1.0f;
}

TESRace *TESObjectREFR::GetVisualsRace() const {
    TESBoundObject *pBoundObject = data.pObjectReference;
    if (pBoundObject) {
        if (pBoundObject->GetFormTypeAsChar() == 45)
            return reinterpret_cast<TESRace *>(static_cast<TESObjectLIGH *>(pBoundObject)->QGodRays());
        return 0;
    }
    return 0;
}

void TESObjectREFR::RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP> &arObjectInstanceT, BGSEquipIndex aEquipIndex, bool abValue) {}

void TESObjectREFR::MarkAsDeleted() {
    SetDelete(true);
    SetAltered(true);
    Set3D(0, true);
}

bool TESObjectREFR::Is3DCritical() const {
    return (!(GetFormTypeAsChar() == 65 ? this : 0)) ? true : false;
}

bool TESObjectREFR::IsWorkshopNPC() const {
    return HasKeyword(static_cast<const BGSKeyword *>(WNPC_Command_KW.QForm()), 0) ||
        HasKeyword(static_cast<const BGSKeyword *>(WNPC_Caravan_KW.QForm()), 0) ||
        HasKeyword(static_cast<const BGSKeyword *>(WNPC_Move_KW.QForm()), 0);
}

bool TESObjectREFR::HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const {
    bool bHasKeywordHelper = HasKeywordHelper(apKeyword, apData);
    if (apKeyword)
        return QExtra().ApplyKeywordOverrides(*apKeyword, bHasKeywordHelper);
    return bHasKeywordHelper;
}

void TESObjectREFR::CollectAllKeywords(BSScrapArray<const BGSKeyword *> &arOutKeywordA, const TBO_InstanceData *apData) const {
    auto collectorfunc = [&arOutKeywordA](const BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
        if (apKeyword)
            AddUnique(arOutKeywordA, apKeyword);
        return BSContainer::Continue;
    };

    const TBO_InstanceData *pdata = apData ? apData : GetInstanceData();
    BGSKeywordForm *pbasekeywords = pdata ? pdata->GetKeywordData() : nullptr;
    if (!pbasekeywords)
        pbasekeywords = BGSKeywordForm::GetFormAsKeywordForm(GetObjectReference());
    if (pbasekeywords)
        pbasekeywords->ForEachKeyword(collectorfunc);

    ExtraAliasInstanceArray *pextra = static_cast<ExtraAliasInstanceArray *>(QExtra().GetExtraData(EXTRA_ALIAS_INSTANCE_ARRAY));
    if (pextra) {
        unsigned int uicount = pextra->QAliasArray().QSize();
        for (unsigned int i = 0; i < uicount; ++i) {
            const BGSRefAlias *palias = pextra->QAliasArray().GetAt(i).pAlias;
            if (palias)
                palias->ForEachKeyword(collectorfunc);
        }
    }

    QExtra().ApplyKeywordOverrides(arOutKeywordA);
}

void TESObjectREFR::ModifyKeyword(const BGSKeyword *apKeyword, bool aAddKeyword) {
    if (aAddKeyword)
        AddKeyword(apKeyword);
    else
        RemoveKeyword(apKeyword);
}

const BGSKeyword *TESObjectREFR::CheckKeywordAttraction(const TESObjectREFR &arCheckRef) const {
    const BGSKeyword *pattractKeyword = nullptr;
    if (CheckInGameFormFlags(32) && arCheckRef.CheckInGameFormFlags(32)) {
        BSScrapArray<const BGSKeyword *> keywordA;
        CollectAllKeywords(keywordA, nullptr);
        keywordA.ForEach([&](const BGSKeyword *apKey) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            if (apKey && apKey->CheckInGameFormFlags(32) && !QExtra().QAttractionKeywordIgnored(apKey) && arCheckRef.HasKeyword(apKey, nullptr)) {
                eresult = BSContainer::Stop;
                pattractKeyword = apKey;
            }
            return eresult;
        });
    }
    return pattractKeyword;
}

bool TESObjectREFR::HasEffectKeyword(BGSKeyword *apKeyword) {
    MagicTarget *pMagicTarget = GetMagicTarget();
    if (pMagicTarget)
        return pMagicTarget->HasEffectWithKeyword(apKeyword, 0);
    return false;
}

bool TESObjectREFR::DoesFloat() const {
    return false;
}

bool TESObjectREFR::GetLight(REFR_LIGHT &arLightOut) const {
    return QExtra().GetLight(arLightOut);
}

bool TESObjectREFR::HasLight() const {
    return QExtra().HasExtra(41);
}

bool TESObjectREFR::GetSpellEffectLight(REFR_LIGHT &arLightData) const {
    return QExtra().GetSpellEffectLight(arLightData);
}

bool TESObjectREFR::HasSpellEffectLight() const {
    return QExtra().HasExtra(63);
}

NiPoint3 TESObjectREFR::GetStartingAngle() {
    return QExtra().GetStartingAngle(this);
}

NiPoint3 TESObjectREFR::GetStartingLocation() {
    return QExtra().GetStartingLocation(this);
}

unsigned int TESObjectREFR::GetActionFlag() {
    return QExtra().GetActionFlag();
}

bool TESObjectREFR::GetAction(OBJECT_ACTION type) const {
    return QExtra().GetAction(type);
}

void TESObjectREFR::SetActionFlag(OBJECT_ACTION type) {
    QExtra().SetActionFlag(type);
}

void TESObjectREFR::SetAction(OBJECT_ACTION type) {
    if (type == OBJECT_ACTION_OPEN) {
        if (GetOriginalOpenByDefaultState())
            RemoveChange(0x800000);
        else
            AddChange(0x800000);
    }
    QExtra().SetAction(type);
}

void TESObjectREFR::ClearAction(OBJECT_ACTION type) {
    if (type == OBJECT_ACTION_OPEN) {
        if (GetOriginalOpenByDefaultState())
            AddChange(0x800000);
        else
            RemoveChange(0x800000);
    }
    QExtra().ClearAction(type);
}

void TESObjectREFR::SetActionRef(TESObjectREFR *apRefIn) {
    QExtra().SetActionRef(apRefIn);
}

TESObjectREFR *TESObjectREFR::GetActionRef() {
    return QExtra().GetActionRef();
}

void TESObjectREFR::SetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb, const BGSObjectInstance &arDeathObject,
                                   BGSBodyPartDefs::CAUSE_OF_DEATH aeDeath, BGSBodyPartDefs::LIMB_ENUM aeLastHitLimb, bool abExplodedLimb,
                                   const BSFixedString &arSeverRoot, float afOffset) {
    ExtraDismemberedLimbs *pAddDismembermentExtra = QExtra().AddDismembermentExtra();
    if (aeLimb != BGSBodyPartDefs::LIMB_NONE)
        pAddDismembermentExtra->Dismember(this, aeLimb, abExplodedLimb, arSeverRoot, afOffset);
    pAddDismembermentExtra->eCauseofDeath = aeDeath;
    pAddDismembermentExtra->pDeathObject = arDeathObject.QObject();
    pAddDismembermentExtra->eLastHitLimb = aeLimb == BGSBodyPartDefs::LIMB_NONE ? aeLastHitLimb : aeLimb;
    AddChange(0x20000);
}

void TESObjectREFR::SetLimbRemoved(BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abRemoved) {
    ExtraDismemberedLimbs *pDismembermentExtra = QExtra().GetDismembermentExtra();
    if (pDismembermentExtra)
        pDismembermentExtra->RemoveLimb(aeLimb, abRemoved);
}

void TESObjectREFR::SetDismembermentAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM aeLimb) {
    ExtraDismemberedLimbs *pDismembermentExtra = QExtra().GetDismembermentExtra();
    if (pDismembermentExtra && aeLimb != BGSBodyPartDefs::LIMB_NONE)
        pDismembermentExtra->AppliedTo3D |= 1 << aeLimb;
}

BGSBodyPartDefs::CAUSE_OF_DEATH TESObjectREFR::GetCauseofDeath() {
    ExtraDismemberedLimbs *pDismembermentExtra = QExtra().GetDismembermentExtra();
    if (pDismembermentExtra)
        return pDismembermentExtra->eCauseofDeath;
    return BGSBodyPartDefs::CAUSE_OF_DEATH_NONE;
}

TESForm *TESObjectREFR::GetDeathObject() {
    ExtraDismemberedLimbs *pDismembermentExtra = QExtra().GetDismembermentExtra();
    if (pDismembermentExtra)
        return pDismembermentExtra->pDeathObject;
    return 0;
}

BGSBodyPartDefs::LIMB_ENUM TESObjectREFR::GetLastHitLimb() {
    ExtraDismemberedLimbs *pDismembermentExtra = QExtra().GetDismembermentExtra();
    if (pDismembermentExtra)
        return pDismembermentExtra->eLastHitLimb;
    return BGSBodyPartDefs::LIMB_NONE;
}

const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &TESObjectREFR::GetCurrentBiped() const {
    return GetBiped();
}

void TESObjectREFR::SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBiped) {}

namespace {

BSSpinLock RefActivateLock;

}  // namespace

void TESObjectREFR::AddWornOutfit(BGSOutfit *apOutfit, bool abQueueItem) {
    AddWornOutfitImpl(apOutfit, abQueueItem);
}

void TESObjectREFR::DoTrap(TrapEntry *apTrapEntry, TargetEntry *apTargetEntry) {}

void TESObjectREFR::DoTrap(TrapData &arTrapData) {}

TESBoundObject *TESObjectREFR::GetOriginalObjectReference() const {
    TESActorBase *pLevCreaOriginalBase = QExtra().GetLevCreaOriginalBase();
    if (!pLevCreaOriginalBase)
        return data.pObjectReference;
    return pLevCreaOriginalBase;
}

void TESObjectREFR::SetObjectReference(TESBoundObject *apObject) {
    data.pObjectReference = apObject;
    SetDestructible(BGSDestructibleObjectForm::IsDestructible(apObject));
}

void TESObjectREFR::SetAngleOnReference(const NiPoint3 &arPoint) {
    if (arPoint != data.Angle) {
        EnsureStartingPosition();
        data.Angle = arPoint;
        if (IsActor())
            data.Angle.z = BSNavmeshMath::ClampAngle(data.Angle.z);
        AddMoveChangeFlag();
    }
}

void TESObjectREFR::SetAngleOnReferenceX(float afx) {
    if (afx == data.Angle.x)
        return;
    EnsureStartingPosition();
    LOADED_REF_DATA *pLOADED_REF_DATA = pLoadedData;
    data.Angle.x = afx;
    if (!pLOADED_REF_DATA) {
        AddChange(2);
        return;
    }
    unsigned char flag = pLOADED_REF_DATA->iFlags >> 4;
    if (flag & 1)
        return;
    if (!AddChange(2))
        return;
    pLoadedData->iFlags |= 0x10;
}

void TESObjectREFR::SetLocationOnReference(const NiPoint3 &arPoint) {
    BSASSERT(11784, arPoint.x != FLT_MAX && arPoint.x != -FLT_MAX, "A Ref is being shot to FLT_MAX X");
    BSASSERT(11785, arPoint.y != FLT_MAX && arPoint.y != -FLT_MAX, "A Ref is being shot to FLT_MAX Y");
    BSASSERT(11786, arPoint.z != FLT_MAX && arPoint.z != -FLT_MAX, "A Ref is being shot to FLT_MAX Z");
#ifdef BETAVERSION
    if (arPoint.x >= CELL_WIDTH_FLOAT * 1000.0f || arPoint.x <= CELL_WIDTH_FLOAT * -1000.0f)
        BSWARNING(WARN_DEFAULT, "Ref %s (%08x) is being shot to BAD X %.3f", GetFormEditorID(), GetFormID(), arPoint.x);
    if (arPoint.y >= CELL_WIDTH_FLOAT * 1000.0f || arPoint.y <= CELL_WIDTH_FLOAT * -1000.0f)
        BSWARNING(WARN_DEFAULT, "Ref %s (%08x) is being shot to BAD Y %.3f", GetFormEditorID(), GetFormID(), arPoint.y);
#endif
    BSASSERT(11795, arPoint.x < CELL_WIDTH_FLOAT * 1000.0f && arPoint.x > CELL_WIDTH_FLOAT * -1000.0f, "A Ref is being shot to BAD X");
    BSASSERT(11796, arPoint.y < CELL_WIDTH_FLOAT * 1000.0f && arPoint.y > CELL_WIDTH_FLOAT * -1000.0f, "A Ref is being shot to BAD Y");

    TESWorldSpace *pworld = nullptr;
    if (GetPersistFlagValue() && TESWorldSpace::IsFixedRef(this)) {
        pworld = GetWorldSpace();
        if (pworld)
            pworld->RemoveFromPersistentRefData(this);
    }
    if (arPoint != data.Location) {
        EnsureStartingPosition();
        data.Location = arPoint;
        AddMoveChangeFlag();
    }
    if (pworld)
        pworld->AddToPersistentRefData(this);
}

void TESObjectREFR::SetLocationOnReferenceZ(float afZ) {
    NiPoint3 kPoint3(data.Location.x, data.Location.y, afZ);
    SetLocationOnReference(kPoint3);
}

void TESObjectREFR::MoveToStartingLocation() {
    ExtraStartingPosition *pExtraData = static_cast<ExtraStartingPosition *>(QExtra().GetExtraData(EXTRA_STARTINGPOSITION));
    if (pExtraData) {
        SetAngleOnReference(pExtraData->startPosition.rot);
        SetLocationOnReference(pExtraData->startPosition.pos);
    }
}

void TESObjectREFR::GetStartingPosition(NiPoint3 &arOutLoc) const {
    BSExtraData *pExtraData = QExtra().GetExtraData(14);
    if (pExtraData)
        arOutLoc = static_cast<ExtraStartingPosition *>(pExtraData)->startPosition.pos;
}

void TESObjectREFR::ForceEditorLocation(BGSLocation *apLocation) {
    QExtra().SetEditorLocation(apLocation);
}

void TESObjectREFR::QuickRelease(const MagicUtilities::QuickReleaseParameters &arParams) {
    TaskQueueInterface::GetInstance()->QueueQuickRelease(this, arParams);
}

bool TESObjectREFR::ClampToGround() {
    if (pParentCell) {
        NiPoint3 kPoint3(data.Location.x, data.Location.y, data.Location.z);
        float fValue;
        if (pParentCell->GetLandHeight(kPoint3, fValue)) {
            kPoint3.z = fValue;
            SetLocationOnReference(kPoint3);
            return true;
        }
        return false;
    }
    return false;
}

void TESObjectREFR::FilteredAddObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData) {
    if (!bPreventHavokAddAll.uValue.b) {
        bool badd = true;
        if (bPreventHavokAddClutter.uValue.b && apCollision) {
            NiAVObject *p3D = apCollision->GetSceneGraphObject();
            NiPointer<TESObjectREFR> spref(FindReferenceFor3D(p3D));
            if (spref && spref->GetObjectReference() && TESContainer::ContainerCanHoldType(spref->GetObjectReference()->GetFormType())) {
                badd = false;
                TESBoundObject *light = 0;
                if (spref->GetObjectReference()->GetFormType() == LIGH_ID)
                    light = spref->GetObjectReference();
                if (light && !static_cast<TESObjectLIGH *>(light)->GetCanCarry())
                    badd = true;
                if (!badd) {
                    p3D->SetFlags(p3D->QFlags() & ~0x6);
                    p3D->SetFlags(p3D->QFlags() | 0x10);
                    arData.bRecurse = false;
                }
            }
        }
        if (badd)
            bhkWorld::AddObject(apCollision, arData);
    } else {
        NiAVObject *sceneObject = apCollision->GetSceneGraphObject();
        sceneObject->SetFlags(sceneObject->QFlags() & ~0x6);
        sceneObject->SetFlags(sceneObject->QFlags() | 0x10);
        arData.bRecurse = false;
    }
}

namespace {

bool DoAttachedModsHavePhysicsRec(NiAVObject &arObj, const bool aUnderModChild) {
    const bool underModChildren = aUnderModChild || BSConnectPoint::Children::Find(&arObj) != nullptr;
    bhkNPCollisionObject *pcolObj = bhkNPCollisionObject::GetbhkNPCollisionObject(&arObj);
    if (underModChildren && pcolObj && !pcolObj->IsCompoundBody())
        return true;

    bool bfoundPhysicsUnderChild = false;
    NiNode *pnode = arObj.IsNode();
    if (pnode) {
        pnode->ForEachChild([&](NiAVObject *apChild) -> BSContainer::ForEachResult {
            if (apChild)
                bfoundPhysicsUnderChild = DoAttachedModsHavePhysicsRec(*apChild, underModChildren);
            return bfoundPhysicsUnderChild ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return bfoundPhysicsUnderChild;
}

bool DoAttachedModsHavePhysics(NiAVObject &arRoot) {
    return DoAttachedModsHavePhysicsRec(arRoot, false);
}

}  // namespace

bool TESObjectREFR::CheckAndAddHavokChangeFlag(NiAVObject *) {
    return false;
}

void TESObjectREFR::SaveRagDollData() {
    if (Get3D())
        QExtra().SetRagDollData(this);
}

NiAVObject *TESObjectREFR::GetFullyLoaded3D() const {
    if (pLoadedData)
        return pLoadedData->m_spData3D;
    return 0;
}

void TESObjectREFR::BeginDeferredTransChangeCallback(BSScrapArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,
                                                     unsigned int> > &arDeferredCallbacksA) {
    BSASSERT(0x331B, !DeferTransChange::pCallbackCmdA,
        "Command array already set.  FinishDeferredTransChangeCallback needs to matched with every call to Begin.");
    DeferTransChange::pCallbackCmdA = &arDeferredCallbacksA;
}

bool TESObjectREFR::HasNonStartsEnabledAlias() const {
    BSExtraData *pExtraData = QExtra().GetExtraData(136);
    return pExtraData && static_cast<ExtraAliasInstanceArray *>(pExtraData)->HasNonStartsEnabledAlias();
}

bool TESObjectREFR::RemoveSounds(NiNode *apNode) {
    bool breturnVal = false;
    if (!apNode)
        return false;
    if (apNode->QHasMovingSound()) {
        BSAudioManager::QInstance().StopMovingSounds(apNode, 0.0f, 0);
        breturnVal = true;
    }
    for (unsigned int n = 0; n < apNode->GetArrayCount(); ++n) {
        NiAVObject *pobj = apNode->GetAt(n);
        if (pobj) {
            NiNode *pnode = pobj->IsNode();
            if (pnode)
                RemoveSounds(pnode);
        }
    }
    return breturnVal;
}

bool TESObjectREFR::RemoveAddonNodes(NiNode *apNode) {
    if (!apNode)
        return false;

    bool baddonRemoved = false;
    if (NiIsKindOf(BSValueNode, apNode)) {
        bhkWorld::RemoveObjects(apNode, true, true);

        BGSAddonNode *paddonNode = TESDataHandler::QInstance().GetAddonNode(static_cast<BSValueNode *>(apNode)->QValue());
        if (paddonNode) {
            if (paddonNode->GetLight()) {
                BSVisit::TraverseScenegraphAVObjects(apNode, [](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                    if (apObj) {
                        NiLight *ptestLight = apObj->IsLight();
                        if (ptestLight)
                            BSShaderManager::GetShadowSceneNode(0)->RemoveLight(ptestLight);
                    }
                    return BSVisit::Continue;
                });
            }
            if (paddonNode->GetModelLength() && apNode->GetChildCount()) {
                TaskQueueInterface::GetInstance()->QueueNodeRemoveAllChildren(apNode);
                baddonRemoved = true;
            }
        }
    }

    for (unsigned int n = 0; n < apNode->GetArrayCount(); ++n) {
        NiAVObject *pobj = apNode->GetAt(n);
        if (pobj) {
            NiNode *pnode = pobj->IsNode();
            if (pnode)
                RemoveAddonNodes(pnode);
        }
    }
    return baddonRemoved;
}

bool TESObjectREFR::HasAddonNodes(NiNode *apNode) {
    if (!apNode)
        return false;
    for (const NiRTTI *pkTmp = apNode->GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
        if (pkTmp == &BSValueNode::ms_RTTI) {
            if (apNode->GetChildCount())
                return true;
            break;
        }
    }
    for (unsigned int n = 0; n < apNode->GetArrayCount(); ++n) {
        NiAVObject *pobj = apNode->GetAt(n);
        if (!pobj)
            continue;
        NiNode *pnode = pobj->IsNode();
        if (!pnode)
            continue;
        if (HasAddonNodes(pnode))
            return true;
    }
    return false;
}

CullAddonsFunctor::CullAddonsFunctor(bool abCull) : bCull(abCull) {}

BSVisit::BSVisitControl CullAddonsFunctor::operator()(NiNode *apNode) {
    if (apNode && NiIsKindOf(BSValueNode, apNode)) {
        apNode->SetAppCulled(bCull);
        return BSVisit::SkipChildren;
    }
    return BSVisit::Continue;
}

void TESObjectREFR::CullAddonNodes(NiNode *apNode, bool abCull) {
    CullAddonsFunctor cullAddons(abCull);
    BSVisit::TraverseScenegraphNodes(apNode, cullAddons);
}

// The lights of addons that are off until something switches them on, such as an effect.
void TESObjectREFR::ShowDefaultOffAddonLights(NiNode *apNode, bool abShow, bool abForceShadowsOff) {
    if (apNode) {
        if (NiIsKindOf(BSValueNode, apNode)) {
            BGSAddonNode *paddonNode = TESDataHandler::QInstance().GetAddonNode(static_cast<BSValueNode *>(apNode)->QValue());
            if (paddonNode) {
                TESObjectLIGH *plightForm = paddonNode->GetLight();
                if (plightForm && plightForm->GetOffByDefault() && !plightForm->GetModelLength()) {
                    NiLight *ptestLight = nullptr;
                    if (abShow) {
                        BSVisit::TraverseScenegraphAVObjects(apNode, [&ptestLight](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                            ptestLight = apObj ? apObj->IsLight() : nullptr;
                            return ptestLight ? BSVisit::Stop : BSVisit::Continue;
                        });
                        if (!ptestLight) {
                            plightForm->GenDynamic(nullptr, apNode, true, true, false, nullptr, 0.0f, abForceShadowsOff);
                            BSVisit::TraverseScenegraphAVObjects(apNode, [](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                                apObj->SetAppCulled(false);
                                return BSVisit::Continue;
                            });
                        }
                    } else {
                        BSVisit::TraverseScenegraphAVObjects(apNode, [&ptestLight](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                            ptestLight = apObj ? apObj->IsLight() : nullptr;
                            return ptestLight ? BSVisit::Stop : BSVisit::Continue;
                        });
                        if (ptestLight) {
                            ShadowSceneNode *pnode = BSShaderManager::GetShadowSceneNode(0);
                            if (pnode)
                                pnode->RemoveLight(ptestLight);
                            TaskQueueInterface::GetInstance()->QueueNodeDetach(ptestLight);
                        }
                        BSVisit::TraverseScenegraphNodes(apNode, [](NiNode *apUnderNode) -> BSVisit::BSVisitControl {
                            apUnderNode->SetAppCulled(true);
                            return BSVisit::Continue;
                        });
                    }
                }
            }
        }

        for (unsigned int n = 0; n < apNode->GetArrayCount(); ++n) {
            NiAVObject *pobj = apNode->GetAt(n);
            if (pobj) {
                NiNode *pnode = pobj->IsNode();
                if (pnode)
                    ShowDefaultOffAddonLights(pnode, abShow, abForceShadowsOff);
            }
        }
    }
}

void TESObjectREFR::MoveHavok(bool abForceRec) {
    bhkNPCollisionObject::ResetSim(Get3D(), abForceRec);
}

void TESObjectREFR::SetLastFinishedSequence(const char *apSequenceName) {
    if (!pSaveLoadGame->GetSaveGameLoading() || !QExtra().GetLastFinishedSequence())
        QExtra().SetLastFinishedSequence(apSequenceName);
}

BGSVoiceType *TESObjectREFR::GetVoiceType() const {
    BGSVoiceType *pForcedVoiceType = QExtra().GetForcedVoiceType();
    if (!pForcedVoiceType) {
        BGSVoiceType *pOverrideVoiceType = QExtra().GetOverrideVoiceType();
        if (!pOverrideVoiceType)
            return data.pObjectReference->GetObjectVoiceType();
        return pOverrideVoiceType;
    }
    return pForcedVoiceType;
}

void TESObjectREFR::PauseCurrentDialogue() {
    ExtraSayToTopicInfo *psayextra = QExtra().GetSayToExtra();
    if (psayextra) {
        BSSoundHandle handle = psayextra->SoundHandle;
        if (handle.IsValid() || psayextra->fVoiceTimer > 0.0f)
            handle.Pause();
        psayextra->bVoicePaused = true;
    }
}

void TESObjectREFR::ResumeCurrentDialogue() {
    ExtraSayToTopicInfo *psayextra = QExtra().GetSayToExtra();
    if (psayextra) {
        BSSoundHandle handle = psayextra->SoundHandle;
        if (handle.IsValid() || psayextra->fVoiceTimer > 0.0f)
            handle.Play();
        psayextra->bVoicePaused = false;
    }
}

TESTopicInfo *TESObjectREFR::GetTopicInfoForPlayerGreeting() {
    TESTopicInfo *aptopicinfo = 0;
    BGSDialogueBranch *pbranch = GetExclusiveBranch();
    if (!pbranch) {
        TESTopicInfo *pplayergreetinfo = BGSStoryTeller::QInstance().GetRunningQuestTopicInfo(DT_MISCELLANEOUS, DST_MISC_GREETING, this,
            pPlayer, 0, 0, 0);
        TESTopicInfo *pgreetinfo = BGSStoryTeller::QInstance().GetRunningQuestTopicInfo(DT_MISCELLANEOUS, DST_MISC_GREETING, pPlayer,
            this, 0, 0, 0);
        if (pplayergreetinfo && (!pgreetinfo
            || pgreetinfo->pParentTopic->GetOwnerQuest()->GetPriority() <= pplayergreetinfo->pParentTopic->GetOwnerQuest()->GetPriority()))
            aptopicinfo = pplayergreetinfo;
        else
            aptopicinfo = BGSStoryTeller::QInstance().GetRunningQuestTopicInfo(DT_MISCELLANEOUS, DST_MISC_HELLO, this, pPlayer, 0, 0, 0);
    } else {
        TESTopic *ptopic = pbranch->QStartingTopic();
        bool bDispositionFailure = false;
        if (ptopic)
            aptopicinfo = ptopic->GetMatchingInfo(bDispositionFailure, this, pPlayer, false, 0, 0, 0);
    }
    return aptopicinfo;
}

void TESObjectREFR::SayToCallBack(void *apRef, bool abSucceeded) {
    TESForm *pform = GetFormByNumericID(reinterpret_cast<unsigned int>(apRef));
    if (!pform)
        return;
    TESObjectREFR *pref = static_cast<TESObjectREFR *>(pform->IsReference());
    if (!pref)
        return;
    void *c = pref->QExtra().GetSayToExtra();
    if (!c)
        return;
    ExtraSayToTopicInfo *psayextra = static_cast<ExtraSayToTopicInfo *>(c);
    if (abSucceeded)
        psayextra->bVoiceDone = true;
    else
        psayextra->fVoiceTimer = fSubtitleSpeechDelay.uValue.f;
}

void TESObjectREFR::DamageObject(const BGSDamageType &arDamageType, float afDamage, bool abSelfDamage) {
    DamageObject(arDamageType.QResistance(), afDamage, abSelfDamage);
}

namespace {

void StopLoopingSoundOnRefr(TESObjectREFR &arRef, unsigned short aFadeMS) {
    BSSoundHandle handle;
    if (arRef.QExtra().GetSound(handle)) {
        if (handle.IsValid()) {
            if (handle.IsEnvelopeLoop())
                handle.Release(false);
            else
                handle.FadeOutAndRelease(aFadeMS);
        }
        arRef.QExtra().RemoveExtra(EXTRA_SOUND);
    }
}

}  // namespace

namespace RefrAudioUtils {

void ControlParentedMarkers(TESObjectREFR &arRef, bool aActivate, bool aImmediate) {
    unsigned short uiValue;
    if (aImmediate)
        uiValue = 0;
    else
        uiValue = uiParentedMarkerSoundFadeTimeMS.uValue.i;
    if (aActivate) {
        StartLoopingSoundOnRefr(arRef, uiValue);
        TESAudio::RegisterRepeaterRef(arRef);
    } else {
        StopLoopingSoundOnRefr(arRef, uiValue);
        TESAudio::UnregisterRepeaterRef(arRef);
    }
}

RefrLoopingSoundEntry::RefrLoopingSoundEntry(const BGSSoundDescriptorForm *apSound, float aMaxDistSq, bool aActive) : pSound(apSound),
                                             MaxDistSq(aMaxDistSq), Active(aActive) {}

BSSpinLock RefrLoopLock;

}  // namespace RefrAudioUtils

void RefrAudioUtils::UpdateRefrLoopingSounds() {
    BSAutoLock<BSSpinLock> l(RefrLoopLock);
    RefrLoopingSoundMap.ConditionalRemove([](BSPointerHandle<TESObjectREFR> aRefHndl, const BSTSmartPointer<RefrLoopingSoundEntry> &arEntry, bool &arRemove) -> BSContainer::ForEachResult {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(aRefHndl);
        if (spref) {
            float fdistSq = BSAudioManager::QInstance().GetListenerDistanceSq(spref->GetLocationOnReference());
            if (arEntry->Active && fdistSq > arEntry->MaxDistSq) {
                StopLoopingSoundOnRefr(*spref, static_cast<unsigned short>(uiDefaultReferenceSoundFadeTimeMS.UInt()));
                arEntry->Active = false;
            } else if (!arEntry->Active && fdistSq <= arEntry->MaxDistSq) {
                StartLoopingSoundOnRefr(*spref, 0);
                arEntry->Active = true;
            }
        } else {
            arRemove = true;
        }
        return BSContainer::Continue;
    });
}

void RefrAudioUtils::RevertRefrLoopingSounds() {
    BSAutoLock<BSSpinLock> l(RefrLoopLock);
    RefrLoopingSoundMap.ClearEach([](BSPointerHandle<TESObjectREFR> aRefHndl, const BSTSmartPointer<RefrLoopingSoundEntry> &) -> BSContainer::ForEachResult {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(aRefHndl);
        if (spref)
            StopLoopingSoundOnRefr(*spref, 0);
        return BSContainer::Continue;
    }, true);
}

void TESObjectREFR::ReleasePhantom() {}

void TESObjectREFR::CullChildMarkers(bool abCull) {
    CullChildMarkersOn3D(Get3D(), abCull);
}

void TESObjectREFR::AddWaterRefToWaterSystem() {
    if (!IsWater() || !Get3D())
        return;
    bool bAdded = pLoadedData ? pLoadedData->iFlags & 8 ? true : false : false;
    if (bAdded)
        return;
    TESBoundObject *pBase = GetObjectReference();
    bool bFlag = IsWater() ? static_cast<TESObjectACTI *>(GetObjectReference())->QIsProceduralWater() : false;
    TESWaterSystem::QInstance().AddWaterRecurse(Get3D(), pBase->GetWaterType(), FLT_MAX, 0,
        static_cast<TESObjectACTI *>(pBase)->QNoDisplacement(), bFlag);
    if (pLoadedData)
        pLoadedData->iFlags |= 8;
    if (UsesStaticVisibility(0)) {
        unsigned int uiID = GetFormID();
        BSPreCulledObjects::UpdateIDto3DMap(uiID, Get3D());
    }
}

void TESObjectREFR::RemoveWaterRefFromWaterSystem() {
    if (IsWater() && (pLoadedData ? pLoadedData->iFlags & 8 ? true : false : false)) {
        TESWaterSystem::QInstance().RemoveWaterRecurse(Get3D());
        if (pLoadedData)
            pLoadedData->iFlags &= ~0x8;
        BSPreCulledObjects::UpdateIDto3DMap(GetFormID(), 0);
    }
}

void TESObjectREFR::SetUnderwater(bool abVal) {
    if (pLoadedData) {
        pLoadedData->iUnderwaterCount += abVal ? 1 : -1;
        if (pLoadedData->iUnderwaterCount < 0)
            pLoadedData->iUnderwaterCount = 0;
        if (!(GetFormTypeAsChar() == 65 ? this : 0) && data.pObjectReference->GetFormTypeAsChar() != 32 &&
            pLoadedData->iUnderwaterCount < 2)
            SetInPlaceableWater(pLoadedData->iUnderwaterCount != 0);
    }
}

bool TESObjectREFR::GetInaccessible() const {
    bool bResult = false;
    if (data.pObjectReference->GetFormTypeAsChar() == 32 && (GetFormFlags() & 0x100) != 0)
        bResult = true;
    return bResult;
}

void TESObjectREFR::SetInaccessible(bool abVal) {
    if (GetObjectReference()->GetFormType() == DOOR_ID)
        SetFormFlags(0x100, abVal);
}

bool TESObjectREFR::GetIsHiddenDoor() {
    bool bResult = false;
    if (data.pObjectReference->GetFormTypeAsChar() == 32 && (GetFormFlags() & 0x40) != 0)
        bResult = true;
    return bResult;
}

void TESObjectREFR::SetIsHiddenDoor(bool abVal) {
    if (GetObjectReference()->GetFormType() == DOOR_ID)
        SetFormFlags(0x40, abVal);
}

bool TESObjectREFR::GetIgnoredBySandbox() const {
    return data.pObjectReference->GetIgnoredBySandbox() || QExtra().GetIgnoredBySandbox();
}

void TESObjectREFR::SetIgnoredBySandbox(bool abVal) {
    QExtra().SetIgnoredBySandbox(abVal);
}

bool TESObjectREFR::IsChild() const {
    return false;
}

bool TESObjectREFR::IsCellLoaded() const {
    if (!pParentCell)
        return false;
    return tes->IsCellLoaded(pParentCell, false);
}

bool TESObjectREFR::IsCellAttached() const {
    if (!pParentCell)
        return false;
    return tes->IsCellLoaded(pParentCell, true);
}

bool TESObjectREFR::HasAlias() const {
    return QExtra().GetExtraAliasInstanceArray() != 0;
}

void TESObjectREFR::AddQuestAlias(TESQuest *apQuest, const BGSRefAlias *apAlias,
                                  const BSTArray<TESPackage *, BSTArrayHeapAllocator> *apPackArrayA) {
    AddChange(-2147483648);
    QExtra().AddAliasToExtraInstanceArray(apQuest, apAlias, apPackArrayA);
}

void TESObjectREFR::ForEachAlias(TESObjectREFRDef::IAliasFunctor &arkFunctor) const {
    QExtra().ForEachAliasInExtraInstanceArray(arkFunctor);
}

BGSAnimationSequencer *TESObjectREFR::GetSequencer() const {
    BSExtraData *pExtraData = QExtra().GetExtraData(141);
    if (pExtraData)
        return static_cast<ExtraAnimationSequencer *>(pExtraData)->QSequencer();
    return 0;
}

BSPointerHandle<TESObjectREFR> TESObjectREFR::GetHandle() {
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(this);
}

void TESObjectREFR::SaveGameTest() {
    if (GetLock())
        UnLock();
}

BGSDialogueBranch *TESObjectREFR::GetExclusiveBranch() const {
    ExtraSayToTopicInfo *pSayToExtra = QExtra().GetSayToExtra();
    if (pSayToExtra)
        return pSayToExtra->pExclusiveBranch;
    return 0;
}

void TESObjectREFR::SetExclusiveBranch(BGSDialogueBranch *apExclusiveBranch) {
    ExtraSayToTopicInfo *pSayToExtra = QExtra().GetSayToExtra();
    if (pSayToExtra)
        pSayToExtra->pExclusiveBranch = apExclusiveBranch;
}

void TESObjectREFR::Speak(TESTopic *apTopic, BGSSoundOutput *apOutputModel) {
    BSSoundHandle hSoundHandle;
    VoiceSoundFunction(hSoundHandle, apTopic, 0, apOutputModel, 0);
}

void TESObjectREFR::SetCurrentSceneActionComplete(SCENE_ACTION_TYPE aeType) {
    BGSScene *pCurrentScene = GetCurrentScene();
    if (pCurrentScene)
        pCurrentScene->SetCurrentActionComplete(this, aeType);
}

void TESObjectREFR::SetSceneDialogueActionsComplete() {
    BGSScene *pCurrentScene = GetCurrentScene();
    if (pCurrentScene)
        pCurrentScene->SetCurrentActionComplete(this, SAT_DIALOGUE);
    BGSScene *pCurrentScene2 = GetCurrentScene();
    if (pCurrentScene2)
        pCurrentScene2->SetCurrentActionComplete(this, SAT_NPC_RESPONSE_DIALOGUE);
    BGSScene *pCurrentScene3 = GetCurrentScene();
    if (pCurrentScene3)
        pCurrentScene3->SetCurrentActionComplete(this, SAT_RADIO);
    BGSScene *pCurrentScene4 = GetCurrentScene();
    if (pCurrentScene4)
        pCurrentScene4->SetCurrentActionComplete(this, SAT_PLAYER_DIALOGUE);
}

BGSScene *TESObjectREFR::GetCurrentScene() const {
    return QExtra().GetSceneExtra();
}

BIPED_OBJECT TESObjectREFR::GetBodyObject() {
    if (data.pObjectReference && data.pObjectReference->GetFormTypeAsChar() == 45) {
        TESRace *pVisualsRace = GetVisualsRace();
        if (pVisualsRace)
            return pVisualsRace->QBodyObject();
        return BO_NONE;
    }
    return BO_NONE;
}

void TESObjectREFR::AdvanceDialogueMenu() {}

void TESObjectREFR::UpdateDecal() {
    BGSDecalGroup *pDecalGroup = GetDecalGroup();
    if (pDecalGroup) {
        pDecalGroup->RemoveAllDecals();
        QExtra().SetDecalGroup(0);
    }
    ApplyDecal();
}

void TESObjectREFR::RemoveDecal() {
    BGSDecalGroup *pDecalGroup = GetDecalGroup();
    if (pDecalGroup) {
        pDecalGroup->RemoveAllDecals();
        QExtra().SetDecalGroup(0);
    }
}

BSContainer::ForEachResult TESObjectREFR::CullOrShowReferencesFunctor::operator()(TESObjectREFR *apRef) {
    if (apRef && apRef->Get3D())
        apRef->Get3D()->SetAppCulled(!bShow);
    return BSContainer::Continue;
}

BGSDecalGroup *TESObjectREFR::GetDecalGroup() const {
    return QExtra().GetDecalGroup();
}

ExtraInteraction *TESObjectREFR::GetInteractionExtra() const {
    return static_cast<ExtraInteraction *>(QExtra().GetExtraData(169));
}

bool TESObjectREFR::ApplyCurrent(float afValue, const hkVector4f &arVector4f, const hkVector4f &arVector4f2) {
    return false;
}

bool TESObjectREFR::OnAddCellPerformQueueReference(TESObjectCELL &arCELL) const {
    return true;
}

Hazard *TESObjectREFR::IsHazard() {
    if (data.pObjectReference)
        return static_cast<Hazard *>(data.pObjectReference->GetFormTypeAsChar() == 52 ? this : 0);
    return 0;
}

const Hazard *TESObjectREFR::IsHazard() const {
    if (data.pObjectReference)
        return static_cast<const Hazard *>(data.pObjectReference->GetFormTypeAsChar() == 52 ? this : 0);
    return 0;
}

bool TESObjectREFR::IsCurrentRecipient() const {
    bool bret = IsWater();
    if (!bret && GetObjectReference()) {
        switch (GetObjectReference()->GetFormType()) {
        case STAT_ID:
        case MSTT_ID:
            bret = GetObjectReference()->QHasCurrents();
            break;
        }
    }
    return bret;
}

NiAVObject *TESObjectREFR::GetActorBone(NiAVObject *apRoot, const char *apSearch) {
    return BSUtilities::GetObjectByName(apRoot, BSFixedString(apSearch), true, true);
}

NiAVObject *TESObjectREFR::GetActorBone(NiAVObject *apRoot, BSFixedString &apSearch) {
    return BSUtilities::GetObjectByName(apRoot, apSearch, true, true);
}

TESObjectREFR::TESAudioAcousticSpaceAutoLocker::TESAudioAcousticSpaceAutoLocker() {
    TESAudio::LockAcousticSpace(true);
}

TESObjectREFR::TESAudioAcousticSpaceAutoLocker::~TESAudioAcousticSpaceAutoLocker() {
    TESAudio::LockAcousticSpace(false);
}

void TESObjectREFR::HandleOutfitItemsFunctor::HandleCollectedItems() {
    OutfitObjectCollectionA.ForEach(*this);
}

RemoveOutfitItemsFunctor::RemoveOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR &arInventoryOwner) :
                                                   TESObjectREFR::HandleOutfitItemsFunctor(auiOutfitID, arInventoryOwner) {}

AddCalcedObjectToInventoryFunctor::AddCalcedObjectToInventoryFunctor(TESObjectREFR &arRef, bool abSilent, TESForm *apLevItemSource)
    : rRef(arRef), pLevItemSource(apLevItemSource), bSilent(abSilent) {}

FindOutfitFunctor::FindOutfitFunctor(const BGSOutfit &arOutfit, TESBoundObject *apTargetObj) : rOutfit(arOutfit), pTargetObj(apTargetObj),
                                     bFound(false) {}

bool FindOutfitFunctor::QFound() const {
    return bFound;
}

void TESObjectREFR::UnequipArmorFromSlot(BIPED_OBJECT aeBIPED_OBJECT, bool abValue) {}

BSContainer::ForEachResult TESObjectREFR::FindLeveledItemObjectFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if (arStack.QExtra().GetExtraLevelItemFormID() == iLevItemFormID) {
        const BGSInventoryItem *pInventoryItem = pCurrentItem;
        pFoundObj = pInventoryItem->QObject();
        uiCount = arStack.QCount();
        return BSContainer::Stop;
    }
    pFoundObj = 0;
    ++uiStackID;
    uiCount = 0;
    return BSContainer::Continue;
}

void TESObjectREFR::SetItemOwnership(TESBoundObject *apObject, unsigned int auiStackID, TESForm *apOwner) {
    if (pInventoryList)
        pInventoryList->SetItemOwnership(apObject, auiStackID, apOwner);
}

void TESObjectREFR::SetItemOriginalReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOriginalRef,
                                             bool abOverwrite, TESForm *apSpecificForm) {
    if (pInventoryList)
        pInventoryList->SetItemOriginalReference(ahOriginalRef, abOverwrite, apSpecificForm);
}

unsigned int TESObjectREFR::FindInventoryItemIndex(TESBoundObject *apObject) const {
    if (pInventoryList)
        return pInventoryList->FindItemIndex(apObject);
    return 0xFFFFFFFF;
}

int TESObjectREFR::GetInventoryValue() const {
    int ivalue = 0;
    ForEachInventoryItem([&ivalue](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        ivalue += arItem.GetInventoryValue(true);
        return BSContainer::Continue;
    });
    return ivalue;
}

void TESObjectREFR::NotifyInventoryItemAdded(TESBoundObject *apObject) {
    if (apObject->GetFormTypeAsChar() == WEAP_ID && static_cast<TESObjectWEAP *>(apObject)->QEmbeddedWeaponMod() && Has3D())
        AttachEmbeddedWeapon(static_cast<TESObjectWEAP *>(apObject), Get3D());
}

void TESObjectREFR::NotifyInventoryItemRemoved(TESBoundObject *apObject) {
    if (apObject->GetFormTypeAsChar() == WEAP_ID && static_cast<TESObjectWEAP *>(apObject)->QEmbeddedWeaponMod() && Has3D())
        DetachEmbeddedWeapon(static_cast<TESObjectWEAP *>(apObject), Get3D());
}

FindEquippedObjectFunctor::FindEquippedObjectFunctor(TESBoundObject *apObject, BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType)
    : pObject(apObject), eBodyPart(aeBodyPart), eFormType(aeFormType), Object(nullptr, nullptr) {}

BSContainer::ForEachResult FindEquippedObjectFunctor::operator()(const BGSInventoryItem &arItem) {
    if ((!pObject || arItem.QObject() == pObject) && arItem.IsEquipped(eBodyPart) &&
        (eFormType == NO_FORM || arItem.QObject()->GetFormType() == eFormType))
        Object = BGSObjectInstance(arItem.QObject(), arItem.GetInstanceData(0));
    return Object.QObject() ? BSContainer::Stop : BSContainer::Continue;
}

const BGSObjectInstance &FindEquippedObjectFunctor::QObject() const {
    return Object;
}

BGSObjectInstance TESObjectREFR::GetEquippedObject(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const {
    FindEquippedObjectFunctor findIt(nullptr, aeBodyPart, aeFormType);
    ForEachEquippedItem(findIt);
    return findIt.QObject();
}

BGSObjectInstance TESObjectREFR::GetEquippedObject(TESBoundObject *apObject) const {
    FindEquippedObjectFunctor findIt(apObject, static_cast<BIPED_OBJECT>(-1), NO_FORM);
    ForEachEquippedItem(findIt);
    return findIt.QObject();
}

BGSEquipIndex TESObjectREFR::GetEquipIndex(const BGSEquipSlot *apEquipSlot) const {
    BGSEquipIndex equipIndex = BGSEquipIndex::DEFAULT;
    if (apEquipSlot) {
        TESRace *prace = GetVisualsRace();
        equipIndex = prace ? prace->GetEquipIndex(apEquipSlot->GetBaseSlot(0)) : BGSEquipIndex::DEFAULT;
    }
    return equipIndex;
}

void TESObjectREFR::InitDefaultWorn(bool abWeapon, bool abAllowChanges) {
    InitDefaultWornImpl(abWeapon, abAllowChanges);
}

CompletelyRemoveWornFunctor::CompletelyRemoveWornFunctor(TESObjectREFR &arRef) : rRef(arRef) {}

void CompletelyRemoveWornFunctor::operator()(TESBoundObject *apPreviouslyWornObject, const BGSEquipSlot *apEquipSlot) {
    BGSObjectInstance object(apPreviouslyWornObject, nullptr);
    rRef.PostRemoveWornObject(object, apEquipSlot);
}

void TESObjectREFR::RemoveAllObjectsWorn() {
    if (HasInventoryChanges()) {
        CompletelyRemoveWornFunctor completelyRemoveWorn(*this);
        pInventoryList->UnequipAll(completelyRemoveWorn);
        pInventoryList->SetCachedWeightDirty();
    }
}

void TESObjectREFR::PostRemoveWornObject(const BGSObjectInstance &arObjectInstance, const BGSEquipSlot *apEquipSlot) {
    AddChange(32);
}

GetWornMaskVisitor::GetWornMaskVisitor() : uiMask(0) {}

unsigned int GetWornMaskVisitor::QMask() const {
    return uiMask;
}

BSContainer::ForEachResult GetWornMaskVisitor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject() && arItem.IsEquipped(0)) {
        switch (arItem.QObject()->GetFormType()) {
        case LIGH_ID:
        case WEAP_ID:
        case AMMO_ID:
            break;
        default:
            uiMask |= arItem.QObject()->GetFilledSlots();
            break;
        }
    }
    return BSContainer::Continue;
}

void TESObjectREFR::SetTorchTimer(float afTime) const {
    if (pInventoryList)
        pInventoryList->SetTorchTimer(afTime);
}

InitWornFunctor::InitWornFunctor(TESObjectREFR &arRef, const BSTSmartPointer<BipedAnim> &arspBipedAnim)
    : rRef(arRef), rspBipedAnim(arspBipedAnim), eTargetFormType(NO_FORM), eCurrentFormType(NO_FORM), pCurrentObj(nullptr), bFavorites(false),
      bOK(false) {}

InitWornFunctor::InitWornFunctor(TESObjectREFR &arRef, const BSTSmartPointer<BipedAnim> &arspBipedAnim, ENUM_FORM_ID aeFormType)
    : rRef(arRef), rspBipedAnim(arspBipedAnim), eTargetFormType(aeFormType), eCurrentFormType(NO_FORM), pCurrentObj(nullptr), bFavorites(true),
      bOK(false) {}

bool InitWornFunctor::ItemQualifies(const BGSInventoryItem &arItem) {
    bool bresult = false;
    if (bFavorites) {
        if ((eTargetFormType == NO_FORM || eTargetFormType == arItem.QObject()->GetFormType()) &&
            GetShouldAttemptVisitFavorite(arItem.QObject()) && arItem.HasExtra(EXTRA_FAVORITE))
            bresult = true;
    } else {
        if (arItem.IsEquipped(0) && (arItem.QObject()->GetFilledSlots() || arItem.QObject()->GetFormType() == LIGH_ID))
            bresult = true;
    }
    return bresult;
}

BSContainer::ForEachResult InitWornFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    BGSObjectInstance currentObject(pCurrentObj, arStack.QExtra().GetInstanceData());
    switch (eCurrentFormType) {
    case LIGH_ID:
        arStack.GetEquipSlots().ForEachEquipSlotIndex([&](BGSInventoryEquipSlotIndex aSlotIndex) -> BSContainer::ForEachResult {
            const BGSEquipSlot *pequipSlot = BGSEquipType::GetEquipSlot(currentObject, aSlotIndex.QIndex());
            BGSEquipIndex equipIndex = rRef.GetEquipIndex(pequipSlot);
            rspBipedAnim->SetBipedTorch(static_cast<TESObjectLIGH *>(currentObject.QObject()), equipIndex);
            bOK = true;

            Actor *pactor = rRef.IsActor();
            if (pactor && pactor->GetCurrentAIProcess() && pactor->GetCurrentAIProcess()->GetEquippedItem(pequipSlot) != currentObject)
                pactor->GetCurrentAIProcess()->SetEquippedItem(pactor, currentObject, pequipSlot);
            return BSContainer::Continue;
        });
        break;
    case WEAP_ID:
        arStack.GetEquipSlots().ForEachEquipSlotIndex([&](BGSInventoryEquipSlotIndex aSlotIndex) -> BSContainer::ForEachResult {
            const BGSEquipSlot *pequipSlot = BGSEquipType::GetEquipSlot(currentObject, aSlotIndex.QIndex());
            BGSEquipIndex equipIndex = rRef.GetEquipIndex(pequipSlot);
            rspBipedAnim->SetBipedWeapon(static_cast<const BGSObjectInstanceT<TESObjectWEAP> &>(currentObject), equipIndex);
            bOK = true;

            Actor *pactor = rRef.IsActor();
            if (pactor && pactor->GetCurrentAIProcess() && pactor->GetCurrentAIProcess()->GetEquippedItem(pequipSlot) != currentObject)
                pactor->GetCurrentAIProcess()->SetEquippedItem(pactor, currentObject, pequipSlot);
            return BSContainer::Continue;
        });
        break;
    case ARMO_ID:
        if (arStack.IsEquipped()) {
            TESNPC *pnpc = static_cast<TESNPC *>(rRef.GetObjectReference());
            BGSObjectInstanceT<TESObjectARMO> armor(static_cast<TESObjectARMO *>(pCurrentObj), arStack.QExtra().GetInstanceData());
            TESObjectARMO::AddToBiped(armor, pnpc->GetFormRace(), rspBipedAnim, static_cast<SEX>(*pnpc->GetFlags() & 1),
                                      armor->GetArmorAddonIndex(armor.QInstanceData()));
            bOK = true;
        }
        break;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult InitWornFunctor::operator()(const BGSInventoryItem &arItem) {
    if (ItemQualifies(arItem)) {
        bOK = false;
        pCurrentObj = arItem.QObject();
        if (pCurrentObj) {
            switch (pCurrentObj->GetFormType()) {
            case AMMO_ID:
                rspBipedAnim->SetBipedAmmo(static_cast<TESAmmo *>(pCurrentObj));
                bOK = true;
                break;
            case ARMO_ID:
            case LIGH_ID:
            case WEAP_ID:
                eCurrentFormType = pCurrentObj->GetFormType();
                arItem.ForEachStack(*this);
                break;
            }
        }
        if (!bOK)
            BSWARNING(WARN_MODELS, "Need to add support for BipedObject object name '%s' in TESNPC::InitWornObject.",
                      TESFullName::GetFullName(pCurrentObj));
    }
    return BSContainer::Continue;
}

// A weapon has to have a free place on the body.
bool InitWornFunctor::GetShouldAttemptVisitFavorite(TESBoundObject *apObj) const {
    bool bresult = true;
    if (apObj->GetFormType() == WEAP_ID) {
        if (rspBipedAnim) {
            TESObjectWEAP *pweap = static_cast<TESObjectWEAP *>(apObj);
            BIPOBJECT *pbipedObject = rspBipedAnim->GetBipObject(weaponToBipedObject[pweap->QWeaponType()]);
            if ((pbipedObject && pbipedObject->Parent.QObject()) || pweap->QWeaponType() == WEAPON_STAFF)
                bresult = false;
        }
    }
    return bresult;
}

CopyToListFunctor::CopyToListFunctor(BGSInventoryList &arTargetCopy) : bWornItems(true), rTargetCopy(arTargetCopy) {}

BSContainer::ForEachResult CopyToListFunctor::operator()(const BGSInventoryItem &arItem) {
    if (bWornItems || !arItem.IsEquipped(0))
        rTargetCopy.AddItem(arItem);
    return BSContainer::Continue;
}

void TESObjectREFR::Set3DUpdateFlag(RESET_3D_FLAGS aeRESET_3D_FLAGS) {}

void TESObjectREFR::ClearAll3DUpdateFlags() {}

void TESObjectREFR::FindAndWriteStackDataForInventoryItem(TESBoundObject *apObject,
                                                          BGSInventoryItem::StackDataCompareFunctor &arCompareFunc,
                                                          BGSInventoryItem::StackDataWriteFunctor &arWriteFunc,
                                                          bool (*apfObjCompFn)(TESBoundObject *, TESBoundObject *), bool abAlwaysContinue) {
    if (pInventoryList)
        pInventoryList->FindAndWriteStackDataForItem(apObject, arCompareFunc, arWriteFunc, apfObjCompFn, abAlwaysContinue);
}

void TESObjectREFR::FindAndWriteStackDataForInventoryItem(BGSInventoryItem::StackDataCompareFunctor &arCompareFunc,
                                                          BGSInventoryItem::StackDataWriteFunctor &arWriteFunc, bool abAlwaysContinue) {
    if (pInventoryList)
        pInventoryList->FindAndWriteStackDataForItem(arCompareFunc, arWriteFunc, abAlwaysContinue);
}

unsigned int TESObjectREFR::GetInventoryObjectCount(const TESBoundObject *apObject) const {
    unsigned int uicount = 0;
    if (apObject) {
        if (HasInventoryChanges()) {
            uicount = QInventoryList()->GetCount(apObject);
        } else {
            TESContainer *pcont = HasContainer();
            if (pcont)
                uicount = pcont->GetObjectCount(apObject);
        }
    }
    return uicount;
}

BSContainer::ForEachResult TESObjectREFR::IsObjectStackEquippedFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    BSContainer::ForEachResult eValue = BSContainer::Continue;
    bool banyStack = uiStackID == 0xFFFFFFFF;
    if (!banyStack && uiStackID) {
        --uiStackID;
    } else {
        bEquipped = arStack.IsEquipped();
        if (bEquipped || !banyStack)
            eValue = BSContainer::Stop;
    }
    return eValue;
}

void TESObjectREFR::SetEquipStateLocked(TESBoundObject *apObject, bool abLock) {
    if (pInventoryList)
        pInventoryList->SetEquipStateLocked(apObject, abLock);
}

void TESObjectREFR::SendContainerChangedEvent(const TESObjectREFR *apOldContainer, const TESObjectREFR *apNewContainer,
                                              const TESBoundObject *apBaseObject, int aiCount, unsigned int auiReferenceFormID,
                                              unsigned short ausUniqueID) const {
    TESObjectREFR_Events::SendContainerChanged(apOldContainer ? apOldContainer->GetFormID() : 0,
        apNewContainer ? apNewContainer->GetFormID() : 0, apBaseObject ? apBaseObject->GetFormID() : 0, aiCount, auiReferenceFormID,
        ausUniqueID);
}

void TESObjectREFR::RemoveTemporaryInventoryItems() {
    if (pInventoryList)
        pInventoryList->RemoveTemporaryItems();
}

void TESObjectREFR::RemoveAllOutfitItems() {
    BSScrapArray<TESBoundObject *> removeItemsA;
    ForEachInventoryItem([&](const BGSInventoryItem aeItem) -> BSContainer::ForEachResult {
        if (aeItem.HasExtra(EXTRA_OUTFIT_ITEM))
            removeItemsA.Add(aeItem.QObject());
        return BSContainer::Continue;
    }, true);

    removeItemsA.ForEach([this](TESBoundObject *apObject) -> BSContainer::ForEachResult {
        RemoveItemData data(apObject, 1, IRR_NONE, 0xFFFFFFFF, nullptr, nullptr, nullptr);
        RemoveItem(data);
        return BSContainer::Continue;
    });
}

void TESObjectREFR::AddWornOutfitImpl(BGSOutfit *apOutfit, bool abValue) {}

void TESObjectREFR::AddAliasInventory(TESContainer *apContainer, TESQuest *apQuest, unsigned int auiAliasID) {
    AddAliasContainerToInventory(apContainer, apQuest, auiAliasID);
    InitLeveledItems();
    InitFromContainerExtra();
    InitScripts();
}

FindEquippedObjFunctor::FindEquippedObjFunctor(TESBoundObject *apObj) : pObj(apObj), uiFoundStack(NoStack()), uiCurrentStack(0) {}

BSContainer::ForEachResult FindEquippedObjFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if (arStack.IsEquipped())
        uiFoundStack = uiCurrentStack;
    else
        ++uiCurrentStack;
    return QFound() ? BSContainer::Stop : BSContainer::Continue;
}

BSContainer::ForEachResult FindEquippedObjFunctor::operator()(const BGSInventoryItem &arItem) {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    if (arItem.QObject() == pObj) {
        arItem.ForEachStack(*this);
        eresult = BSContainer::Stop;
    }
    return eresult;
}

bool FindEquippedObjFunctor::QFound() const {
    return uiFoundStack != NoStack();
}

unsigned int FindEquippedObjFunctor::QFoundStack() const {
    return uiFoundStack;
}

unsigned int FindEquippedObjFunctor::NoStack() {
    return 0xFFFFFFFF;
}

void TESObjectREFR::UniqueIDUpdate(TESObjectREFR *apDroppedRef, int aiNumberDropped) const {
    if (!apDroppedRef)
        return;
    unsigned int uioldbaseID = apDroppedRef->data.pObjectReference->GetFormID();
    unsigned int uireferenceFormID = apDroppedRef->GetFormID();
    unsigned short uioldID = 0;
    unsigned int uibaseObjFormID = 0;
    apDroppedRef->QExtra().GetUniqueID(uioldID, uibaseObjFormID);
    if (uioldID) {
        apDroppedRef->QExtra().SetUniqueID(0, 0);
        apDroppedRef->SetFormRetainsID(true);
        TESObjectREFR_Events::SendUniqueIDChange(uioldID, uibaseObjFormID, 0, uireferenceFormID, uioldbaseID);
    }
    const_cast<TESObjectREFR *>(this)->SendContainerChangedEvent(this, 0, apDroppedRef->data.pObjectReference, aiNumberDropped,
        uireferenceFormID, 0);
}

FindFormIDFunctor::FindFormIDFunctor(unsigned int auiID, bool abSkipRefHandleCheck)
    : uiSearchForID(auiID), bSkipRefHandleCheck(abSkipRefHandleCheck), bFound(false) {}

BSContainer::ForEachResult FindFormIDFunctor::operator()(const ExtraDataList &arExtra) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(arExtra.GetOriginalReferenceHandle());
    if (spref && spref->GetFormID() == uiSearchForID)
        bFound = true;
    return bFound ? BSContainer::Stop : BSContainer::Continue;
}

BSContainer::ForEachResult FindFormIDFunctor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject()->GetFormID() == uiSearchForID)
        bFound = true;
    else if (!bSkipRefHandleCheck)
        arItem.ForEachExtraList(*this);
    return bFound ? BSContainer::Stop : BSContainer::Continue;
}

bool FindFormIDFunctor::QFound() const {
    return bFound;
}

bool TESObjectREFR::HasObjectId(unsigned int aId, bool abSkipRefHandleCheck) const {
    FindFormIDFunctor findFormID(aId, abSkipRefHandleCheck);
    ForEachInventoryItem(findFormID);
    return findFormID.QFound();
}

const char *TESObjectREFR::GetInventoryDisplayFullName(TESBoundObject *apObject, unsigned int auiStackID) const {
    return pInventoryList->GetDisplayFullName(apObject, auiStackID);
}

CountInventoryFunctor::CountInventoryFunctor(bool abOnlyCountPlayable, bool abOnlyCountEquipped)
    : pObject(nullptr), uiCount(0), bOnlyCountPlayable(abOnlyCountPlayable), bOnlyCountEquipped(abOnlyCountEquipped) {}

BSContainer::ForEachResult CountInventoryFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if ((!bOnlyCountPlayable || IsPlayable(pObject, arStack.QExtra().GetInstanceData())) && (!bOnlyCountEquipped || arStack.IsEquipped()))
        uiCount += BSMAX(1u, arStack.QCount());
    return BSContainer::Continue;
}

BSContainer::ForEachResult CountInventoryFunctor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject()->GetFormType() != LVLI_ID) {
        pObject = arItem.QObject();
        arItem.ForEachStack(*this);
        pObject = nullptr;
    }
    return BSContainer::Continue;
}

unsigned int CountInventoryFunctor::QCount() const {
    return uiCount;
}

int TESObjectREFR::GetInventoryCount(bool abPlayableCount, bool abEquippedCount) const {
    int icount = -1;
    if (HasContainer()) {
        CountInventoryFunctor countInventory(abPlayableCount, abEquippedCount);
        ForEachInventoryItem(countInventory);
        icount = countInventory.QCount();
    }
    return icount;
}

CalcContainerWeight::CalcContainerWeight(TESObjectREFR &arRef) : rRef(arRef), pCurrObj(nullptr) {}

float CalcContainerWeight::CalcItemWeight(const BGSInventoryItem &arItem) {
    pCurrObj = arItem.QObject();
    fItemWeight = 0.0f;
    arItem.ForEachStack(*this);
    return fItemWeight;
}

BSContainer::ForEachResult CalcContainerWeight::operator()(const BGSInventoryItem::Stack &arStack) {
    float fstackWeight = 0.0f;
    if (!arStack.QExtra().HasQuestObjectAlias()) {
        float fweight = BSMAX(0.0f, TESWeightForm::GetFormWeight(pCurrObj, arStack.QExtra().GetInstanceData()));
        unsigned int uinumAdjusted = 0;
        float fadjustedWeight = 0.0f;
        if (pCurrObj && arStack.QCount() > 0) {
            bool bmodifyWholeStack = false;
            fadjustedWeight = rRef.AdjustItemWeight(*pCurrObj, arStack, fweight, &bmodifyWholeStack);
            uinumAdjusted = bmodifyWholeStack ? arStack.QCount() : 1;
        }
        fstackWeight = (arStack.QCount() - uinumAdjusted) * fweight + uinumAdjusted * fadjustedWeight;
    }
    fItemWeight += fstackWeight;
    return BSContainer::Continue;
}

BSContainer::ForEachResult CalcContainerWeight::operator()(const BGSInventoryItem &arItem) {
    return InventoryWeightFunctor::operator()(arItem);
}

float TESObjectREFR::AdjustItemWeight(TESBoundObject &arBoundObject, const BGSInventoryItem::Stack &arStack, float afValue, bool *apValue) {
    return afValue;
}

HasQuestObjectFunctor::HasQuestObjectFunctor() : bFound(false) {}

BSContainer::ForEachResult HasQuestObjectFunctor::operator()(const ExtraDataList &arItem) {
    if (arItem.HasQuestObjectAlias()) {
        bFound = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

bool HasQuestObjectFunctor::QFound() const {
    return bFound;
}

HasAliasedObjectFunctor::HasAliasedObjectFunctor() : bFound(false) {}

BSContainer::ForEachResult HasAliasedObjectFunctor::operator()(const BGSInventoryItem &arItem) {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    if (arItem.HasExtra(EXTRA_ALIAS_INSTANCE_ARRAY)) {
        bFound = true;
        eresult = BSContainer::Stop;
    }
    return eresult;
}

bool HasAliasedObjectFunctor::QFound() const {
    return bFound;
}

bool TESObjectREFR::HasAliasedObject() const {
    HasAliasedObjectFunctor hasAliasedObject;
    ForEachInventoryItem(hasAliasedObject, true);
    return hasAliasedObject.QFound();
}

void TESObjectREFR::RemoveQuestAlias(const BGSRefAlias *apRefAlias) {
    if (apRefAlias) {
        QExtra().RemoveAliasFromExtraInstanceArray(apRefAlias);
        if (pInventoryList)
            pInventoryList->RemoveQuestAlias(QExtra().GetOriginalReferenceHandle(), *apRefAlias);
    }
}

AddAliasContainerListFunctor::AddAliasContainerListFunctor(TESObjectREFR &arRef, TESQuest *apQuest, unsigned int auiAliasID)
    : rRef(arRef), pQuest(apQuest), uiAliasID(auiAliasID) {}

BSContainer::ForEachResult AddAliasContainerListFunctor::operator()(ContainerObject *apContainerObj) {
    AddAliasContainerObject(apContainerObj->pObj, apContainerObj->i_count, apContainerObj->pItemExtra, pQuest, uiAliasID, 0);
    return BSContainer::Continue;
}

void TESObjectREFR::RemoveNonAliasInventoryItems() {
    if (pInventoryList) {
        TESObjectREFR *pREFR = GetFormTypeAsChar() == 65 ? this : 0;
        if (pREFR && PowerArmor::QActorInPowerArmor(*static_cast<const Actor *>(pREFR)))
            PowerArmor::ResetActorInPowerArmor(*static_cast<Actor *>(pREFR), true);
        pInventoryList->RemoveNonAliasItems();
        if (pInventoryList->QItemCount() == 0)
            DestroyInventoryList();
    }
}

InventoryScoringFunctor::InventoryScoringFunctor(const TESForm *apUser)
    : pUser(apUser), BestCandidate(nullptr, nullptr), uiBestCandidateCount(0), fBestScore(-FLT_MAX) {}

BSContainer::ForEachResult InventoryScoringFunctor::operator()(const BGSInventoryItem &arItem) {
    BSTSmallArray<TBO_InstanceData *, 64> instanceDataArray;
    arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult { AddUnique(instanceDataArray, arStack.QExtra().GetInstanceData()); return BSContainer::Continue; });
    return instanceDataArray.ForEach([&](TBO_InstanceData *apInstanceData) -> BSContainer::ForEachResult { return EvaluateObject(arItem, BGSObjectInstance(arItem.QObject(), apInstanceData)); });
}

BSContainer::ForEachResult InventoryScoringFunctor::EvaluateObject(const BGSInventoryItem &arItem, const BGSObjectInstance &arObject) {
    if (ItemQualifies(arObject)) {
        float fcandidateScore = arObject->GetDesirability(arObject.QInstanceDataPtr().GetPtr(), pUser);
        if (fcandidateScore > fBestScore) {
            BestCandidate = arObject;
            fBestScore = fcandidateScore;
            uiBestCandidateCount = arItem.SumStackCounts();
        }
    }
    return BSContainer::Continue;
}

BGSObjectInstance InventoryScoringFunctor::QBestCandidate() const {
    return BestCandidate;
}

unsigned int InventoryScoringFunctor::QBestCandidateCount() const {
    return uiBestCandidateCount;
}

float InventoryScoringFunctor::QBestScore() const {
    return fBestScore;
}

BSContainer::ForEachResult GetBestWeaponFunctor::EvaluateObject(const BGSInventoryItem &arItem, const BGSObjectInstance &arObject) {
    if (eBipedObject != BO_NONE && arItem.IsAnyStackFlagged(BGSInventoryItem::Stack::INV_EQUIP_STATE_LOCKED) &&
        arItem.IsEquipped(eBipedObject)) {
        BestCandidate = arObject;
        return BSContainer::Stop;
    }
    return InventoryScoringFunctor::EvaluateObject(arItem, arObject);
}

bool GetBestAmmoFunctor::ItemQualifies(const BGSObjectInstance &arObject) const {
    return arObject.QObject() && arObject.QObject()->GetFormTypeAsChar() == 44;
}

BSContainer::ForEachResult GetBestArmorFunctor::EvaluateObject(const BGSInventoryItem &arItem, const BGSObjectInstance &arObject) {
    if (bUseCannotWear && arItem.IsAnyStackFlagged(BGSInventoryItem::Stack::INV_EQUIP_STATE_LOCKED) && arItem.IsEquipped(eBipedObject)) {
        BestCandidate = arObject;
        return BSContainer::Stop;
    }
    return InventoryScoringFunctor::EvaluateObject(arItem, arObject);
}

bool GetBestLightFunctor::ItemQualifies(const BGSObjectInstance &arObject) const {
    return arObject.QObject() && arObject.QObject()->GetFormTypeAsChar() == 34;
}

namespace {

GetKeywordItemCountFunctor::GetKeywordItemCountFunctor(const BGSKeyword *apKeyword, ENUM_FORM_ID aeFormType, bool abEquippedOnly,
                                                       BSScrapArray<TESForm *> *apOutObjectsA)
    : pOutObjectsA(apOutObjectsA), pBaseKeywords(nullptr), pKeyword(apKeyword), pCurrObject(nullptr), uiCount(0), eFormType(aeFormType),
      bEquippedOnly(abEquippedOnly) {}

BSContainer::ForEachResult GetKeywordItemCountFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if ((!bEquippedOnly || arStack.IsEquipped()) && arStack.HasKeyword(pKeyword, pBaseKeywords)) {
        uiCount += arStack.QCount();
        if (pOutObjectsA)
            AddUnique(*pOutObjectsA, pCurrObject);
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult GetKeywordItemCountFunctor::operator()(const BGSInventoryItem &arItem) {
    pBaseKeywords = arItem.QObject() ? BGSKeywordForm::GetFormAsKeywordForm(arItem.QObject()) : nullptr;
    if (eFormType == NO_FORM || (arItem.QObject() && arItem.QObject()->GetFormType() == eFormType)) {
        pCurrObject = arItem.QObject();
        arItem.ForEachStack(*this);
    }
    return BSContainer::Continue;
}

unsigned int GetKeywordItemCountFunctor::QCount() const {
    return uiCount;
}

}  // namespace

unsigned int TESObjectREFR::GetKeywordItemCount(const BGSKeyword *apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly,
                                                BSScrapArray<TESForm *> *apOutObjects) const {
    GetKeywordItemCountFunctor func(apKeyword, aeFilterType, abEquippedOnly, apOutObjects);
    ForEachInventoryItem(func);
    return func.QCount();
}

void TESObjectREFR::GetComponentItems(BGSComponent *apComponent, BSScrapArray<TESForm *> &arOutObjects) const {
    ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        TESObjectMISC *pmisc = arItem.QObject() && arItem.QObject()->GetFormType() == MISC_ID ? static_cast<TESObjectMISC *>(arItem.QObject()) : nullptr;
        if (pmisc && BGSTypedFormValuePair::GetFormValue(pmisc->QComponentData(), apComponent))
            AddUnique(arOutObjects, static_cast<TESForm *>(arItem.QObject()));
        return BSContainer::Continue;
    });
}

bool TESObjectREFR::GetItemCount(unsigned int &arRetVal, TESForm *apItem, bool abCountComponents) {
    bool bresult = true;
    if (apItem) {
        if (apItem->GetFormType() == KYWD_ID) {
            arRetVal = GetKeywordItemCount(static_cast<BGSKeyword *>(apItem), NO_FORM, false, nullptr);
        } else if (apItem->GetFormType() == CMPO_ID) {
            arRetVal = GetComponentItemCount(static_cast<BGSComponent *>(apItem), abCountComponents);
        } else if (apItem->IsBoundObject()) {
            arRetVal = GetInventoryObjectCount(static_cast<TESBoundObject *>(apItem));
        } else if (apItem->GetFormType() == FLST_ID) {
            unsigned int uicount = 0;
            static_cast<BGSListForm *>(apItem)->ForEachInList([&](TESForm *apForm) -> BSContainer::ForEachResult {
                if (apForm->GetFormType() == KYWD_ID)
                    uicount += GetKeywordItemCount(static_cast<BGSKeyword *>(apForm), NO_FORM, false, nullptr);
                else if (apForm->GetFormType() == CMPO_ID)
                    uicount += GetComponentItemCount(static_cast<BGSComponent *>(apForm), abCountComponents);
                else if (apForm->IsBoundObject())
                    uicount += GetInventoryObjectCount(static_cast<TESBoundObject *>(apForm));
                return BSContainer::Continue;
            });
            arRetVal += uicount;
        } else if (apItem->IsReference()) {
            arRetVal = static_cast<TESObjectREFR *>(apItem)->QExtra().GetContainerReferenceHandle() == GetHandle() ? 1 : 0;
        } else {
            bresult = false;
        }
    } else {
        unsigned int uicount = 0;
        ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            if (HasInventoryChanges() || arItem.QObject()->GetFormType() != LVLI_ID)
                uicount += arItem.SumStackCounts();
            return BSContainer::Continue;
        });
        arRetVal = uicount;
    }
    return bresult;
}

unsigned int TESObjectREFR::GetComponentItemCount(BGSComponent *apComponent, bool abCountComponents) const {
    unsigned int uicount = 0;
    ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        TESObjectMISC *pmisc = arItem.QObject() && arItem.QObject()->GetFormType() == MISC_ID ? static_cast<TESObjectMISC *>(arItem.QObject()) : nullptr;
        if (pmisc) {
            unsigned int uivalue = BGSTypedFormValuePair::GetFormValue(pmisc->QComponentData(), apComponent);
            if (!abCountComponents)
                uivalue = BSMIN(uivalue, 1u);
            uicount += uivalue * arItem.SumStackCounts();
        }
        return BSContainer::Continue;
    });
    return uicount;
}

bool TESObjectREFR::WornHasKeyword(BGSKeyword *apKeyword) const {
    return GetKeywordItemCount(apKeyword, NO_FORM, true, 0) != 0;
}

void TESObjectREFR::GetPhysicsTransform(NiTransform &arOutTransform) const {
    GetOrientation(arOutTransform.m_Rotate);
    arOutTransform.m_Translate.x = data.Location.x;
    arOutTransform.m_Translate.y = data.Location.y;
    arOutTransform.m_Translate.z = data.Location.z;
    arOutTransform.m_fScale = GetScale();
}

float TESObjectREFR::GetPrimitiveAlpha() const {
    float falpha = 0.0f;
    if (GetObjectReference() == pBoundMarker)
        falpha = fPrimitiveAlphaMultibound.Float();
    else if (GetObjectReference() == pPlaneMarker)
        falpha = fPrimitiveAlphaOcclusion.Float();
    else if (GetObjectReference() == pPortalMarker)
        falpha = fPrimitiveAlphaPortal.Float();
    else if (GetObjectReference() == pRoomMarker)
        falpha = fPrimitiveAlphaRoom.Float();
    else if (GetObjectReference() == pCollisionMarker)
        falpha = fPrimitiveAlphaCollision.Float();
    else if (GetObjectReference() == pWaterCurrentZoneMarker)
        falpha = fPrimitiveAlphaCurrent.Float();
    else if (GetObjectReference() == pLightBoxMarker)
        falpha = fPrimitiveAlphaLight.Float();
    else if (GetObjectReference() == pLODClipVolume)
        falpha = fPrimitiveAlphaLODClipVolume.Float();
    else if (GetObjectReference()->GetFormType() == ACTI_ID)
        falpha = fPrimitiveAlphaActivator.Float();
    else if (GetObjectReference()->GetFormType() == ASPC_ID)
        falpha = fPrimitiveAlphaAcousticSpace.Float();
    else if (GetObjectReference()->GetFormType() == SOUN_ID)
        falpha = fPrimitiveAlphaSoundEmitter.Float();
    else if (GetObjectReference()->GetFormType() == LIGH_ID)
        falpha = fPrimitiveAlphaLight.Float();
    else if (GetObjectReference()->GetFormType() == TXST_ID)
        falpha = fPrimitiveAlphaDecalVolume.Float();

    falpha *= fPrimitiveAlphaMultiplier.Float();
    if (falpha > 1.0f)
        falpha = 1.0f;
    return falpha;
}

SettingT<INISettingCollection> bLeveledCreaturesAreMarkers("bLeveledCreaturesAreMarkers:General", true);

bool TESObjectREFR::IsMarker() const {
    return data.pObjectReference && data.pObjectReference->IsMarker();
}

bool TESObjectREFR::IsFlightAvoidanceArea() const {
    return FlightAvoidAreaObjDO.QForm() == data.pObjectReference;
}

bool TESObjectREFR::GetCanHaveOwner() const {
    bool bret = true;
    switch (GetObjectReference()->GetFormType()) {
    case TXST_ID:
    case TREE_ID:
        bret = false;
        break;
    case DOOR_ID:
        bret = !static_cast<TESObjectDOOR *>(GetObjectReference())->IsRandomDoor();
        break;
    }
    return bret;
}

namespace TESObjectREFRJSON {

#ifdef BETAVERSION
void PersistentReferenceReplace(TESObjectREFR *apRef, unsigned int auiNewReferenceID,
    std::function<BSPointerHandle<TESObjectREFR>()> apGetOldValueFunc,
    std::function<void(BSPointerHandle<TESObjectREFR>)> apSetNewValueFunc) {
    BSPointerHandle<TESObjectREFR> holdValue = apGetOldValueFunc();
    TESObjectREFRPtr spoldValue(holdValue);

    TESForm *prefForm = TESForm::GetFormByNumericID(auiNewReferenceID);
    TESObjectREFR *pnewValue = prefForm && prefForm->GetFormType() == REFR_ID ? static_cast<TESObjectREFR *>(prefForm) : nullptr;
    if (pnewValue != apRef)
        apSetNewValueFunc(pnewValue ? pnewValue->GetHandle() : BSPointerHandle<TESObjectREFR>());
}

void UserFormReplace(TESObjectREFR *apRef, unsigned int auiNewFormID, ENUM_FORM_ID aeFormType,
    std::function<TESForm *()> apGetOldValueFunc, std::function<void(TESForm *)> apSetNewValueFunc) {
    TESForm *pnew = TESForm::GetFormByNumericID(auiNewFormID);
    if (pnew && pnew->GetFormType() == aeFormType) {
        if (pnew != apRef)
            apSetNewValueFunc(pnew);
    } else {
        apSetNewValueFunc(nullptr);
    }
}

void ApplyValues(TESObjectREFR *apRef, const Json::Value &arRoot) {
    unsigned int uiid = 0;

    TESBoundObject *poldObj = apRef->GetObjectReference();
    ENUM_FORM_ID eobjType = poldObj ? poldObj->GetFormType() : NO_FORM;

    // Base data
    if (!poldObj->GetRequiresHelperObject() && arRoot.isMember(BASE_OBJECT_JSON_NAME)) {
        uiid = arRoot[BASE_OBJECT_JSON_NAME].asUInt();
        TESForm *pbo = TESForm::GetFormByNumericID(uiid);
        if (pbo && pbo->IsBoundObject() && !static_cast<TESBoundObject *>(pbo)->GetRequiresHelperObject())
            apRef->SetObjectReference(static_cast<TESBoundObject *>(pbo));
    }

    if (arRoot.isMember(ENCOUNTER_ZONE_JSON_NAME)) {
        UserFormReplace(
            apRef, arRoot[ENCOUNTER_ZONE_JSON_NAME].asUInt(), ECZN_ID, [&]() -> TESForm * { return apRef->GetEncounterZone(); },
            [&](TESForm *apValue) { apRef->SetEncounterZone(static_cast<BGSEncounterZone *>(apValue)); });
    }

    // Flags
    if (arRoot.isMember(TURN_OFF_FIRE_JSON_NAME))
        apRef->SetFireOff(arRoot[TURN_OFF_FIRE_JSON_NAME].asBool());
    if (arRoot.isMember(NO_AI_ACQUIRE_JSON_NAME))
        apRef->SetNoAIAcquire(arRoot[NO_AI_ACQUIRE_JSON_NAME].asBool());
    if (arRoot.isMember(INITIALLY_DISABLED_JSON_NAME))
        apRef->SetDisabled(arRoot[INITIALLY_DISABLED_JSON_NAME].asBool());
    if (arRoot.isMember(HIDDEN_FROM_LOCAL_MAP_JSON_NAME)) {
        bool bval = arRoot[HIDDEN_FROM_LOCAL_MAP_JSON_NAME].asBool();
        apRef->SetIsHiddenDoor(bval);
        apRef->SetOnLocalMap(!bval);
    }
    if (arRoot.isMember(INACCESSIBLE_JSON_NAME))
        apRef->SetInaccessible(arRoot[INACCESSIBLE_JSON_NAME].asBool());
    if ((eobjType == DOOR_ID || eobjType == CONT_ID) && arRoot.isMember(OPEN_BY_DEFAULT_JSON_NAME)) {
        if (arRoot[OPEN_BY_DEFAULT_JSON_NAME].asBool()) {
            apRef->SetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
            BGSOpenCloseForm::SetOpenState(apRef, true, true);
        } else {
            apRef->ClearAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
        }
    }
    if (arRoot.isMember(MOTION_BLUR_JSON_NAME))
        apRef->SetMotionBlur(arRoot[MOTION_BLUR_JSON_NAME].asBool());
    if (eobjType == NPC__ID) {
        if (arRoot.isMember(STARTS_DEAD_JSON_NAME))
            apRef->SetEditorDead(arRoot[STARTS_DEAD_JSON_NAME].asBool());
    } else if (eobjType != CONT_ID && arRoot.isMember(RESPAWNS_JSON_NAME)) {
        apRef->SetFormFlags(0x40000000, !arRoot[RESPAWNS_JSON_NAME].asBool());
    }
    if (arRoot.isMember(REFLECTED_BY_AUTOWATER_JSON_NAME))
        apRef->SetReflectedByAutoWater(arRoot[REFLECTED_BY_AUTOWATER_JSON_NAME].asBool());
    if (arRoot.isMember(IGNORED_BY_SANDBOX_JSON_NAME))
        apRef->SetIgnoredBySandbox(arRoot[IGNORED_BY_SANDBOX_JSON_NAME].asBool());
    if (arRoot.isMember(IS_FULL_LOD_JSON_NAME))
        apRef->SetFullLODRef(arRoot[IS_FULL_LOD_JSON_NAME].asBool());
    if (arRoot.isMember(DONT_HAVOK_SETTLE_JSON_NAME))
        apRef->SetBypassHavokSettleOnLoad(arRoot[DONT_HAVOK_SETTLE_JSON_NAME].asBool());
    if (arRoot.isMember(STARTS_UNCONSCIOUS_JSON_NAME))
        apRef->SetEditorUnconscious(arRoot[STARTS_UNCONSCIOUS_JSON_NAME].asBool());
    if (arRoot.isMember(GROUND_PIECE_JSON_NAME))
        apRef->SetIsGroundPiece(arRoot[GROUND_PIECE_JSON_NAME].asBool());
    if (arRoot.isMember(LOD_RESPECTS_ENABLE_STATE_JSON_NAME)) {
        if (apRef->GetObjectReference() &&
            (apRef->GetObjectReference()->GetFormType() == STAT_ID || apRef->GetObjectReference()->GetFormType() == SCOL_ID))
            apRef->SetLODRespectsEnableState(arRoot[LOD_RESPECTS_ENABLE_STATE_JSON_NAME].asBool());
    }

    // 3D data
    {
        NiPoint3 kpos = apRef->GetLocationOnReference();
        if (arRoot.isMember(POSX_JSON_NAME))
            kpos.x = arRoot.get(POSX_JSON_NAME, kpos.x).asFloat();
        if (arRoot.isMember(POSY_JSON_NAME))
            kpos.y = arRoot.get(POSY_JSON_NAME, kpos.y).asFloat();
        if (arRoot.isMember(POSZ_JSON_NAME))
            kpos.z = arRoot.get(POSZ_JSON_NAME, kpos.z).asFloat();
        if (arRoot.isMember(POSX_JSON_NAME) || arRoot.isMember(POSY_JSON_NAME) || arRoot.isMember(POSZ_JSON_NAME))
            apRef->SetLocationOnReference(kpos);
    }
    {
        NiPoint3 krot = apRef->GetAngleOnReference();
        if (arRoot.isMember(ROTX_JSON_NAME))
            krot.x = arRoot.get(ROTX_JSON_NAME, krot.x).asFloat() * DEG_TO_RAD;
        if (arRoot.isMember(ROTY_JSON_NAME))
            krot.y = arRoot.get(ROTY_JSON_NAME, krot.y).asFloat() * DEG_TO_RAD;
        if (arRoot.isMember(ROTZ_JSON_NAME))
            krot.z = arRoot.get(ROTZ_JSON_NAME, krot.z).asFloat() * DEG_TO_RAD;
        if (arRoot.isMember(ROTX_JSON_NAME) || arRoot.isMember(ROTY_JSON_NAME) || arRoot.isMember(ROTZ_JSON_NAME))
            apRef->SetAngleOnReference(krot);
    }
    if (arRoot.isMember(SCALE_JSON_NAME))
        apRef->SetScale(arRoot[SCALE_JSON_NAME].asFloat());

    // Primitive data
    BGSPrimitive *pprim = apRef->QExtra().GetPrimitive();
    if (pprim) {
        if (arRoot.isMember(PRIMITIVE_COLOR_JSON_NAME)) {
            unsigned int uicolor = arRoot[PRIMITIVE_COLOR_JSON_NAME].asUInt();
            NiColorA clra = pprim->GetColor();
            clra.ExtractRGB(uicolor);
            pprim->SetColor(clra);
        }

        bool bplayeractivate = false;
        if (arRoot.isMember(PRIMITIVE_PLAYER_ACTIVATION_NAME)) {
            bplayeractivate = arRoot[PRIMITIVE_PLAYER_ACTIVATION_NAME].asBool();
            CollisionData *pdata = apRef->QExtra().GetCollisionData();
            if (bplayeractivate) {
                if (!pdata) {
                    pdata = new CollisionData();
                    apRef->QExtra().SetCollisionData(pdata);
                }
                pdata->SetLayer(L_NONCOLLIDABLE);
            } else if (pdata) {
                pdata->SetLayer(L_ACTORZONE);
            }
        }
        if (!bplayeractivate && arRoot.isMember(PRIMITIVE_COLLISION_LAYER_JSON_NAME)) {
            uiid = arRoot[PRIMITIVE_COLLISION_LAYER_JSON_NAME].asUInt();
            BGSCollisionLayer *pcollisionLayer = static_cast<BGSCollisionLayer *>(TESForm::GetFormByNumericID(uiid));
            if (pcollisionLayer) {
                CollisionData *pdata = apRef->QExtra().GetCollisionData();
                if (!pdata) {
                    pdata = new CollisionData();
                    apRef->QExtra().SetCollisionData(pdata);
                }
                pdata->SetLayer(static_cast<COL_LAYER>(pcollisionLayer->QCollisionIdx()));
            }
        }

        NiPoint3 kbounds = pprim->GetRadii() * 2.0f;
        kbounds.x = arRoot.get(PRIMITIVE_BOUNDS_X_JSON_NAME, kbounds.x).asFloat();
        kbounds.y = arRoot.get(PRIMITIVE_BOUNDS_Y_JSON_NAME, kbounds.y).asFloat();
        kbounds.z = arRoot.get(PRIMITIVE_BOUNDS_Z_JSON_NAME, kbounds.z).asFloat();
        kbounds *= 0.5f;
        pprim->SetRadii(kbounds);
    }

    // Extra data
    if (arRoot.isMember(COUNT_JSON_NAME))
        apRef->QExtra().SetCount(arRoot[COUNT_JSON_NAME].asUInt());
    if (arRoot.isMember(HEALTH_JSON_NAME))
        apRef->QExtra().SetHealthPerc(arRoot[HEALTH_JSON_NAME].asFloat());
    if (arRoot.isMember(AMMO_COUNT_JSON_NAME))
        apRef->QExtra().SetAmmoCount(arRoot[AMMO_COUNT_JSON_NAME].asUInt());
    if (arRoot.isMember(TIME_LEFT_JSON_NAME))
        apRef->QExtra().SetTimeLeft(arRoot[TIME_LEFT_JSON_NAME].asFloat());
    if (arRoot.isMember(ALPHA_CUTOFF_JSON_NAME)) {
        ExtraAlphaCutoff *palphaCutoff = static_cast<ExtraAlphaCutoff *>(apRef->QExtra().GetExtraData(EXTRA_ALPHA_CUTOFF));
        apRef->QExtra().SetAlphaCutoff(arRoot[ALPHA_CUTOFF_JSON_NAME].asUInt(),
            palphaCutoff ? palphaCutoff->ucOriginalCutoff
                         : static_cast<unsigned char>(BSLimit<short>(BSShaderUtil::GetEditorAlphaTestRef(apRef->Get3D()), 0, 255)));
        BSShaderUtil::SetEditorAlphaTestRef(apRef->Get3D(), apRef->QExtra().GetAlphaCutoff());
    }
    if (arRoot.isMember(RADIUS_JSON_NAME))
        apRef->QExtra().SetRadius(arRoot[RADIUS_JSON_NAME].asFloat());
    if (arRoot.isMember(HEAD_TRACKING_WEIGHT_JSON_NAME))
        apRef->QExtra().SetHeadTrackingWeight(arRoot[HEAD_TRACKING_WEIGHT_JSON_NAME].asFloat());
    if (arRoot.isMember(FAVOR_COST_JSON_NAME))
        apRef->QExtra().SetFavorCost(arRoot[FAVOR_COST_JSON_NAME].asFloat());
    if (arRoot.isMember(MATERIAL_SWAP_JSON_NAME)) {
        UserFormReplace(
            apRef, arRoot[MATERIAL_SWAP_JSON_NAME].asUInt(), MSWP_ID, [&]() -> TESForm * { return apRef->QExtra().GetMaterialSwap(); },
            [&](TESForm *apValue) { apRef->QExtra().SetMaterialSwap(static_cast<BGSMaterialSwap *>(apValue)); });
    }
    if (arRoot.isMember(SKY_MARKER_JSON_NAME))
        apRef->SetFormFlags(0x2000, arRoot[SKY_MARKER_JSON_NAME].asBool());

    // Emittance data
    if (arRoot.isMember(INTERIOR_LIGHT_JSON_NAME)) {
        UserFormReplace(
            apRef, arRoot[INTERIOR_LIGHT_JSON_NAME].asUInt(), LIGH_ID,
            [&]() -> TESForm * { return apRef->QExtra().GetEmittanceSource(); },
            [&](TESForm *apValue) { apRef->QExtra().SetEmittanceSource(apValue); });
    }
    if (arRoot.isMember(EXTERIOR_LIGHT_JSON_NAME)) {
        UserFormReplace(
            apRef, arRoot[EXTERIOR_LIGHT_JSON_NAME].asUInt(), REGN_ID,
            [&]() -> TESForm * { return apRef->QExtra().GetEmittanceSource(); },
            [&](TESForm *apValue) { apRef->QExtra().SetEmittanceSource(apValue); });
    }

    // Light data
    if (poldObj && poldObj->GetFormType() == LIGH_ID) {
        if (arRoot.isMember(FOV_JSON_NAME))
            apRef->QExtra().SetLightFOV(arRoot[FOV_JSON_NAME].asFloat());
        if (arRoot.isMember(FADE_JSON_NAME))
            apRef->SetFade(arRoot[FADE_JSON_NAME].asFloat());
        if (arRoot.isMember(NEAR_CLIP_JSON_NAME))
            apRef->QExtra().SetLightSpotNearClip(arRoot[NEAR_CLIP_JSON_NAME].asFloat());
        if (arRoot.isMember(END_DISTANCE_CAP_JSON_NAME))
            apRef->QExtra().SetLightEndDistanceCap(arRoot[END_DISTANCE_CAP_JSON_NAME].asFloat());
        if (arRoot.isMember(SHADOW_DEPTH_BIAS_JSON_NAME))
            apRef->QExtra().SetLightShadowDepthBias(arRoot[SHADOW_DEPTH_BIAS_JSON_NAME].asFloat());
        if (arRoot.isMember(DOESNT_LIGHT_LANDSCAPE_JSON_NAME))
            apRef->SetFormFlags(0x20000, arRoot[DOESNT_LIGHT_LANDSCAPE_JSON_NAME].asBool());
        if (arRoot.isMember(NEVER_FADES_JSON_NAME))
            apRef->SetNeverFades(arRoot[NEVER_FADES_JSON_NAME].asBool());
        if (arRoot.isMember(DOESNT_LIGHT_WATER_JSON_NAME))
            apRef->SetFormFlags(0x100, arRoot[DOESNT_LIGHT_WATER_JSON_NAME].asBool());
    }

    // Leveled data
    if (arRoot.isMember(LEVELED_CREATURE_LEVEL_MODIFIER_JSON_NAME)) {
        const char *pval = arRoot[LEVELED_CREATURE_LEVEL_MODIFIER_JSON_NAME].asCString();
        if (!BSstrempty(pval)) {
            for (unsigned int i = 0; i < 5; ++i) {
                if (BSstricmp(pLevCreaModNames[i], pval) == 0) {
                    apRef->QExtra().SetLevCreaModifier(i);
                    i = 5;
                }
            }
        }
    }
    if (arRoot.isMember(LEVELED_ITEM_BASE_OBJECT_JSON_NAME)) {
        UserFormReplace(
            apRef, arRoot[LEVELED_ITEM_BASE_OBJECT_JSON_NAME].asUInt(), LVLI_ID,
            [&]() -> TESForm * { return apRef->QExtra().GetLeveledItemBase(); },
            [&](TESForm *apValue) { apRef->QExtra().SetLeveledItemBase(static_cast<TESLevItem *>(apValue)); });
    }
    if (arRoot.isMember(PERSISTENCE_LOCATION_JSON_NAME)) {
        UserFormReplace(
            apRef, arRoot[PERSISTENCE_LOCATION_JSON_NAME].asUInt(), LCTN_ID, [&]() -> TESForm * { return apRef->QExtra().GetLocation(); },
            [&](TESForm *apValue) { apRef->QExtra().SetLocation(static_cast<BGSLocation *>(apValue)); });
    }

    // Lock data
    REFR_LOCK *plock = apRef->GetMyLock();
    if (arRoot.isMember(LOCKED_JSON_NAME)) {
        bool blocked = arRoot[LOCKED_JSON_NAME].asBool();
        if (blocked && !plock) {
            plock = new REFR_LOCK();
            apRef->QExtra().SetLockPtr(plock);
        } else if (!blocked && plock) {
            apRef->QExtra().SetLockPtr(nullptr);
            plock = nullptr;
        }
    }
    if (plock) {
        if (arRoot.isMember(LOCK_LEVEL_JSON_NAME)) {
            const char *plevel = arRoot[LOCK_LEVEL_JSON_NAME].asCString();
            unsigned int uilevel = UINT_MAX;
            for (unsigned int i = 0; uilevel == UINT_MAX && i < 9; ++i) {
                char ccomp[MAX_PATH];
                BSsprintf(ccomp, MAX_PATH, "%u: %s", i, pLockLevelNames[i]->String());
                if (BSstricmp(plevel, ccomp) == 0)
                    uilevel = i;
            }
            if (uilevel == UINT_MAX)
                uilevel = 0;
            plock->cBaseLevel = REFR_LOCK::EnumToNumericValue(static_cast<LOCK_LEVEL>(uilevel));
        }
        if (arRoot.isMember(LOCK_LEVELED_JSON_NAME))
            plock->SetLeveled(arRoot[LOCK_LEVELED_JSON_NAME].asBool());
        if (arRoot.isMember(KEY_JSON_NAME)) {
            UserFormReplace(
                apRef, arRoot[KEY_JSON_NAME].asUInt(), KEYM_ID, [&]() -> TESForm * { return plock->pKey; },
                [&](TESForm *apValue) { plock->pKey = static_cast<TESKey *>(apValue); });
        }
    }

    // Location data
    if (arRoot.isMember(LOCATION_REFERENCE_TYPE_JSON_NAME)) {
        UserFormReplace(
            apRef, arRoot[LOCATION_REFERENCE_TYPE_JSON_NAME].asUInt(), LCRT_ID,
            [&]() -> TESForm * { return apRef->GetFirstLocationRefType(); },
            [&](TESForm *apValue) {
                apRef->QExtra().RemoveLocationRefType(apRef->GetFirstLocationRefType());
                if (!apRef->GetBaseLocationRefType())
                    apRef->QExtra().AddLocationRefType(static_cast<BGSLocationRefType *>(apValue));
            });
    }

    // Map marker data
    MapMarkerData *pmapData = apRef->QExtra().GetMapMarkerData();
    if (arRoot.isMember(MAP_MARKER_DATA_JSON_NAME)) {
        bool bhasData = arRoot[MAP_MARKER_DATA_JSON_NAME].asBool();
        if (bhasData && !pmapData) {
            pmapData = new MapMarkerData();
            apRef->QExtra().SetMapMarkerPtr(pmapData);
        } else if (!bhasData && pmapData) {
            apRef->QExtra().SetMapMarkerPtr(nullptr);
            pmapData = nullptr;
        }
    }
    if (pmapData) {
        if (arRoot.isMember(MAP_MARKER_NAME_JSON_NAME))
            pmapData->SetLocationName(arRoot[MAP_MARKER_NAME_JSON_NAME].asCString());
        if (arRoot.isMember(MAP_MARKER_TYPE_JSON_NAME)) {
            const char *pdata = arRoot[MAP_MARKER_TYPE_JSON_NAME].asCString();
            for (unsigned int i = 0; i < MARKER_COUNT_EDITOR; ++i) {
                if (BSstricmp(MapMarkerData::QMarkerTypeName(static_cast<MARKER_TYPE>(i)), pdata) == 0) {
                    pmapData->SetMarkerType(static_cast<MARKER_TYPE>(i));
                    break;
                }
            }
        }
        if (arRoot.isMember(MAP_MARKER_VISIBLE_JSON_NAME))
            pmapData->SetVisible(arRoot[MAP_MARKER_VISIBLE_JSON_NAME].asBool());
        if (arRoot.isMember(MAP_MARKER_CAN_TRAVEL_TO_JSON_NAME))
            pmapData->SetTravelLoc(arRoot[MAP_MARKER_CAN_TRAVEL_TO_JSON_NAME].asBool());
        if (arRoot.isMember(MAP_MARKER_USE_LOC_NAME_JSON_NAME))
            pmapData->SetUseLocName(arRoot[MAP_MARKER_USE_LOC_NAME_JSON_NAME].asBool());
        if (arRoot.isMember(MAP_MARKER_SHOW_ALL_HIDDEN_JSON_NAME))
            pmapData->SetHidden(arRoot[MAP_MARKER_SHOW_ALL_HIDDEN_JSON_NAME].asBool());
    }

    // Multibound data
    MultiBoundMarkerData *pmbmData = apRef->QExtra().GetMultiBoundData();
    if (pmbmData) {
        NiPoint3 khalfExtents = pmbmData->GetHalfExtents();
        khalfExtents.x = arRoot.get(MULTIBOUND_HALFEXTENTS_X_JSON_NAME, khalfExtents.x).asFloat();
        khalfExtents.y = arRoot.get(MULTIBOUND_HALFEXTENTS_Y_JSON_NAME, khalfExtents.y).asFloat();
        khalfExtents.z = arRoot.get(MULTIBOUND_HALFEXTENTS_Z_JSON_NAME, khalfExtents.z).asFloat();
        pmbmData->SetHalfExtents(khalfExtents);
    }

    // Owner
    if (arRoot.isMember(OWNER_NPC_JSON_NAME)) {
        UserFormReplace(
            apRef, arRoot[OWNER_NPC_JSON_NAME].asUInt(), NPC__ID, [&]() -> TESForm * { return apRef->GetOwner(); },
            [&](TESForm *apValue) { apRef->SetOwner(apValue); });
        apRef->QExtra().SetRank(0);
    }
    if (arRoot.isMember(OWNER_FACTION_JSON_NAME)) {
        UserFormReplace(
            apRef, arRoot[OWNER_FACTION_JSON_NAME].asUInt(), FACT_ID, [&]() -> TESForm * { return apRef->GetOwner(); },
            [&](TESForm *apValue) {
                apRef->SetOwner(apValue);
                if (!apValue)
                    apRef->QExtra().SetRank(0);
            });
    }
    if (arRoot.isMember(OWNER_REQUIRED_RANK_JSON_NAME))
        apRef->QExtra().SetRank(arRoot[OWNER_REQUIRED_RANK_JSON_NAME].asInt());

    // Patrol data
    PatrolRefData *ppatrolData = apRef->QExtra().GetPatrolRefData();
    if (arRoot.isMember(PATROL_DATA_JSON_NAME)) {
        bool bhasData = arRoot[PATROL_DATA_JSON_NAME].asBool();
        if (bhasData && !ppatrolData) {
            ppatrolData = new PatrolRefData();
            apRef->QExtra().SetPatrolRefData(ppatrolData);
        } else if (!bhasData && ppatrolData) {
            apRef->QExtra().SetPatrolRefData(nullptr);
            ppatrolData = nullptr;
        }
    }
    if (ppatrolData) {
        if (arRoot.isMember(PATROL_IDLE_TIME_JSON_NAME))
            ppatrolData->SetTimeAtRef(arRoot[PATROL_IDLE_TIME_JSON_NAME].asFloat());
    }

    // Projected decal
    if (arRoot.isMember(PROJECTED_DECAL_WIDTH_JSON_NAME))
        apRef->QExtra().SetProjectedDecalWidthScale(arRoot[PROJECTED_DECAL_WIDTH_JSON_NAME].asFloat());
    if (arRoot.isMember(PROJECTED_DECAL_HEIGHT_JSON_NAME))
        apRef->QExtra().SetProjectedDecalHeightScale(arRoot[PROJECTED_DECAL_HEIGHT_JSON_NAME].asFloat());

    // Radio data
    RADIO_DATA *pradioData = apRef->QExtra().GetRadioData();
    if (pradioData) {
        if (arRoot.isMember(RADIO_STATION_JSON_NAME))
            pradioData->fRadioStation = arRoot[RADIO_STATION_JSON_NAME].asFloat();
        if (arRoot.isMember(RADIO_IGNORES_DISTANCE_CHECKS_JSON_NAME))
            pradioData->bIgnoreDistanceCheck = arRoot[RADIO_IGNORES_DISTANCE_CHECKS_JSON_NAME].asBool();
        if (arRoot.isMember(RADIO_MIN_WEAK_DISTANCE_JSON_NAME))
            pradioData->fMinWeakSignalRange = arRoot[RADIO_MIN_WEAK_DISTANCE_JSON_NAME].asFloat();
        if (arRoot.isMember(RADIO_MAX_WEAK_DISTANCE_JSON_NAME))
            pradioData->fMaxWeakSignalRange = arRoot[RADIO_MAX_WEAK_DISTANCE_JSON_NAME].asFloat();
    }

    // Room data
    if (arRoot.isMember(ROOM_IMAGE_SPACE_JSON_NAME)) {
        UserFormReplace(
            apRef, arRoot[ROOM_IMAGE_SPACE_JSON_NAME].asUInt(), IMGS_ID,
            [&]() -> TESForm * { return apRef->QExtra().GetRoomImageSpace(); },
            [&](TESForm *apValue) { apRef->QExtra().SetRoomImageSpace(static_cast<TESImageSpace *>(apValue)); });
    }
    if (arRoot.isMember(ROOM_LIGHTING_TEMPLATE_JSON_NAME)) {
        UserFormReplace(
            apRef, arRoot[ROOM_LIGHTING_TEMPLATE_JSON_NAME].asUInt(), LGTM_ID,
            [&]() -> TESForm * { return apRef->QExtra().GetRoomLightingTemplate(); },
            [&](TESForm *apValue) { apRef->QExtra().SetRoomLightingTemplate(static_cast<BGSLightingTemplate *>(apValue)); });
    }

    // Spline data
    const bool bthickness = arRoot.isMember(SPLINE_THICKNESS_JSON_NAME);
    const bool bslack = arRoot.isMember(SPLINE_SLACK_JSON_NAME);
    const bool bflexibility = arRoot.isMember(SPLINE_FLEXIBILITY_JSON_NAME);
    const bool bwindSensibility = arRoot.isMember(SPLINE_WIND_SENSIBILITY_JSON_NAME);
    const bool bhasDetachedEnd = arRoot.isMember(SPLINE_DETACHED_END_JSON_NAME);
    if (bthickness || bslack || bflexibility || bwindSensibility) {
        float fthickness = bthickness ? arRoot[SPLINE_THICKNESS_JSON_NAME].asFloat() : 0.0f;
        float fslack = bslack ? arRoot[SPLINE_SLACK_JSON_NAME].asFloat() : 0.0f;
        bool bdetachedEnd = bhasDetachedEnd ? arRoot[SPLINE_DETACHED_END_JSON_NAME].asBool() : false;
        apRef->QExtra().SetBendableSplineInfo(
            bthickness ? &fthickness : nullptr, bslack ? &fslack : nullptr, nullptr, bhasDetachedEnd ? &bdetachedEnd : nullptr);
    }

    // Teleport
    DoorTeleportData *pteleportData = apRef->GetTeleport();
    if (arRoot.isMember(TELEPORT_DATA_JSON_NAME)) {
        bool bhasData = arRoot[TELEPORT_DATA_JSON_NAME].asBool();
        if (bhasData && !pteleportData) {
            apRef->AddTeleport();
        } else if (!bhasData && pteleportData) {
            UserFormReplace(
                apRef, uiid, MESG_ID, [&]() -> TESForm * { return apRef->QExtra().GetTeleportNameMessage(); },
                [&](TESForm *) { apRef->QExtra().SetTeleportNameMessage(nullptr); });
            apRef->RemoveTeleport();
            pteleportData = nullptr;
        }
    }
    if (pteleportData) {
        if (arRoot.isMember(LINKED_DOOR_JSON_NAME)) {
            uiid = arRoot[LINKED_DOOR_JSON_NAME].asUInt();
            PersistentReferenceReplace(
                apRef, uiid,
                [&]() -> BSPointerHandle<TESObjectREFR> {
                    DoorTeleportData *pteleportData = apRef->GetTeleport();
                    NiPointer<TESObjectREFR> spref;
                    pteleportData->GetLinkedDoorPtr(spref);
                    return spref ? spref->GetHandle() : BSPointerHandle<TESObjectREFR>();
                },
                [&](BSPointerHandle<TESObjectREFR> ahDoor) {
                    DoorTeleportData *pteleportData = apRef->GetTeleport();
                    pteleportData->SetLinkedDoor(ahDoor);
                });
        }
        if (arRoot.isMember(NO_ALARM_JSON_NAME))
            pteleportData->SetNoAlarm(arRoot[NO_ALARM_JSON_NAME].asBool());
        if (arRoot.isMember(TELEPORT_LOC_NAME_JSON_NAME)) {
            uiid = arRoot[TELEPORT_LOC_NAME_JSON_NAME].asUInt();
            UserFormReplace(
                apRef, uiid, MESG_ID, [&]() -> TESForm * { return apRef->QExtra().GetTeleportNameMessage(); },
                [&](TESForm *apMessage) { apRef->QExtra().SetTeleportNameMessage(static_cast<BGSMessage *>(apMessage)); });
        }
    }
    if (poldObj && static_cast<TESObjectDOOR *>(poldObj)->IsRandomDoor()) {
        if (arRoot.isMember(RANDOM_MARKER_JSON_NAME)) {
            uiid = arRoot[RANDOM_MARKER_JSON_NAME].asUInt();
            PersistentReferenceReplace(
                apRef, uiid,
                [&]() -> BSPointerHandle<TESObjectREFR> {
                    TESObjectREFR *pmarker = apRef->QExtra().GetRandomTeleportMarker();
                    return pmarker ? pmarker->GetHandle() : BSPointerHandle<TESObjectREFR>();
                },
                [&](BSPointerHandle<TESObjectREFR> ahMarker) { apRef->QExtra().SetRandomTeleportMarker(TESObjectREFRPtr(ahMarker)); });
        }
    }

    // Water current
    if (apRef->IsCurrentRecipient() || poldObj == pWaterCurrentZoneMarker) {
        NiPoint3 klinearVelocity = NiPoint3::ZERO;
        apRef->QExtra().GetWaterCurrentLinearVelocity(klinearVelocity);
        NiPoint3 kangularVelocity = NiPoint3::ZERO;
        apRef->QExtra().GetWaterCurrentAngularVelocity(kangularVelocity);
        klinearVelocity.x = arRoot.get(WATER_CURRENT_LINEARX_JSON_NAME, klinearVelocity.x).asFloat();
        klinearVelocity.y = arRoot.get(WATER_CURRENT_LINEARY_JSON_NAME, klinearVelocity.y).asFloat();
        klinearVelocity.z = arRoot.get(WATER_CURRENT_LINEARZ_JSON_NAME, klinearVelocity.z).asFloat();
        apRef->QExtra().SetWaterCurrentLinearVelocity(klinearVelocity);
        kangularVelocity.x = arRoot.get(WATER_CURRENT_ANGULARX_JSON_NAME, kangularVelocity.x).asFloat();
        kangularVelocity.y = arRoot.get(WATER_CURRENT_ANGULARY_JSON_NAME, kangularVelocity.y).asFloat();
        kangularVelocity.z = arRoot.get(WATER_CURRENT_ANGULARZ_JSON_NAME, kangularVelocity.z).asFloat();
        apRef->QExtra().SetWaterCurrentAngularVelocity(kangularVelocity);
    }

    // Associated references
    if (arRoot.isMember(ATTACH_REFERENCE_JSON_NAME)) {
        uiid = arRoot[ATTACH_REFERENCE_JSON_NAME].asUInt();
        PersistentReferenceReplace(
            apRef, uiid,
            [&]() -> BSPointerHandle<TESObjectREFR> {
                NiPointer<TESObjectREFR> spattach;
                apRef->QExtra().GetAttachRef(spattach);
                return spattach ? spattach->GetHandle() : BSPointerHandle<TESObjectREFR>();
            },
            [&](BSPointerHandle<TESObjectREFR> ahAttach) {
                NiPointer<TESObjectREFR> spoldAttach;
                apRef->QExtra().GetAttachRef(spoldAttach);
                if (spoldAttach != nullptr)
                    spoldAttach->QExtra().RemoveAttachRefChild(apRef->GetHandle());
                apRef->QExtra().SetAttachRef(ahAttach);
                TESObjectREFRPtr spnewAttach(ahAttach);
                if (spnewAttach != nullptr)
                    spnewAttach->QExtra().AddAttachRefChild(apRef->GetHandle());
            });
    }
    if (arRoot.isMember(ENABLE_STATE_PARENT_JSON_NAME)) {
        uiid = arRoot[ENABLE_STATE_PARENT_JSON_NAME].asUInt();
        PersistentReferenceReplace(
            apRef, uiid, [&]() -> BSPointerHandle<TESObjectREFR> { return apRef->QExtra().GetEnableStateParent(); },
            [&](BSPointerHandle<TESObjectREFR> ahParent) { apRef->SetEnableStateParent(ahParent, true); });
    }
    if (arRoot.isMember(ENABLE_STATE_OPPOSITE_JSON_NAME))
        apRef->QExtra().SetEnableStateInverse(arRoot[ENABLE_STATE_OPPOSITE_JSON_NAME].asBool());
    if (arRoot.isMember(LINKED_REFERENCE_JSON_NAME)) {
        uiid = arRoot[LINKED_REFERENCE_JSON_NAME].asUInt();
        TESForm *pref = TESForm::GetFormByNumericID(uiid);
        apRef->SetLinkedRef(pref && pref->GetFormType() == REFR_ID ? static_cast<TESObjectREFR *>(pref) : nullptr, nullptr);
    }
    if (arRoot.isMember(KEYWORD_LINKED_REFERENCES_JSON_NAME)) {
        const Json::Value &rvalue = arRoot[KEYWORD_LINKED_REFERENCES_JSON_NAME];
        unsigned int uicount = rvalue.size();
        for (unsigned int i = 0; i < uicount; ++i) {
            BGSKeyword *pkeyword =
                static_cast<BGSKeyword *>(TESForm::GetFormByNumericID(rvalue[i][BGSJSONUtil::TUPLE_FIRST_JSON_NAME].asUInt()));
            TESObjectREFR *pref =
                static_cast<TESObjectREFR *>(TESForm::GetFormByNumericID(rvalue[i][BGSJSONUtil::TUPLE_SECOND_JSON_NAME].asUInt()));
            if (rvalue[i].isMember(BGSJSONUtil::ELEMENT_DELETED_JSON_NAME) && rvalue[i][BGSJSONUtil::ELEMENT_DELETED_JSON_NAME].asBool()) {
                if (apRef->GetLinkedRef(pkeyword) == pref)
                    apRef->SetLinkedRef(nullptr, pkeyword);
            } else if (rvalue[i].isMember(BGSJSONUtil::ELEMENT_SHARED_JSON_NAME) &&
                       rvalue[i][BGSJSONUtil::ELEMENT_SHARED_JSON_NAME].asBool()) {
                apRef->SetLinkedRef(pref, pkeyword);
            }
        }
    }
    if (arRoot.isMember(ACTIVATE_PARENTS_JSON_NAME)) {
        const Json::Value &rvalue = arRoot[ACTIVATE_PARENTS_JSON_NAME];
        unsigned int uicount = rvalue.size();
        for (unsigned int i = 0; i < uicount; ++i) {
            TESObjectREFR *pref =
                static_cast<TESObjectREFR *>(TESForm::GetFormByNumericID(rvalue[i][BGSJSONUtil::TUPLE_FIRST_JSON_NAME].asUInt()));
            float fdelay = rvalue[i][BGSJSONUtil::TUPLE_SECOND_JSON_NAME].asFloat();
            if (rvalue[i].isMember(BGSJSONUtil::ELEMENT_DELETED_JSON_NAME) && rvalue[i][BGSJSONUtil::ELEMENT_DELETED_JSON_NAME].asBool()) {
                apRef->QExtra().RemoveActivateParent(pref);
            } else if (rvalue[i].isMember(BGSJSONUtil::ELEMENT_SHARED_JSON_NAME) &&
                       rvalue[i][BGSJSONUtil::ELEMENT_SHARED_JSON_NAME].asBool()) {
                if (TESObjectREFR::CanBeActivateParent(pref, reinterpret_cast<__int64>(apRef))) {
                    apRef->QExtra().AddActivateParent(pref);
                    apRef->QExtra().SetActivateDelay(pref, fdelay);
                }
            }
        }
    }
    if (arRoot.isMember(ACTIVATE_PARENT_ONLY_JSON_NAME)) {
        const Json::Value &rvalue = arRoot[ACTIVATE_PARENT_ONLY_JSON_NAME];
        apRef->QExtra().SetActivateParentOnly(rvalue.asBool());
    }
    if (arRoot.isMember(MULTIBOUND_REF_JSON_NAME)) {
        uiid = arRoot[MULTIBOUND_REF_JSON_NAME].asUInt();
        PersistentReferenceReplace(
            apRef, uiid,
            [&]() -> BSPointerHandle<TESObjectREFR> {
                TESObjectREFR *pmb = apRef->GetMultiBoundRef();
                return pmb ? pmb->GetHandle() : BSPointerHandle<TESObjectREFR>();
            },
            [&](BSPointerHandle<TESObjectREFR> ahMultibound) { apRef->QExtra().SetMultiBoundRef(TESObjectREFRPtr(ahMultibound)); });
    }
    if (TESContainer::ContainerCanHoldType(eobjType)) {
        if (arRoot.isMember(SPAWN_CONTAINER_JSON_NAME)) {
            uiid = arRoot[SPAWN_CONTAINER_JSON_NAME].asUInt();
            PersistentReferenceReplace(
                apRef, uiid, [&]() -> BSPointerHandle<TESObjectREFR> { return apRef->QExtra().GetSpawnContainer(); },
                [&](BSPointerHandle<TESObjectREFR> ahContainer) { apRef->QExtra().SetSpawnContainer(ahContainer); });
        }
    }
    if (arRoot.isMember(ACOUSTIC_PARENT_JSON_NAME)) {
        uiid = arRoot[ACOUSTIC_PARENT_JSON_NAME].asUInt();
        PersistentReferenceReplace(
            apRef, uiid, [&]() -> BSPointerHandle<TESObjectREFR> { return apRef->QExtra().GetAcousticParent(); },
            [&](BSPointerHandle<TESObjectREFR> aParent) { apRef->QExtra().SetAcousticParent(aParent); });
    }

    if (arRoot.isMember(COMMENTS_JSON_NAME))
        apRef->SetComments(arRoot[COMMENTS_JSON_NAME].asCString());
}

void CollectValues(const TESObjectREFR *apRef, Json::Value &arRoot) {
    TESBoundObject *pobjRef = apRef->GetObjectReference();
    if (!pobjRef)
        return;
    ENUM_FORM_ID eobjType = pobjRef->GetFormType();

    // Base data
    if (!pobjRef->GetRequiresHelperObject())
        arRoot[BASE_OBJECT_JSON_NAME] = Json::Value(pobjRef->GetFormID());
    arRoot[ENCOUNTER_ZONE_JSON_NAME] =
        Json::Value(apRef->QExtra().GetEncounterZone() ? apRef->GetEncounterZone()->GetFormID() : 0);

    // Flags
    arRoot[TURN_OFF_FIRE_JSON_NAME] = Json::Value(apRef->GetFireOff());
    arRoot[INITIALLY_DISABLED_JSON_NAME] = Json::Value(apRef->GetInitiallyDisabled());
    arRoot[HIDDEN_FROM_LOCAL_MAP_JSON_NAME] = Json::Value(!apRef->GetOnLocalMap());
    arRoot[INACCESSIBLE_JSON_NAME] = Json::Value(apRef->GetInaccessible());
    if (eobjType == DOOR_ID || eobjType == CONT_ID)
        arRoot[OPEN_BY_DEFAULT_JSON_NAME] = Json::Value(apRef->GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT));
    arRoot[MOTION_BLUR_JSON_NAME] = Json::Value(apRef->GetMotionBlur());
    if (eobjType == NPC__ID) {
        arRoot[STARTS_DEAD_JSON_NAME] = Json::Value(apRef->GetEditorDead());
        arRoot[STARTS_UNCONSCIOUS_JSON_NAME] = Json::Value(apRef->GetEditorUnconscious());
    } else if (eobjType != CONT_ID) {
        arRoot[RESPAWNS_JSON_NAME] = Json::Value(apRef->GetRefRespawns());
    }
    arRoot[REFLECTED_BY_AUTOWATER_JSON_NAME] = Json::Value(apRef->GetReflectedByAutoWater());
    arRoot[IGNORED_BY_SANDBOX_JSON_NAME] = Json::Value(apRef->GetIgnoredBySandbox());
    arRoot[IS_FULL_LOD_JSON_NAME] = Json::Value(apRef->GetFullLODRef());
    arRoot[DONT_HAVOK_SETTLE_JSON_NAME] = Json::Value(apRef->GetBypassHavokSettleOnLoad());
    arRoot[GROUND_PIECE_JSON_NAME] = Json::Value(apRef->QIsGroundPiece());
    arRoot[LOD_RESPECTS_ENABLE_STATE_JSON_NAME] = Json::Value(apRef->QLODRespectsEnableState());

    // 3D data
    arRoot[POSX_JSON_NAME] = Json::Value(apRef->GetLocationOnReference().x);
    arRoot[POSY_JSON_NAME] = Json::Value(apRef->GetLocationOnReference().y);
    arRoot[POSZ_JSON_NAME] = Json::Value(apRef->GetLocationOnReference().z);
    NiPoint3 krot = apRef->GetAngleOnReference();
    krot *= RAD_TO_DEG;
    arRoot[ROTX_JSON_NAME] = Json::Value(krot.x);
    arRoot[ROTY_JSON_NAME] = Json::Value(krot.y);
    arRoot[ROTZ_JSON_NAME] = Json::Value(krot.z);
    arRoot[SCALE_JSON_NAME] = Json::Value(apRef->GetScale());

    // Primitive data
    BGSPrimitive *pprim = apRef->QExtra().GetPrimitive();
    if (pprim) {
        unsigned int uicol;
        pprim->GetColor().GetRGBA(&uicol);
        arRoot[PRIMITIVE_COLOR_JSON_NAME] = Json::Value(uicol);

        CollisionData *pcoll = apRef->QExtra().GetCollisionData();
        const BGSCollisionLayer *pcollisionLayer = pcoll ? BGSCollisionLayer::GetCollisionLayerFromIndex(pcoll->QLayer()) : nullptr;
        bool bplayeractivate = false;
        if (apRef->GetObjectReference()->GetFormType() == ACTI_ID) {
            bplayeractivate = pcoll && pcoll->QLayer() == L_NONCOLLIDABLE;
            arRoot[PRIMITIVE_PLAYER_ACTIVATION_NAME] = Json::Value(bplayeractivate);
        }
        if (!bplayeractivate)
            arRoot[PRIMITIVE_COLLISION_LAYER_JSON_NAME] = Json::Value(pcollisionLayer ? pcollisionLayer->GetFormID() : 0);

        NiPoint3 kbounds = pprim->GetRadii() * 2.0f;
        arRoot[PRIMITIVE_BOUNDS_X_JSON_NAME] = Json::Value(kbounds.x);
        arRoot[PRIMITIVE_BOUNDS_Y_JSON_NAME] = Json::Value(kbounds.y);
        arRoot[PRIMITIVE_BOUNDS_Z_JSON_NAME] = Json::Value(kbounds.z);
    }

    // Extra data
    bool bcountEnabled = false;
    bool bhealthEnabled = false;
    bool bammoEnabled = false;
    bool blightEnabled = false;
    bool bradiusEnabled = false;
    bool balphaCutoffEnabled = false;
    switch (eobjType) {
    case ACTI_ID:
    case TACT_ID:
    case CONT_ID:
    case DOOR_ID:
    case FURN_ID:
    case NPC__ID:
    case IDLM_ID:
        break;
    default:
        bcountEnabled = TESContainer::ContainerCanHoldType(pobjRef->GetFormType());
        bhealthEnabled = TESHealthForm::GetFormHealth(pobjRef, nullptr) != 0;
        if (pobjRef->GetFormType() == LIGH_ID)
            blightEnabled = static_cast<TESObjectLIGH *>(pobjRef)->GetCanCarry();
        else if (pobjRef->GetFormType() == WEAP_ID)
            bammoEnabled = static_cast<TESObjectWEAP *>(pobjRef)->QAmmo(nullptr) != nullptr;
        bradiusEnabled = true;
        apRef->IsMarker();
        balphaCutoffEnabled = !apRef->IsMarker() && BSShaderUtil::GetEditorAlphaTestRef(apRef->Get3D()) >= 0;
        break;
    }
    if (bcountEnabled)
        arRoot[COUNT_JSON_NAME] = Json::Value(apRef->QExtra().GetCount());
    if (bhealthEnabled)
        arRoot[HEALTH_JSON_NAME] = Json::Value(apRef->QExtra().GetHealthPerc());
    if (bammoEnabled)
        arRoot[AMMO_COUNT_JSON_NAME] = Json::Value(apRef->QExtra().GetAmmoCount());
    if (blightEnabled)
        arRoot[TIME_LEFT_JSON_NAME] = Json::Value(apRef->QExtra().GetTimeLeft());
    if (balphaCutoffEnabled)
        arRoot[ALPHA_CUTOFF_JSON_NAME] = Json::Value(apRef->QExtra().GetAlphaCutoff());
    if (bradiusEnabled)
        arRoot[RADIUS_JSON_NAME] = Json::Value(apRef->QExtra().GetRadius());
    arRoot[HEAD_TRACKING_WEIGHT_JSON_NAME] = Json::Value(apRef->QExtra().GetHeadTrackingWeight());
    arRoot[FAVOR_COST_JSON_NAME] = Json::Value(apRef->QExtra().GetFavorCost());
    BGSMaterialSwap *pms = apRef->QExtra().GetMaterialSwap();
    arRoot[MATERIAL_SWAP_JSON_NAME] = Json::Value(pms ? pms->GetFormID() : 0);
    arRoot[SKY_MARKER_JSON_NAME] = Json::Value(apRef->IsSkyMarker());

    // Emittance data
    TESForm *pemittanceSource = apRef->QExtra().GetEmittanceSource();
    arRoot[INTERIOR_LIGHT_JSON_NAME] =
        Json::Value(pemittanceSource && pemittanceSource->GetFormType() == LIGH_ID ? pemittanceSource->GetFormID() : 0);
    arRoot[EXTERIOR_LIGHT_JSON_NAME] =
        Json::Value(pemittanceSource && pemittanceSource->GetFormType() == REGN_ID ? pemittanceSource->GetFormID() : 0);

    // Light data
    if (eobjType == LIGH_ID) {
        arRoot[FOV_JSON_NAME] = Json::Value(apRef->QExtra().GetLightFOV());
        arRoot[FADE_JSON_NAME] = Json::Value(apRef->GetFade(static_cast<TESObjectLIGH *>(pobjRef)->GetFade()));
        arRoot[NEAR_CLIP_JSON_NAME] = Json::Value(apRef->QExtra().GetLightSpotNearClip());
        arRoot[END_DISTANCE_CAP_JSON_NAME] = Json::Value(apRef->QExtra().GetLightEndDistanceCap());
        arRoot[SHADOW_DEPTH_BIAS_JSON_NAME] = Json::Value(apRef->QExtra().GetLightShadowDepthBias());
        arRoot[DOESNT_LIGHT_LANDSCAPE_JSON_NAME] = Json::Value((apRef->GetFormFlags() & 0x20000) ? true : false);
        arRoot[NEVER_FADES_JSON_NAME] = Json::Value(apRef->GetNeverFades());
        arRoot[DOESNT_LIGHT_WATER_JSON_NAME] = Json::Value((apRef->GetFormFlags() & 0x100) ? true : false);
    }

    // Leveled data
    if (eobjType == NPC__ID && static_cast<TESNPC *>(pobjRef)->GetUsesLeveledTemplate(UINT_MAX))
        arRoot[LEVELED_CREATURE_LEVEL_MODIFIER_JSON_NAME] = Json::Value(pLevCreaModNames[apRef->QExtra().GetLevCreaModifier()]);
    if (TESContainer::ContainerCanHoldType(eobjType)) {
        TESLevItem *pitem = apRef->QExtra().GetLeveledItemBase();
        arRoot[LEVELED_ITEM_BASE_OBJECT_JSON_NAME] = Json::Value(pitem ? pitem->GetFormID() : 0);
    }

    // Location and lock data
    if (eobjType == NPC__ID) {
        BGSLocation *ploc = apRef->QExtra().GetLocation();
        arRoot[PERSISTENCE_LOCATION_JSON_NAME] = Json::Value(ploc ? ploc->GetFormID() : 0);
    } else if (eobjType == DOOR_ID || eobjType == CONT_ID) {
        REFR_LOCK *plock = apRef->GetMyLock();
        arRoot[LOCKED_JSON_NAME] = Json::Value(plock != nullptr);
        unsigned int uival = REFR_LOCK::NumericValueToEnum(plock ? plock->cBaseLevel : 0);
        char cval[MAX_PATH];
        BSsprintf(cval, MAX_PATH, "%u: %s", uival, pLockLevelNames[uival]->String());
        arRoot[LOCK_LEVEL_JSON_NAME] = Json::Value(cval);
        arRoot[LOCK_LEVELED_JSON_NAME] = Json::Value(plock ? plock->QLeveled() : false);
        arRoot[KEY_JSON_NAME] = Json::Value(plock && plock->pKey ? plock->pKey->GetFormID() : 0);
    }
    BGSLocationRefType *plrt = apRef->GetFirstLocationRefType();
    arRoot[LOCATION_REFERENCE_TYPE_JSON_NAME] = Json::Value(plrt ? plrt->GetFormID() : 0);

    // Map marker data
    if (pobjRef == pMapMarker) {
        MapMarkerData *pmmData = apRef->QExtra().GetMapMarkerData();
        arRoot[MAP_MARKER_DATA_JSON_NAME] = Json::Value(pmmData != nullptr);
        arRoot[MAP_MARKER_NAME_JSON_NAME] = Json::Value(pmmData ? pmmData->GetLocationName() : "");
        arRoot[MAP_MARKER_TYPE_JSON_NAME] = Json::Value(pmmData ? MapMarkerDataUtils::pMarkerTypeNamesA[pmmData->GetMarkerType()] : "");
        arRoot[MAP_MARKER_VISIBLE_JSON_NAME] = Json::Value(pmmData ? pmmData->GetVisible() : false);
        arRoot[MAP_MARKER_CAN_TRAVEL_TO_JSON_NAME] = Json::Value(pmmData ? pmmData->GetTravelLoc() : false);
        arRoot[MAP_MARKER_USE_LOC_NAME_JSON_NAME] = Json::Value(pmmData ? pmmData->GetUseLocName() : false);
        arRoot[MAP_MARKER_SHOW_ALL_HIDDEN_JSON_NAME] = Json::Value(pmmData ? pmmData->GetHidden() : false);
    }

    // Multibound data
    if (pobjRef == pBoundMarker) {
        MultiBoundMarkerData *pmmData = apRef->QExtra().GetMultiBoundData();
        if (pmmData) {
            arRoot[MULTIBOUND_HALFEXTENTS_X_JSON_NAME] = Json::Value(pmmData->GetHalfExtents().x);
            arRoot[MULTIBOUND_HALFEXTENTS_Y_JSON_NAME] = Json::Value(pmmData->GetHalfExtents().y);
            arRoot[MULTIBOUND_HALFEXTENTS_Z_JSON_NAME] = Json::Value(pmmData->GetHalfExtents().z);
        }
    }

    // Owner
    if (apRef->GetCanHaveOwner()) {
        TESForm *powner = apRef->GetOwner();
        if (powner && powner->GetFormType() == NPC__ID) {
            arRoot[OWNER_NPC_JSON_NAME] = Json::Value(powner->GetFormID());
            arRoot[OWNER_FACTION_JSON_NAME] = Json::Value(0);
            arRoot[OWNER_REQUIRED_RANK_JSON_NAME] = Json::Value(0);
        } else if (powner && powner->GetFormType() == FACT_ID) {
            arRoot[OWNER_NPC_JSON_NAME] = Json::Value(0);
            arRoot[OWNER_FACTION_JSON_NAME] = Json::Value(powner->GetFormID());
            arRoot[OWNER_REQUIRED_RANK_JSON_NAME] = Json::Value(apRef->QExtra().GetRank());
        } else {
            arRoot[OWNER_NPC_JSON_NAME] = Json::Value(0);
            arRoot[OWNER_FACTION_JSON_NAME] = Json::Value(0);
            arRoot[OWNER_REQUIRED_RANK_JSON_NAME] = Json::Value(0);
        }
    }

    // Patrol data
    if (apRef->IsFurniture() || pobjRef == pXMarker || pobjRef->IsHeadingMarker() || pobjRef->GetFormType() == IDLM_ID) {
        PatrolRefData *pdata = apRef->QExtra().GetPatrolRefData();
        arRoot[PATROL_DATA_JSON_NAME] = Json::Value(pdata != nullptr);
        arRoot[PATROL_IDLE_TIME_JSON_NAME] = Json::Value(pdata ? pdata->GetTimeAtRef() : 0.0f);
    }

    // Projected decal and radio data
    if (eobjType == TXST_ID) {
        arRoot[PROJECTED_DECAL_WIDTH_JSON_NAME] = Json::Value(apRef->QExtra().GetProjectedDecalWidthScale());
        arRoot[PROJECTED_DECAL_HEIGHT_JSON_NAME] = Json::Value(apRef->QExtra().GetProjectedDecalHeightScale());
    } else if (eobjType == ACTI_ID) {
        RADIO_DATA *pradioData = apRef->QExtra().GetRadioData();
        arRoot[RADIO_STATION_JSON_NAME] = Json::Value(pradioData ? pradioData->fRadioStation : 0.0f);
        arRoot[RADIO_IGNORES_DISTANCE_CHECKS_JSON_NAME] = Json::Value(pradioData ? pradioData->bIgnoreDistanceCheck : false);
        arRoot[RADIO_MIN_WEAK_DISTANCE_JSON_NAME] = Json::Value(pradioData ? pradioData->fMinWeakSignalRange : 0.0f);
        arRoot[RADIO_MAX_WEAK_DISTANCE_JSON_NAME] = Json::Value(pradioData ? pradioData->fMaxWeakSignalRange : 0.0f);
    }

    // Room data
    if (pobjRef == pRoomMarker) {
        TESImageSpace *pris = apRef->QExtra().GetRoomImageSpace();
        arRoot[ROOM_IMAGE_SPACE_JSON_NAME] = Json::Value(pris ? pris->GetFormID() : 0);
        BGSLightingTemplate *prlt = apRef->QExtra().GetRoomLightingTemplate();
        arRoot[ROOM_LIGHTING_TEMPLATE_JSON_NAME] = Json::Value(prlt ? prlt->GetFormID() : 0);
    }

    // Spline data
    if (apRef->IsSpline()) {
        float fthickness = 0.0f;
        float fslack = 0.0f;
        bool bEndDetached = false;
        apRef->QExtra().GetBendableSplineInfo(&fthickness, &fslack, nullptr, &bEndDetached);
        arRoot[SPLINE_THICKNESS_JSON_NAME] = Json::Value(fthickness);
        arRoot[SPLINE_SLACK_JSON_NAME] = Json::Value(fslack);
        arRoot[SPLINE_DETACHED_END_JSON_NAME] = Json::Value(bEndDetached);
    }

    // Teleport
    if (eobjType == DOOR_ID) {
        if (static_cast<TESObjectDOOR *>(pobjRef)->IsRandomDoor()) {
            TESObjectREFR *pmarker = apRef->QExtra().GetRandomTeleportMarker();
            arRoot[RANDOM_MARKER_JSON_NAME] = Json::Value(pmarker ? pmarker->GetFormID() : 0);
        } else {
            DoorTeleportData *pteleportData = apRef->GetTeleport();
            arRoot[TELEPORT_DATA_JSON_NAME] = Json::Value(pteleportData != nullptr);
            NiPointer<TESObjectREFR> splinkedDoor;
            if (pteleportData)
                pteleportData->GetLinkedDoorPtr(splinkedDoor);
            arRoot[LINKED_DOOR_JSON_NAME] = Json::Value(splinkedDoor ? splinkedDoor->GetFormID() : 0);
            arRoot[NO_ALARM_JSON_NAME] = Json::Value(pteleportData ? pteleportData->GetNoAlarm() : false);
            BGSMessage *ptm = apRef->QExtra().GetTeleportNameMessage();
            arRoot[TELEPORT_LOC_NAME_JSON_NAME] = Json::Value(ptm ? ptm->GetFormID() : 0);
        }
    }

    // Water current
    if (apRef->IsCurrentRecipient() || pobjRef == pWaterCurrentZoneMarker) {
        NiPoint3 klinearVelocity = NiPoint3::ZERO;
        apRef->QExtra().GetWaterCurrentLinearVelocity(klinearVelocity);
        NiPoint3 kangularVelocity = NiPoint3::ZERO;
        apRef->QExtra().GetWaterCurrentAngularVelocity(kangularVelocity);
        arRoot[WATER_CURRENT_LINEARX_JSON_NAME] = Json::Value(klinearVelocity.x);
        arRoot[WATER_CURRENT_LINEARY_JSON_NAME] = Json::Value(klinearVelocity.y);
        arRoot[WATER_CURRENT_LINEARZ_JSON_NAME] = Json::Value(klinearVelocity.z);
        arRoot[WATER_CURRENT_ANGULARX_JSON_NAME] = Json::Value(kangularVelocity.x);
        arRoot[WATER_CURRENT_ANGULARY_JSON_NAME] = Json::Value(kangularVelocity.y);
        arRoot[WATER_CURRENT_ANGULARZ_JSON_NAME] = Json::Value(kangularVelocity.z);
    }

    // Associated references
    NiPointer<TESObjectREFR> spattach;
    apRef->QExtra().GetAttachRef(spattach);
    arRoot[ATTACH_REFERENCE_JSON_NAME] = Json::Value(spattach ? spattach->GetFormID() : 0);

    TESObjectREFRPtr spparent(apRef->QExtra().GetEnableStateParent());
    arRoot[ENABLE_STATE_PARENT_JSON_NAME] = Json::Value(spparent ? spparent->GetFormID() : 0);
    ExtraEnableStateParent *pextraParent = static_cast<ExtraEnableStateParent *>(apRef->GetExtraData(EXTRA_ENABLESTATEPARENT));
    arRoot[ENABLE_STATE_OPPOSITE_JSON_NAME] = Json::Value(pextraParent ? pextraParent->IsInverse() : false);

    TESObjectREFR *plr = apRef->QExtra().GetLinkedRef(nullptr, true);
    arRoot[LINKED_REFERENCE_JSON_NAME] = Json::Value(plr ? plr->GetFormID() : 0);

    unsigned int uiindex = 0;
    apRef->QExtra().ForEachLinkedRef([&](BGSKeyword *apKeyword, TESObjectREFR *apLinkedRef) -> BSContainer::ForEachResult {
        if (apKeyword && apLinkedRef) {
            arRoot[KEYWORD_LINKED_REFERENCES_JSON_NAME][uiindex][BGSJSONUtil::TUPLE_FIRST_JSON_NAME] = Json::Value(apKeyword->GetFormID());
            arRoot[KEYWORD_LINKED_REFERENCES_JSON_NAME][uiindex++][BGSJSONUtil::TUPLE_SECOND_JSON_NAME] =
                Json::Value(apLinkedRef->GetFormID());
        }
        return BSContainer::Continue;
    });
    if (arRoot[KEYWORD_LINKED_REFERENCES_JSON_NAME].size() == 0) {
        arRoot[KEYWORD_LINKED_REFERENCES_JSON_NAME][uiindex][BGSJSONUtil::TUPLE_FIRST_JSON_NAME] = Json::Value(0u);
        arRoot[KEYWORD_LINKED_REFERENCES_JSON_NAME][uiindex][BGSJSONUtil::TUPLE_SECOND_JSON_NAME] = Json::Value(0u);
    }

    uiindex = 0;
    BSSimpleList<REF_ACTIVATE_DATA *> *plist = apRef->QExtra().GetActivateParentList();
    if (plist && plist->GetItem()) {
        while (plist && plist->GetItem()) {
            REF_ACTIVATE_DATA *pdata = plist->GetItem();
            TESObjectREFRPtr spref(pdata->hActivateRef);
            arRoot[ACTIVATE_PARENTS_JSON_NAME][uiindex][BGSJSONUtil::TUPLE_FIRST_JSON_NAME] = Json::Value(spref ? spref->GetFormID() : 0);
            arRoot[ACTIVATE_PARENTS_JSON_NAME][uiindex++][BGSJSONUtil::TUPLE_SECOND_JSON_NAME] = Json::Value(pdata->fActivateDelay);
            plist = plist->GetNext();
        }
    } else {
        arRoot[ACTIVATE_PARENTS_JSON_NAME][uiindex][BGSJSONUtil::TUPLE_FIRST_JSON_NAME] = Json::Value(0u);
        arRoot[ACTIVATE_PARENTS_JSON_NAME][uiindex][BGSJSONUtil::TUPLE_SECOND_JSON_NAME] = Json::Value(0.0f);
    }
    arRoot[ACTIVATE_PARENT_ONLY_JSON_NAME] = Json::Value(apRef->QExtra().IsActivateParentOnly());

    TESObjectREFR *pmb = apRef->GetMultiBoundRef();
    arRoot[MULTIBOUND_REF_JSON_NAME] = Json::Value(pmb ? pmb->GetFormID() : 0);
    if (TESContainer::ContainerCanHoldType(eobjType)) {
        TESObjectREFRPtr spspawnCont(apRef->GetSpawnContainer());
        arRoot[SPAWN_CONTAINER_JSON_NAME] = Json::Value(spspawnCont ? spspawnCont->GetFormID() : 0);
    }
    if (eobjType == SOUN_ID) {
        TESObjectREFRPtr spacousticParent(apRef->GetAcousticParent());
        arRoot[ACOUSTIC_PARENT_JSON_NAME] = Json::Value(spacousticParent ? spacousticParent->GetFormID() : 0);
    }

    arRoot[COMMENTS_JSON_NAME] = Json::Value(apRef->GetComments());
    arRoot[MATERIAL_COUNT_JSON_NAME] = Json::Value(apRef->Get3D() ? BGSModelMaterialSwap::CountMaterials(apRef->Get3D()) : 0);
}

void TESObjectREFR_MetaData(Json::Value &arRoot) {
    Json::Value wip;

    arRoot[BASE_OBJECT_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoundObjectType(wip),
            "Base Object", "The reference's base object"), GROUP_BASE_DATA_NAME);
    wip.clear();

    arRoot[LAYER_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, LAYR_ID),
            "Layer", "The layer the reference is in"), GROUP_BASE_DATA_NAME);
    wip.clear();

    arRoot[ENCOUNTER_ZONE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, ECZN_ID),
            "Encounter Zone", "The reference's encounter zone"), GROUP_BASE_DATA_NAME);
    wip.clear();

    arRoot[COMMENTS_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateStringType(wip),
            "Comments", "Comments associated with this reference"), GROUP_BASE_DATA_NAME);
    wip.clear();

    arRoot[MATERIAL_COUNT_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateUnsignedIntType(wip),
            "Num. Materials", "Number of materials this reference uses"), GROUP_BASE_DATA_NAME);
    wip.clear();

    arRoot[TURN_OFF_FIRE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Turn Off Fire", "Todo because I don't know what this means"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[INITIALLY_DISABLED_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Initially Disabled", "True if this reference is initially disabled"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[HIDDEN_FROM_LOCAL_MAP_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Hidden From Local Map", "True if this reference is hidden from the local map"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[INACCESSIBLE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Inaccessible", "True if this reference is inaccessible"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[OPEN_BY_DEFAULT_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Open by Default", "True if this reference is open by default"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[MOTION_BLUR_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Motion Blur", "True if this reference has motion blur"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[STARTS_DEAD_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Starts Dead", "True if this reference starts dead"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[STARTS_UNCONSCIOUS_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Starts Unconscious", "True if this reference starts unconscious"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[RESPAWNS_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip), "Respawn", "True if this reference respawns"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[REFLECTED_BY_AUTOWATER_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Reflected by Autowater", "True if this reference is reflected by autowater"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[IGNORED_BY_SANDBOX_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Ignored by Sandbox", "True if this reference should be ignored by sandbox packages"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[IS_FULL_LOD_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Is Full LOD", "True if this reference has full LOD"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[DONT_HAVOK_SETTLE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Don't Havok Settle", "True if this reference should not be subject to havok settling"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[GROUND_PIECE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Is Ground Piece", "True if this reference is a ground piece"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[LOD_RESPECTS_ENABLE_STATE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "LOD Respects Enable State", "True if this reference's LOD respects the enable state"), GROUP_FLAGS_NAME);
    wip.clear();

    arRoot[POSX_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Pos X", "X location of the reference"), GROUP_3D_DATA_NAME);
    wip.clear();

    arRoot[POSY_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Pos Y", "Y location of the reference"), GROUP_3D_DATA_NAME);
    wip.clear();

    arRoot[POSZ_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Pos Z", "Z location of the reference"), GROUP_3D_DATA_NAME);
    wip.clear();

    arRoot[ROTX_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Rot X", "X rotation of the reference"), GROUP_3D_DATA_NAME);
    wip.clear();

    arRoot[ROTY_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Rot Y", "Y rotation of the reference"), GROUP_3D_DATA_NAME);
    wip.clear();

    arRoot[ROTZ_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Rot Z", "Z rotation of the reference"), GROUP_3D_DATA_NAME);
    wip.clear();

    arRoot[SCALE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Scale", "The reference's scale"), GROUP_3D_DATA_NAME);
    wip.clear();

    arRoot[TEST_RADIUS_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Test radius", "The reference's test radius"), GROUP_3D_DATA_NAME);
    wip.clear();

    arRoot[PRIMITIVE_COLOR_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateColorType(wip), "Color", "Primitive color"), GROUP_PRIMITIVE_NAME);
    wip.clear();

    arRoot[PRIMITIVE_PLAYER_ACTIVATION_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip), "Player Activate", "Player Activatable"), GROUP_PRIMITIVE_NAME);
    wip.clear();

    arRoot[PRIMITIVE_COLLISION_LAYER_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, COLL_ID),
            "Collision Layer", "Primitive collision layer"), GROUP_PRIMITIVE_NAME);
    wip.clear();

    arRoot[PRIMITIVE_BOUNDS_X_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Bound X", "X bound of the primitive"), GROUP_PRIMITIVE_NAME);
    wip.clear();

    arRoot[PRIMITIVE_BOUNDS_Y_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Bound Y", "Y bound of the primitive"), GROUP_PRIMITIVE_NAME);
    wip.clear();

    arRoot[PRIMITIVE_BOUNDS_Z_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Bound Z", "Z bound of the primitive"), GROUP_PRIMITIVE_NAME);
    wip.clear();

    arRoot[COUNT_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateUnsignedIntType(wip), "Count", "Reference count data"), GROUP_EXTRA_DATA_NAME);
    wip.clear();

    arRoot[HEALTH_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Health", "Reference health"), GROUP_EXTRA_DATA_NAME);
    wip.clear();

    arRoot[AMMO_COUNT_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateUnsignedIntType(wip),
            "Ammo Count", "Reference ammo count data"), GROUP_EXTRA_DATA_NAME);
    wip.clear();

    arRoot[TIME_LEFT_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Time Left", "Reference time left"), GROUP_EXTRA_DATA_NAME);
    wip.clear();

    arRoot[ALPHA_CUTOFF_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Alpha Cutoff", "Reference alpha cutoff"), GROUP_EXTRA_DATA_NAME);
    wip.clear();

    arRoot[RADIATION_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip),
            "Radiation", "Radiation the reference emits"), GROUP_EXTRA_DATA_NAME);
    wip.clear();

    arRoot[RADIUS_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Radius", "Reference radius"), GROUP_EXTRA_DATA_NAME);
    wip.clear();

    arRoot[HEAD_TRACKING_WEIGHT_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip),
            "Head-tracking Weight", "Reference head-tracking weight"), GROUP_EXTRA_DATA_NAME);
    wip.clear();

    arRoot[FAVOR_COST_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Favor Cost", "Reference favor cost"), GROUP_EXTRA_DATA_NAME);
    wip.clear();

    arRoot[MATERIAL_SWAP_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, MSWP_ID),
            "Material Swap", "Reference material swap"), GROUP_EXTRA_DATA_NAME);
    wip.clear();

    arRoot[SKY_MARKER_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Sky Marker", "True if a reference is a sky marker"), GROUP_EXTRA_DATA_NAME);
    wip.clear();

    arRoot[INTERIOR_LIGHT_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, LIGH_ID),
            "Interior Light", "Interior light emittance source "), GROUP_EMITTANCE_NAME), EXTERIOR_LIGHT_JSON_NAME, true);
    wip.clear();

    arRoot[EXTERIOR_LIGHT_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, REGN_ID),
            "Exterior Light", "Exterior light emittance source "), GROUP_EMITTANCE_NAME), INTERIOR_LIGHT_JSON_NAME, true);
    wip.clear();

    arRoot[FOV_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "FOV", "Light FOV"), GROUP_LIGHT_NAME);
    wip.clear();

    arRoot[FADE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Fade", "Light fade"), GROUP_LIGHT_NAME);
    wip.clear();

    arRoot[NEAR_CLIP_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Near Clip", "Light near clip"), GROUP_LIGHT_NAME);
    wip.clear();

    arRoot[END_DISTANCE_CAP_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "End Distance Cap", "Light end distance cap"), GROUP_LIGHT_NAME);
    wip.clear();

    arRoot[SHADOW_DEPTH_BIAS_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Shadow Depth Bias", "Light shadow depth bias"), GROUP_LIGHT_NAME);
    wip.clear();

    arRoot[DOESNT_LIGHT_LANDSCAPE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Doesn't light landscape", "True if the light doesn't light landscape"), GROUP_LIGHT_NAME);
    wip.clear();

    arRoot[NEVER_FADES_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip), "Never fades", "True if the light never fades"), GROUP_LIGHT_NAME);
    wip.clear();

    arRoot[DOESNT_LIGHT_WATER_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Doesn't light water", "True if the light doesn't light water"), GROUP_LIGHT_NAME);
    wip.clear();

    arRoot[LEVELED_CREATURE_LEVEL_MODIFIER_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateEnumeratedType(wip, pLevCreaModNames, 5),
            "Level Modifier", ""), GROUP_LEVELED_DATA_NAME);
    wip.clear();

    arRoot[LEVELED_ITEM_BASE_OBJECT_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, LVLI_ID), "Base Object", ""), GROUP_LEVELED_DATA_NAME);
    wip.clear();

    arRoot[PERSISTENCE_LOCATION_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip), "Persistence Location", ""), GROUP_LOCATION_ITEM_NAME);
    wip.clear();

    arRoot[LOCKED_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip), "Locked", "Is this reference locked?"), GROUP_LOCK_NAME);
    wip.clear();

    const char *plockLevelNameStringsA[9];
    for (unsigned int i = 0; i < 9; ++i) {
        char *pbuffer = new char[MAX_PATH];
        BSsprintf(pbuffer, MAX_PATH, "%u: %s", i, pLockLevelNames[i]->String());
        plockLevelNameStringsA[i] = pbuffer;
    }
    arRoot[LOCK_LEVEL_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateEnumeratedType(wip, plockLevelNameStringsA, 9), "Lock Level", ""), GROUP_LOCK_NAME);
    wip.clear();

    for (const char *pname : plockLevelNameStringsA)
        delete pname;
    arRoot[LOCK_LEVELED_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip), "Lock Leveled", ""), GROUP_LOCK_NAME), LOCKED_JSON_NAME, false);
    wip.clear();

    arRoot[KEY_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, KEYM_ID), "Key", ""), GROUP_LOCK_NAME), LOCKED_JSON_NAME, false);
    wip.clear();

    arRoot[LOCATION_REFERENCE_TYPE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, LCRT_ID), "Location Ref Type", ""), GROUP_LOCATION_NAME);
    wip.clear();

    arRoot[MAP_MARKER_DATA_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip), "Has Map Marker Data", ""), GROUP_MAP_MARKER_NAME);
    wip.clear();

    arRoot[MAP_MARKER_NAME_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateStringType(wip),
            "Name", ""), GROUP_MAP_MARKER_NAME), MAP_MARKER_DATA_JSON_NAME, false);
    wip.clear();

    arRoot[MAP_MARKER_TYPE_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateEnumeratedType(wip, MapMarkerDataUtils::pMarkerTypeNamesA, MARKER_COUNT_EDITOR),
            "Type", ""), GROUP_MAP_MARKER_NAME), MAP_MARKER_DATA_JSON_NAME, false);
    wip.clear();

    arRoot[MAP_MARKER_VISIBLE_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Visible", ""), GROUP_MAP_MARKER_NAME), MAP_MARKER_DATA_JSON_NAME, false);
    wip.clear();

    arRoot[MAP_MARKER_CAN_TRAVEL_TO_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Is Travel Location", ""), GROUP_MAP_MARKER_NAME), MAP_MARKER_DATA_JSON_NAME, false);
    wip.clear();

    arRoot[MAP_MARKER_USE_LOC_NAME_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Use Location Name", ""), GROUP_MAP_MARKER_NAME), MAP_MARKER_DATA_JSON_NAME, false);
    wip.clear();

    arRoot[MAP_MARKER_SHOW_ALL_HIDDEN_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Hidden", "True if this map marker is hidden even when showing all map markers"), GROUP_MAP_MARKER_NAME), MAP_MARKER_DATA_JSON_NAME, false);
    wip.clear();

    arRoot[MULTIBOUND_HALFEXTENTS_X_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Half-extents X", ""), GROUP_MULTIBOUND_NAME);
    wip.clear();

    arRoot[MULTIBOUND_HALFEXTENTS_Y_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Half-extents Y", ""), GROUP_MULTIBOUND_NAME);
    wip.clear();

    arRoot[MULTIBOUND_HALFEXTENTS_Z_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Half-extents Z", ""), GROUP_MULTIBOUND_NAME);
    wip.clear();

    arRoot[NAVMESH_IMPORT_TYPE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateUnsignedIntType(wip),
            "Import Type", ""), GROUP_NAVMESH_GENERATION_IMPORT_OPTIONS_NAME);
    wip.clear();

    arRoot[OWNER_NPC_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, NPC__ID),
            "Owner Actor", ""), GROUP_OWNER_NAME), OWNER_FACTION_JSON_NAME, true);
    wip.clear();

    arRoot[OWNER_FACTION_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, FACT_ID),
            "Owner Faction", ""), GROUP_OWNER_NAME), OWNER_NPC_JSON_NAME, true);
    wip.clear();

    arRoot[OWNER_REQUIRED_RANK_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateSignedIntType(wip),
            "Required Rank", ""), GROUP_OWNER_NAME), OWNER_FACTION_JSON_NAME, false);
    wip.clear();

    arRoot[PATROL_DATA_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip), "Has Patrol Data", ""), GROUP_PATROL_NAME);
    wip.clear();

    arRoot[PATROL_IDLE_TIME_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Idle Time", ""), GROUP_PATROL_NAME), PATROL_DATA_JSON_NAME, false);
    wip.clear();

    arRoot[PROJECTED_DECAL_WIDTH_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Width", ""), GROUP_PROJECTED_DECAL_NAME);
    wip.clear();

    arRoot[PROJECTED_DECAL_HEIGHT_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Height", ""), GROUP_PROJECTED_DECAL_NAME);
    wip.clear();

    arRoot[RADIO_STATION_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Radio Station", ""), GROUP_RADIO_NAME);
    wip.clear();

    arRoot[RADIO_IGNORES_DISTANCE_CHECKS_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Ignores Distance Check", ""), GROUP_RADIO_NAME);
    wip.clear();

    arRoot[RADIO_MIN_WEAK_DISTANCE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip), "Min Weak Distance", ""), GROUP_RADIO_NAME);
    wip.clear();

    arRoot[RADIO_MAX_WEAK_DISTANCE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Max Weak Distance", ""), GROUP_RADIO_NAME);
    wip.clear();

    arRoot[ROOM_IMAGE_SPACE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, IMGS_ID), "Imagespace", ""), GROUP_ROOM_NAME);
    wip.clear();

    arRoot[ROOM_LIGHTING_TEMPLATE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, LGTM_ID), "Lighting Template", ""), GROUP_ROOM_NAME);
    wip.clear();

    arRoot[SPLINE_THICKNESS_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Thickness", ""), GROUP_SPLINE_NAME);
    wip.clear();

    arRoot[SPLINE_SLACK_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Slack", ""), GROUP_SPLINE_NAME);
    wip.clear();

    arRoot[TELEPORT_DATA_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip), "Has Teleport Data", ""), GROUP_TELEPORT_NAME);
    wip.clear();

    arRoot[LINKED_DOOR_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, REFR_ID),
            "Linked Door", ""), GROUP_TELEPORT_NAME), TELEPORT_DATA_JSON_NAME, false);
    wip.clear();

    arRoot[NO_ALARM_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "No Alarm", ""), GROUP_TELEPORT_NAME), TELEPORT_DATA_JSON_NAME, false);
    wip.clear();

    arRoot[TELEPORT_LOC_NAME_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, MESG_ID),
            "Teleport Loc Name", ""), GROUP_TELEPORT_NAME), TELEPORT_DATA_JSON_NAME, false);
    wip.clear();

    arRoot[RANDOM_MARKER_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, REFR_ID), "Random Teleport Marker", ""), GROUP_TELEPORT_NAME);
    wip.clear();

    arRoot[WATER_CURRENT_LINEARX_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Linear Velocity X", ""), GROUP_WATER_CURRENT_DATA_NAME);
    wip.clear();

    arRoot[WATER_CURRENT_LINEARY_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Linear Velocity Y", ""), GROUP_WATER_CURRENT_DATA_NAME);
    wip.clear();

    arRoot[WATER_CURRENT_LINEARZ_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Linear Velocity Z", ""), GROUP_WATER_CURRENT_DATA_NAME);
    wip.clear();

    arRoot[WATER_CURRENT_ANGULARX_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Angular Velocity X", ""), GROUP_WATER_CURRENT_DATA_NAME);
    wip.clear();

    arRoot[WATER_CURRENT_ANGULARY_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Angular Velocity Y", ""), GROUP_WATER_CURRENT_DATA_NAME);
    wip.clear();

    arRoot[WATER_CURRENT_ANGULARZ_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFloatType(wip), "Angular Velocity Z", ""), GROUP_WATER_CURRENT_DATA_NAME);
    wip.clear();

    arRoot[ATTACH_REFERENCE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, REFR_ID), "Attach Reference", ""), GROUP_ASSOCIATED_REFERENCES_NAME);
    wip.clear();

    arRoot[ENABLE_STATE_PARENT_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, REFR_ID),
            "Enable State Parent", ""), GROUP_ASSOCIATED_REFERENCES_NAME);
    wip.clear();

    arRoot[ENABLE_STATE_OPPOSITE_JSON_NAME] = BGSJSONUtil::AddDependency(BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip),
            "Enable State Opposite", ""), GROUP_ASSOCIATED_REFERENCES_NAME), ENABLE_STATE_PARENT_JSON_NAME, false);
    wip.clear();

    arRoot[LINKED_REFERENCE_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, REFR_ID), "Linked Reference", ""), GROUP_ASSOCIATED_REFERENCES_NAME);
    wip.clear();

    Json::Value first, second;
    BGSJSONUtil::CreateFormType(first, KYWD_ID);
    BGSJSONUtil::CreateFormType(second, REFR_ID);
    arRoot[KEYWORD_LINKED_REFERENCES_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateTupleArrayType(wip, first, second),
            "Keyword Linked References", ""), GROUP_ASSOCIATED_REFERENCES_NAME);
    wip.clear();

    first.clear();
    second.clear();
    BGSJSONUtil::CreateFormType(first, REFR_ID);
    BGSJSONUtil::CreateFloatType(second);
    arRoot[ACTIVATE_PARENTS_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateTupleArrayType(wip, first, second),
            "Activate Parents", ""), GROUP_ASSOCIATED_REFERENCES_NAME);
    wip.clear();

    arRoot[ACTIVATE_PARENT_ONLY_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateBoolType(wip), "Activate Parent Only", ""), GROUP_ASSOCIATED_REFERENCES_NAME);
    wip.clear();

    arRoot[MULTIBOUND_REF_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, REFR_ID), "Multibound Ref", ""), GROUP_ASSOCIATED_REFERENCES_NAME);
    wip.clear();

    arRoot[SPAWN_CONTAINER_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, REFR_ID), "Spawn Container", ""), GROUP_ASSOCIATED_REFERENCES_NAME);
    wip.clear();

    arRoot[ACOUSTIC_PARENT_JSON_NAME] = BGSJSONUtil::AddGroup(
        BGSJSONUtil::AttachHelpData(BGSJSONUtil::CreateFormType(wip, REFR_ID), "Acoustic Parent", ""), GROUP_ASSOCIATED_REFERENCES_NAME);
    wip.clear();

    first.clear();
    second.clear();
}
#endif

}  // namespace TESObjectREFRJSON

void TESObjectREFR::SetBaseActorValue(const ActorValueInfo &arInfo, float afValue) {
    CreateActorValueStorage(*this)->SetBaseActorValue(arInfo, afValue);
    CheckActorValueStorage(arInfo);
    AddChange(-2147483648);
    ActorValueEvents::ActorValueChangedEvent kActorValueChangedEvent(arInfo, this);
    Notify(kActorValueChangedEvent);
}

void TESObjectREFR::ModBaseActorValue(const ActorValueInfo &arInfo, float afDelta) {
    if (afDelta != 0.0f) {
        ActorValueStorage *pCreateActorValueStorage = CreateActorValueStorage(*this);
        pCreateActorValueStorage->SetBaseActorValue(arInfo, pCreateActorValueStorage->GetBaseActorValue(arInfo) + afDelta);
        CheckActorValueStorage(arInfo);
        AddChange(-2147483648);
        ActorValueEvents::ActorValueChangedEvent kActorValueChangedEvent(arInfo, this);
        Notify(kActorValueChangedEvent);
    }
}

float TESObjectREFR::GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo &arInfo) const {
    ExtraActorValueStorage *pExtraData = static_cast<ExtraActorValueStorage *>(QExtra().GetExtraData(EXTRA_ACTOR_VALUE_STORAGE));
    if (pExtraData) {
        ActorValueStorage *pActorValueStorage = &pExtraData->kStorage;
        if (pActorValueStorage) {
            const Modifiers *pModifiers = pActorValueStorage->GetModifiers(arInfo);
            if (pModifiers)
                return pModifiers->fModifiers[aeModifier];
            return 0.0f;
        }
        return 0.0f;
    }
    return 0.0f;
}

bool TESObjectREFR::SetBoneCulled(const BSFixedString &arBoneNameC, bool abCull) {
    BSFixedString kFixedString;
    bool bCullBoneHelper = AnimationUtils::CullBoneHelper(*this, arBoneNameC, abCull, kFixedString);
    if (bCullBoneHelper) {
        if (abCull) {
            QExtra().AddCulledBone(arBoneNameC, kFixedString);
            AddChange(-2147483648);
        } else {
            QExtra().RemoveCulledBone(arBoneNameC);
        }
    }
    return bCullBoneHelper;
}

namespace {

#ifdef BETAVERSION
SettingT<INISettingCollection> bOutputCollectObjectFailure("bOutputCollectObjectFailure:General", false);

void OutputFailReason(const TESObjectREFR &arRef, const char *apReason) {
    BSWARNING(WARN_DEFAULT, "Failed to collect ref\t%s\t%08X\t%s", arRef.GetFormEditorID(), arRef.GetFormID(), apReason);
}
#endif

// Collected objects have no reference of their own any more, so links other than those to a LOD object would be lost.
bool HasSafeLinkData(const ExtraDataList &arExtra) {
    bool bretval = true;
    if (arExtra.HasExtra(EXTRA_LINKED_REF) || arExtra.HasExtra(EXTRA_LINKED_REF_CHILDREN)) {
        BGSKeyword *plodlink = LODLinkDO.QFormT<BGSKeyword>();
        if (plodlink) {
            arExtra.ForEachLinkedRef([&](BGSKeyword *apKey, TESObjectREFR *) -> BSContainer::ForEachResult {
                bretval = apKey == plodlink;
                return bretval ? BSContainer::Continue : BSContainer::Stop;
            });

            if (bretval) {
                ExtraLinkedRefChildren *plinkchildextra = static_cast<ExtraLinkedRefChildren *>(arExtra.GetExtraData(EXTRA_LINKED_REF_CHILDREN));
                if (plinkchildextra) {
                    for (const ExtraLinkedRefChildren::LinkedRefChild &child : plinkchildextra->LinkedChildrenA) {
                        if (child.pKeyword != plodlink) {
                            bretval = false;
                            break;
                        }
                    }
                }
            }
        } else {
            bretval = false;
        }
    }
    return bretval;
}

}  // namespace

bool TESObjectREFR::CanCollectObject() const {
    bool bcollectable = false;
    switch (GetObjectReference()->GetFormType()) {
    case STAT_ID:
    case SCOL_ID:
        if (Get3D() && !GetInitiallyDisabled() && !HasAnimationGraphManager() && !IsSkyStaticRef() && !IsMarker()) {
            bcollectable = !QFormRetainsID() && !GetObjectReference()->QFormRetainsID();
            bcollectable = bcollectable && !QExtra().GetExtraData(EXTRA_OCCLUSION_SHAPE);
            bcollectable = bcollectable && !QExtra().HasExtra(EXTRA_LOCATIONREFTYPE) && !GetBaseLocationRefType();
            bcollectable = bcollectable && HasSafeLinkData(QExtra());
            bcollectable = bcollectable && !QExtra().HasExtra(EXTRA_ENABLESTATEPARENT);
            bcollectable = bcollectable && !QExtra().HasExtra(EXTRA_ATTACH_REF) && !QExtra().HasExtra(EXTRA_ATTACH_REF_CHILDREN);
            bcollectable = bcollectable && !QExtra().HasExtra(EXTRA_EMITTANCE_SOURCE);
            bcollectable = bcollectable && !BGSDestructibleObjectForm::IsDestructible(GetObjectReference());
            bcollectable = bcollectable && !(Workshop::HasRecipe(*this) && Workshop::FindNearestValidWorkshop(*this));
            bcollectable = bcollectable && !TESHavokUtilities::Should3DRagDoll(this, Get3D());

            if (bcollectable) {
                bool bfoundtrishape = false;
                BSVisit::TraverseScenegraphAVObjects(Get3D(), [&](NiAVObject *ap3D) -> BSVisit::BSVisitControl {
                    bcollectable = bcollectable && !ap3D->IsParticlesGeom();
                    bcollectable = bcollectable && !ap3D->IsSwitchNode();
                    bcollectable = bcollectable && !NiIsKindOf(NiBillboardNode, ap3D);
                    bcollectable = bcollectable && !ap3D->GetControllers();

                    BSGeometry *pgeom = ap3D->IsTriShape();
                    if (bcollectable && pgeom) {
                        bfoundtrishape |= true;
                        if (pgeom->QShaderProperty())
                            bcollectable = !CheckTimeControllers(pgeom->QShaderProperty()->GetControllers(), false);
                        if (bcollectable && pgeom->QAlphaProperty())
                            bcollectable = !CheckTimeControllers(pgeom->QAlphaProperty()->GetControllers(), false);
                    }
                    bfoundtrishape = bfoundtrishape || ap3D->IsTriShape();
                    return bcollectable ? BSVisit::Continue : BSVisit::Stop;
                });
                bcollectable = bcollectable && bfoundtrishape;
            }
        }
        break;
    }
    return bcollectable;
}

namespace {

void UpdateLightVisibility(void *apLight, bool abShow) {
    if (!apLight)
        return;
    if (BSPreCulledObjects::QEnabled()) {
        if (static_cast<BSLight *>(apLight)->QOccluded() == abShow) {
            static_cast<BSLight *>(apLight)->ClearRenderPasses();
            static_cast<BSLight *>(apLight)->SetOccluded(!abShow);
        }
    }
}

}  // namespace

bool TESObjectREFR::InvalidatesPreCalcDataForCell(TESObjectCELL *apCell) const {
    if (apCell && ((apCell->GetFormID() ^ GetFormID()) & ~0xFFFFFF) == 0)
        return apCell->IsCombinedObjectRef(*this);
    return false;
}

BGSDefaultObject ActivationBlockedKeywordObject("ActivationBlockedKeywordObject", 4,
    "Activation is blocked if the reference has this keyword.");

bool TESObjectREFR::IsAshPile(const TESForm &arForm) {
    const BGSKeywordForm *pkeys;
    if (arForm.IsReference()) {
        pkeys = BGSKeywordForm::GetFormAsKeywordFormConst(static_cast<const TESObjectREFR &>(arForm).data.pObjectReference);
    } else if (arForm.IsBoundObject())
        pkeys = BGSKeywordForm::GetFormAsKeywordFormConst(&arForm);
    else
        return false;
    if (!pkeys)
        return false;
    return pkeys->HasKeyword(static_cast<const BGSKeyword *>(IsAshPile_DO.QForm()), 0);
}

unsigned int TESObjectREFR::GetGoldAmount() const {
    unsigned int uiamount = 0;
    ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        if (TESContainer::IsGold(arItem.QObject())) {
            uiamount = arItem.SumStackCounts();
            eresult = BSContainer::Stop;
        }
        return eresult;
    });
    return uiamount;
}

TESObjectREFR *TESObjectREFR::GetWorldLocationMarkerRef() const {
    TESObjectREFR *pworldLocMarker = 0;
    if (pParentCell) {
        BGSLocation *pparentLoc = pParentCell->GetLocation();
        if (pparentLoc && pparentLoc->CheckFormFlags(0x800)) {
            NiPointer<TESObjectREFR> spMarker;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pparentLoc->QWorldLocaMarkerRef(), spMarker);
            pworldLocMarker = spMarker;
        }
    }
    return pworldLocMarker;
}

void TESObjectREFR::DisableInputForPlayer(const char *astrDisableReason, unsigned int auiDisableFlags) {
    BSTSmartPointer<BSInputEnableLayer> penableLayer;
    QExtra().GetInputEnableLayer(penableLayer);
    if (!penableLayer) {
        BSInputEnableManager::QInstance().AllocateNewLayer(penableLayer, [&](BSFixedString &arsStringOut) {
            BSStaticStringT<256> buffer;
            buffer.SPrintF("%s on %s (%08X)", astrDisableReason, GetFormEditorID(), GetFormID());
            arsStringOut << buffer;
        });
        if (penableLayer) {
            AddChange(0x80000000);
            QExtra().SetInputEnableLayer(penableLayer);
        }
    }
    if (penableLayer)
        penableLayer->EnableUserEvent(auiDisableFlags, false, UserEvents::SENDER_GAMEPLAY);
}

void TESObjectREFR::ReenableInputForPlayer() {
    BSTSmartPointer<BSInputEnableLayer> penableLayer;
    QExtra().GetInputEnableLayer(penableLayer);
    if (penableLayer) {
        AddChange(0x80000000);
        QExtra().SetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer>());
    }
}
