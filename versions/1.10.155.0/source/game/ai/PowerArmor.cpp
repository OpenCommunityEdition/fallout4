#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.inl"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsutilities.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/imagespaceeffectmodmenu.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/playercharacter.h"
#include "game/ai/playerregionstate.h"
#include "game/ai/powerarmor.h"
#include "game/ai/powerarmor.local.h"
#include "game/ai/processlists.h"
#include "game/interface/uimessagedata.h"
#include "game/misc/mainstatus.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedefs.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesmodeldb.h"
#include "shared/formcomponents/bgsbipedobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/teshealthform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/magic/alchemyitem.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/teslevitem.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarma.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace MainStatus { void RegisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace MainStatus { void UnregisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace PowerArmor { void ResetModLimbConditionActorValues(); }
extern const ActorValueInfo *pModLimbConditionActorValuesA[6];
extern SettingT<GameSettingCollection> fPowerArmorLimbArmorFactor;
extern SettingT<GameSettingCollection> fPowerArmorLimbArmorBase;
extern SettingT<GameSettingCollection> fPowerArmorLimbDamageFactor;
extern SettingT<GameSettingCollection> fPowerArmorLimbDamageBase;
extern SettingT<GameSettingCollection> fPowerArmorLimbArmorDmgReductionExp;
extern SettingT<GameSettingCollection> fPowerArmorLimbMinDamageReduction;
extern SettingT<GameSettingCollection> fPowerArmorLimbMaxDamageReduction;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorPtr;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
namespace TESObjectREFR_Events { void SendLimbCrippleEvent(const ActorValueInfo &arActorValue, bool abCrippled, NiPointer<TESObjectREFR> ahCrippledActor, bool abSubsegment); }
namespace UIUtils { void PlayMenuSound(const char *apSoundNameA); }
namespace UIUtils { void PlayMenuSound(const BGSSoundDescriptorForm *apSoundForm, bool abOverrideToUIOutputModel); }
extern SettingT<INISettingCollection> fPowerArmorCriticalDamagePercent;
BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon(TESForm *apActorForm);
extern TESObjectWEAP *pDefaultUnarmedWeapon;
namespace InteractionUtils { bool GetFurnitureExitPosition(const TESObjectREFR &arInteractingRef, const TESRace &arInteractingRace, SEX aInteractingSex, bool abForPlayer, TESObjectREFR &arInteractionRef, NiPoint3 &arPositionOUT); }
namespace InteractionUtils { bool GetFurnitureExitPosition(const TESObjectREFR &arInteractingRef, const TESRace &arInteractingRace, SEX aInteractingSex, bool abForPlayer, TESFurniture &arFurniture, NiPoint3 &arPositionOUT); }
extern SettingT<INISettingCollection> bEnableBorderRegion;
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
extern SettingT<GameSettingCollection> fAutoDoorActivateDistance;
namespace InteractionUtils { bool SphereCast(const NiPoint3 &arStartNiPtC, const NiPoint3 &arEndNiPtC, const bool abForEntryC, const TESObjectREFR &arInteractionRefC, const float afActorDiameter, const float afActorHeight, bool abCollideWithPlayer, TESObjectREFR * *appHitRefrOut, bool abFullLengthCast); }
namespace BGSMod { void DetachParentsAddedByNode(NiPointer<NiAVObject> &arspNode, NiNode &arRoot); }
namespace FusionCoreEjected { void NotifyOfFusionCoreEjected(); }
extern SettingT<GameSettingCollection> fPowerArmorPowerDrainPerActionPoint;
namespace PreloadPowerArmor { void NotifyOfPreloadPowerArmor(); }
unsigned int GetDesiredDegradeLevel(const NiPoint3 &arLocation, float afAdditionalRadius);
namespace BSModelDB { BSResource::ErrorCode Demand(const char *apNameText, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &arResult, const BSModelDB::DBTraits::ArgsType &arArgs); }
namespace BSModelDB { BSResource::ErrorCode Demand(const char *apNameText, NiPointer<NiNode> &arResult, const BSModelDB::DBTraits::ArgsType &arArgs); }
namespace ExitPowerArmor { void NotifyOfExitPowerArmor(); }
namespace SendHUDMessage { void SetPowerArmorMode(bool abInPowerArmor); }
namespace BSPrecomputedVisibility { void EnableCameraZShift(bool abEnable); }
#undef BS_FILE
#define BS_FILE "AI\\PowerArmor.cpp"
extern SettingT<GameSettingCollection> fAPRestoredOnPowerArmorExit;
extern SettingT<GameSettingCollection> fPowerArmorPowerDrainPerSecondRunning;
namespace FusionCoreConsumed { void NotifyOfFusionCoreConsumed(); }
extern SettingT<GameSettingCollection> fPowerArmorLowBatterySoundThreshold;

namespace PowerArmor {

void ResetModLimbConditionActorValues() {
    pModLimbConditionActorValuesA[0] = &ActorValue::QPOWER_ARMOR_HEAD_CONDITION();
    pModLimbConditionActorValuesA[1] = &ActorValue::QPOWER_ARMOR_TORSO_CONDITION();
    pModLimbConditionActorValuesA[2] = &ActorValue::QPOWER_ARMOR_LEFT_ARM_CONDITION();
    pModLimbConditionActorValuesA[3] = &ActorValue::QPOWER_ARMOR_RIGHT_ARM_CONDITION();
    pModLimbConditionActorValuesA[4] = &ActorValue::QPOWER_ARMOR_LEFT_LEG_CONDITION();
    pModLimbConditionActorValuesA[5] = &ActorValue::QPOWER_ARMOR_RIGHT_LEG_CONDITION();
}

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

LoadWatcher LoadWatcher;

bool CompareObjectFormTypes(TESBoundObject *apObj1, TESBoundObject *apObj2) {
    return apObj1 == apObj2 || (apObj1 && apObj2 && apObj1->GetFormTypeAsChar() == apObj2->GetFormTypeAsChar());
}

bool CompareObjects(TESBoundObject *apObj1, TESBoundObject *apObj2) {
    return apObj1 == apObj2;
}

float GetArmorDamageResistance(const HitData &arHitData, TESObjectARMO &arArmorObj, const TESObjectARMO::InstanceData &arArmorInstance) {
    float ftotalDamageResistance = arArmorObj.GetCalculatedArmorRating(&arArmorInstance);
    arHitData.ForEachDamageType([&](TESForm *apwResistedTypeForm, float) -> BSContainer::ForEachResult {
        bool bfoundMatchingResistance = false;
        arArmorInstance.ForEachDamageType([&](TESForm *apwArmorResistTypeForm, unsigned int auiArmorResistValue) -> BSContainer::ForEachResult {
            if (apwResistedTypeForm == apwArmorResistTypeForm) {
                ftotalDamageResistance += auiArmorResistValue;
                bfoundMatchingResistance = true;
            }
            return bfoundMatchingResistance ? BSContainer::Stop : BSContainer::Continue;
        });
        return BSContainer::Continue;
    });
    return ftotalDamageResistance;
}

SettingT<GameSettingCollection> fPowerArmorLimbDamageFactor("fPowerArmorLimbDamageFactor", 0.25f);
SettingT<GameSettingCollection> fPowerArmorLimbDamageBase("fPowerArmorLimbDamageBase", 0.0f);
SettingT<GameSettingCollection> fPowerArmorLimbArmorFactor("fPowerArmorLimbArmorFactor", 1.0f);
SettingT<GameSettingCollection> fPowerArmorLimbArmorBase("fPowerArmorLimbArmorBase", 0.0f);
SettingT<GameSettingCollection> fPowerArmorLimbArmorDmgReductionExp("fPowerArmorLimbArmorDmgReductionExp", 0.5f);
SettingT<GameSettingCollection> fPowerArmorLimbMinDamageReduction("fPowerArmorLimbMinDamageReduction", 0.01f);
SettingT<GameSettingCollection> fPowerArmorLimbMaxDamageReduction("fPowerArmorLimbMaxDamageReduction", 0.85f);

float CalculateLimbArmorDamage(Actor &arHitActor, const HitData &arHitData, TESObjectARMO &arArmorObj,
                               const TESObjectARMO::InstanceData &arArmorInstance) {
    float ftotalResistance = GetArmorDamageResistance(arHitData, arArmorObj, arArmorInstance) + arHitActor.GetActorValue(ActorValue::QDAMAGE_RESISTANCE());

    float fdenominator = fPowerArmorLimbArmorFactor.Float() * ftotalResistance + fPowerArmorLimbArmorBase.Float();
    if (fdenominator == 0.0f)
        fdenominator = 1.0f;
    float fdamageAvoided = 1.0f - BSPow((fPowerArmorLimbDamageFactor.Float() * arHitData.QTotalDamage() + fPowerArmorLimbDamageBase.Float()) / fdenominator,
                                        fPowerArmorLimbArmorDmgReductionExp.Float());

    float fdamage;
    if (ftotalResistance != 0.0f) {
        BSClamp(fdamageAvoided, fPowerArmorLimbMinDamageReduction.Float(), fPowerArmorLimbMaxDamageReduction.Float());
        fdamage = (1.0f - fdamageAvoided) * arHitData.QTotalDamage();
    } else {
        fdamage = arHitData.QTotalDamage();
    }
    return fdamage;
}

void DamageExternalLimb(Actor &arHitActor, const HitData &arHitData, BGSBodyPart &arExternalBodyPart) {
    BGSBodyPartData *phumanBodyPartData = arHitActor.GetRace()->GetBodyPartData();
    BGSBodyPart *phumanBodyPart = phumanBodyPartData ? phumanBodyPartData->GetBodyPart(arExternalBodyPart.GetPartType()) : nullptr;
    if (phumanBodyPart && phumanBodyPart->QActorValue()) {
        arHitActor.ForEachEquippedItem([&](const BGSInventoryItem &arEquippedItem) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            TESBoundObject *pobject = arEquippedItem.QObject();
            if (pobject && pobject->GetFormType() == ARMO_ID) {
                TESObjectARMO *parmorObj = static_cast<TESObjectARMO *>(pobject);
                if (parmorObj->HasKeyword(PowerArmor::GetArmorKeyword(), nullptr) && parmorObj->Protects(*phumanBodyPart->QActorValue(), false)) {
                    unsigned int uistackcount = 0;
                    arEquippedItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                        BSContainer::ForEachResult eresult = BSContainer::Continue;
                        if (arStack.IsEquipped()) {
                            float farmorDamage = CalculateLimbArmorDamage(arHitActor, arHitData, *parmorObj,
                                *BSBetaDyncast<const TESObjectARMO::InstanceData *>(arStack.QExtra().GetInstanceData()));
                            farmorDamage *= arHitActor.QIsPlayer() ? PowerArmor::fPowerArmorPCArmorDamageMultiplier.Float()
                                                                   : PowerArmor::fPowerArmorNPCArmorDamageMultiplier.Float();
                            const unsigned int uibasehealth = TESHealthForm::GetFormHealth(parmorObj, arStack.QExtra().GetInstanceData());
                            float curHealth = arStack.QExtra().GetHealth(parmorObj);
                            farmorDamage = BSMIN(curHealth, farmorDamage);
                            const float fnewHealthPerc = static_cast<unsigned int>(curHealth - farmorDamage) / static_cast<float>(uibasehealth);
                            BGSInventoryItem::CheckStackIDFunctor findStackFunctor(uistackcount);
                            BGSInventoryItem::SetHealthFunctor setHealthFunctor(fnewHealthPerc);
                            arHitActor.FindAndWriteStackDataForInventoryItem(parmorObj, findStackFunctor, setHealthFunctor, CompareObjects, true);

                            if (arStack.QExtra().IsBroken()) {
                                ActorEquipManager::QInstance().UnequipObject(&arHitActor, parmorObj, 1, nullptr, uistackcount, false, true, false,
                                                                             false, nullptr);
                                if (!arHitActor.IsDead(false)) {
                                    if (arHitActor.CanMove())
                                        arHitActor.Stagger(STAGGER_EXTRA_LARGE,
                                                           static_cast<BGSAction *>(BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_LIMB_CRITICAL)),
                                                           &arHitData);
                                    if (arExternalBodyPart.IsOnCripplePart())
                                        arHitActor.OnCrippleLimb(&arExternalBodyPart);
                                    TESObjectREFR_Events::SendLimbCrippleEvent(*arExternalBodyPart.QActorValue(), true,
                                                                               TESObjectREFRPtr(arHitActor.GetHandle()), false);
                                }
                                if (arHitActor.QIsPlayer())
                                    UIUtils::PlayMenuSound("UIPowerArmorPartStatusDestroyed");
                            } else if (arHitActor.QIsPlayer() && curHealth / uibasehealth > fPowerArmorCriticalDamagePercent.Float() * 0.01f &&
                                       fnewHealthPerc < fPowerArmorCriticalDamagePercent.Float() * 0.01f) {
                                UIUtils::PlayMenuSound("UIPowerArmorPartStatusRed");
                            }

                            if (arExternalBodyPart.QActorValue())
                                arHitActor.SetActorValue(*arExternalBodyPart.QActorValue(), fnewHealthPerc * 100.0f);
                            eresult = BSContainer::Stop;
                        } else {
                            ++uistackcount;
                        }
                        return eresult;
                    });
                    eresult = BSContainer::Stop;
                }
            }
            return eresult;
        });
    } else {
        const ActorValueInfo *plimbCondition = arExternalBodyPart.QActorValue();
        if (plimbCondition && plimbCondition->QType() == ActorValue::CONDITION) {
            float flimbDamage = arHitData.QTargetedLimbDamage();
            const BGSObjectInstanceT<TESObjectWEAP> &rweapon = arHitData.QWeapon();
            ActorPtr spaggressor(arHitData.QAggressor());
            BGSObjectInstance aggressorInstance(spaggressor, nullptr);
            BGSObjectInstance unarmedInstance(spaggressor ? spaggressor->GetUnarmedWeapon() :
                                                            BGSObjectInstanceT<TESObjectWEAP>(pDefaultUnarmedWeapon, nullptr));
            const BGSObjectInstance *pweaponInstance = rweapon.QObject() != nullptr ? &rweapon : &unarmedInstance;
            if (spaggressor) {
                BGSObjectInstance targetInstance(&arHitActor, nullptr);
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_OUTGOING_LIMB_DAMAGE, spaggressor, &targetInstance, pweaponInstance, &flimbDamage);
            }

            float flimbConditionPre = arHitActor.GetActorValue(*plimbCondition);
            if (flimbConditionPre > 0.0f && flimbConditionPre - flimbDamage <= 0.0f) {
                arHitActor.OnCrippleLimb(&arExternalBodyPart);
                TESObjectREFR_Events::SendLimbCrippleEvent(*plimbCondition, true, TESObjectREFRPtr(arHitActor.GetHandle()), false);
            }
            arHitActor.ModActorValue(AVM_DAMAGE, *plimbCondition, -flimbDamage, spaggressor);
        }
    }
}

void TransferWornArmorToFurniture(TESObjectREFR *apArmorFurniture, Actor &arWearer, TESObjectARMO &arPowerArmorObject) {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    BSScrapArray<BSTTuple<TESObjectARMO *, unsigned int> > aarmorToRemove(6);
    arWearer.ForEachEquippedItem([&](const BGSInventoryItem &arEquippedItem) -> BSContainer::ForEachResult {
        TESObjectARMO *parmorObj = static_cast<TESObjectARMO *>(arEquippedItem.QObject());
        if (parmorObj->GetFormType() == ARMO_ID && parmorObj->GetFormID() != arPowerArmorObject.GetFormID()) {
            if (parmorObj->HasKeyword(PowerArmor::GetArmorKeyword(), nullptr)) {
                unsigned int uistackCount = 0;
                arEquippedItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                    bool bequipped = arStack.IsEquipped();
                    if (!bequipped)
                        ++uistackCount;
                    return bequipped ? BSContainer::Stop : BSContainer::Continue;
                });
                aarmorToRemove.Add(BSTTuple<TESObjectARMO *, unsigned int>(parmorObj, uistackCount));
            }
        }
        return BSContainer::Continue;
    });
    aarmorToRemove.ForEach([&](BSTTuple<TESObjectARMO *, unsigned int> &arArmorStackPair) -> BSContainer::ForEachResult {
        ActorEquipManager::QInstance().UnequipObject(&arWearer, arArmorStackPair.First, 1, nullptr, UINT_MAX, false, true, false, false, nullptr);
        TESObjectREFR::RemoveItemData data(arArmorStackPair.First, 1, apArmorFurniture ? IRR_STORE_IN_CONTAINER : IRR_NONE, arArmorStackPair.Second,
                                           nullptr, nullptr, nullptr);
        data.pOtherContainer = apArmorFurniture;
        arWearer.RemoveItem(data);
        return BSContainer::Continue;
    });
}

}  // namespace

