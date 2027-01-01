#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/ai/powerarmor.local.h"
#include "game/misc/mainstatus.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tesmodeldb.h"
#include "shared/formcomponents/bgsbipedobjectform.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace PowerArmor { BGSKeyword *GetBatteryKeyword(); }
namespace PowerArmor { ActorValueInfo *GetBatteryDamageRateValue(); }
namespace PowerArmor { BGSKeyword *GetArmorKeyword(); }
namespace { const ActorValueInfo *GetPowerArmorConditionProtectedByArmor(Actor &arWearer, const TESObjectARMO &arArmor); }
namespace PowerArmor { void SyncFurnitureVisualsToInventory(TESObjectREFR &arFurniture, bool abForce3dUpdate, BGSInventoryItem *apTempItemToAdd, bool abHideCore); }
namespace PowerArmor { BGSKeyword *GetPreventExitTriggerKeyword(); }
namespace PowerArmor { TESRace *GetPowerArmorRace(); }
extern SettingT<GameSettingCollection> fPowerArmorPowerDrainPerActionPoint;
namespace PowerArmor { void DrainPlayerBattery(float afAmountToDrain); }
namespace MainStatus { void RegisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace MainStatus { void UnregisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace PowerArmor { void ResetModLimbConditionActorValues(); }

namespace PowerArmor {

SettingT<INISettingCollection> bPreloadPAEnter("bPreloadPAEnter:GamePlay", true);
SettingT<INISettingCollection> bPreloadPAExit("bPreloadPAExit:GamePlay", true);

}  // namespace PowerArmor

namespace {

LoadWatcher::LoadWatcher() {
    MainStatus::RegisterForStageEvents(this);
}

LoadWatcher::~LoadWatcher() {
    MainStatus::UnregisterForStageEvents(this);
}

BSEventNotifyControl LoadWatcher::ProcessEvent(const MainStatus::StageEvent &arStageEvent,
                                               BSTEventSource<MainStatus::StageEvent> *apTEventSource) {
    if (arStageEvent.QStage() == MainStatus::StageEvent::InitialLoad)
        PowerArmor::ResetModLimbConditionActorValues();
    return Continue;
}

bool CompareObjectFormTypes(TESBoundObject *apObj1, TESBoundObject *apObj2) {
    return apObj1 == apObj2 || (apObj1 && apObj2 && apObj1->GetFormTypeAsChar() == apObj2->GetFormTypeAsChar());
}

bool CompareObjects(TESBoundObject *apObj1, TESBoundObject *apObj2) {
    return apObj1 == apObj2;
}

SettingT<GameSettingCollection> fPowerArmorLimbDamageFactor("fPowerArmorLimbDamageFactor", 0.25f);
SettingT<GameSettingCollection> fPowerArmorLimbDamageBase("fPowerArmorLimbDamageBase", 0.0f);
SettingT<GameSettingCollection> fPowerArmorLimbArmorFactor("fPowerArmorLimbArmorFactor", 1.0f);
SettingT<GameSettingCollection> fPowerArmorLimbArmorBase("fPowerArmorLimbArmorBase", 0.0f);
SettingT<GameSettingCollection> fPowerArmorLimbArmorDmgReductionExp("fPowerArmorLimbArmorDmgReductionExp", 0.5f);
SettingT<GameSettingCollection> fPowerArmorLimbMinDamageReduction("fPowerArmorLimbMinDamageReduction", 0.01f);
SettingT<GameSettingCollection> fPowerArmorLimbMaxDamageReduction("fPowerArmorLimbMaxDamageReduction", 0.85f);

}  // namespace

namespace PowerArmor {

void InitializePowerArmorRaceExtra(Actor &arWearer) {
    TESRace *praceToBecome = GetPowerArmorRace();
    arWearer.QExtra().SetPowerArmorRace(praceToBecome);
}

const ActorValueInfo *GetInternalHeadCondition(Actor &arActor) {
    if (arActor.GetRace()->GetBodyPartData()) {
        BGSBodyPart *pheadPart = arActor.GetRace()->GetBodyPartData()->GetBodyPart(BGSBodyPartDefs::LIMB_HEAD_1);
        if (pheadPart)
            return pheadPart->QActorValue();
    }
    return 0;
}

CheckOutfitKeywordFunctor::CheckOutfitKeywordFunctor(BGSKeyword *apKeyword) : pKeyword(apKeyword), bfound(false) {}

bool CheckOutfitKeywordFunctor::QFoundKeyword() {
    return bfound;
}

EventHandler::EventHandler() : uiUseCount(0) {}

EventHandler::~EventHandler() {}

}  // namespace PowerArmor

void PowerArmor::EventHandler::AddListener() {
    BSAutoLock<BSSpinLock> locker(SpinLock);
    if (!uiUseCount) {
        TESObjectREFR_Events::RegisterForHit(this);
        TESObjectREFR_Events::RegisterForTriggerEnter(this);
        TESObjectREFR_Events::RegisterForTriggerLeave(this);
    }
    ++uiUseCount;
}

BSEventNotifyControl PowerArmor::EventHandler::ProcessEvent(const TESTriggerEnterEvent &arEvent, BSTEventSource<TESTriggerEnterEvent> *) {
    TESObjectREFR *owner = arEvent.hTrigger;
    if (owner && arEvent.hActionRef) {
        if (owner->HasKeyword(PowerArmor::GetPreventExitTriggerKeyword(), 0)) {
            TESObjectREFR *form = arEvent.hActionRef;
            if ((form->GetFormTypeAsChar() == ACHR_ID ? form : 0) && PowerArmor::QActorInPowerArmor(*arEvent.hActionRef->IsActor()))
                arEvent.hActionRef->QExtra().SetCanExitPowerArmor(EXTRA_NONE);
        }
    }
    return Continue;
}

namespace PowerArmor {

bool ReferenceHasBattery(TESObjectREFR &arRef) {
    return arRef.GetKeywordItemCount(GetBatteryKeyword(), NO_FORM, false, 0) != 0;
}

BSPointerHandle<TESObjectREFR> GetArmorFurnitureHandle(const Actor &arWearer) {
    BSPointerHandle<TESObjectREFR> hRef(BSUntypedPointerHandle<21, 5>::hNull);
    arWearer.QExtra().GetPowerArmorHandle(hRef);
    return hRef;
}

void DrainPlayerBattery(float afAmountToDrain) {
    if (pPlayer->GetActorValue(ActorValue::QPOWER_ARMOR_BATTERY()) > 0.0f) {
        ActorValueInfo *pbatteryDrainRate = GetBatteryDamageRateValue();
        if (pbatteryDrainRate)
            afAmountToDrain *= pPlayer->GetActorValue(*pbatteryDrainRate);
        if (afAmountToDrain > 0.0f)
            pPlayer->ModActorValue(AVM_DAMAGE, ActorValue::QPOWER_ARMOR_BATTERY(), -afAmountToDrain);
    }
}

void HandleUnequipArmor(Actor &arWearer, const TESObjectARMO &arArmor) {
    if (arArmor.HasKeyword(GetArmorKeyword(), 0)) {
        const ActorValueInfo *pconditionToModify = GetPowerArmorConditionProtectedByArmor(arWearer, arArmor);
        if (pconditionToModify) {
            arWearer.DeleteModifiers(*pconditionToModify);
            arWearer.SetActorValue(*pconditionToModify, 0.0f);
        }
    }
}

void HandleActionPointsModified(Actor &arWearer, float afOriginalValue, float afDelta) {
    if (arWearer.QIsPlayer() && afOriginalValue > 0.0f && afDelta < 0.0f)
        DrainPlayerBattery(-(fPowerArmorPowerDrainPerActionPoint.uValue.f * afDelta));
}

}  // namespace PowerArmor

namespace {

QueueAddonsFunctor::QueueAddonsFunctor(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> &arQueuedModel, SEX aeSex,
                                       bool abPlayer) : rQueuedModel(arQueuedModel), eSex(aeSex), bPlayer(abPlayer) {}

SetAddonTextureDegradeFunctor::SetAddonTextureDegradeFunctor(SEX aeSex) : eSex(aeSex), bAllResourcesAvailable(true) {}

bool SetAddonTextureDegradeFunctor::QAllResourcesAvailable() {
    return bAllResourcesAvailable;
}

RemoveLeveledExtraFunctor::RemoveLeveledExtraFunctor() {}

}  // namespace

void RemoveLeveledExtraFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().RemoveLevelItemExtra();
}

namespace PowerArmor {

void HandleFurniture3DLoad(TESObjectREFR &arFurniture) {
    SyncFurnitureVisualsToInventory(arFurniture, false, 0, false);
}

}  // namespace PowerArmor

namespace {

void RemoveArmorFromBiped(TESObjectARMO &arArmor, BSTSmartPointer<BipedAnim> &arspBiped) {
    if (!arspBiped.GetPtr())
        return;
    unsigned int i = 0;
    do {
        if (arArmor.FillsBipedSlot(static_cast<BIPED_OBJECT>(i)))
            arspBiped->RemovePart(static_cast<BIPED_OBJECT>(i), true);
        ++i;
    } while (i < 44);
}

}  // namespace
