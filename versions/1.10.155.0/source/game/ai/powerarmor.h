#pragma once
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/enums.h"
#include "shared/misc/powerarmor_shared.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/objects/bgsmod_object.h"

class Actor;
class ActorValueInfo;
class BGSBodyPart;
class BGSConstructibleObject;
class BGSInventoryItem;
class BGSKeyword;
class BGSPerk;
class BGSSoundCategorySnapshot;
class BGSSoundDescriptorForm;
class ExtraDataList;
class TESAmmo;
class TESBoundObject;
class TESCombatStyle;
class TESForm;
class TESFurniture;
class TESObjectARMO;
class TESObjectLIGH;
class TESObjectREFR;
class TESObjectWEAP;
class TESRace;
struct QueueData;

namespace PowerArmor {

bool OccupiedFurnitureIsPowerArmor(Actor &arActor);
bool ReferenceHasBattery(TESObjectREFR &arRef);
bool IsPowerArmorBattery(const TESBoundObject *apItemData);
BSPointerHandle<TESObjectREFR> GetArmorFurnitureHandle(const Actor &arWearer);
TESObjectARMO *GetPowerArmorArmorObject(Actor &arForActor, bool abIgnoreInArmor);
BGSBodyPart *GetInternalBodyPartForDamage(Actor *apActor, BGSBodyPart *apBodyPart);
const ActorValueInfo *GetInternalHeadCondition(Actor &arActor);
void DrainPlayerBattery(float afAmountToDrain);
void ReEquipArmor(Actor &arWearer);
void FireFusionCore(Actor &arWearer);
void HandleAddWornItem(Actor &arWearer, const TESObjectARMO &arArmor, const ExtraDataList &arExtra);
void HandleActionPointsModified(Actor &arWearer, float afOriginalValue, float afDelta);
void HandleAddInventoryItem(Actor &arWearer, TESBoundObject *apObj, BSTSmartPointer<const ExtraDataList> aspExtra);
void HandleItemTransfer(TESObjectREFR &arArmorFurniture, TESBoundObject &arItem, bool abFromContainer, BSTSmartPointer<const ExtraDataList> aspItemExtra);
void HandleUnequipArmor(Actor &arWearer, const TESObjectARMO &arArmor);
void HandleKill(Actor &arWearer);
void HandleLeaveHigh(Actor &arWearer, PROCESS_TYPE aNewProcessType);
bool QActorInPowerArmor(const Actor &arActor);
NiPoint3A GetExitLocation(const Actor &arActor);
bool IsExitLocationClear(const Actor &arActor, TESObjectREFR **appHitRefrOut);
bool IsLimbCoveredByPowerArmor(const Actor &arActor, const BGSBodyPartDefs::LIMB_ENUM &arLimb);
void InitiatePowerArmorEnter(Actor &arWearer, TESObjectREFR &arArmorFurniture, bool abInstant);
void SwitchToPowerArmor(Actor &arWearer, TESObjectREFR *apArmorFurniture, bool abFromFurnitureEnter);
void FinalizePowerArmorExit(Actor &arWearer);
void PlaySoundAtPlayer(BGSSoundDescriptorForm &arSoundDescriptor);
void PreloadSwitchFromPowerArmor(Actor &arWearer, TESObjectREFR &arArmorFurniture);
void ResetActorInPowerArmor(Actor &arWearer, bool abRemoveItems);
void AddRemoveBatteryMod(Actor &arWearer, bool abAdd);
void SwitchFromPowerArmorFurnitureLoaded(Actor &arWearer, PROCESS_TYPE aProcessTypeOverride);
void SwitchFromPowerArmorActorLoaded(Actor &arWearer, PROCESS_TYPE aProcessTypeOverride);
void SwitchFromPowerArmorStart(Actor &arWearer);
void QueueFurnitureVisualsSync(TESObjectREFR &arFurniture, QueueData &arQueueData);
void HandleFurniture3DLoad(TESObjectREFR &arFurniture);
void SyncFurnitureVisualsToInventory(TESObjectREFR &arFurniture, bool abForce3dUpdate, BGSInventoryItem *apTempItemToAdd, bool abHideCore);
unsigned char GetMobilityCrippled(const Actor &arWearer);
void BatteryModifiedCallback(Actor *apActor, const ActorValueInfo &, float afOriginalValue, float afDelta, Actor *);
void LoadGame(Actor &arWearer);
void Update(Actor &arWearer, float afDelta);
void ResetModLimbConditionActorValues();
void InitializePowerArmorRaceExtra(Actor &arWearer);
TESForm *GetFirstRequiredItem(BGSConstructibleObject &arConstructObject);
TESBoundObject *GetItemRequiredToConstructMod(const BGSMod::Attachment::Mod &arMod);
TESBoundObject *GetBatteryObject(TESObjectREFR &arArmorFurniture);
void RestoreBattery(Actor &arWearer, float afDelta);
const ExtraDataList *GetInventoryObjectFirstStackExtra(TESObjectREFR &arRef, TESBoundObject &arObject);
void RepositionFurnitureOnExit(Actor &arWearer, TESObjectREFR &arFurniture);
void DoActorToFurnitureSwap(Actor &arWearer, TESObjectREFR &arFurniture, PROCESS_TYPE aProcessTypeOverride);
void InitializeBatteryValue(Actor &arActor, TESObjectREFR *apArmorFurniture);
void ApplyDamageToBatteryItem(TESObjectREFR &arArmorFurniture, float afBatteryHealth);

// The default objects.
BGSKeyword *GetLinkedFurnitureKeyword();
BGSKeyword *GetBatteryKeyword();
BGSKeyword *GetFurnitureKeyword();
BGSKeyword *GetPipboyLightOverrideKeyword();
BGSKeyword *GetArmorKeyword();
BGSKeyword *GetFrameKeyword();
BGSKeyword *GetPreventCoreStealingKeyword();
BGSKeyword *GetPreventArmorDamageKeyword();
BGSKeyword *GetPreventExitTriggerKeyword();
BGSSoundDescriptorForm *GetCoreEjectCountdownStartSound();
BGSSoundDescriptorForm *GetCoreEjectCountdownSound();
BGSSoundDescriptorForm *GetCoreEjectSound();
BGSSoundDescriptorForm *GetPowerDownSoundSound();
BGSSoundDescriptorForm *GetBatteryCriticalSound();
BGSSoundDescriptorForm *GetBatteryRechargeSound();
BGSSoundDescriptorForm *GetBatteryDrainSound();
BGSSoundDescriptorForm *GetBatteryMaximumSound();
BGSSoundDescriptorForm *GetBatteryDepletedSound();
BGSSoundDescriptorForm *GetInteriorHumSound();
BGSSoundDescriptorForm *GetBatteryAutoLoadSound();
TESRace *GetPowerArmorRace();
TESObjectLIGH *GetPipboyLightOverride();
TESObjectARMO *GetDefaultFrame();
TESFurniture *GetDefaultFrameFurniture();
ActorValueInfo *GetBatteryDamageRateValue();
TESCombatStyle *GetCombatStyle();
TESAmmo *GetDefaultBatteryObject();
BGSSoundCategorySnapshot *GetInteriorSoundCategorySnapshot();
BGSPerk *GetFusionCoreLaunchPerk();
TESObjectWEAP *GetFusionCoreLaunchWeapon();

extern SettingT<INISettingCollection> bPreloadPAEnter;
extern SettingT<INISettingCollection> bPreloadPAExit;
extern SettingT<GameSettingCollection> fNewBatteryCapacity;
extern SettingT<GameSettingCollection> fPowerArmorNPCArmorDamageMultiplier;
extern SettingT<GameSettingCollection> fPowerArmorPCArmorDamageMultiplier;
extern SettingT<GameSettingCollection> fWorkbenchMaxPowerArmorDistance;

}  // namespace PowerArmor