namespace PowerArmor {

void InitializePowerArmorRaceExtra(Actor &arWearer) {
    TESRace *praceToBecome = GetPowerArmorRace();
    arWearer.QExtra().SetPowerArmorRace(praceToBecome);
}

TESForm *GetFirstRequiredItem(BGSConstructibleObject &arConstructObject) {
    TESForm *prequiredItem = nullptr;
    BGSTypedFormValuePair::ForEachPair([&](TESForm *apObj, unsigned int) -> BSContainer::ForEachResult {
        prequiredItem = apObj;
        return BSContainer::Stop;
    }, arConstructObject.QRequiredItems());
    return prequiredItem;
}

TESBoundObject *GetItemRequiredToConstructMod(const BGSMod::Attachment::Mod &arMod) {
    TESBoundObject *prequiredBoundObject = nullptr;
    TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
        if (apForm && apForm->GetFormType() == COBJ_ID && !apForm->GetDeleted()) {
            BGSConstructibleObject *pconstructObject = static_cast<BGSConstructibleObject *>(apForm);
            if (pconstructObject->QCreatedItem() && pconstructObject->QCreatedItem()->GetFormID() == arMod.GetFormID()) {
                TESForm *prequiredObject = GetFirstRequiredItem(*pconstructObject);
                if (prequiredObject) {
                    BSASSERT(478, prequiredObject->IsBoundObject(), "The item required to construct a mod is not a bound object");
                    prequiredBoundObject = static_cast<TESBoundObject *>(prequiredObject);
                }
            }
        }
        return prequiredBoundObject ? BSContainer::Stop : BSContainer::Continue;
    });
    return prequiredBoundObject;
}

const ActorValueInfo *GetInternalHeadCondition(Actor &arActor) {
    BGSBodyPart *pheadPart = arActor.GetRace()->GetBodyPartData() ? arActor.GetRace()->GetBodyPartData()->GetBodyPart(BGSBodyPartDefs::LIMB_HEAD_1) : nullptr;
    return pheadPart ? pheadPart->QActorValue() : nullptr;
}

CheckOutfitKeywordFunctor::CheckOutfitKeywordFunctor(BGSKeyword *apKeyword) : pKeyword(apKeyword), bfound(false) {}

BSContainer::ForEachResult CheckOutfitKeywordFunctor::operator()(TESForm *apForm) {
    if (apForm->GetFormType() == ARMO_ID) {
        if (static_cast<TESObjectARMO *>(apForm)->HasKeyword(pKeyword, nullptr))
            bfound = true;
    }
    return bfound ? BSContainer::Stop : BSContainer::Continue;
}

bool CheckOutfitKeywordFunctor::QFoundKeyword() {
    return bfound;
}

TESObjectARMO *GetPowerArmorArmorObject(Actor &arForActor, bool abIgnoreInArmor) {
    TESObjectARMO *preturnArmor = GetDefaultFrame();
    if (!abIgnoreInArmor && QActorInPowerArmor(arForActor)) {
        BSScrapArray<TESForm *> framesA(1);
        arForActor.GetKeywordItemCount(GetFrameKeyword(), ARMO_ID, false, &framesA);
        if (framesA.QSize() > 0)
            preturnArmor = GetFormAsTypeChecked<TESObjectARMO>(framesA[0]);
    } else {
        BSScrapArray<TESObjectARMO *> framesA(5);
        TESDataHandler::QInstance().ForEachFormOfType(ARMO_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
            TESObjectARMO *parmor = static_cast<TESObjectARMO *>(apForm);
            if (parmor->HasKeyword(GetFrameKeyword(), nullptr))
                framesA.Add(parmor);
            return BSContainer::Continue;
        });

        bool bfoundFrame = false;
        framesA.ForEach([&](TESObjectARMO *apFrameArmor) -> BSContainer::ForEachResult {
            apFrameArmor->ForEachKeyword([&](BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
                if (apKeyword != GetFrameKeyword() && arForActor.WornHasKeyword(apKeyword)) {
                    preturnArmor = apFrameArmor;
                    bfoundFrame = true;
                }
                return bfoundFrame ? BSContainer::Stop : BSContainer::Continue;
            });
            return bfoundFrame ? BSContainer::Stop : BSContainer::Continue;
        });

        if (!bfoundFrame && !arForActor.Get3D()) {
            TESNPC *pnpc = arForActor.GetNPC();
            BGSOutfit *poutfit = pnpc ? pnpc->QDefaultOutfit() : nullptr;
            if (poutfit) {
                framesA.ForEach([&](TESObjectARMO *apFrameArmor) -> BSContainer::ForEachResult {
                    apFrameArmor->ForEachKeyword([&](BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
                        CheckOutfitKeywordFunctor func(apKeyword);
                        poutfit->ForEachItem(func);
                        bfoundFrame = func.QFoundKeyword();
                        if (bfoundFrame)
                            preturnArmor = apFrameArmor;
                        return bfoundFrame ? BSContainer::Stop : BSContainer::Continue;
                    });
                    return bfoundFrame ? BSContainer::Stop : BSContainer::Continue;
                });
            }
        }
    }
    return preturnArmor;
}

unsigned char GetMobilityCrippled(const Actor &arWearer) {
    unsigned char bretVal = 0;
    if (arWearer.GetPermanentActorValue(ActorValue::QPOWER_ARMOR_BATTERY()) <= -0.99f)
        bretVal = 1;
    return bretVal;
}

TESBoundObject *GetBatteryObject(TESObjectREFR &arArmorFurniture) {
    TESBoundObject *pretObject = nullptr;
    TESObjectREFR *pcontainerRef = nullptr;
    if (arArmorFurniture.QInventoryList() && !arArmorFurniture.QInventoryList()->QEmpty())
        pcontainerRef = &arArmorFurniture;
    BSScrapArray<TESForm *> batteryList(1);
    if (pcontainerRef) {
        if (pcontainerRef->GetKeywordItemCount(GetBatteryKeyword(), NO_FORM, false, &batteryList))
            pretObject = static_cast<TESBoundObject *>(batteryList[0]);
    }
    return pretObject;
}

void RestoreBattery(Actor &arWearer, float afDelta) {
    bool bdelay = arWearer.UpdateRegenDelay(ActorValue::QPOWER_ARMOR_BATTERY(), afDelta);
    if (arWearer.IsActorValueDamaged(ActorValue::QPOWER_ARMOR_BATTERY()) && !bdelay)
        arWearer.HandleRestoreActorValue(ActorValue::QPOWER_ARMOR_BATTERY(), afDelta);
}

const ExtraDataList *GetInventoryObjectFirstStackExtra(TESObjectREFR &arRef, TESBoundObject &arObject) {
    const ExtraDataList *preturn = nullptr;
    if (arRef.MakeInventoryChanges()) {
        InventoryInterface::Handle hitem(arRef.GetHandle(), &arObject);
        const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(hitem);
        if (pitem)
            preturn = &pitem->QTopStack().QExtra();
    }
    return preturn;
}

void RepositionFurnitureOnExit(Actor &arWearer, TESObjectREFR &arFurniture) {
    NiPoint3 pos(arWearer.GetLocationOnReference());
    arWearer.DisableCollision();
    arFurniture.SetLocationOnReference(pos);
    arFurniture.SetAngleOnReferenceZ(arWearer.GetHeading());
    NiAVObject *p3D = arFurniture.Get3D();
    if (p3D) {
        arFurniture.Update3DPosition(true);
        BSFadeNode *parmorfadenode = p3D->IsTopFadeNode();
        if (parmorfadenode)
            parmorfadenode->TurnFadeNodeOn();
    }
    if (arFurniture.GetParentCell() != arWearer.GetParentCell())
        TESObjectREFR::MoveRefToNewSpace(&arFurniture, arWearer.GetParentCell(), arWearer.GetWorldSpace());
}

void DoActorToFurnitureSwap(Actor &arWearer, TESObjectREFR &arFurniture, PROCESS_TYPE aProcessTypeOverride) {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    PROCESS_TYPE wearerProcessLevel = aProcessTypeOverride != PROCESS_TYPE_COUNT ? aProcessTypeOverride : arWearer.GetProcessLevel();

    arFurniture.QExtra().RemoveExtra(EXTRA_OBJECTINSTANCE);
    arWearer.QExtra().ClearFurnitureEntryData();

    // The furniture still holds the armor from before it was entered.
    BSTArray<BGSInventoryItem> aItemsToRemove(6);
    arFurniture.ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        if (arItem.QObject()->GetFormType() == ARMO_ID)
            aItemsToRemove.Add(arItem);
        return BSContainer::Continue;
    });
    aItemsToRemove.ForEach([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        TESObjectREFR::RemoveItemData data(arItem.QObject(), 1, IRR_NONE, UINT_MAX, nullptr, nullptr, nullptr);
        arFurniture.RemoveItem(data);
        return BSContainer::Continue;
    });

    TESObjectARMO *parmorToUnequip = GetPowerArmorArmorObject(arWearer, false);
    if (parmorToUnequip) {
        TransferWornArmorToFurniture(&arFurniture, arWearer, *parmorToUnequip);

        if (wearerProcessLevel < PROCESS_TYPE_MIDDLE_LOW)
            TaskQueueInterface::GetInstance()->QueueSyncPowerArmorFurnitureVisuals(&arFurniture, false, nullptr, false, true);

        arWearer.SetEquipStateLocked(parmorToUnequip, false);
        ActorEquipManager::QInstance().UnequipObject(&arWearer, parmorToUnequip, 1, nullptr, UINT_MAX, false, true, false, false, nullptr);
        TESObjectREFR::RemoveItemData data(parmorToUnequip, 1, IRR_NONE, UINT_MAX, nullptr, nullptr, nullptr);
        arWearer.RemoveItem(data);
    }

    arWearer.QExtra().SetPowerArmorRace(nullptr);
    arWearer.ReEquipAll();

    if (wearerProcessLevel < PROCESS_TYPE_MIDDLE_LOW)
        arWearer.GetCurrentAIProcess()->Set3DUpdateFlag(static_cast<RESET_3D_FLAGS>(RESET_HAVOK | RESET_KEEP_HEAD | RESET_SKELETON));

    RepositionFurnitureOnExit(arWearer, arFurniture);
    arWearer.QExtra().SetPowerArmorState(ARMOR_STATE_EXIT_LOADING_ACTOR);
}

void InitializeBatteryValue(Actor &arActor, TESObjectREFR *apArmorFurniture) {
    TESBoundObject *pbatteryObject = apArmorFurniture ? GetBatteryObject(*apArmorFurniture) : nullptr;
    arActor.SetActorValue(ActorValue::QPOWER_ARMOR_BATTERY(), fNewBatteryCapacity.Float());
    if (pbatteryObject) {
        if (apArmorFurniture->QInventoryList() && !apArmorFurniture->QInventoryList()->QEmpty()) {
            const ExtraDataList *pbatteryExtra = GetInventoryObjectFirstStackExtra(*apArmorFurniture, *pbatteryObject);
            if (pbatteryExtra) {
                float fbatteryHealth = pbatteryExtra->GetHealthPerc();
                if (fbatteryHealth >= 0.0f)
                    arActor.ModActorValue(AVM_DAMAGE, ActorValue::QPOWER_ARMOR_BATTERY(),
                                          fNewBatteryCapacity.Float() * fbatteryHealth - fNewBatteryCapacity.Float());
            }
        }
    } else if (apArmorFurniture) {
        arActor.SetActorValue(ActorValue::QPOWER_ARMOR_BATTERY(), -1.0f);
    }
}

EventHandler::EventHandler() : uiUseCount(0) {}

EventHandler::~EventHandler() {}

void EventHandler::AddListener() {
    BSAutoLock<BSSpinLock> locker(SpinLock);
    if (uiUseCount == 0) {
        TESObjectREFR_Events::RegisterForHit(this);
        TESObjectREFR_Events::RegisterForTriggerEnter(this);
        TESObjectREFR_Events::RegisterForTriggerLeave(this);
    }
    ++uiUseCount;
}

void EventHandler::RemoveListener() {
    BSAutoLock<BSSpinLock> locker(SpinLock);
    BSASSERT(881, uiUseCount > 0, "Removing more listeners than were added");
    if (uiUseCount == 1) {
        TESObjectREFR_Events::UnregisterForHit(this);
        TESObjectREFR_Events::UnregisterForTriggerEnter(this);
        TESObjectREFR_Events::UnregisterForTriggerLeave(this);
    }
    --uiUseCount;
}

void ApplyDamageToBatteryItem(TESObjectREFR &arArmorFurniture, float afBatteryHealth) {
    TESBoundObject *pbatteryObject = GetBatteryObject(arArmorFurniture);
    if (arArmorFurniture.QInventoryList() && !arArmorFurniture.QInventoryList()->QEmpty() && pbatteryObject && arArmorFurniture.MakeInventoryChanges()) {
        BGSInventoryItem::CheckStackIDFunctor findFirstStack(0);
        BGSInventoryItem::SetHealthFunctor setHealthFunctor(afBatteryHealth);
        arArmorFurniture.FindAndWriteStackDataForInventoryItem(pbatteryObject, findFirstStack, setHealthFunctor, CompareObjectFormTypes, true);
    }
}

BSEventNotifyControl EventHandler::ProcessEvent(const TESHitEvent &arEvent, BSTEventSource<TESHitEvent> *) {
    TESObjectREFR *phitref = arEvent.GetTarget();
    if (phitref && phitref->QExtra().GetPowerArmorRace() && arEvent.QUsesHitData()) {
        Actor *phitActor = phitref->IsActor();
        if (phitActor) {
            const HitData &rhitData = arEvent.QHitData();
            TESObjectREFRPtr spsourceRef(rhitData.QSourceRef());
            Explosion *pexplosion = spsourceRef ? spsourceRef->IsExplosion() : nullptr;
            bool bignoreExternalDamage = phitref->HasKeyword(GetPreventArmorDamageKeyword(), nullptr);

            if (pexplosion) {
                BGSBodyPartData *pbodyPartData = phitActor->GetBodyPartData();
                const BSTArray<Explosion::ExplodedLimb> *plimbArray = pexplosion->GetAffectedLimbArray(phitActor);
                if (pbodyPartData && plimbArray) {
                    for (const Explosion::ExplodedLimb &limb : *plimbArray) {
                        BGSBodyPart *pexternalBodyPart = pbodyPartData->GetBodyPart(limb.eLimb);
                        BGSBodyPart *pinternalBodyPart = GetInternalBodyPartForDamage(phitActor, pbodyPartData->GetBodyPart(limb.eLimb));
                        if (pinternalBodyPart) {
                            const ActorValueInfo *pinternalLimbCondition = pinternalBodyPart->QActorValue();
                            if (pinternalLimbCondition && pinternalLimbCondition->QType() == ActorValue::CONDITION) {
                                const float fhealthDamage = rhitData.QHealthDamage();
                                if (fhealthDamage > 0.0f) {
                                float flimbHealth = pinternalBodyPart->GetHealthPercent() * 0.01f * phitActor->GetBaseActorValue(ActorValue::QHEALTH());
                                float fconditionPercent = fhealthDamage / flimbHealth * 100.0f;
                                const BGSObjectInstanceT<TESObjectWEAP> &weapon = rhitData.QWeapon();
                                TESObjectREFR *pcauseref = arEvent.GetCause();
                                Actor *pcauseActor = pcauseref ? pcauseref->IsActor() : nullptr;
                                BGSObjectInstance causeInstance(pcauseref, nullptr);
                                BGSObjectInstance unarmedInstance(pcauseActor ? pcauseActor->GetUnarmedWeapon() :
                                                                                BGSObjectInstanceT<TESObjectWEAP>(pDefaultUnarmedWeapon, nullptr));
                                const BGSObjectInstance *pweaponInstance = weapon.QObject() != nullptr ? &weapon : &unarmedInstance;
                                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_INCOMING_LIMB_DAMAGE, phitActor, &causeInstance, pweaponInstance,
                                                                &fconditionPercent);
                                if (pcauseActor) {
                                    BGSObjectInstance targetInstance(phitActor, nullptr);
                                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_OUTGOING_LIMB_DAMAGE, pcauseActor, &targetInstance,
                                                                    pweaponInstance, &fconditionPercent);
                                }
                                phitActor->ModActorValue(AVM_DAMAGE, *pinternalLimbCondition, -fconditionPercent, pcauseActor);
                                }
                            }
                        } else if (!bignoreExternalDamage) {
                            DamageExternalLimb(*phitActor, rhitData, *pexternalBodyPart);
                        }
                    }
                }
            } else {
                BGSBodyPartDefs::LIMB_ENUM elimb = rhitData.QDamageLimb();
                if (elimb != BGSBodyPartDefs::LIMB_WEAPON && elimb != BGSBodyPartDefs::LIMB_NONE) {
                    BGSBodyPartData *pbodyPartData = phitActor->GetBodyPartData();
                    BGSBodyPart *pexternalBodyPart = pbodyPartData ? pbodyPartData->GetBodyPart(elimb) : nullptr;
                    BGSBodyPart *pinternalBodyPart = GetInternalBodyPartForDamage(phitActor, pexternalBodyPart);
                    if (pinternalBodyPart) {
                        const ActorValueInfo *pinternalLimbCondition = pinternalBodyPart->QActorValue();
                        if (pinternalLimbCondition && pinternalLimbCondition->QType() == ActorValue::CONDITION) {
                            float flimbDamage = rhitData.QTargetedLimbDamage();
                            const BGSObjectInstanceT<TESObjectWEAP> &weapon = rhitData.QWeapon();
                            ActorPtr spaggressor(rhitData.QAggressor());
                            BGSObjectInstance aggressorInstance(spaggressor, nullptr);
                            BGSObjectInstance unarmedInstance(spaggressor ? spaggressor->GetUnarmedWeapon() :
                                                                            BGSObjectInstanceT<TESObjectWEAP>(pDefaultUnarmedWeapon, nullptr));
                            const BGSObjectInstance *pweaponInstance = weapon.QObject() != nullptr ? &weapon : &unarmedInstance;
                            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_INCOMING_LIMB_DAMAGE, phitActor, &aggressorInstance, pweaponInstance,
                                                            &flimbDamage);
                            if (spaggressor) {
                                BGSObjectInstance targetInstance(phitActor, nullptr);
                                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_OUTGOING_LIMB_DAMAGE, spaggressor, &targetInstance, pweaponInstance,
                                                                &flimbDamage);
                            }
                            phitActor->ModActorValue(AVM_DAMAGE, *pinternalLimbCondition, -flimbDamage, spaggressor);
                        }
                    } else if (pexternalBodyPart && !bignoreExternalDamage) {
                        DamageExternalLimb(*phitActor, rhitData, *pexternalBodyPart);
                    }
                }
            }
        }
    }
    return Continue;
}

