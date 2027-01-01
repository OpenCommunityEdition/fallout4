#pragma once
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bsmain/bspointerhandle.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/enums.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

class ActiveEffect;
class Actor;
class ActorValueInfo;
class AlchemyItem;
class BGSDecalEmitter;
class BGSEquipIndex;
class BGSHeadPart;
class BGSInventoryItem;
class BGSMaterialSwap;
class BGSPerk;
class BGSTextureSet;
class BSFaceGenPendingHeadData;
class BSFixedString;
class BSGeometry;
class BSPackedTaskQueue;
class BSTempEffect;
class CombatQueuedEvent;
class Crime;
class EffectItem;
class Hazard;
class HitData;
class MagicItem;
class NiAVObject;
class NiColor;
class NiColorA;
class NiNode;
class NiPoint3;
class Projectile;
class QueuedAnimationObject;
class ShaderReferenceEffect;
class SpellItem;
class TESAmmo;
class TESBoundObject;
class TESObjectCELL;
class TESObjectLIGH;
class TESObjectREFR;
class TESObjectWEAP;
class TESTopicInfo;
class TESWeather;
class TESWorldSpace;
class TaskQueueInterface;
class VatsEffectTarget;
class bhkNPCollisionObject;
class bhkWorld;
struct BSPackedTask;
struct DISMEMBER_DATA;
template <class T, class U> class BSPointerHandle;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BGSObjectInstanceT;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSDismember { struct LimbInput; }
namespace MagicUtilities { struct QuickReleaseParameters; }

struct DISMEMBER_DATA {
    int iLimb;
    int iCause;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hKiller;
};

