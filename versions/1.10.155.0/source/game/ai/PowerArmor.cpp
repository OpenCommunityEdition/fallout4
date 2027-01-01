#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/xinisetting.h"
#include "game/ai/powerarmor.local.h"
#include "game/misc/mainstatus.h"
#include "shared/fileio/tesmodeldb.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/objects/tesobject.h"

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

CheckOutfitKeywordFunctor::CheckOutfitKeywordFunctor(BGSKeyword *apKeyword) : pKeyword(apKeyword), bfound(false) {}

bool CheckOutfitKeywordFunctor::QFoundKeyword() {
    return bfound;
}

EventHandler::EventHandler() : uiUseCount(0) {}

EventHandler::~EventHandler() {}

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