BSEventNotifyControl EventHandler::ProcessEvent(const TESTriggerEnterEvent &arEvent, BSTEventSource<TESTriggerEnterEvent> *) {
    if (arEvent.hTrigger && arEvent.hActionRef && arEvent.hTrigger->HasKeyword(GetPreventExitTriggerKeyword(), nullptr) &&
        arEvent.hActionRef->IsActor() && QActorInPowerArmor(*arEvent.hActionRef->IsActor()))
        arEvent.hActionRef->QExtra().SetCanExitPowerArmor(false);
    return Continue;
}

BSEventNotifyControl EventHandler::ProcessEvent(const TESTriggerLeaveEvent &arEvent, BSTEventSource<TESTriggerLeaveEvent> *) {
    if (arEvent.hTrigger && arEvent.hActionRef && arEvent.hTrigger->HasKeyword(GetPreventExitTriggerKeyword(), nullptr) &&
        arEvent.hActionRef->IsActor() && QActorInPowerArmor(*arEvent.hActionRef->IsActor()))
        arEvent.hActionRef->QExtra().SetCanExitPowerArmor(true);
    return Continue;
}

EventHandler EventHandlerInstance;

}  // namespace PowerArmor

namespace {

const ExtraDataList *GetEquippedObjectExtra(Actor &arActor, TESObjectARMO *apArmor) {
    const ExtraDataList *preturn = nullptr;
    if (apArmor) {
        InventoryInterface::Handle hitem(arActor.GetHandle(), apArmor);
        const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(hitem);
        BGSInventoryItem::GetEquippedStackFunctor func(apArmor, nullptr);
        if (pitem) {
            pitem->ForEachStack(func);
            if (func.QFoundStack())
                preturn = &func.QFoundStack()->QExtra();
        }
    }
    return preturn;
}

BGSObjectInstanceExtra *GetEquippedObjectInstanceExtra(Actor &arActor, TESObjectARMO *apArmor) {
    BGSObjectInstanceExtra *preturn = nullptr;
    const ExtraDataList *pextra = GetEquippedObjectExtra(arActor, apArmor);
    if (pextra)
        preturn = static_cast<BGSObjectInstanceExtra *>(pextra->GetExtraData(EXTRA_OBJECTINSTANCE));
    return preturn;
}

}  // namespace

namespace PowerArmor {

void PlaySoundAtPlayer(BGSSoundDescriptorForm &arSoundDescriptor) {
    BSSoundHandle hsound;
    BSAudioManager::QInstance().GetSoundHandle(hsound, arSoundDescriptor, 0.0f, 16, nullptr);
    if (pPlayer->Is3rdPersonVisible())
        hsound.SetPosition(pPlayer->GetLocationOnReference());
    hsound.Play();
}

BGSBodyPart *GetInternalBodyPartForDamage(Actor *apActor, BGSBodyPart *apBodyPart) {
    if (apActor && apBodyPart) {
        const ActorValueInfo *pavInfo = apBodyPart->QActorValue();
        if (pavInfo && pavInfo->QType() == ActorValue::CONDITION && apActor->GetActorValue(*pavInfo) <= 0.0f) {
            BGSBodyPartData *pinternalBodyPartData = apActor->GetRace() ? apActor->GetRace()->GetBodyPartData() : nullptr;
            if (pinternalBodyPartData)
                return pinternalBodyPartData->GetBodyPart(apBodyPart->GetPartType());
        }
    }
    return nullptr;
}

bool OccupiedFurnitureIsPowerArmor(Actor &arActor) {
    AIProcess *pprocess = arActor.GetCurrentAIProcess();
    BSPointerHandle<TESObjectREFR> curFur(pprocess ? pprocess->GetOccupiedFurniture() : BSUntypedPointerHandle<>::hNull);
    TESObjectREFRPtr spfurptr(curFur);
    return spfurptr && spfurptr->HasKeywordDirect(GetFurnitureKeyword());
}

bool ReferenceHasBattery(TESObjectREFR &arRef) {
    return arRef.GetKeywordItemCount(GetBatteryKeyword(), NO_FORM, false, nullptr) > 0;
}

BSPointerHandle<TESObjectREFR> GetArmorFurnitureHandle(const Actor &arWearer) {
    BSPointerHandle<TESObjectREFR> hhandle(BSUntypedPointerHandle<>::hNull);
    arWearer.QExtra().GetPowerArmorHandle(hhandle);
    return hhandle;
}

NiPoint3A GetExitLocation(const Actor &arActor) {
    NiPoint3A exitPosition;
    TESObjectREFRPtr spfurniture(GetArmorFurnitureHandle(arActor));
    bool bsuccess = false;
    if (arActor.GetRace()) {
        if (spfurniture) {
            bsuccess = InteractionUtils::GetFurnitureExitPosition(arActor, *arActor.GetRace(), arActor.GetSex(), arActor.QIsPlayer(), *spfurniture, exitPosition);
        } else {
            if (arActor.GetNPC() && arActor.GetNPC()->QPowerArmorFurniture()) {
                bsuccess = InteractionUtils::GetFurnitureExitPosition(arActor, *arActor.GetRace(), arActor.GetSex(), arActor.QIsPlayer(),
                                                                      *arActor.GetNPC()->QPowerArmorFurniture(), exitPosition);
            } else if (GetDefaultFrameFurniture()) {
                bsuccess = InteractionUtils::GetFurnitureExitPosition(arActor, *arActor.GetRace(), arActor.GetSex(), arActor.QIsPlayer(),
                                                                      *GetDefaultFrameFurniture(), exitPosition);
            }
        }
        if (!bsuccess)
            BSWARNING(WARN_AI, "ERROR: Actor '%s' (%08X) failed to determine an exit position for exiting power armor and will not be able to get out",
                      arActor.GetFormEditorID(), arActor.GetFormID());
    }
    return exitPosition;
}

bool IsExitLocationClear(const Actor &arActor, TESObjectREFR **appHitRefrOut) {
    bool bblocked = !arActor.QExtra().GetCanExitPowerArmor();
    if (arActor.GetProcessLevel() == PROCESS_TYPE_HIGH) {
        if (!bblocked) {
            if (arActor.GetParentCell() && !arActor.GetParentCell()->GetTransitionCell()) {
                NiPoint3A exitPosition = GetExitLocation(arActor);
                if (bEnableBorderRegion.Bool() && (arActor.QIsPlayer() || arActor.GetParentCell() == pPlayer->GetParentCell()) &&
                    !PlayerRegionState::QInstance().QCellFullyBorderContained() && pPlayer->GetWorldSpace() && pPlayer->GetWorldSpace()->GetHasBorderRegion())
                    bblocked = !PlayerRegionState::QInstance().CurrentBorderRegionPointTest(exitPosition);

                if (!bblocked) {
                    LoadedReferenceMap *pteldoors = pLoadedReferenceCollection->GetTeleportDoorMap();
                    unsigned int telDoorCount = pteldoors ? pteldoors->GetCount() : 0;
                    if (telDoorCount > 0) {
                        pteldoors->ForEach([&](unsigned int, BSPointerHandle<TESObjectREFR> ahRef) -> BSContainer::ForEachResult {
                            TESObjectREFRPtr spref(ahRef);
                            TESObjectDOOR *pdoor = spref ? static_cast<TESObjectDOOR *>(spref->GetObjectReference()) : nullptr;
                            if (pdoor && pdoor->QAutomaticDoor()) {
                                if (spref->GetDistanceSqFromPoint(exitPosition) <
                                    fAutoDoorActivateDistance.Float() * spref->GetScale() * fAutoDoorActivateDistance.Float() * spref->GetScale())
                                    bblocked = true;
                            }
                            return bblocked ? BSContainer::Stop : BSContainer::Continue;
                        });
                    }
                }
                if (!bblocked)
                    bblocked = InteractionUtils::SphereCast(arActor.GetLocationOnReference(), exitPosition, false, arActor, arActor.GetActorWidthOrRefDiameter(),
                                                            arActor.GetActorHeightOrRefBound(), false, appHitRefrOut, true);
            } else {
                bblocked = true;
            }
        }
        bhkCharacterController *pcon = arActor.GetCharController();
        if (!bblocked && (!pcon || !pcon->GetSupportBody() || pcon->GetSupportBody()->IsBodyKeyframed()))
            bblocked = true;
    } else {
        bblocked = false;
    }
    return !bblocked;
}

bool IsLimbCoveredByPowerArmor(const Actor &arActor, const BGSBodyPartDefs::LIMB_ENUM &arLimb) {
    bool blimbCovered = false;
    if (QActorInPowerArmor(arActor)) {
        BGSBodyPart *pbodyPart = arActor.GetRace() && arActor.GetRace()->GetBodyPartData() ? arActor.GetRace()->GetBodyPartData()->GetBodyPart(arLimb) : nullptr;
        const ActorValueInfo *plimbCondition = pbodyPart ? pbodyPart->QActorValue() : nullptr;
        if (plimbCondition) {
            arActor.ForEachEquippedItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                TESObjectARMO *parmor = GetFormAsTypeChecked<TESObjectARMO>(arItem.QObject());
                if (parmor && parmor->Protects(*plimbCondition, false)) {
                    if (arLimb == BGSBodyPartDefs::LIMB_HEAD_1) {
                        BGSKeywordForm *pbaseKeywords = arItem.QObject() ? BGSKeywordForm::GetFormAsKeywordForm(arItem.QObject()) : nullptr;
                        blimbCovered = arItem.QTopStack().HasKeyword(GetArmorKeyword(), pbaseKeywords);
                    } else {
                        blimbCovered = true;
                    }
                    return BSContainer::Stop;
                }
                return BSContainer::Continue;
            });
        } else {
            blimbCovered = true;
        }
    }
    return blimbCovered;
}

bool IsPowerArmorBattery(const TESBoundObject *apItemData) {
    return apItemData &&
           ((apItemData->GetFormType() == ALCH_ID && static_cast<const AlchemyItem *>(apItemData)->HasKeyword(GetBatteryKeyword(), nullptr)) ||
            (apItemData->GetFormType() == AMMO_ID && static_cast<const TESAmmo *>(apItemData)->HasKeyword(GetBatteryKeyword(), nullptr)) ||
            (apItemData->GetFormType() == MISC_ID && static_cast<const TESObjectMISC *>(apItemData)->HasKeyword(GetBatteryKeyword(), nullptr)));
}

}  // namespace PowerArmor

namespace {

void LevelFurniture(TESObjectREFR &arFurniture) {
    NiAVObject *p3dObj = arFurniture.Get3D();
    if (p3dObj) {
        NiMatrix3 rot;
        rot.FromEulerAnglesZXY(arFurniture.GetAngleOnReference().z, 0.0f, 0.0f);
        p3dObj->SetRotate(rot);
        arFurniture.SetOrientation(rot);
    }
}

void MoveItemToPlayerInventory(TESObjectREFR &arFromContainerRef, TESBoundObject &arItem, unsigned int auiStackID) {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    InventoryUpdateData::SetSuppressInventoryUpdateMessages(true);
    pPlayer->AddPlayerAddItemEvent(&arItem, pPlayer, &arFromContainerRef, AQUIRE_TYPE_CONTAINER);
    TESObjectREFR::RemoveItemData data(&arItem, 1, IRR_STORE_IN_CONTAINER, auiStackID, pPlayer, nullptr, nullptr);
    arFromContainerRef.RemoveItem(data);
    arItem.HandleRemoveItemFromContainer(&arFromContainerRef);
    InventoryUpdateData::SetSuppressInventoryUpdateMessages(false);
}

void RemoveModGeometry(NiNode *apNode, BSScrapArray<const BGSMod::Attachment::Mod *> &arMods) {
    if (apNode) {
        arMods.ForEach([&](const BGSMod::Attachment::Mod *pmod) -> BSContainer::ForEachResult {
            BSScrapArray<NiAVObject *> nodesToRemove(2);
            apNode->ForEachChild([&](NiAVObject *pobj) -> BSContainer::ForEachResult {
                if (pobj && pobj->IsGeometry()) {
                    const BSConnectPoint::ChildOrigin *powningFormIDExtra = BSConnectPoint::ChildOrigin::Find(pobj);
                    if (powningFormIDExtra && powningFormIDExtra->QID() != 0) {
                        const BGSMod::Attachment::Mod *pskinSourceMod = BGSObjectInstanceExtra::GetModFromID(powningFormIDExtra->QID());
                        if (pskinSourceMod == pmod) {
                            AddUnique(nodesToRemove, pobj);
                            if (powningFormIDExtra->QKeptBones()) {
                                NiAVObject *porigin = powningFormIDExtra->QOrigin();
                                if (porigin)
                                    AddUnique(nodesToRemove, porigin);
                            }
                        }
                    }
                }
                return BSContainer::Continue;
            });
            nodesToRemove.ForEach([&](NiAVObject *apNodeToRemove) -> BSContainer::ForEachResult {
                apNodeToRemove->SetAppCulled(true);
                NiPointer<NiAVObject> spnodeToRemove(apNodeToRemove);
                BGSMod::DetachParentsAddedByNode(spnodeToRemove, *apNode);
                TaskQueueInterface::GetInstance()->QueueNodeDetach(apNodeToRemove);
                return BSContainer::Continue;
            });
            return BSContainer::Continue;
        });
    }
}

BGSMod::Attachment::Mod *GetModConstructedByObject(TESBoundObject &arObject) {
    BGSMod::Attachment::Mod *preturnMod = nullptr;
    TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
        if (apForm && apForm->GetFormType() == COBJ_ID && !apForm->GetDeleted()) {
            BGSConstructibleObject *pconstructObject = static_cast<BGSConstructibleObject *>(apForm);
            TESForm *prequiredObject = PowerArmor::GetFirstRequiredItem(*pconstructObject);
            if (prequiredObject && prequiredObject->GetFormID() == arObject.GetFormID() && pconstructObject->QCreatedItem() &&
                pconstructObject->QCreatedItem()->GetFormType() == OMOD_ID)
                preturnMod = static_cast<BGSMod::Attachment::Mod *>(pconstructObject->QCreatedItem());
        }
        return preturnMod ? BSContainer::Stop : BSContainer::Continue;
    });
    return preturnMod;
}

}  // namespace