class TaskQueueInterface {
public:
    enum PACKED_TASK_TYPES {
        TASK_EXAMPLE_PRINT_FLOAT,
        TASK_EXAMPLE_PRINT_INT,
        TASK_SKY_EMITTANCE_UPDATE,
        TASK_ATTACH_NODE,
        TASK_DETACH_NODE,
        TASK_SSN_REMOVEOBJECT,
        TASK_ACTOR_CREATEBLOOD,
        TASK_UPDATE_DESTRUCTIBLEOBJECT,
        TASK_KILL_ACTOR,
        TASK_ACTOR_MELEEATTACK,
        TASK_ACTOR_KNOCKEXPLOSION,
        TASK_ACTOR_KNOCKPARALYZE,
        TASK_ACTOR_CLEARKNOCK,
        TASK_ACTOR_GETUP_FROM_KNOCK,
        TASK_ACTOR_HITME,
        TASK_MHE_INSTANTIATE_HIT_EFFECTS,
        TASK_3D_HAVOKADD,
        TASK_3D_HAVOKREMOVE,
        TASK_ATTACH_WEAPON,
        TASK_REMOVE_WEAPON,
        TASK_REPARENT_WEAPON,
        TASK_SET_3D_NULL,
        TASK_UPDATE_3D,
        TASK_ADD_OBSTACLE_DOOR_OPEN,
        TASK_ADD_OBSTACLE_DOOR_CLOSE,
        TASK_CHARACTER_RESET3D,
        TASK_SET_OPEN_STATE,
        TASK_SCRIPT_FUNCTION_CALL,
        TASK_WEAPON_FIRE,
        TASK_ACTOR_SETPOSITION,
        TASK_ACTOR_SETROTATION,
        TASK_3D_HAVOK_CHANGE_MOTION,
        TASK_3D_HAVOK_CHANGE_COL_LAYER,
        TASK_WO_HAVOK_CHANGE_COL_FILTER,
        TASK_3D_HAVOK_CHANGE_COL_LAYER_GROUP,
        TASK_3D_SCALE_DYNAMIC_MASS,
        TASK_WATER_SPLASH_EFFECTS,
        TASK_ADD_RIPPLE,
        TASK_ACTOR_TRIGGERPAIN,
        TASK_ACTOR_APPLYCRITSTAGE,
        TASK_HAVOKMOVE,
        TASK_HAVOKDETACH,
        TASK_ACTOR_MOVECHARCONTROLLER,
        TASK_ACTOR_SET_WORLD_CHARCONTROLLER,
        TASK_HAVOKINIT,
        TASK_DELETE_ACTIVE_EFFECT,
        TASK_DETACH_BIPED_3D,
        TASK_ATTACH_BIPED_AMMO,
        TASK_ATTACH_BIPED_TORCH,
        TASK_REMOVE_PICKEDUP_OBJECT,
        TASK_ATTACH_DETACH_CASTING_AV,
        TASK_REMOVE_ALL_CHILDREN,
        TASK_CLEAR_SHADEREFFECT,
        TASK_FORCE_WEATHER,
        TASK_KILL_HAZARD,
        TASK_INITIALIZE_HAZARD_3D,
        TASK_ATTACH_HAZARD_LIGHT,
        TASK_UPDATE_HAZARD_LIGHT,
        TASK_DETACH_HAZARD_LIGHT,
        TASK_QUEUED_ACTIVE_EFFECT_START,
        TASK_ACTOR_SET_FLY_STATE,
        TASK_QUEUE_REMOVE_DECAL,
        TASK_QUEUE_REMOVE_ALL_DECALS,
        TASK_ADD_DECAL_EMITTER,
        TASK_ATTACH_ENCHANTMENT_VISUALS,
        TASK_MENU_TEXTURE_DEGRADE,
        TASK_SET_RAGDOLL_PHYSICS_WORLD,
        TASK_ADD_RAGDOLL_TO_WORLD,
        TASK_CHANGE_CHARCON_BUMPER_STATE,
        TASK_SHOW_1ST_PERSON,
        TASK_COLLISION_GROUP_CHANGE_FOR_FLY_ACTION_REQUEST,
        TASK_HAVOK_CONSTRAIN_OBJECTS_AND_ADD,
        TASK_ADD_TEMP_EFFECT,
        TASK_REMOVE_TEMP_EFFECT,
        TASK_DISABLE_REFERENCE,
        TASK_KILL_ALL_ACTORS,
        TASK_MOVE_REF_TO_NEW_SPACE,
        TASK_ACTOR_UPDATE_MODEL,
        TASK_DETACH_TEMP_EFFECT,
        TASK_QUEUE_TUTORIAL_MENU,
        TASK_QUEUE_REMOVE_PERK,
        TASK_QUEUE_SEND_SWITCH_RACE_COMPLETE_EVENT,
        TASK_QUEUE_UPDATE_ACTOR_IN_WATER,
        TASK_QUEUE_ACTOR_DISARM,
        TASK_QUEUE_WEAPON_KILL_FORCE,
        TASK_REMOVE_SPELL,
        TASK_DISPEL_SPELL,
        TASK_APPLY_PERK,
        TASK_KILL_HAVOK,
        TASK_CLOTH_SCALE_SKIN_BONES,
        TASK_SWAP_TEXTURES,
        TASK_CULL_PLAYER_GEOMETRY,
        TASK_VATS_EFFECT_HIGHLIGHT,
        TASK_VATS_OCCLUSION_QUERY,
        TASK_VATS_EFFECT_DISABLE,
        TASK_TINT_SCENEGRAPH,
        TASK_ACTORGREETPLAYER,
        TASK_ACTORSTARTCOMBAT,
        TASK_ACTORSTOPCOMBAT,
        TASK_COMBATEVENT,
        TASK_PLAYERPASSTIME,
        TASK_SHOW_PIPBOY,
        TASK_CLOSE_PIPBOY,
        TASK_TOGGLE_PIPBOY_LIGHT,
        TASK_SET_TIME_SLOWDOWN,
        TASK_THROW_LOOKSMENU_PICK,
        TASK_SYNC_POWER_ARMOR_VISUALS,
        TASK_ADD_FOLLOWER,
        TASK_POST_HEAD_LOAD,
        TASK_CALL_FOR_HELP,
        TASK_ADD_ACTIVE_EFFECT,
        TASK_REMOVE_ACTIVE_EFFECT,
        TASK_TRANSFER_ACTIVE_EFFECT,
        TASK_SET_DISPLACEMENT_SPELL,
        TASK_ATTACH_ANIMATION_OBJECT,
        TASK_NON_ACTOR_MAGIC_CASTER_UPDATE,
        TASK_BREAKABLE_PARTICLE_FX,
        TASK_REPLACE_HEAD_PART,
        TASK_REBUILD_BENDABLE_SPLINE,
        TASK_GET_WORKSHOP_BUDGET_COUNTS,
        TASK_ATTACKED_BY,
        TASK_SET_LIGHT_STATE,
        TASK_ADD_OR_REMOVE_LIGHT,
        TASK_PROJECTILE_COMBAT_HIT,
        TASK_APPLY_MATERIAL_SWAP,
        TASK_REPAIR_WORKSHOP_OBJECT,
        TASK_QUICK_RELEASE_MAGIC,
        TASK_PROCESS_WORKSHOP_SWITCH_EVENT,
        TASK_PROCESS_WORKSHOP_DESTRUCT_EVENT,
        TASK_REFILL_SHARED_WORKSHOP_CONTAINER,
        TASK_START_ANIMATED_CAMERA,
        TASK_STOP_INTERACTING_QUICK,
        TASK_ALERT_ACTORS_TO_DOOR_OPEN,
        TASK_EQUIP_ITEM,
        TASK_SET_SWITCHNODE_INDEX,
        TASK_PROJECTILE_3D_LOADED,
        TASK_REMOVE_FROM_SKY_CELL,
        TASK_INVENTORY_ITEM_STACK_UPDATED,
        TASK_TYPE_COUNT,
    };
    bool ProcessQueues(float afBudgetMS, unsigned int auiMaxIterations);
    void FlushQueues();
    void ForceFlushQueues();
    void QueueSkyEmittanceUpdate(NiNode *apNode, NiColor *apEmitColor);
    void QueueScriptFunctionCall(unsigned int aeFunc, TESObjectREFR *apRefObject, ...);
    void QueueWeaponFire(TESObjectWEAP *apWeapon, TESObjectREFR *apRefObject, BGSEquipIndex aEquipIndex, TESAmmo *apAmmo);
    void QueueCellTransformChildTask(NiNode *apNode);
    void QueueNodeAttach(NiAVObject *apChildNode, NiNode *apNewParetNode, bool abFirstAvailable, bool abUpdateProperties);
    void QueueNodeDetach(NiAVObject *apObject);
    void QueueNodeRemoveAllChildren(NiNode *apNode);
    void QueueBiped3DDetach(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner, NiAVObject *apObject,
                            bool abShouldRetarget3D);
    void QueueSSNRemoveObject(NiAVObject *apObject, int aiIndex);
    void QueueActorHitMe(Actor *apTarget, const HitData &arHitData);
    void QueueActorCreateBlood(Actor *apTarget, const HitData &arHitData);
    void QueueMHEInstantiateHitEffects(ActiveEffect *apTarget);
    void QueueActiveEffectStart(ActiveEffect *apActiveEffect);
    void QueueUpdateDestructibleObject(TESObjectREFR *apObject, float afDamage, const ActorValueInfo *apResistance, bool abSelfDamage);
    void QueuePickedUpObjectRemoval(TESObjectREFR *apPickUpRef, bool abDelete);
    void QueueActorKill(Actor *apActor, float afDamage, DISMEMBER_DATA *apDismemberData, bool abSendEvent, bool abRagdollInstant);
    void QueueActorKillAll();
    void QueueActorMeleeAttack(Actor *apActor, BGSEquipIndex aEquipIndex, bool abInCombatAttack);
    void QueueActorKnockParalyze(Actor *apActor, bool abAllowDeadActor);
    void QueueActorKnockExplosion(Actor *apActor, float afLocationX, float afLocationY, float afLocationZ, float afMagnitude);
    void QueueActorClearKnock(Actor *apActor, const bool aQueryMobilityForKnockState);
    void QueueActorUpdateModel(Actor &arActor, unsigned short ausUpdateFlags);
    void QueueActorGreetPlayer(Actor &arActor, TESTopicInfo *apInfo);
    void QueueActorStartCombat(Actor &arActor, Actor &arTarget, bool abPreferredTarget);
    void QueueActorStopCombat(Actor &arActor);
    void QueueCombatEvent(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatQueuedEvent *apQueuedEvent);
    void QueueGetUpFromKnock(Actor &arActor);
    void QueueHavokInit(TESObjectREFR *apRef);
    void QueueHavokAdd(NiAVObject *ap3D, bhkWorld *apWorld, unsigned int auiGroup, BIPED_PART aIgnorePart);
    void QueueHavokRemove(NiAVObject *ap3D);
    void QueueHavokMotionChange(NiAVObject *ap3D, hknpMotionPropertiesId::Preset aeType, bool abForce);
    void QueueHavokCollisionLayerChange(NiAVObject *ap3D, unsigned int auiLayer);
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject *apColObj, unsigned int auiFilter);
    void QueueHavokCollisionLayerGroupChange(NiAVObject *ap3D, COL_LAYER aeLayer, unsigned int aiGroup);
    void QueueHavokScaleDynamicMass(NiAVObject *ap3D, float afScale);
    void QueueHavokMove(TESObjectREFR *apRef);
    void QueueHavokDetach(TESObjectREFR *apRef);
    void QueueHavokCollisionGroupChangeForFlyActionRequest(Actor *apActor, bool abSetting);
    void QueueHavokConstrainObjectsAndAdd(int aiConstraintType, TESObjectREFR *apRefA, TESObjectREFR *apRefB, NiAVObject *apAttachObjectA,
                                          NiAVObject *apAttachObjectB, const NiPoint3 &arLocalOffsetA, const NiPoint3 &arLocalOffsetB,
                                          unsigned int auiOriginalCollisionGroupB, float afDynamicMassScaleB, bool abAdd);
    void QueueCharConBumperState(Actor &arActor, bool abEnable);
    void QueueKillHavok(NiAVObject *ap3D);
    void QueueClothScaleSkinBones(NiAVObject &ar3D, Actor &arActor);
    void QueueAttachEnchantmentVisuals(TESObjectREFR *apRef);
    void QueueAttachAnimationObject(QueuedAnimationObject *apQueuedAnimObj);
    void QueueAttachWeapon(Actor *apActor, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSEquipIndex aEquipIndex);
    void QueueRemoveWeapon(Actor *apActor, TESObjectWEAP *apWeapon, BGSEquipIndex aEquipIndex);
    void QueueReparentWeapon(Actor *apActor, const TESObjectWEAP *apWeapon, BGSEquipIndex aEquipIndex, bool abDrawn);
    void QueueAttachTorch(Actor *apActor, TESObjectLIGH *apTorch, BGSEquipIndex aEquipIndex);
    void QueueAttachAmmo(Actor *apActor, TESAmmo *apAmmo, BGSEquipIndex aEquipIndex);
    void QueueSet3DNull(TESObjectREFR *apRef);
    void QueueUpdate3D(TESObjectREFR *apRef, unsigned int aiFlags);
    void QueueSetSwitchnodeIndex(TESObjectREFR *apRef, unsigned int aIndex);
    void QueueDismemberLimb(const BSDismember::LimbInput &);
    void QueueObstacleDoorOpenClose(TESObjectREFR *apDoorRef, bool abOpen);
    void QueueCharacterReset3D(Actor *apActor, bool abReloadAll, unsigned int auiAdditionalFlags, unsigned int auiExcludeFlags);
    void QueueSetOpenState(TESObjectREFR *apRef, bool abOpen, bool abSnap);
    void QueueActorSetPosition(Actor *apActor, TESObjectCELL *apCell, const NiPoint3 &aLocation, float afHeading, bool abUpdatePitchRoll,
                               bool aUpdate3dPosition);
    void QueueActorSetRotation(Actor &arActor, const NiPoint3 &arRotation);
    void QueueActorSetHavokWeapon(Actor *, bool);
    void QueueWaterSplashEffects(float afSplashingBodySize, const NiPoint3 &aSplashLocation);
    void QueueAddRipple(float afSize, const NiPoint3 &aLocation);
    void QueueActorTriggerPain(Actor *apActor, bool abVoice, bool abBlur);
    void QueueActorApplyCriticalStage(Actor *apActor);
    void QueueActorMoveCharController(Actor *apActor, bool aClearNoSim);
    void QueueActorSetWorldCharController(Actor *apActor, bhkWorld *apWorld);
    void QueueDeleteActiveEffect(ActiveEffect *apEffect);
    void QueueRemoveSpell(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTargetActor, SpellItem *apSpell);
    void QueueDispelSpell(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTargetActor, MagicItem *apSpell);
    void QueueSetDisplacementSpell(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTargetActor, AlchemyItem *apPotion);
    void QueueNonActorMagicCasterUpdate(TESObjectREFR &arCaster, float aDelta);
    void QueueQuickRelease(TESObjectREFR *apCaster, const MagicUtilities::QuickReleaseParameters &arParams);
    void QueueAttachDetachCastingAudioVisuals(Actor *apActor, MagicSystem::CastingSource aeSource, bool abAttach, bool abFresh);
    void QueueClearShaderReferenceEffect(ShaderReferenceEffect *apHitEffect);
    void QueueForceWeather(TESWeather *apWeather, bool abOverride);
    void QueueKillHazard(Hazard *apHazard);
    void QueueInitializeHazard3D(Hazard *apHazard);
    void QueueAttachHazardLight(Hazard *apHazard);
    void QueueUpdateHazardLight(Hazard *apHazard, float aDelta);
    void QueueDetachHazardLight(Hazard *apHazard);
    void QueueActorSetFlyState(Actor *apActor, FLY_STATE aeFlyState);
    void QueueRemoveDecal(unsigned int auiEffectID, bool abPermanent);
    void QueueRemoveAllDecals(bool abSkipPermanent);
    void QueueAddDecalEmitter(BGSDecalEmitter *apEmitter);
    void QueueMenuTextureDegrade(unsigned int auiMaxPriority, unsigned int auiAmountToFree);
    void QueueSetRagdollPhysicsWorld(Actor *apActor, bhkWorld *apWorld);
    void QueueAddRagdollToWorld(Actor *apActor);
    void QueueShow1stPerson(bool abShow1stPerson);
    void QueueAddTempEffect(BSTempEffect *apEffect);
    void QueueRemoveTempEffect(BSTempEffect *apEffect);
    void QueueDetachTempEffect(BSTempEffect *apEffect);
    void QueueDisableReference(TESObjectREFR *apReference);
    void QueueMoveRefToNewSpace(TESObjectREFR *apRef, TESObjectCELL *apCell, TESWorldSpace *apWorld);
    void QueueTutorialMenu(DEFAULT_OBJECT aeMessage);
    void QueueRemovePerk(Actor *apActor, BGSPerk *apPerk, bool abTemporary);
    void QueueApplyPerk(Actor *apOwner, BGSPerk *apPerk, unsigned char acOldRank, unsigned char acNewRank);
    void QueueSendRaceSwitchComplete(Actor *apActor);
    void QueueUpdateActorInWater(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, bool abAdd);
    void QueueActorDisarm(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget,
                          BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahAttacker);
    void QueueWeaponKillForce(const HitData &arHitData);
    void QueueSwapTextures(BSGeometry *apGeom, BGSTextureSet *apTextureSet);
    void QueueCullPlayerGeometry(bool abFirstPerson, bool abCull);
    void QueueVATSEffectHighlight(const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> &arspTarget,
                                  const NiPointer<NiAVObject> &aspOccluder);
    void QueueVATSOcclusionQuery(const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> &arspTarget);
    void QueueVATSEffectDisable();
    void QueueTintScenegraph(NiAVObject *apRoot, const NiColorA &arColor);
    void QueuePlayerPassTime(int aiHours, bool abAllowAutoSave);
    void QueueShowPipboy(DEFAULT_OBJECT aeAnimType);
    void QueueClosePipboy();
    void QueueTogglePipboyLight();
    void QueueSetTimeSlowdown(float afTimeMult, float afPlayerMult);
    void QueueLooksMenuPick();
    void QueueSyncPowerArmorFurnitureVisuals(TESObjectREFR *apFurniture, bool abForceFurnitureUpdate, BGSInventoryItem *apTempItemToAdd,
                                             bool abHideCore, bool abRevealFurniture);
    void QueueAddFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahLeader,
                          BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahFollower, float afIntendedDistance);
    void QueueActorHeadPostLoad(BSFaceGenPendingHeadData *apPendingHeadData);
    void QueueCallForHelp(Actor *apActor, Crime *apCrime);
    void QueueAddActiveEffect(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, ActiveEffect &arEffect);
    void QueueRemoveActiveEffect(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, ActiveEffect &arEffect);
    void QueueTransferActiveEffect(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahFromTarget,
                                   BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahToTarget, ActiveEffect &arEffect);
    void QueueBreakableParticleFX(unsigned int aMaterial, NiNode &arTarget);
    void QueueReplaceHeadPart(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, BGSHeadPart *apOldPart, BGSHeadPart *apNewPart);
    void QueueRebuildBendableSpline(TESObjectREFR &arRef, bool aCreatePhysics, NiAVObject *apChildNode);
    void QueueRepairWorkshopObject(TESObjectREFR &arRef);
    void QueueProcessWorkshopSwitchEvent(TESObjectREFR &arWorkshop, TESObjectREFR &arRef, bool aOpen);
    void QueueProcessWorkshopDestructionEvent(TESObjectREFR &arWorkshop, TESObjectREFR &arRef, bool aDestroyed, bool aRepaired);
    void QueueRefillSharedWorkshopContainer();
    void QueueGetWorkshopBudgetCounts(const unsigned int aDrawsBefore, const unsigned int aTrianglesBefore, const unsigned int aScrapped,
                                      const unsigned int aStored);
    void QueueAttackedBy(Actor &arAttacked, Actor &arAttacker, const BGSObjectInstanceT<TESObjectWEAP> *apWeapon, EffectItem *apEffectItem);
    void QueueSetLightState(TESObjectREFR &arRef, bool abValue);
    void QueueAddOrRemoveLight(TESObjectREFR &arRef, bool aAdd, bool aMagic);
    void QueueProjectileCombatHit(Projectile &arCollider, Actor *apCollidee);
    void QueueApplyMaterialSwap(NiAVObject *apRoot, BGSMaterialSwap *apSwapToApply, float aRemappingIndex, bool aUncullAfter,
                                bool aForceUpgradeAfter);
    void QueueStartAnimatedCamera(const BSFixedString &arPayload, bool abApplyOffsets);
    void QueueStopInteractingQuick(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, bool abInstant, bool abMoveActor);
    void QueueRemoveFromSkyCell(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void QueueAlertActorsToDoorOpen(TESObjectREFR &arRef);
    void QueueEquipItem(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahEquipper, TESBoundObject *apObj, bool abEquipLockState,
                        bool abSilent);
    void QueueProjectile3DLoaded(Projectile *apProjectileRef);
    void QueueInventoryItemStackUpdated(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &ahOwner, TESBoundObject *apObject);
    static void Instantiate(BSPackedTaskQueue &apQueue, BSPackedTaskQueue &apSecondayQueue);
    static void Shutdown();
    static TaskQueueInterface *GetInstance() { return pInstance; }
    static void TaskUnpackFunc(const BSPackedTask &arTask);
    ~TaskQueueInterface();
    static bool QActive() { return bActive; }

    static bool SetActive(bool abActive) {
        bool bWasActive = bActive;
        bActive = abActive;
        return bWasActive;
    }

    static void SetProcessingThread(unsigned int aThreadID) { ThreadID = aThreadID; }
    static unsigned int QProcessingThread() { return ThreadID; }
private:
    TaskQueueInterface(BSPackedTaskQueue &apQueue, BSPackedTaskQueue &apSecondaryQueue);
    TaskQueueInterface();
    BSPackedTaskQueue *GetActiveQueue() { return pActiveQueue; }
    void QueueIfActive(const BSPackedTask &arTask);
    static bool bActive;
    static unsigned int ThreadID;
    static TaskQueueInterface *pInstance;
    BSPackedTaskQueue *pQueue;
    BSPackedTaskQueue *pSecondaryQueue;
    BSPackedTaskQueue *pActiveQueue;
};