namespace PowerArmor {

void DrainPlayerBattery(float afAmountToDrain) {
    if (pPlayer->GetActorValue(ActorValue::QPOWER_ARMOR_BATTERY()) > 0.0f) {
        ActorValueInfo *pbatteryDrainRate = GetBatteryDamageRateValue();
        if (pbatteryDrainRate)
            afAmountToDrain *= pPlayer->GetActorValue(*pbatteryDrainRate);
        if (afAmountToDrain > 0.0f)
            pPlayer->ModActorValue(AVM_DAMAGE, ActorValue::QPOWER_ARMOR_BATTERY(), -afAmountToDrain);
    }
}

void ReEquipArmor(Actor &arWearer) {
    TESObjectARMO *parmor = GetPowerArmorArmorObject(arWearer, false);
    PACKAGE_OBJECT_TYPE eout;
    bool bhasArmor = arWearer.HasObjects(parmor, POTYPE_NONE, 1, 0, eout);
    if (bhasArmor) {
        BSTSmartPointer<ExtraDataList> sporiginalFrameExtra(const_cast<ExtraDataList *>(GetInventoryObjectFirstStackExtra(arWearer, *parmor)));
        TESObjectREFR::RemoveItemData data(parmor, 1, IRR_NONE, 0, nullptr, nullptr, nullptr);
        arWearer.RemoveItem(data);

        parmor = GetPowerArmorArmorObject(arWearer, true);
        sporiginalFrameExtra->SetUniqueID(0, 0);
        arWearer.AddInventoryItem(parmor, sporiginalFrameExtra, 1, nullptr, nullptr, nullptr);

        BGSInventoryItem::FindEquippedStackFunctor findEquippedStack;
        BGSInventoryItem::SetFlagFunctor setShouldEquip(BGSInventoryItem::Stack::INV_SHOULD_EQUIP, true);
        arWearer.FindAndWriteStackDataForInventoryItem(parmor, findEquippedStack, setShouldEquip, CompareObjectFormTypes, true);
        ActorEquipManager::QInstance().EquipObject(&arWearer, parmor, 0, 1, nullptr, false, false, true, false, false);
        arWearer.SetEquipStateLocked(parmor, true);

        arWearer.ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            TESObjectARMO *parmorObj = GetFormAsTypeChecked<TESObjectARMO>(arItem.QObject());
            if (parmorObj && parmorObj->HasKeyword(GetArmorKeyword(), nullptr))
                ActorEquipManager::QInstance().EquipObject(&arWearer, parmorObj, 0, 1, nullptr, false, false, true, false, false);
            return BSContainer::Continue;
        });
    } else {
        arWearer.QExtra().RemoveExtra(EXTRA_POWER_ARMOR);
    }
}

}  // namespace PowerArmor

namespace {

const ActorValueInfo *GetPowerArmorConditionProtectedByArmor(Actor &arWearer, const TESObjectARMO &arArmor) {
    const ActorValueInfo *preturnVal = nullptr;
    BGSBodyPartData *ppowerArmorBodyData = arWearer.GetVisualsRace()->GetBodyPartData();
    BGSBodyPartData *phumanBodyPartData = arWearer.GetRace()->GetBodyPartData();
    for (unsigned int i = 0; i < 6 && !preturnVal; ++i) {
        BGSBodyPart *ppowerArmorBodyPart = ppowerArmorBodyData->GetBodyPart(pModLimbConditionActorValuesA[i]);
        BGSBodyPart *phumanBodyPart = phumanBodyPartData->GetBodyPart(ppowerArmorBodyPart->GetPartType());
        if (phumanBodyPart && arArmor.Protects(*phumanBodyPart->QActorValue(), false))
            preturnVal = pModLimbConditionActorValuesA[i];
    }
    return preturnVal;
}

void UnloadPowerArmorPreloadData(Actor &arWearer) {
    arWearer.QExtra().RemoveExtra(EXTRA_POWER_ARMOR_PRELOAD);
    arWearer.QExtra().RemoveExtra(EXTRA_ANIM_GRAPH_PRELOAD);
}

}  // namespace

namespace PowerArmor {

void FireFusionCore(Actor &arWearer) {
    TESObjectWEAP *pcoreLaunchWeapon = GetFusionCoreLaunchWeapon();
    if (pcoreLaunchWeapon) {
        TESAmmo *pcoreAmmo = pcoreLaunchWeapon->QAmmo(nullptr);
        ActorEquipManager::QInstance().EquipObject(&arWearer, pcoreLaunchWeapon, 0, 1, nullptr, false, false, false, false, false);
        TESObjectWEAP::Fire(pcoreLaunchWeapon, &arWearer, arWearer.GetWeaponEquipIndex(pcoreLaunchWeapon), pcoreAmmo, nullptr);
        arWearer.ModActorValue(AVM_DAMAGE, ActorValue::QPOWER_ARMOR_BATTERY(), -arWearer.GetActorValue(ActorValue::QPOWER_ARMOR_BATTERY()));
        ActorEquipManager::QInstance().UnequipObject(&arWearer, pcoreLaunchWeapon, 1, nullptr, UINT_MAX, false, false, false, false, nullptr);
        FusionCoreEjected::NotifyOfFusionCoreEjected();
    }
}

void HandleAddWornItem(Actor &arWearer, const TESObjectARMO &arArmor, const ExtraDataList &arExtra) {
    const ActorValueInfo *pconditionToModify = GetPowerArmorConditionProtectedByArmor(arWearer, arArmor);
    if (pconditionToModify) {
        if (arArmor.HasKeyword(GetArmorKeyword(), arExtra.GetInstanceData()))
            arWearer.SetActorValue(*pconditionToModify, arExtra.HasExtra(EXTRA_HEALTH) ? arExtra.GetHealthPerc() * 100.0f : 100.0f);
        else
            arWearer.SetActorValue(*pconditionToModify, 0.0f);
    }
}

void HandleUnequipArmor(Actor &arWearer, const TESObjectARMO &arArmor) {
    if (arArmor.HasKeyword(GetArmorKeyword(), nullptr)) {
        const ActorValueInfo *pconditionToModify = GetPowerArmorConditionProtectedByArmor(arWearer, arArmor);
        if (pconditionToModify) {
            arWearer.DeleteModifiers(*pconditionToModify);
            arWearer.SetActorValue(*pconditionToModify, 0.0f);
        }
    }
}

void HandleKill(Actor &arWearer) {
    char armorState = arWearer.QExtra().GetPowerArmorState();
    if (armorState == ARMOR_STATE_EXIT_LOADING_FURNITURE || armorState == ARMOR_STATE_EXIT_AWAITING_PRELOAD) {
        UnloadPowerArmorPreloadData(arWearer);
        BSPointerHandle<TESObjectREFR> harmorFurniture;
        arWearer.QExtra().GetPowerArmorHandle(harmorFurniture);
        TESObjectREFRPtr sparmorFurniture(harmorFurniture);
        if (sparmorFurniture) {
            sparmorFurniture->Set3D(nullptr, true);
            sparmorFurniture->Disable();
            if (armorState == ARMOR_STATE_EXIT_LOADING_FURNITURE)
                BGSDynamicPersistenceManager::QInstance().DemoteReference(sparmorFurniture, GetPowerArmorRace(), false);
        }
    }
}

void HandleLeaveHigh(Actor &arWearer, PROCESS_TYPE aNewProcessType) {
    char armorState = arWearer.QExtra().GetPowerArmorState();
    if (armorState == ARMOR_STATE_EXIT_LOADING_FURNITURE || armorState == ARMOR_STATE_EXIT_AWAITING_PRELOAD) {
        UnloadPowerArmorPreloadData(arWearer);
        BSPointerHandle<TESObjectREFR> harmorFurniture;
        arWearer.QExtra().GetPowerArmorHandle(harmorFurniture);
        TESObjectREFRPtr sparmorFurniture(harmorFurniture);
        if (sparmorFurniture) {
            sparmorFurniture->SetMarkerReserved(0, &arWearer, false, true);
            if (armorState == ARMOR_STATE_EXIT_LOADING_FURNITURE)
                BGSDynamicPersistenceManager::QInstance().DemoteReference(sparmorFurniture, GetPowerArmorRace(), false);
        }

        if (armorState == ARMOR_STATE_EXIT_LOADING_FURNITURE) {
            SwitchFromPowerArmorFurnitureLoaded(arWearer, aNewProcessType);
        } else if (armorState == ARMOR_STATE_EXIT_AWAITING_PRELOAD && sparmorFurniture) {
            DoActorToFurnitureSwap(arWearer, *sparmorFurniture, aNewProcessType);
            SwitchFromPowerArmorActorLoaded(arWearer, aNewProcessType);
        }
    }
    if (armorState != ARMOR_STATE_IN)
        arWearer.QExtra().RemoveExtra(EXTRA_POWER_ARMOR);
}

void HandleActionPointsModified(Actor &arWearer, float afOriginalValue, float afDelta) {
    if (arWearer.QIsPlayer() && afOriginalValue > 0.0f && afDelta < 0.0f)
        DrainPlayerBattery(-(fPowerArmorPowerDrainPerActionPoint.Float() * afDelta));
}

void HandleAddInventoryItem(Actor &arWearer, TESBoundObject *apObj, BSTSmartPointer<const ExtraDataList> aspExtra) {
    if (arWearer.QIsPlayer() && apObj && arWearer.GetActorValue(ActorValue::QPOWER_ARMOR_BATTERY()) <= 0.0f && IsPowerArmorBattery(apObj)) {
        BSPointerHandle<TESObjectREFR> harmorFurn;
        arWearer.QExtra().GetPowerArmorHandle(harmorFurn);
        TESObjectREFRPtr sparmorFurn(harmorFurn);
        BSASSERT(1730, sparmorFurn, "The player has a power armor battery value but no power armor furniture");
        if (sparmorFurn) {
            TESObjectREFR::RemoveItemData data(apObj, 1, IRR_NONE, 0, nullptr, nullptr, nullptr);
            data.pOtherContainer = !ReferenceHasBattery(*sparmorFurn) ? static_cast<TESObjectREFR *>(sparmorFurn) : nullptr;
            arWearer.RemoveItem(data);
        }

        float fbatteryHealth = aspExtra ? aspExtra->GetHealthPerc() : -1.0f;
        arWearer.SetActorValue(ActorValue::QPOWER_ARMOR_BATTERY(), fNewBatteryCapacity.Float());
        arWearer.DeleteModifiers(ActorValue::QPOWER_ARMOR_BATTERY());
        if (fbatteryHealth >= 0.0f)
            arWearer.ModActorValue(AVM_DAMAGE, ActorValue::QPOWER_ARMOR_BATTERY(), fNewBatteryCapacity.Float() * fbatteryHealth - fNewBatteryCapacity.Float());
        AddRemoveBatteryMod(arWearer, true);
    }
}

void HandleItemTransfer(TESObjectREFR &arArmorFurniture, TESBoundObject &arItem, bool abFromContainer, BSTSmartPointer<const ExtraDataList> aspItemExtra) {
    AutoMemContext tempMemContext(MC_GAME_ACTOR, true, BS_FILE, 1766);

    bool bfound = false;
    bool battachesToArmor = false;
    bool baddedFusionCore = false;
    TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
        if (apForm && apForm->GetFormType() == COBJ_ID && !apForm->GetDeleted()) {
            BGSConstructibleObject *pconstructObject = static_cast<BGSConstructibleObject *>(apForm);
            TESForm *prequiredObject = GetFirstRequiredItem(*pconstructObject);
            if (prequiredObject && prequiredObject->GetFormID() == arItem.GetFormID() && pconstructObject->QCreatedItem() &&
                pconstructObject->QCreatedItem()->GetFormType() == OMOD_ID) {
                BGSObjectInstanceExtra *pobjectInstanceExtra =
                    static_cast<BGSObjectInstanceExtra *>(arArmorFurniture.QExtra().GetExtraData(EXTRA_OBJECTINSTANCE));
                bfound = true;
                if (abFromContainer) {
                    BSASSERT(1790, pobjectInstanceExtra, "Removing a mod from a power armor furniture without mods");
                    if (pobjectInstanceExtra) {
                        BSScrapArray<const BGSMod::Attachment::Mod *> modsToRemoveA(1);
                        pobjectInstanceExtra->ForEachAttachmentAndIndex([&](const BGSMod::Attachment::Mod &arMod, unsigned char) -> BSContainer::ForEachResult {
                            if (pconstructObject->QCreatedItem() && arMod.GetFormID() == pconstructObject->QCreatedItem()->GetFormID()) {
                                modsToRemoveA.Add(&arMod);
                                return BSContainer::Stop;
                            }
                            return BSContainer::Continue;
                        }, false);

                        if (modsToRemoveA.QSize() > 0) {
                            pobjectInstanceExtra->RemoveMod(modsToRemoveA[0], UCHAR_MAX);
                            NiNode *pfurnitureRoot = static_cast<NiNode *>(arArmorFurniture.Get3D());
                            if (pfurnitureRoot) {
                                RemoveModGeometry(pfurnitureRoot, modsToRemoveA);
                                NiUpdateData updateData;
                                pfurnitureRoot->Update(updateData);
                            }
                        }
                    }
                } else {
                    BGSMod::Attachment::Mod *pconstructedMod = static_cast<BGSMod::Attachment::Mod *>(pconstructObject->QCreatedItem());
                    if (pconstructedMod->QTarget() == ARMO_ID) {
                        if (arArmorFurniture.GetObjectReference() && arArmorFurniture.IsFurniture()) {
                            TESFurniture *parmorFurn = static_cast<TESFurniture *>(arArmorFurniture.GetObjectReference());
                            parmorFurn->QAttachParents().ForEachKeyword([&](const BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
                                if (apKeyword == pconstructedMod->QAttachPoint().GetKeyword())
                                    battachesToArmor = true;
                                return battachesToArmor ? BSContainer::Stop : BSContainer::Continue;
                            });
                        }

                        if (battachesToArmor) {
                            bool bneedToAddMod = true;
                            if (pobjectInstanceExtra) {
                                bool bfoundAttachMatch = false;
                                BSScrapArray<const BGSMod::Attachment::Mod *> modToRemoveA(1);
                                pobjectInstanceExtra->ForEachAttachmentAndIndex([&](const BGSMod::Attachment::Mod &arMod, unsigned char) -> BSContainer::ForEachResult {
                                    if (arMod.QAttachPoint().GetKeyword() == pconstructedMod->QAttachPoint().GetKeyword()) {
                                        bfoundAttachMatch = true;
                                        TESBoundObject *prequiredObject = GetItemRequiredToConstructMod(arMod);
                                        if (prequiredObject) {
                                            if (IsPowerArmorBattery(&arItem))
                                                baddedFusionCore = true;
                                            else
                                                MoveItemToPlayerInventory(arArmorFurniture, *prequiredObject, 0);
                                        }
                                        if (pconstructedMod->GetFormID() == arMod.GetFormID())
                                            bneedToAddMod = false;
                                        else
                                            modToRemoveA.Add(&arMod);
                                    }
                                    return bfoundAttachMatch ? BSContainer::Stop : BSContainer::Continue;
                                }, false);

                                if (!modToRemoveA.QEmpty()) {
                                    NiNode *parmorGeom = static_cast<NiNode *>(arArmorFurniture.Get3D());
                                    RemoveModGeometry(parmorGeom, modToRemoveA);
                                    for (const BGSMod::Attachment::Mod *pmod : modToRemoveA)
                                        pobjectInstanceExtra->RemoveMod(pmod, UCHAR_MAX);
                                }
                            } else {
                                pobjectInstanceExtra = new BGSObjectInstanceExtra();
                                arArmorFurniture.QExtra().AddExtra(pobjectInstanceExtra);
                            }

                            if (bneedToAddMod) {
                                pobjectInstanceExtra->AddMod(*pconstructedMod, 0, 1, true);
                                NiNode *parmorGeom = static_cast<NiNode *>(arArmorFurniture.Get3D());
                                if (parmorGeom) {
                                    pconstructedMod->TryAttach3DRecurse(parmorGeom, nullptr, nullptr);
                                    if (IsPowerArmorBattery(&arItem))
                                        baddedFusionCore = true;
                                    NiUpdateData updateData;
                                    parmorGeom->Update(updateData);
                                }
                            }
                        }
                    }
                }
            }
        }
        return bfound ? BSContainer::Stop : BSContainer::Continue;
    });

    if (!bfound && !abFromContainer) {
        if (arItem.GetFormType() == ARMO_ID && static_cast<TESObjectARMO &>(arItem).HasKeyword(GetArmorKeyword(), nullptr) &&
            (!aspItemExtra || !aspItemExtra->IsBroken())) {
            BGSBipedObjectForm *pbipObj = BGSBipedObjectForm::GetFormAsBipedObject(&arItem);
            if (pbipObj) {
                unsigned int uiarmorStackID = 0;
                TESBoundObject *pobj = nullptr;
                BSContainer::ForEachResult containerResult = BSContainer::Continue;
                arArmorFurniture.ForEachInventoryItem([&](const BGSInventoryItem &arFurnitureItem) -> BSContainer::ForEachResult {
                    pobj = arFurnitureItem.QObject();
                    if (pobj && pobj->GetFormType() == ARMO_ID) {
                        BGSBipedObjectForm *pfurnitureBipObj = BGSBipedObjectForm::GetFormAsBipedObject(pobj);
                        if (pfurnitureBipObj && pfurnitureBipObj->FillsMatchingBipedSlots(pbipObj)) {
                            if (pobj->GetFormID() == arItem.GetFormID()) {
                                uiarmorStackID = 0;
                                arFurnitureItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                                    if (aspItemExtra && aspItemExtra->CompareListForContainer(arStack.QExtra())) {
                                        containerResult = BSContainer::Stop;
                                    } else if (arFurnitureItem.GetStackAt(0)->QCount() > 1) {
                                        uiarmorStackID = 0;
                                        containerResult = BSContainer::Stop;
                                    }
                                    if (containerResult == BSContainer::Continue)
                                        ++uiarmorStackID;
                                    return containerResult;
                                });
                            } else {
                                uiarmorStackID = 0;
                                containerResult = BSContainer::Stop;
                            }
                        }
                    }
                    return containerResult;
                });
                if (containerResult == BSContainer::Stop)
                    MoveItemToPlayerInventory(arArmorFurniture, *pobj, uiarmorStackID);
            }
        } else {
            MoveItemToPlayerInventory(arArmorFurniture, arItem, 0);
        }
    }
    TaskQueueInterface::GetInstance()->QueueSyncPowerArmorFurnitureVisuals(&arArmorFurniture, true, nullptr, baddedFusionCore, false);
}

bool QActorInPowerArmor(const Actor &arActor) {
    return arActor.QExtra().HasExtra(EXTRA_POWER_ARMOR) && arActor.GetVisualsRace() == GetPowerArmorRace();
}

}  // namespace PowerArmor

namespace {

QueueAddonsFunctor::QueueAddonsFunctor(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> &arQueuedModel, SEX aeSex,
                                       bool abPlayer) : rQueuedModel(arQueuedModel), eSex(aeSex), bPlayer(abPlayer) {}

BSContainer::ForEachResult QueueAddonsFunctor::operator()(const TESObjectARMO::ArmorAddon &arArmorAddon) {
    TESObjectARMA *parmorAddon = arArmorAddon.QArmorAddon();
    if (parmorAddon) {
        TESModel *pmodel = parmorAddon->GetBipedTESModel(eSex);
        if (pmodel)
            rQueuedModel->AddRequest(pmodel, BSModelDB::DBTraits::ArgsType());
        if (bPlayer) {
            pmodel = parmorAddon->GetBipedTESModel1stPerson(eSex);
            if (pmodel)
                rQueuedModel->AddRequest(pmodel, BSModelDB::DBTraits::ArgsType());
        }
        pmodel = parmorAddon->GetFacebonesTESModel(eSex);
        if (pmodel)
            rQueuedModel->AddRequest(pmodel, BSModelDB::DBTraits::ArgsType());
    }
    return BSContainer::Continue;
}

FindPowerArmorUnwearablesConditionFunctor::FindPowerArmorUnwearablesConditionFunctor(const ActorValueInfo *apCondition, Actor *apActor, bool abNot)
    : pCondition(apCondition), pActor(apActor), bNot(abNot) {}

BSContainer::ForEachResult FindPowerArmorUnwearablesConditionFunctor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject()) {
        if (arItem.QObject()->GetFormType() == ARMO_ID) {
            bool bprotectsCondition = static_cast<TESObjectARMO *>(arItem.QObject())->Protects(*pCondition, false);
            if ((bprotectsCondition && !bNot) || (!bprotectsCondition && bNot))
                FoundDataA.Add(arItem.QObject());
        } else if (bNot && arItem.QObject()->GetFormType() == WEAP_ID) {
            TESObjectWEAP *pweap = GetFormAsTypeChecked<TESObjectWEAP>(arItem.QObject());
            const TESObjectWEAP::InstanceData *pweapdata = pweap->GetBaseInstanceData();
            if (pweapdata && (pweapdata->eType == WEAPON_NONE || pweapdata->eType == WEAPON_HAND_TO_HAND))
                FoundDataA.Add(arItem.QObject());
        }
    }
    return BSContainer::Continue;
}

void FindPowerArmorUnwearablesConditionFunctor::UnequipAllFound() {
    FoundDataA.ForEach([&](TESBoundObject *apObject) -> BSContainer::ForEachResult {
        ActorEquipManager::QInstance().UnequipObject(pActor, apObject, 1, nullptr, UINT_MAX, false, true, false, false, nullptr);
        return BSContainer::Continue;
    });
}

void FindPowerArmorUnwearablesConditionFunctor::QueueAllFound(QueueAddonsFunctor &arQueueFunctor) {
    FoundDataA.ForEach([&](TESBoundObject *apObject) -> BSContainer::ForEachResult {
        if (apObject->GetFormType() == ARMO_ID) {
            TESObjectARMO *pobjArmor = static_cast<TESObjectARMO *>(apObject);
            const BSTArray<TESObjectARMO::ArmorAddon> *parmorModelA = pobjArmor->GetModelArray();
            if (parmorModelA)
                parmorModelA->ForEach(arQueueFunctor);
        }
        return BSContainer::Continue;
    });
}

void PreloadSwitchToPowerArmor(Actor &arWearer, TESObjectARMO &arArmorToPreload, TESObjectREFR &arArmorFurniture) {
    PreloadPowerArmor::NotifyOfPreloadPowerArmor();
    UnloadPowerArmorPreloadData(arWearer);

    TESRace *ppowerArmorRace = PowerArmor::GetPowerArmorRace();
    if (ppowerArmorRace) {
        ExtraPowerArmorPreload *pmodelExtra = new ExtraPowerArmorPreload();
        pmodelExtra->spPreloadedPowerArmorData = new QueuedFile(IO_TASK_PRIORITY_CRITICAL, nullptr, true);
        BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queuedModel(IO_TASK_PRIORITY_CRITICAL, pmodelExtra->spPreloadedPowerArmorData);
        QueueAddonsFunctor queueAddonsFunctor(queuedModel, arWearer.GetSex(), arWearer.QIsPlayer());

        arWearer.QExtra().CreateFurnitureEntryData(arArmorFurniture, *pmodelExtra->spPreloadedPowerArmorData);

        TESObjectARMO *pobjArmor = ppowerArmorRace->QFormSkin();
        if (pobjArmor) {
            const BSTArray<TESObjectARMO::ArmorAddon> *parmorModelA = pobjArmor->GetModelArray();
            if (parmorModelA)
                parmorModelA->ForEach(queueAddonsFunctor);
        }
        pobjArmor = arWearer.GetRace()->QFormSkin();
        if (pobjArmor) {
            const BSTArray<TESObjectARMO::ArmorAddon> *parmorModelA = pobjArmor->GetModelArray();
            if (parmorModelA)
                parmorModelA->ForEach(queueAddonsFunctor);
        }
        const BSTArray<TESObjectARMO::ArmorAddon> *parmorModelA = arArmorToPreload.GetModelArray();
        if (parmorModelA)
            parmorModelA->ForEach(queueAddonsFunctor);

        unsigned int uioriginalLoadLevel = ModelLoader::QInstance().GetTextureLoadLevel();
        unsigned int uidesiredLoadLevel = GetDesiredDegradeLevel(arArmorFurniture.GetLocationOnReference(), 0.0f);
        ModelLoader::QInstance().SetTextureLoadLevel(uidesiredLoadLevel);
        ModelLoader::BoundObjectInfo info(arArmorFurniture.GetObjectReference(), &arArmorFurniture, false);
        BSModelDB::DBTraits::ArgsType args(info.eLODFadeMult, true, false, uidesiredLoadLevel, true, true, false, true);

        bool bhelmetInFurniture = false;
        const ActorValueInfo *pheadCondition = PowerArmor::GetInternalHeadCondition(arWearer);
        if (arArmorFurniture.QInventoryList() && !arArmorFurniture.QInventoryList()->QEmpty()) {
            arArmorFurniture.ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                TESBoundObject *pobj = arItem.QObject();
                if (pobj) {
                    if (pobj->GetFormType() == ARMO_ID) {
                        BGSObjectInstanceExtra *pobjectInstanceExtra =
                            static_cast<BGSObjectInstanceExtra *>(arItem.QTopStack().QExtra().GetExtraData(EXTRA_OBJECTINSTANCE));
                        if (pobjectInstanceExtra)
                            pobjectInstanceExtra->Queue(queuedModel, args, arWearer.QIsPlayer());
                        if (static_cast<TESObjectARMO *>(arItem.QObject())->Protects(*pheadCondition, false))
                            bhelmetInFurniture = true;
                    } else if (PowerArmor::IsPowerArmorBattery(pobj)) {
                        BGSMod::Attachment::Mod *pcoreMod = GetModConstructedByObject(*pobj);
                        if (pcoreMod)
                            pcoreMod->Queue(queuedModel, args, arWearer.QIsPlayer());
                    }
                }
                return BSContainer::Continue;
            });
        }

        if (!bhelmetInFurniture) {
            FindPowerArmorUnwearablesConditionFunctor collectUnwearablesFunc(pheadCondition, &arWearer, false);
            arWearer.ForEachEquippedItem(collectUnwearablesFunc);
            collectUnwearablesFunc.QueueAllFound(queueAddonsFunctor);
        }
        ModelLoader::QInstance().SetTextureLoadLevel(uioriginalLoadLevel);

        ExtraAnimGraphPreload *pgraphExtra = new ExtraAnimGraphPreload(ppowerArmorRace);
        pgraphExtra->LoadAnimGraphs(arWearer, nullptr);

        arWearer.QExtra().AddExtra(pmodelExtra);
        arWearer.QExtra().AddExtra(pgraphExtra);
    }
}

bool DemandAndSetTextureDegrade(TESModel &arModel, bool abDegrade) {
    bool bresourceReady = false;
    if (arModel.GetModelLength() > 0) {
        BSModelDB::DBTraits::ArgsType argstype(LOD_MULT_ACTORS, false, false, ModelLoader::QInstance().GetTextureLoadLevel(), true, true, false, true);
        const char *pmodelName = arModel.GetModel();
        BSResource::EntryDB<BSModelDB::DBTraits>::HandleType handle;
        if (BSModelDB::Demand(pmodelName, handle, argstype) == BSResource::EC_NONE) {
            bresourceReady = true;
            NiPointer<NiNode> spnode(handle->QData());
            if (spnode)
                BSShaderUtil::SetTexturesCanDegrade(spnode, abDegrade);
        }
    }
    return bresourceReady;
}

SetAddonTextureDegradeFunctor::SetAddonTextureDegradeFunctor(SEX aeSex) : eSex(aeSex), bAllResourcesAvailable(true) {}

BSContainer::ForEachResult SetAddonTextureDegradeFunctor::operator()(const TESObjectARMO::ArmorAddon &arArmorAddon) {
    TESObjectARMA *parmorAddon = arArmorAddon.QArmorAddon();
    if (parmorAddon) {
        TESModel *pmodel = parmorAddon->GetBipedTESModel(eSex);
        if (pmodel)
            bAllResourcesAvailable = DemandAndSetTextureDegrade(*pmodel, false);
        pmodel = parmorAddon->GetBipedTESModel1stPerson(eSex);
        if (pmodel)
            bAllResourcesAvailable = DemandAndSetTextureDegrade(*pmodel, false);
    }
    return bAllResourcesAvailable ? BSContainer::Continue : BSContainer::Stop;
}

bool SetAddonTextureDegradeFunctor::QAllResourcesAvailable() {
    return bAllResourcesAvailable;
}

template <class Functor>
void ForEachArmorAddonToBeReequipped(Actor &arWearer, Functor &functor) {
    arWearer.ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        TESBoundObject *pobj = arItem.QObject();
        if (pobj && pobj->GetFormType() == ARMO_ID) {
            TESObjectARMO *parmor = static_cast<TESObjectARMO *>(pobj);
            arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                if (arStack.ShouldEquip() || (arStack.IsEquipped() && parmor && !parmor->HasKeyword(PowerArmor::GetArmorKeyword(), nullptr))) {
                    const BSTArray<TESObjectARMO::ArmorAddon> *parmorModelA = parmor ? parmor->GetModelArray() : nullptr;
                    if (parmorModelA)
                        parmorModelA->ForEach(functor);
                }
                return BSContainer::Continue;
            });
        }
        return BSContainer::Continue;
    });
}

}  // namespace

namespace PowerArmor {

void PreloadSwitchFromPowerArmor(Actor &arWearer, TESObjectREFR &arArmorFurniture) {
    UnloadPowerArmorPreloadData(arWearer);

    ExtraPowerArmorPreload *pmodelExtra = new ExtraPowerArmorPreload();
    pmodelExtra->spPreloadedPowerArmorData = new QueuedFile(IO_TASK_PRIORITY_CRITICAL, nullptr, true);
    BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queuedModel(IO_TASK_PRIORITY_CRITICAL, pmodelExtra->spPreloadedPowerArmorData);
    QueueAddonsFunctor queueAddonsFunctor(queuedModel, arWearer.GetSex(), arWearer.QIsPlayer());

    TESObjectARMO *pobjArmor = arWearer.GetRace()->QFormSkin();
    if (pobjArmor) {
        const BSTArray<TESObjectARMO::ArmorAddon> *parmorModelA = pobjArmor->GetModelArray();
        if (parmorModelA)
            parmorModelA->ForEach(queueAddonsFunctor);
    }
    ForEachArmorAddonToBeReequipped(arWearer, queueAddonsFunctor);

    ExtraAnimGraphPreload *pgraphExtra = new ExtraAnimGraphPreload(arWearer.GetRace());
    pgraphExtra->LoadAnimGraphs(arWearer, &arArmorFurniture);

    arWearer.QExtra().AddExtra(pmodelExtra);
    arWearer.QExtra().AddExtra(pgraphExtra);
}

void InitiatePowerArmorEnter(Actor &arWearer, TESObjectREFR &arArmorFurniture, bool abInstant) {
    BSPointerHandle<TESObjectREFR> hinactiveArmorHandle;
    arWearer.QExtra().GetPowerArmorHandle(hinactiveArmorHandle);
    if (hinactiveArmorHandle == BSUntypedPointerHandle<>::hNull)
        arWearer.QExtra().CreatePowerArmorExtraData();

    ArmorState earmorState = static_cast<ArmorState>(arWearer.QExtra().GetPowerArmorState());
    if (!abInstant && earmorState != ARMOR_STATE_NONE && earmorState != ARMOR_STATE_COUNT)
        BSWARNING(WARN_AI, "Actor '%s' (%08X) enters a power armor while in state %i", arWearer.GetFormEditorID(), arWearer.GetFormID(), earmorState);

    if (earmorState < ARMOR_STATE_IN)
        arWearer.QExtra().SetPowerArmorState(ARMOR_STATE_ENTERING);
    else if (earmorState == ARMOR_STATE_EXIT_LOADING_ACTOR)
        SwitchFromPowerArmorActorLoaded(arWearer, PROCESS_TYPE_COUNT);

    if (!abInstant) {
        PROCESS_TYPE currentProcessLevel = arWearer.GetProcessLevel();
        if (bPreloadPAEnter.Bool() && currentProcessLevel == PROCESS_TYPE_HIGH && arWearer.IsCellAttached()) {
            TESObjectARMO *ppowerArmorObject = GetPowerArmorArmorObject(arWearer, false);
            BSASSERT(2432, ppowerArmorObject, "Actor '%s' (%08X) has no power armor to load", arWearer.GetFormEditorID(), arWearer.GetFormID());
            if (ppowerArmorObject)
                PreloadSwitchToPowerArmor(arWearer, *ppowerArmorObject, arArmorFurniture);
        }

        NiPointer<Actor> spcameraTarget;
        PlayerCamera::QInstance().GetCameraTarget(spcameraTarget);
        if (spcameraTarget == &arWearer) {
            unsigned int uiFurnitureCollisionGroup = PlayerCamera::SetReferenceCollisionGroupToCamera(arArmorFurniture);
            arWearer.QExtra().SetPowerArmorCollisionGroup(uiFurnitureCollisionGroup);
        }
    }
    LevelFurniture(arArmorFurniture);
}

}  // namespace PowerArmor

namespace {

RemoveLeveledExtraFunctor::RemoveLeveledExtraFunctor() {}

void RemoveLeveledExtraFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().RemoveLevelItemExtra();
}

// What is crippled outside has nothing to do with what is crippled inside. The values stay as they are, only the effects come and go.
void RedoUndoLimbCrippledEffects(Actor &arActor, bool abRedo) {
    BSScrapArray<float> fPreModifiedConditionValues;
    fPreModifiedConditionValues.SetSize(ActorValue::GetAVTypeCount(ActorValue::CONDITION));

    unsigned int i = 0;
    ActorValue::ForEachActorValue([&](const ActorValueInfo &arInfo) -> BSContainer::ForEachResult {
        fPreModifiedConditionValues.SetAt(i, arActor.GetActorValue(arInfo));
        if (fPreModifiedConditionValues[i] <= 0.0f)
            arActor.ModActorValue(AVM_DAMAGE, arInfo, 1.0f - fPreModifiedConditionValues[i]);
        ++i;
        return BSContainer::Continue;
    }, ActorValue::CONDITION);

    if (abRedo)
        arActor.SetActorValue(ActorValue::QIGNORE_CRIPPLED_LIMBS(), 0.0f);
    else
        arActor.SetActorValue(ActorValue::QIGNORE_CRIPPLED_LIMBS(), 1.0f);

    i = 0;
    ActorValue::ForEachActorValue([&](const ActorValueInfo &arInfo) -> BSContainer::ForEachResult {
        if (fPreModifiedConditionValues[i] <= 0.0f)
            arActor.ModActorValue(AVM_DAMAGE, arInfo, fPreModifiedConditionValues[i] - 1.0f);
        ++i;
        return BSContainer::Continue;
    }, ActorValue::CONDITION);
}

}  // namespace

namespace PowerArmor {

void SwitchFromPowerArmorFurnitureLoaded(Actor &arWearer, PROCESS_TYPE aProcessTypeOverride) {
    BSPointerHandle<TESObjectREFR> hArmorFurniture(BSUntypedPointerHandle<>::hNull);
    if (arWearer.QExtra().GetPowerArmorHandle(hArmorFurniture)) {
        AutoMemContext tempMemContext(MC_GAME_ACTOR, true, BS_FILE, 2562);
        PROCESS_TYPE wearerProcessLevel = aProcessTypeOverride != PROCESS_TYPE_COUNT ? aProcessTypeOverride : arWearer.GetProcessLevel();
        TESObjectREFRPtr sparmorFurniture(hArmorFurniture);
        if (sparmorFurniture) {
            ExtraAnimGraphPreload *ppreloadExtra = static_cast<ExtraAnimGraphPreload *>(arWearer.QExtra().GetExtraData(EXTRA_ANIM_GRAPH_PRELOAD));
            if (ppreloadExtra && !ppreloadExtra->IsFinishedLoading()) {
                arWearer.QExtra().SetPowerArmorState(ARMOR_STATE_EXIT_AWAITING_PRELOAD);
            } else {
                if (ppreloadExtra)
                    ppreloadExtra->bUse = true;
                DoActorToFurnitureSwap(arWearer, *sparmorFurniture, wearerProcessLevel);
            }

            TESObjectCELL *pcell = arWearer.GetParentCell();
            if (!sparmorFurniture->GetHasOwner() && sparmorFurniture->GetParentCell() && pcell->GetOwner() &&
                (arWearer.QIsPlayer() || !pcell->IsActorCellOwner(&arWearer))) {
                if (arWearer.GetCanDoFavor(true))
                    sparmorFurniture->SetOwner(pPlayer->GetObjectReference());
                else
                    sparmorFurniture->SetOwner(arWearer.GetOriginalObjectReference());
            }

            if (arWearer.QIsPlayer()) {
                NiPointer<Actor> spcameraTarget;
                PlayerCamera::QInstance().GetCameraTarget(spcameraTarget);
                if (spcameraTarget == &arWearer) {
                    arWearer.QExtra().SetPowerArmorCollisionGroup(PlayerCamera::SetReferenceCollisionGroupToCamera(*sparmorFurniture));
                    PlayerCamera::QInstance().StartFurnitureMode(sparmorFurniture);
                    ExitPowerArmor::NotifyOfExitPowerArmor();
                }
                SendHUDMessage::SetPowerArmorMode(false);
                BSPrecomputedVisibility::EnableCameraZShift(false);
                pPlayer->DisablePowerArmorInteriorSounds();
                if (pPlayer->IsPipboyLightOn())
                    pPlayer->TogglePipboyLight();
                pPlayer->SetLastUsedPowerArmor(sparmorFurniture->GetHandle());
            }

            if (wearerProcessLevel > PROCESS_TYPE_MIDDLE_HIGH)
                SwitchFromPowerArmorActorLoaded(arWearer, PROCESS_TYPE_COUNT);
            BGSDynamicPersistenceManager::QInstance().DemoteReference(sparmorFurniture, GetPowerArmorRace(), false);
        }
    }
}

void SwitchFromPowerArmorActorLoaded(Actor &arWearer, PROCESS_TYPE aProcessTypeOverride) {
    BSPointerHandle<TESObjectREFR> hArmorFurniture(BSUntypedPointerHandle<>::hNull);
    if (arWearer.QExtra().GetPowerArmorHandle(hArmorFurniture)) {
        AutoMemContext tempMemContext(MC_GAME_ACTOR, true, BS_FILE, 2642);
        TESObjectREFRPtr sparmorFurniture(hArmorFurniture);
        PROCESS_TYPE processLevel = aProcessTypeOverride != PROCESS_TYPE_COUNT ? aProcessTypeOverride : arWearer.GetProcessLevel();
        if (sparmorFurniture) {
            arWearer.QExtra().SetPowerArmorState(ARMOR_STATE_EXITING);
            if (arWearer.GetCurrentAIProcess() && arWearer.GetCurrentAIProcess()->GetOccupiedFurniture() == BSUntypedPointerHandle<>::hNull &&
                processLevel == PROCESS_TYPE_HIGH) {
                arWearer.DisableCollision();
                NiPointer<Actor> spcameraTarget;
                PlayerCamera::QInstance().GetCameraTarget(spcameraTarget);
                if (spcameraTarget == &arWearer)
                    arWearer.QExtra().SetPowerArmorCollisionGroup(PlayerCamera::SetReferenceCollisionGroupToCamera(*sparmorFurniture));
                arWearer.PutActorInChairBedQuick(sparmorFurniture, 0);
            }
            EventHandlerInstance.RemoveListener();

            float fbatteryValue = arWearer.GetActorValue(ActorValue::QPOWER_ARMOR_BATTERY());
            if (fbatteryValue > 0.0f) {
                float fbatteryHealth = fbatteryValue / fNewBatteryCapacity.Float();
                if (fbatteryHealth < 1.0f)
                    ApplyDamageToBatteryItem(*sparmorFurniture, fbatteryHealth);
            } else {
                arWearer.RestoreActorValue(ActorValue::QACTION_POINTS(), fAPRestoredOnPowerArmorExit.Float());
            }

            for (unsigned int i = 0; i < 6; ++i)
                arWearer.DeleteModifiers(*pModLimbConditionActorValuesA[i]);
            arWearer.SetActorValue(ActorValue::QPOWER_ARMOR_BATTERY(), 0.0f);
            arWearer.DeleteModifiers(ActorValue::QPOWER_ARMOR_BATTERY());

            if (processLevel > PROCESS_TYPE_HIGH) {
                arWearer.QExtra().AddBadPositionExtra();
                FinalizePowerArmorExit(arWearer);
            }
            UnloadPowerArmorPreloadData(arWearer);
            RedoUndoLimbCrippledEffects(arWearer, true);
        } else {
            BSWARNING(WARN_DEFAULT, "Power armor extra data exists but the furniture has been deleted! Wearer will not be able to exit the power armor!");
        }
    }
}

void SwitchFromPowerArmorStart(Actor &arWearer) {
    BSPointerHandle<TESObjectREFR> hArmorFurniture(BSUntypedPointerHandle<>::hNull);
    bool bcreatedReference = false;
    char powerArmorState = arWearer.QExtra().GetPowerArmorState();
    arWearer.QExtra().GetPowerArmorHandle(hArmorFurniture);
    TESObjectREFRPtr sparmorFurniture(hArmorFurniture);

    if (powerArmorState == ARMOR_STATE_IN) {
        if (!sparmorFurniture || !sparmorFurniture->GetFullyLoaded3D()) {
            if (arWearer.QIsPlayer()) {
                BSInputDeviceManager::QInstance().SetInputDeviceLightState(DEVICE_LIGHT_STATE_POWER_ARMOR, false);
                ImageSpaceEffectModMenu::UsePowerArmorColor = false;
                pPlayer->SetActorDoingPlayerCommand(nullptr);
            }

            if (hArmorFurniture == BSUntypedPointerHandle<>::hNull) {
                // Who starts the game in power armor has no furniture yet.
                TESFurniture *parmorFurnitureBaseObject = arWearer.GetNPC() ? arWearer.GetNPC()->QPowerArmorFurniture() : nullptr;
                if (!parmorFurnitureBaseObject)
                    parmorFurnitureBaseObject = GetDefaultFrameFurniture();
                if (parmorFurnitureBaseObject) {
                    NiPoint3 direction(0.0f, 0.0f, arWearer.GetHeading());
                    NEW_REFR_DATA refData(parmorFurnitureBaseObject, arWearer.GetLocationOnReference(), direction,
                                          arWearer.GetParentCell(), arWearer.GetWorldSpace(), nullptr, nullptr, nullptr, false, true, nullptr, nullptr,
                                          false);
                    hArmorFurniture = TESDataHandler::QInstance().CreateReferenceAtLocation(refData);
                    if (hArmorFurniture != BSUntypedPointerHandle<>::hNull) {
                        sparmorFurniture = TESObjectREFRPtr(hArmorFurniture);
                        arWearer.QExtra().SetPowerArmorHandle(hArmorFurniture);
                        bcreatedReference = true;
                        sparmorFurniture->SetOwner(arWearer.GetOriginalObjectReference());
                        if (!arWearer.GetLinkedRef(GetLinkedFurnitureKeyword()) && sparmorFurniture)
                            arWearer.SetLinkedRef(sparmorFurniture, GetLinkedFurnitureKeyword());
                    }
                }
            }

            if (hArmorFurniture != BSUntypedPointerHandle<>::hNull) {
                AutoMemContext tempMemContext(MC_GAME_ACTOR, true, BS_FILE, 2788);
                if (sparmorFurniture) {
                    sparmorFurniture->SetFirstFreeMarkerReserved(&arWearer, true);

                    TESObjectARMO *parmorToUnequip = GetPowerArmorArmorObject(arWearer, false);
                    const ExtraDataList *pframeExtra = GetInventoryObjectFirstStackExtra(arWearer, *parmorToUnequip);
                    BGSObjectInstanceExtra *pframeModExtra =
                        pframeExtra ? static_cast<BGSObjectInstanceExtra *>(pframeExtra->GetExtraData(EXTRA_OBJECTINSTANCE)) : nullptr;
                    if (!pframeModExtra || pframeModExtra->GetNumMods(false) == 0) {
                        TESBoundObject *pbatteryObject = GetBatteryObject(*sparmorFurniture);
                        if (pbatteryObject) {
                            TESObjectREFR::RemoveItemData data(pbatteryObject, 1, IRR_NONE, UINT_MAX, nullptr, nullptr, nullptr);
                            sparmorFurniture->RemoveItem(data);
                        }
                    }

                    if (arWearer.GetProcessLevel() <= PROCESS_TYPE_HIGH && bPreloadPAExit.Bool() && arWearer.IsCellAttached() &&
                        !arWearer.QExtra().HasExtra(EXTRA_ANIM_GRAPH_PRELOAD))
                        PreloadSwitchFromPowerArmor(arWearer, *sparmorFurniture);

                    if (!bcreatedReference) {
                        NiPoint3 pos(arWearer.GetLocationOnReference());
                        sparmorFurniture->SetLocationOnReference(pos);
                        if (arWearer.QIsPlayer())
                            sparmorFurniture->SetLocationOnReferenceZ(pos.z + 200.0f);
                        sparmorFurniture->SetAngleOnReferenceZ(arWearer.GetHeading());
                        if (sparmorFurniture->GetParentCell() != arWearer.GetParentCell()) {
                            TESObjectREFR::MoveRefToNewSpace(sparmorFurniture, arWearer.GetParentCell(), arWearer.GetWorldSpace());
                            sparmorFurniture->AddChange(0x400);
                        }
                        sparmorFurniture->Enable(true);
                    }

                    if (arWearer.QIsPlayer())
                        sparmorFurniture->DisableInputForPlayer("SwitchFromPowerArmor", 0x5e5);
                    arWearer.QExtra().SetPowerArmorState(ARMOR_STATE_EXIT_LOADING_FURNITURE);
                    if (arWearer.GetProcessLevel() > PROCESS_TYPE_MIDDLE_HIGH)
                        SwitchFromPowerArmorFurnitureLoaded(arWearer, PROCESS_TYPE_COUNT);
                }
            }
        }
    } else {
        BSWARNING(WARN_AI, "Actor '%s' (%08X) trying to exit power armor while their state is %d, this will be ignored", arWearer.GetFormEditorID(),
                  arWearer.GetFormID(), powerArmorState);
    }
}

void QueueFurnitureVisualsSync(TESObjectREFR &arFurniture, QueueData &arQueueData) {
    if (arFurniture.QInventoryList() && !arFurniture.QInventoryList()->QEmpty()) {
        arFurniture.ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            TESBoundObject *pobj = arItem.QObject();
            if (pobj) {
                if (pobj->GetFormType() == ARMO_ID) {
                    BGSObjectInstanceExtra *pobjectInstanceExtra =
                        static_cast<BGSObjectInstanceExtra *>(arItem.QTopStack().QExtra().GetExtraData(EXTRA_OBJECTINSTANCE));
                    if (pobjectInstanceExtra)
                        pobjectInstanceExtra->Queue(arQueueData);
                } else if (IsPowerArmorBattery(pobj)) {
                    BGSMod::Attachment::Mod *pcoreMod = GetModConstructedByObject(*pobj);
                    if (pcoreMod)
                        pcoreMod->Queue(*arQueueData.pQueue, *arQueueData.pArgs, false);
                }
            }
            return BSContainer::Continue;
        });
    }
}

void HandleFurniture3DLoad(TESObjectREFR &arFurniture) {
    SyncFurnitureVisualsToInventory(arFurniture, false, nullptr, false);
}

void SyncFurnitureVisualsToInventory(TESObjectREFR &arFurniture, bool abForce3dUpdate, BGSInventoryItem *apTempItemToAdd, bool abHideCore) {
    bool bcheckforPreviewObject = apTempItemToAdd != nullptr;
    if (apTempItemToAdd)
        arFurniture.AddTemporaryInventoryItem(*apTempItemToAdd);

    NiNode *pfurn3d = arFurniture.Get3D() ? arFurniture.Get3D()->IsNode() : nullptr;
    if (pfurn3d) {
        BGSObjectInstanceExtra *ppreFurnitureinstanceExtra = static_cast<BGSObjectInstanceExtra *>(arFurniture.QExtra().GetExtraData(EXTRA_OBJECTINSTANCE));
        if (ppreFurnitureinstanceExtra) {
            BSScrapArray<const BGSMod::Attachment::Mod *> amodsToRemove(6);
            ppreFurnitureinstanceExtra->ForEachAttachmentAndIndex([&](BGSMod::Attachment::Mod &arMod, unsigned char) -> BSContainer::ForEachResult {
                amodsToRemove.Add(&arMod);
                return BSContainer::Continue;
            }, false);
            RemoveModGeometry(pfurn3d, amodsToRemove);
        }
    }
    arFurniture.QExtra().RemoveExtra(EXTRA_OBJECTINSTANCE);

    if (arFurniture.QInventoryList() && !arFurniture.QInventoryList()->QEmpty()) {
        BGSObjectInstanceExtra *pfurnitureInstanceExtra = new BGSObjectInstanceExtra();
        arFurniture.QExtra().AddExtra(pfurnitureInstanceExtra);

        const BGSInventoryItem *ppreviewItem = nullptr;
        const BGSInventoryItem::Stack *ppreviewStack = nullptr;
        if (bcheckforPreviewObject) {
            arFurniture.ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                TESBoundObject *pobj = arItem.QObject();
                if (pobj && pobj->GetFormType() == ARMO_ID) {
                    arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                        if (arStack.IsTemporary()) {
                            ppreviewItem = &arItem;
                            ppreviewStack = &arStack;
                        }
                        return ppreviewItem ? BSContainer::Stop : BSContainer::Continue;
                    });
                }
                return BSContainer::Continue;
            });
        }

        arFurniture.ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            TESBoundObject *pobj = arItem.QObject();
            if (pobj) {
                if (pobj->GetFormType() == ARMO_ID) {
                    if (pfurn3d) {
                        arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                            bool add = true;
                            if (ppreviewItem && (ppreviewItem != &arItem || ppreviewStack != &arStack)) {
                                TESObjectARMO *parmo = static_cast<TESObjectARMO *>(pobj);
                                add = !parmo->FillsMatchingBipedSlots(static_cast<TESObjectARMO *>(ppreviewItem->QObject()));
                            }
                            if (add) {
                                BGSObjectInstanceExtra *pobjectInstanceExtra =
                                    static_cast<BGSObjectInstanceExtra *>(arStack.QExtra().GetExtraData(EXTRA_OBJECTINSTANCE));
                                if (pobjectInstanceExtra) {
                                    TBO_InstanceData *parmorinstdata = arStack.QExtra().GetInstanceData();
                                    pobjectInstanceExtra->ForEachAttachmentAndIndex([&](const BGSMod::Attachment::Mod &arMod, unsigned char) -> BSContainer::ForEachResult {
                                        if (arMod.TryAttach3DRecurse(pfurn3d, nullptr, parmorinstdata))
                                            pfurnitureInstanceExtra->AddMod(arMod, 0, 1, true);
                                        return BSContainer::Continue;
                                    }, false);
                                }
                            }
                            return BSContainer::Continue;
                        });
                    }
                } else if (IsPowerArmorBattery(pobj)) {
                    BGSMod::Attachment::Mod *pcoreMod = GetModConstructedByObject(*pobj);
                    if (pcoreMod) {
                        if (pfurn3d)
                            pcoreMod->TryAttach3DRecurse(pfurn3d, nullptr, nullptr);
                        pfurnitureInstanceExtra->AddMod(*pcoreMod, 0, 1, true);
                    }
                    if (pfurn3d && abHideCore) {
                        pfurn3d->ForEachChild([&](NiAVObject *apObj) -> BSContainer::ForEachResult {
                            if (apObj && apObj->IsGeometry()) {
                                const BSConnectPoint::ChildOrigin *powningFormIDExtra = BSConnectPoint::ChildOrigin::Find(apObj);
                                if (powningFormIDExtra && powningFormIDExtra->QID() == pcoreMod->GetFormID())
                                    apObj->SetAppCulled(true);
                            }
                            return BSContainer::Continue;
                        });
                    }
                }
            }
            return BSContainer::Continue;
        });
    }

    if (pfurn3d && abForce3dUpdate) {
        NiUpdateData updateData;
        pfurn3d->Update(updateData);
    }
}

void ResetActorInPowerArmor(Actor &arWearer, bool abRemoveItems) {
    BSPointerHandle<TESObjectREFR> harmorfurniture(BSUntypedPointerHandle<>::hNull);
    arWearer.QExtra().GetPowerArmorHandle(harmorfurniture);
    TESObjectREFRPtr spfurnref(harmorfurniture);
    if (spfurnref) {
        spfurnref->QExtra().RemoveExtra(EXTRA_OBJECTINSTANCE);
        spfurnref->Enable(true);
        spfurnref->ResetInventory(false);
    }
    if (abRemoveItems) {
        TESObjectARMO *parmorToUnequip = GetPowerArmorArmorObject(arWearer, false);
        arWearer.SetEquipStateLocked(parmorToUnequip, false);
        TESObjectREFR::RemoveItemData data(parmorToUnequip, 1, IRR_NONE, UINT_MAX, nullptr, nullptr, nullptr);
        arWearer.RemoveItem(data);
        TransferWornArmorToFurniture(nullptr, arWearer, *parmorToUnequip);
    }
    arWearer.QExtra().RemoveExtra(EXTRA_POWER_ARMOR);
}

}  // namespace PowerArmor

namespace {

void RemoveArmorFromBiped(TESObjectARMO &arArmor, BSTSmartPointer<BipedAnim> &arspBiped) {
    if (arspBiped) {
        for (unsigned int i = 0; i < BIPED_OBJECT_COUNT; ++i) {
            if (arArmor.FillsBipedSlot(static_cast<BIPED_OBJECT>(i)))
                arspBiped->RemovePart(static_cast<BIPED_OBJECT>(i), true);
        }
    }
}

}  // namespace

namespace PowerArmor {

void AddRemoveBatteryMod(Actor &arWearer, bool abAdd) {
    TESBoundObject *pbatteryObj = GetDefaultBatteryObject();
    BGSMod::Attachment::Mod *pbatteryMod = nullptr;
    TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
        if (apForm && !apForm->GetDeleted()) {
            BGSConstructibleObject *pconstructObject = static_cast<BGSConstructibleObject *>(apForm);
            TESForm *prequiredObject = GetFirstRequiredItem(*pconstructObject);
            if (prequiredObject && prequiredObject->GetFormID() == pbatteryObj->GetFormID() && pconstructObject->QCreatedItem() &&
                pconstructObject->QCreatedItem()->GetFormType() == OMOD_ID)
                pbatteryMod = static_cast<BGSMod::Attachment::Mod *>(pconstructObject->QCreatedItem());
        }
        return pbatteryMod ? BSContainer::Stop : BSContainer::Continue;
    });

    if (pbatteryMod) {
        TESObjectARMO *pframe = GetPowerArmorArmorObject(arWearer, false);
        if (!abAdd)
            arWearer.SetActorValue(ActorValue::QPOWER_ARMOR_BATTERY(), -1.0f);
        BSASSERT(3159, pframe, "Actor '%s' (%08X) has no power armor frame", arWearer.GetFormEditorID(), arWearer.GetFormID());
        if (pframe) {
            BGSInventoryItem::CheckStackIDFunctor compareFunc(0);
            BGSInventoryItem::ModifyModDataFunctor recreateFunc(pbatteryMod, UCHAR_MAX, abAdd, nullptr);
            arWearer.FindAndWriteStackDataForInventoryItem(pframe, compareFunc, recreateFunc, BGSInventoryList::StandardObjectCompareCallbackFn, false);

            arWearer.SetEquipStateLocked(pframe, false);
            ActorEquipManager::QInstance().UnequipObject(&arWearer, pframe, 1, nullptr, UINT_MAX, false, false, false, false, nullptr);
            ActorEquipManager::QInstance().EquipObject(&arWearer, pframe, 0, 1, nullptr, false, false, false, false, false);
            arWearer.SetEquipStateLocked(pframe, true);

            BSTSmartPointer<BipedAnim> spwearerBipedAnim = arWearer.GetBiped();
            RemoveArmorFromBiped(*pframe, spwearerBipedAnim);
            if (arWearer.QIsPlayer()) {
                spwearerBipedAnim = static_cast<TESObjectREFR &>(arWearer).GetBiped(pPlayer->Is3rdPersonVisible());
                RemoveArmorFromBiped(*pframe, spwearerBipedAnim);
            }
        }
    }
}

}  // namespace PowerArmor

namespace {

void HandleBatteryAddedToEnteringActor(TESBoundObject &arBattery, BSTSmartPointer<ExtraDataList> &arspNewArmorExtra) {
    BGSMod::Attachment::Mod *pbatteryMod = GetModConstructedByObject(arBattery);
    if (pbatteryMod) {
        if (!arspNewArmorExtra)
            arspNewArmorExtra = new ExtraDataList();
        BGSObjectInstanceExtra *pobjectInstanceExtra = static_cast<BGSObjectInstanceExtra *>(arspNewArmorExtra->GetExtraData(EXTRA_OBJECTINSTANCE));
        if (!pobjectInstanceExtra) {
            pobjectInstanceExtra = new BGSObjectInstanceExtra();
            arspNewArmorExtra->AddExtra(pobjectInstanceExtra);
        }
        pobjectInstanceExtra->AddMod(*pbatteryMod, 0, 1, true);
    }
}

}  // namespace

namespace PowerArmor {

void SwitchToPowerArmor(Actor &arWearer, TESObjectREFR *apArmorFurniture, bool abFromFurnitureEnter) {
    AutoMemContext tempMemContext(MC_GAME_ACTOR, true, BS_FILE, 3222);
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);

    TESFurniture *pfurnitureBaseObject = !apArmorFurniture && arWearer.GetNPC() ? arWearer.GetNPC()->QPowerArmorFurniture() : nullptr;
    if (!abFromFurnitureEnter) {
        BSPointerHandle<TESObjectREFR> hinactiveArmorHandle;
        arWearer.QExtra().GetPowerArmorHandle(hinactiveArmorHandle);
        if (hinactiveArmorHandle == BSUntypedPointerHandle<>::hNull)
            arWearer.QExtra().CreatePowerArmorExtraData();
        arWearer.QExtra().SetPowerArmorState(ARMOR_STATE_ENTERING);
    }

    RedoUndoLimbCrippledEffects(arWearer, false);
    for (unsigned int i = 0; i < 6; ++i)
        arWearer.SetActorValue(*pModLimbConditionActorValuesA[i], 0.0f);

    arWearer.AddChange(0x80000000);
    if (apArmorFurniture)
        arWearer.QExtra().SetPowerArmorHandle(apArmorFurniture->GetHandle());

    TESObjectARMO *parmorToEquip = GetPowerArmorArmorObject(arWearer, false);
    BGSInventoryItem::FindEquippedStackFunctor findEquippedStack;
    BGSInventoryItem::SetFlagFunctor setShouldEquip(BGSInventoryItem::Stack::INV_SHOULD_EQUIP, true);
    arWearer.FindAndWriteStackDataForInventoryItem(parmorToEquip, findEquippedStack, setShouldEquip, CompareObjectFormTypes, true);

    const ActorValueInfo *pheadCondition = GetInternalHeadCondition(arWearer);
    if (pheadCondition) {
        FindPowerArmorUnwearablesConditionFunctor collectUnwearablesFunc(pheadCondition, &arWearer, true);
        arWearer.ForEachEquippedItem(collectUnwearablesFunc);
        collectUnwearablesFunc.UnequipAllFound();
    }

    PROCESS_TYPE currentProcessLevel = arWearer.GetProcessLevel();
    InitializePowerArmorRaceExtra(arWearer);

    BSTSmartPointer<ExtraDataList> spnewArmorExtra;
    if (apArmorFurniture) {
        TESForm *pownership = apArmorFurniture->GetOwner();
        if (!pownership && apArmorFurniture->GetParentCell())
            pownership = apArmorFurniture->GetParentCell()->GetOwner();
        if (pownership && !apArmorFurniture->IsAnOwner(&arWearer, true, false) && !apArmorFurniture->QExtra().GetOwnedNoCrime()) {
            TBO_InstanceData *pinstanceData = apArmorFurniture->QExtra().GetInstanceData();
            BGSObjectInstance objInstance(apArmorFurniture->GetObjectReference(), pinstanceData);
            arWearer.StealAlarm(apArmorFurniture, &objInstance, 1, 0, pownership, false);
        }

        if (!apArmorFurniture->QInventoryList())
            apArmorFurniture->InitLeveledItems();
        if (apArmorFurniture->MakeInventoryChanges()) {
            BSTArray<BGSInventoryItem> aItemsToMove(6);
            TESBoundObject *pFusionCore = nullptr;
            apArmorFurniture->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                TESBoundObject *pobj = arItem.QObject();
                if (pobj && pobj->GetFormType() == ARMO_ID) {
                    if (arItem.QTopStack().QExtra().HasExtra(EXTRA_LEVELITEM)) {
                        BGSInventoryItem::CheckStackIDFunctor findStackFunctor(0);
                        RemoveLeveledExtraFunctor removeExtraFunctor;
                        apArmorFurniture->FindAndWriteStackDataForInventoryItem(arItem.QObject(), findStackFunctor, removeExtraFunctor, CompareObjects, true);
                    }
                    aItemsToMove.Add(pobj, arItem.QTopStack());
                } else if (IsPowerArmorBattery(pobj)) {
                    pFusionCore = pobj;
                }
                return BSContainer::Continue;
            });

            aItemsToMove.ForEach([&](const BGSInventoryItem &arMovedItem) -> BSContainer::ForEachResult {
                unsigned int uistackcount = 0;
                TESObjectREFR::RemoveItemData data(arMovedItem.QObject(), 1, IRR_STORE_IN_CONTAINER, 0, &arWearer, nullptr, nullptr);
                apArmorFurniture->RemoveItem(data);

                arWearer.ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                    BSContainer::ForEachResult containerResult = BSContainer::Continue;
                    if (arItem.QObject() == arMovedItem.QObject()) {
                        arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                            if (arMovedItem.QTopStack() == arStack)
                                containerResult = BSContainer::Stop;
                            else
                                ++uistackcount;
                            return containerResult;
                        });
                        if (uistackcount >= arItem.GetStackCount())
                            uistackcount = 0;
                    }
                    return containerResult;
                });
                ActorEquipManager::QInstance().EquipObject(&arWearer, arMovedItem.QObject(), uistackcount, 1, nullptr, false, false, false, false, false);
                return BSContainer::Continue;
            });

            if (pFusionCore)
                HandleBatteryAddedToEnteringActor(*pFusionCore, spnewArmorExtra);
        }
    } else if (pfurnitureBaseObject) {
        TESContainer *pfurnContainer = pfurnitureBaseObject->GetContainer();
        if (pfurnContainer) {
            unsigned int uibatteryCount = 0;
            pfurnContainer->ForEachContainerObject([&](ContainerObject *apContObj) -> BSContainer::ForEachResult {
                if (apContObj && apContObj->pObj) {
                    if (apContObj->pObj->GetFormType() == LVLI_ID) {
                        TESLevItem *plevitem = static_cast<TESLevItem *>(apContObj->pObj);
                        unsigned int uicalclevel = arWearer.GetCalcLevel(false);
                        BSScrapArray<CALCED_OBJECT> calcobjA(16);
                        plevitem->CalculateCurrentFormList(uicalclevel, 1, calcobjA, LeveledListAllBelowForce::DEFAULT, true, nullptr, nullptr);
                        arWearer.AddCalcedObjectsToInventory(calcobjA, true, nullptr);
                        calcobjA.ForEach([&](const CALCED_OBJECT &arObject) -> BSContainer::ForEachResult {
                            if (arObject.pObject) {
                                if (arObject.pObject->GetFormType() == ARMO_ID) {
                                    ActorEquipManager::QInstance().EquipObject(&arWearer, static_cast<TESBoundObject *>(arObject.pObject), 0, 1, nullptr, false,
                                                                               false, false, false, false);
                                } else if (IsPowerArmorBattery(static_cast<TESBoundObject *>(arObject.pObject)) && uibatteryCount == 0) {
                                    TESObjectREFR::RemoveItemData data(static_cast<TESBoundObject *>(arObject.pObject), 1, IRR_NONE, 0, nullptr, nullptr,
                                                                       nullptr);
                                    data.pOtherContainer = apArmorFurniture;
                                    arWearer.RemoveItem(data);
                                    HandleBatteryAddedToEnteringActor(*static_cast<TESBoundObject *>(arObject.pObject), spnewArmorExtra);
                                    ++uibatteryCount;
                                }
                            }
                            return BSContainer::Continue;
                        });
                    } else if (apContObj->pObj->GetFormType() == ARMO_ID) {
                        arWearer.AddInventoryItem(apContObj->pObj, nullptr, 1, nullptr, nullptr, nullptr);
                        ActorEquipManager::QInstance().EquipObject(&arWearer, apContObj->pObj, 0, 1, nullptr, false, false, false, false, false);
                    } else if (IsPowerArmorBattery(apContObj->pObj) && uibatteryCount == 0) {
                        HandleBatteryAddedToEnteringActor(*apContObj->pObj, spnewArmorExtra);
                        ++uibatteryCount;
                    }
                }
                return BSContainer::Continue;
            });
        }
    }

    if (apArmorFurniture)
        arWearer.QExtra().CreateFurnitureEntryData(*apArmorFurniture, IO_TASK_PRIORITY_CRITICAL);
    else if (pfurnitureBaseObject && currentProcessLevel <= PROCESS_TYPE_MIDDLE_HIGH)
        arWearer.QExtra().CreateFurnitureEntryData(*pfurnitureBaseObject, IO_TASK_PRIORITY_CRITICAL);

    if (spnewArmorExtra) {
        spnewArmorExtra->RemoveExtra(EXTRA_INSTANCE_DATA);
        spnewArmorExtra->CreateInstanceData(parmorToEquip, false);
    }
    arWearer.AddInventoryItem(parmorToEquip, spnewArmorExtra, 1, nullptr, nullptr, nullptr);
    ActorEquipManager::QInstance().EquipObject(&arWearer, parmorToEquip, 0, 1, nullptr, false, true, false, false, false);
    arWearer.SetEquipStateLocked(parmorToEquip, true);

    if (apArmorFurniture) {
        // The camera stays where it is while the body around it changes.
        NiTransform cameraTransform;
        NiTransform cameraTargetTransform;
        if (arWearer.QIsPlayer()) {
            NiAVObject *pcameraNode = PlayerCamera::QInstance().GetCameraNode();
            if (pcameraNode) {
                cameraTransform = pcameraNode->GetLocalTransform();
                static const BSFixedString camTarget("CamTarget");
                NiAVObject *ptargetBone = BSUtilities::GetObjectByName(pPlayer->Get3D(), camTarget, true, true);
                if (ptargetBone)
                    cameraTargetTransform = ptargetBone->GetLocalTransform();
            }
        }

        if (arWearer.GetCurrentAIProcess() && currentProcessLevel <= PROCESS_TYPE_MIDDLE_HIGH) {
            ExtraAnimGraphPreload *panimPreload = static_cast<ExtraAnimGraphPreload *>(arWearer.QExtra().GetExtraData(EXTRA_ANIM_GRAPH_PRELOAD));
            if (panimPreload) {
                if (panimPreload->IsFinishedLoading())
                    panimPreload->bUse = true;
                else
                    arWearer.QExtra().RemoveExtra(EXTRA_ANIM_GRAPH_PRELOAD);
            }
            arWearer.GetCurrentAIProcess()->Set3DUpdateFlag(static_cast<RESET_3D_FLAGS>(RESET_HAVOK | RESET_KEEP_HEAD | RESET_SKELETON));
            arWearer.GetCurrentAIProcess()->Update3dModel(&arWearer, true);
        }

        apArmorFurniture->QExtra().SetMultiBoundRef(nullptr);
        BGSDynamicPersistenceManager::QInstance().PromoteReference(apArmorFurniture, GetPowerArmorRace());
        TaskQueueInterface::GetInstance()->QueueDisableReference(apArmorFurniture);

        if (abFromFurnitureEnter) {
            TESObjectREFRPtr spref(arWearer.GetCurrentAIProcess()->GetCurrentFurniture());
            if (spref)
                spref->ReenableInputForPlayer();
            if (pPlayer->QLastUsedPowerArmor() == apArmorFurniture->GetHandle())
                pPlayer->RemoveLastUsedPowerArmor();
            arWearer.QExtra().SetPowerArmorState(ARMOR_STATE_IN);

            if (arWearer.QIsPlayer()) {
                NiAVObject *pcameraNode = PlayerCamera::QInstance().GetCameraNode();
                if (pcameraNode) {
                    pcameraNode->SetLocalTransform(cameraTransform);
                    static const BSFixedString camTarget("CamTarget");
                    NiAVObject *ptargetBone = BSUtilities::GetObjectByName(pPlayer->Get3D(), camTarget, true, true);
                    if (ptargetBone)
                        ptargetBone->SetLocalTransform(cameraTargetTransform);
                }
                TaskQueueInterface::GetInstance()->QueueStopInteractingQuick(arWearer.GetActorHandle(), true, false);
            } else {
                arWearer.StopInteractingQuick(true, false, true);
            }
        }
    }

    EventHandlerInstance.AddListener();
    if (arWearer.QIsPlayer()) {
        BSInputDeviceManager::QInstance().SetInputDeviceLightState(DEVICE_LIGHT_STATE_POWER_ARMOR, true);
        ImageSpaceEffectModMenu::UsePowerArmorColor = true;
        if (pPlayer->IsPipboyLightOn())
            pPlayer->TogglePipboyLight();
    } else {
        CombatController *pcombatController = arWearer.QCombatController();
        if (pcombatController)
            pcombatController->UpdateCurrentCombatStyle();
    }
    InitializeBatteryValue(arWearer, apArmorFurniture);
    arWearer.QExtra().SetPowerArmorState(ARMOR_STATE_IN);

    if (arWearer.QIsPlayer()) {
        SendHUDMessage::SetPowerArmorMode(true);
        BSPrecomputedVisibility::EnableCameraZShift(true);
    }
}

void FinalizePowerArmorExit(Actor &arWearer) {
    BSPointerHandle<TESObjectREFR> hArmorFurniture(BSUntypedPointerHandle<>::hNull);
    if (arWearer.QExtra().GetPowerArmorHandle(hArmorFurniture)) {
        unsigned int uiarmorCollisionGroup = UINT_MAX;
        if (arWearer.QExtra().GetPowerArmorCollisionGroup(uiarmorCollisionGroup) && uiarmorCollisionGroup != UINT_MAX) {
            TESObjectREFRPtr sparmorFurniture(hArmorFurniture);
            if (sparmorFurniture)
                PlayerCamera::RestoreReferenceCollisionGroup(*sparmorFurniture, uiarmorCollisionGroup);
        }

        CombatController *pcombatController = arWearer.QCombatController();
        if (pcombatController)
            pcombatController->UpdateCurrentCombatStyle();
    }
    arWearer.QExtra().DestroyPowerArmorExtraData();
}

void LoadGame(Actor &arWearer) {
    InitializePowerArmorRaceExtra(arWearer);

    if (arWearer.GetCurrentAIProcess()) {
        RESET_3D_FLAGS eresetFlags = static_cast<RESET_3D_FLAGS>(RESET_HAVOK | RESET_KEEP_HEAD);
        if (arWearer.GetProcessLevel() <= PROCESS_TYPE_MIDDLE_HIGH && !arWearer.GetCurrentAIProcess()->Get3DUpdateFlag(RESET_KEEP_HEAD))
            eresetFlags = static_cast<RESET_3D_FLAGS>(eresetFlags | RESET_SKELETON);
        arWearer.GetCurrentAIProcess()->ClearAll3DUpdateFlags();
        arWearer.GetCurrentAIProcess()->Set3DUpdateFlag(eresetFlags);
    }
    EventHandlerInstance.AddListener();

    TESObjectREFRPtr spfurnitureRef(GetArmorFurnitureHandle(arWearer));
    if (spfurnitureRef) {
        spfurnitureRef->QExtra().RemoveExtra(EXTRA_OBJECTINSTANCE);
        arWearer.QExtra().CreateFurnitureEntryData(*spfurnitureRef, IO_TASK_PRIORITY_CRITICAL);
    } else if (GetDefaultFrameFurniture()) {
        arWearer.QExtra().CreateFurnitureEntryData(*GetDefaultFrameFurniture(), IO_TASK_PRIORITY_CRITICAL);
    }

    if (arWearer.QIsPlayer())
        ImageSpaceEffectModMenu::UsePowerArmorColor = true;
}

void Update(Actor &arWearer, float afDelta) {
    if (arWearer.QIsPlayer() && arWearer.IsRunning())
        DrainPlayerBattery(fPowerArmorPowerDrainPerSecondRunning.Float() * afDelta);

    BSPointerHandle<TESObjectREFR> hArmorFurniture(BSUntypedPointerHandle<>::hNull);
    if (arWearer.QExtra().GetPowerArmorHandle(hArmorFurniture)) {
        TESObjectREFRPtr sparmorFurniture(hArmorFurniture);
        if (sparmorFurniture) {
            ExtraAnimGraphPreload *ppreloadExtra = static_cast<ExtraAnimGraphPreload *>(arWearer.QExtra().GetExtraData(EXTRA_ANIM_GRAPH_PRELOAD));
            char state = arWearer.QExtra().GetPowerArmorState();
            if (state >= ARMOR_STATE_EXIT_LOADING_FURNITURE && arWearer.GetWeaponMagicDrawn()) {
                arWearer.DrawWeaponMagicHands(false);
            } else if (state >= ARMOR_STATE_EXIT_LOADING_FURNITURE && arWearer.GetAnimationSpeed() > 5.0f) {
                arWearer.StopMoving(1.0f);
            } else if (state == ARMOR_STATE_EXIT_LOADING_FURNITURE) {
                if (sparmorFurniture->GetFullyLoaded3D())
                    SwitchFromPowerArmorFurnitureLoaded(arWearer, PROCESS_TYPE_COUNT);
            } else if (state == ARMOR_STATE_EXIT_LOADING_ACTOR) {
                if (!ppreloadExtra && arWearer.GetFullyLoaded3D() && arWearer.HasAnimationGraphManager() && arWearer.QInteractingState() == IS_NOT_INTERACTING &&
                    (!arWearer.QIsPlayer() || pPlayer->Is3rdPersonVisible())) {
                    AIProcess *pproc = arWearer.GetCurrentAIProcess();
                    if (pproc && pproc->AreInitialSubGraphsLoaded(arWearer, IO_TASK_PRIORITY_INVALID) &&
                        (pproc->GetProcessLevelType() >= PROCESS_TYPE_MIDDLE_HIGH || pproc->GetAll3DUpdateFlags() == 0)) {
                        if (!arWearer.QIsPlayer() && !IsExitLocationClear(arWearer, nullptr)) {
                            if (arWearer.GetCurrentAIProcess() && (!arWearer.GetCurrentAIProcess()->GetCurrentPackage() ||
                                                                   !arWearer.GetCurrentAIProcess()->GetCurrentPackage()->IsInterruptPackage()))
                                arWearer.InitiateClearPowerArmorExit();
                        } else {
                            SwitchFromPowerArmorActorLoaded(arWearer, PROCESS_TYPE_COUNT);
                        }
                    }
                }
            } else if (state == ARMOR_STATE_EXIT_AWAITING_PRELOAD) {
                if (!ppreloadExtra || ppreloadExtra->IsFinishedLoading()) {
                    if (ppreloadExtra)
                        ppreloadExtra->bUse = true;
                    DoActorToFurnitureSwap(arWearer, *sparmorFurniture, PROCESS_TYPE_COUNT);
                }
            }

            if (bPreloadPAExit.Bool() && arWearer.QIsPlayer() && arWearer.QExtra().GetPowerArmorState() == ARMOR_STATE_IN) {
                if (arWearer.QExtra().HasExtra(EXTRA_ANIM_GRAPH_PRELOAD)) {
                    ExtraPowerArmorPreload *ppaPreloadExtra =
                        static_cast<ExtraPowerArmorPreload *>(arWearer.QExtra().GetExtraData(EXTRA_POWER_ARMOR_PRELOAD));
                    if (ppaPreloadExtra && ppaPreloadExtra->spPreloadedPowerArmorData && !ppaPreloadExtra->bPostProcessed &&
                        ppaPreloadExtra->spPreloadedPowerArmorData->GetAllChildrenFinished()) {
                        SetAddonTextureDegradeFunctor degradeFunctor(arWearer.GetSex());
                        ForEachArmorAddonToBeReequipped(arWearer, degradeFunctor);
                        if (degradeFunctor.QAllResourcesAvailable())
                            ppaPreloadExtra->bPostProcessed = true;
                    }
                } else {
                    PreloadSwitchFromPowerArmor(arWearer, *sparmorFurniture);
                }
            }
        }
    }
}

void BatteryModifiedCallback(Actor *apActor, const ActorValueInfo &, float afOriginalValue, float afDelta, Actor *) {
    if (apActor) {
        float fbatteryBase = apActor->GetBaseActorValue(ActorValue::QPOWER_ARMOR_BATTERY());
        bool bbatteryGone = false;
        float fbatteryVal = afOriginalValue + afDelta;
        if (afOriginalValue >= 0.0f && fbatteryVal <= 0.01f && fbatteryBase > 0.0f) {
            FusionCoreConsumed::NotifyOfFusionCoreConsumed();
            if (apActor->QIsPlayer() && GetBatteryDepletedSound())
                PlaySoundAtPlayer(*GetBatteryDepletedSound());

            BSScrapArray<TESForm *> batteryList(1);
            if (apActor->GetKeywordItemCount(GetBatteryKeyword(), NO_FORM, false, &batteryList)) {
                const BGSInventoryItem *pfirstBattery = apActor->GetInventoryItem(static_cast<TESBoundObject *>(batteryList[0]));
                if (pfirstBattery) {
                    const ExtraDataList *pfirstBatteryExtra = pfirstBattery->GetExtraDataAt(0);
                    float fbatteryHealth = pfirstBatteryExtra ? pfirstBatteryExtra->GetHealthPerc() : -1.0f;
                    apActor->DeleteModifiers(ActorValue::QPOWER_ARMOR_BATTERY());
                    apActor->SetActorValue(ActorValue::QPOWER_ARMOR_BATTERY(), fNewBatteryCapacity.Float());
                    if (fbatteryHealth >= 0.0f)
                        apActor->ModActorValue(AVM_DAMAGE, ActorValue::QPOWER_ARMOR_BATTERY(),
                                               fNewBatteryCapacity.Float() * fbatteryHealth - fNewBatteryCapacity.Float());

                    if (apActor->QIsPlayer()) {
                        pPlayer->AddPlayerRemoveItemEvent(pfirstBattery->QObject(), nullptr, nullptr, REMOVE_TYPE_CONSUMED);
                        if (GetBatteryAutoLoadSound())
                            PlaySoundAtPlayer(*GetBatteryAutoLoadSound());
                        if (GetBatteryMaximumSound())
                            PlaySoundAtPlayer(*GetBatteryMaximumSound());
                    }
                    TESObjectREFR::RemoveItemData data(pfirstBattery->QObject(), 1, IRR_NONE, 0, nullptr, nullptr, nullptr);
                    apActor->RemoveItem(data);
                }
            } else {
                AddRemoveBatteryMod(*apActor, false);
                bbatteryGone = true;
            }
        } else if (apActor->QIsPlayer() && afDelta < 0.0f && fbatteryVal < fPowerArmorLowBatterySoundThreshold.Float() &&
                   afOriginalValue > fPowerArmorLowBatterySoundThreshold.Float() && GetBatteryCriticalSound()) {
            PlaySoundAtPlayer(*GetBatteryCriticalSound());
        }

        if (bbatteryGone || (afOriginalValue <= -1.0f && fbatteryVal != -1.0f))
            apActor->ForceUpdateCachedMovementType();
        if (fbatteryVal < -1.0f)
            apActor->DeleteModifiers(ActorValue::QPOWER_ARMOR_BATTERY());
    }
}

}  // namespace PowerArmor

namespace {

void RemoveModComponentItems(Actor &arWearer, BSScrapArray<const BGSMod::Attachment::Mod *> &arMods) {
    TESObjectREFRPtr spfurnitureRef(PowerArmor::GetArmorFurnitureHandle(arWearer));
    if (spfurnitureRef) {
        arMods.ForEach([&](const BGSMod::Attachment::Mod *pmod) -> BSContainer::ForEachResult {
            bool bfound = false;
            TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
                if (apForm && apForm->GetFormType() == COBJ_ID && !apForm->GetDeleted()) {
                    BGSConstructibleObject *pconstructObject = static_cast<BGSConstructibleObject *>(apForm);
                    if (pconstructObject->QCreatedItem() && pconstructObject->QCreatedItem()->GetFormID() == pmod->GetFormID()) {
                        bfound = true;
                        TESForm *prequiredItem = PowerArmor::GetFirstRequiredItem(*pconstructObject);
                        if (prequiredItem) {
                            BSASSERT(3898, prequiredItem->IsBoundObject(), "The item required to construct a mod is not a bound object");
                            TESObjectREFR::RemoveItemData data(static_cast<TESBoundObject *>(prequiredItem), 1, IRR_NONE, 0, nullptr, nullptr, nullptr);
                            spfurnitureRef->RemoveItem(data);
                        }
                    }
                }
                return bfound ? BSContainer::Stop : BSContainer::Continue;
            });
            return BSContainer::Continue;
        });
    }
}

}  // namespace
