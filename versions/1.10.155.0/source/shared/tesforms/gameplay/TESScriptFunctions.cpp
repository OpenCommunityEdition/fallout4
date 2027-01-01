#include <math.h>
#include "bsaudio/bsaudiomanager.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderproperty.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/gameenums.h"
#include "game/interface/menus/consolelog.h"
#include "game/magic/magictarget.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/serialize/data/util/hkdataobjectutil.local.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/tescondition.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/screensplatter.h"
#include "shared/sharedenums.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptfunctions.local.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/objects/bgstalkingactivator.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesweather.h"

extern NiPointer<PlayerCharacter> pPlayer;
extern TESGlobal *pPlayCredits;
extern TES *tes;
extern SettingT<INISettingCollection> bAllowScriptedAutosave;
extern BGSSaveLoadManager *pSaveLoadManager;
extern SettingT<INISettingCollection> bAllowScriptedForceSave;

bool Script::UnimplementedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    return false;
}

void Script::HandleMessageMenu(char acButtonPressed) {
    m_cButtonValue = acButtonPressed;
}

bool Script::GetDistanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetDistanceConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetWithinActivateDistanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetWithinActivateDistanceConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetInZoneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetInZoneConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

namespace {

AddToContainerFunctor::AddToContainerFunctor(int aiCount, BSScrapArray<CALCED_OBJECT> &arTempCont) : rTempCont(arTempCont),
                                             iCount(aiCount) {}

BSContainer::ForEachResult AddToContainerFunctor::operator()(TESForm *apForm) {
    if (apForm->IsBoundObject())
        TESLeveledList::AddCalcedObject(rTempCont, static_cast<TESBoundObject *>(apForm), iCount, 0, 0, 0);
    return BSContainer::Continue;
}

AddToRemoveAFunctor::AddToRemoveAFunctor(BSTArray<TESForm *, BSTArrayHeapAllocator> &arRemoveA) : rRemoveA(arRemoveA) {}

}  // namespace

bool Script::DuplicateAllItemsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    void *pValue = 0;
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &iValue))
        return false;
    if (apRefObject)
        apRefObject->CopyInventoryList(static_cast<TESObjectREFR *>(pValue), true, true);
    return true;
}

bool Script::GetOwnershipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (!pValue)
        pValue = pPlayer->GetObjectReference();
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetOwnershipConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    return true;
}

bool Script::PurgeCellBuffers(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    tes->PurgeBufferedCells();
    return true;
}

bool Script::ForceWeather(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    void *pValue = 0;
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &iValue))
        return false;
    TaskQueueInterface::GetInstance()->QueueForceWeather(static_cast<TESWeather *>(pValue), iValue != 0);
    return true;
}

bool Script::ReleaseWeatherOverride(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    Sky::GetInstance()->ReleaseWeatherOverride();
    return true;
}

bool Script::ApplyImageSpaceModifier(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    void *pValue = 0;
    float fValue = 1.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &fValue))
        return false;
    ImageSpaceModifierInstanceForm::Trigger(static_cast<TESImageSpaceModifier *>(pValue), fValue,
        apRefObject ? apRefObject->Get3D(false) : 0);
    return true;
}

bool Script::RemoveImageSpaceModifier(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    void *pValue = 0;
    float fValue = 1.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &fValue))
        return false;
    ImageSpaceModifierInstanceForm::Stop(static_cast<TESImageSpaceModifier *>(pValue));
    return true;
}

bool Script::ApplyImageSpaceModifierCrossFade(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    float fValue = 1.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &fValue))
        return false;
    ImageSpaceModifierInstanceForm::TriggerCrossFade(static_cast<TESImageSpaceModifier *>(pValue), fValue);
    return true;
}

bool Script::RemoveImageSpaceModifierCrossFade(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fValue = 1.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue))
        return false;
    ImageSpaceModifierInstanceForm::StopCrossFade(fValue);
    return true;
}

bool Script::ShowViewerStringsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    return true;
}

bool Script::TriggerHUDShudderFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    return true;
}

bool Script::SetAllVisible(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    Actor::bAllPointsVisible = iValue != 0;
    return true;
}

bool Script::HasLoaded3DFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasLoaded3DConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetActorValueConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetActorValuePercentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetActorValuePercentConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::IsUniqueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsUniqueConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetPermanentActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetPermanentActorValueConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::SetSizeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue))
        return false;
    Actor *pActor = dynamic_cast<Actor *>(apRefObject);
    if (pActor) {
        bhkCharacterController *pCharController = pActor->GetCharController();
        if (pCharController)
            pCharController->SetSize(fValue);
    }
    return true;
}

bool Script::GetStaminaPercentageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetStaminaPercentageConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetHealthPercentageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetHealthPercentageConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetBaseActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetBaseActorValueConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetCauseofDeathFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetCauseofDeathConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsLimbGoneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsLimbGoneConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetKillingBlowLimbFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetKillingBlowLimbConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetCurrentTimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams;
    return GetCurrentTimeConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetSecondsPassedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams;
    return GetSecondsPassedConditionFunction(kConditionCheckParams, apScript, 0, afReturnValue);
}

bool Script::SkipAnimFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    return true;
}

bool Script::StopCombatAlarmOnActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    if (apRefObject) {
        Actor *pActor = dynamic_cast<Actor *>(apRefObject);
        if (pActor) {
            ProcessLists::QInstance().StopCombatandAlarmonActor(pActor, false);
            pActor->StopCombat();
            pActor->SetAngryAtPlayer(false);
        }
    }
    return true;
}

bool Script::GetScaleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetScaleConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

void Script::SetScaleBase(TESObjectREFR *apRefObject, float afValue) {
    if (apRefObject) {
        apRefObject->SetScale(afValue);
        apRefObject->SetAltered(true);
    }
}

bool Script::GetLOSFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetLOSConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::DispelAllSpellsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    if (apRefObject) {
        Actor *pActor = dynamic_cast<Actor *>(apRefObject);
        if (pActor)
            pActor->DispelAllSpells(false);
    }
    return true;
}

bool Script::CalcPathToPointFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    return true;
}

bool Script::ScriptEffectStartFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    if (apScriptLocals && apScriptLocals->m_pScriptEffectData && apScriptLocals->m_pScriptEffectData->m_bScriptEffectStart)
        afReturnValue = 1.0f;
    return true;
}

bool Script::ScriptEffectFinishFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    if (apScriptLocals && apScriptLocals->m_pScriptEffectData && apScriptLocals->m_pScriptEffectData->m_bScriptEffectFinish)
        afReturnValue = 1.0f;
    return true;
}

bool Script::ScriptEffectUpdateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    if (apScript && &apScript->m_header && apScript->m_header.bIsMagicEffectScript)
        afReturnValue = 1.0f;
    return true;
}

bool Script::ScriptEffectElapsedTimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    if (apScriptLocals && apScriptLocals->m_pScriptEffectData)
        afReturnValue = apScriptLocals->m_pScriptEffectData->m_fSecondsElapsed;
    return true;
}

bool Script::GetDisabledFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetDisabledConditionFunction(kConditionCheckParams, apScriptLocals, 0, afReturnValue);
}

bool Script::GetLockedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetLockedConditionFunction(kConditionCheckParams, apScriptLocals, 0, afReturnValue);
}

bool Script::GetLockLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetLockLevelConditionFunction(kConditionCheckParams, apScriptLocals, 0, afReturnValue);
}

bool Script::GetIsLockBrokenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsLockBrokenConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsVoiceTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsVoiceTypeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::CreateFullCopyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::DeleteFullCopyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::Autosave(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                      unsigned int &auiOffset) {
    if (bAllowScriptedAutosave.Bool())
        pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::QUEUED_AUTO_SAVE);
    return true;
}

bool Script::ForceSave(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                       unsigned int &auiOffset) {
    if (bAllowScriptedForceSave.Bool() && pSaveLoadManager->CanSave(-1))
        pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::QUEUED_FORCE_SAVE);
    return true;
}

bool Script::GetDisease(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetDiseaseConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetClothingValue(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetClothingValueConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::SameFaction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return SameFactionConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::SameRace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                      unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return SameRaceConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::SameSex(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                     unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return SameSexConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetDetected(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetDetectedConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetDead(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                     unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetDeadConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetDying(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                      unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetDyingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetItemCount(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetItemCountConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetComponentCount(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetComponentCountConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetKeywordItemCount(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetKeywordItemCountConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::ResetHealthFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    if (apRefObject) {
        TESObjectREFR *pREFR = apRefObject->GetFormTypeAsChar() == 65 ? apRefObject : 0;
        if (pREFR)
            static_cast<Actor *>(pREFR)->RestoreFullHealthAndConditions();
    }
    return true;
}

bool Script::GetEquippedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetEquippedConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetGold(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                     unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetGoldConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetSleeping(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetSleepingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetSitting(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetSittingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsCurrentFurnitureRef(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsCurrentFurnitureRefConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::IsCurrentFurnitureObj(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsCurrentFurnitureObjConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::CurrentFurnitureHasKeyword(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return CurrentFurnitureHasKeywordConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetTalkedToPC(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetTalkedToPCConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetTalkedToPCParam(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams;
    return GetTalkedToPCConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetQuestRunning(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetQuestRunningConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetQuestCompleted(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetQuestCompletedConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetStage(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                      unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetStageConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::CompleteQuestFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (pValue)
        static_cast<TESQuest *>(pValue)->SetCompleted(true);
    return true;
}

bool Script::GetFactionRankDifference(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetFactionRankDifferenceConditionFunction(kConditionCheckParams, pValue, pValue2, afReturnValue);
}

bool Script::GetAlarmed(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetAlarmedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsPleasant(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsPleasantConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsCloudy(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsCloudyConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsRaining(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsRainingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsSnowing(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsSnowingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetWindSpeedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetWindSpeedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetWeatherPercentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetWeatherPercentConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsCurrentWeatherFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsCurrentWeatherConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetAttacked(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetAttackedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsCreature(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsCreatureConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetShouldAttack(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetShouldAttackConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetShouldHelp(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetShouldHelpConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::IsHostileToActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsHostileToActorConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetInCell(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                       unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetInCellConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetInWorldspace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetInWorldspaceConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::SetCellPublicFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    void *pValue = 0;
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &iValue))
        return false;
    if (pValue)
        static_cast<TESObjectCELL *>(pValue)->SetPublic(iValue > 0);
    return true;
}

bool Script::GetInSameCell(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetInSameCellConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetIsClass(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsClassConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetIsRace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                       unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsRaceConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetIsPlayableRace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsPlayableRaceConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetInFaction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetInFactionConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetIsID(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                     unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsIDConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::IsInListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsInListConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetIsChild(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsChildConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsUsedItem(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsUsedItemConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetIsRef(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                      unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsRefConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetFactionRank(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetFactionRankConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::SetFactionReaction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2,
        &iValue))
        return false;
    afReturnValue = 0.0f;
    if (pValue2 && pValue)
        static_cast<TESFaction *>(pValue)->SetFactionReaction(static_cast<TESFaction *>(pValue2), iValue);
    return true;
}

bool Script::ModFactionReaction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2,
        &iValue))
        return false;
    afReturnValue = 0.0f;
    if (pValue2 && pValue)
        static_cast<TESFaction *>(pValue)->ModFactionReaction(static_cast<TESFaction *>(pValue2), iValue);
    return true;
}

bool Script::GetXPForNextLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetXPForNextLevelConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetGlobalValue(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetGlobalValueConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetRandomPercent(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetRandomPercentConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetLevel(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                      unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetLevelConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetDeadCount(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetDeadCountConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::SetAlertFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    if (apRefObject) {
        Actor *pActor = dynamic_cast<Actor *>(apRefObject);
        if (pActor)
            pActor->SetAlert(iValue > 0);
    }
    return true;
}

bool Script::GetAlertFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetAlertConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetPlantedExplosiveFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetPlantedExplosiveConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::CompleteAllObjectivesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (pValue)
        static_cast<TESQuest *>(pValue)->SetAllObjectivesComplete();
    return true;
}

bool Script::FailAllObjectivesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (pValue)
        static_cast<TESQuest *>(pValue)->SetAllObjectivesFailed();
    return true;
}

void Script::CheckFlagFunction(unsigned int aiFlag, TESObjectREFR *apRefObject, TESForm *apActionForm, ScriptLocals *apScriptLocals,
                               float &afReturnValue) {
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(apActionForm, aiFlag))
        afReturnValue = 1.0f;
}

bool Script::OnAddFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 1))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnSellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 0x4000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::ActorOnEquipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 2))
        afReturnValue = 1.0f;
    return true;
}

bool Script::ActorOnUnequipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 8))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnEquipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 2))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnUnequipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 8))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnDropFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 4))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnActivateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (apRefObject) {
        if (apRefObject->GetAction(OBJECT_ACTION_ACTIVATE))
            afReturnValue = 1.0f;
        apRefObject->ClearAction(OBJECT_ACTION_USE_DEFAULT);
        apRefObject->ClearAction(OBJECT_ACTION_ACTIVATE);
    }
    return true;
}

bool Script::OnOpenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(0, 0x10000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnCloseFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(0, 0x20000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnGrabFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(0, 0x80000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnReleaseFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(0, 0x100000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnDestructionStageChangeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    int iValue = -2147483648;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(0, 0x200000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnHitFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 128))
        afReturnValue = 1.0f;
    return true;
}

namespace {

CheckFlagFunctor::CheckFlagFunctor(TESObjectREFR &arRef, float &arReturn, ScriptLocals &arLocals) : rRefObject(arRef),
                                   rScriptLocals(arLocals), rReturnValue(arReturn) {}

}  // namespace

bool Script::OnDeathFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 16))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnStartCombatFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 0x8000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnMurderFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 32))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnCombatEndFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(0, 64))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnSayToDoneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    void *pValue = 0;
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue);
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 0x40000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnPackageStartFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 512))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnPackageEndFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 1024))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnPackageChangeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 2048))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnLoadFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(0, 0x1000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnResetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(0, 0x80000000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnMagicEffectHitFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 0x2000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnTriggerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 0x10000000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnTriggerEnterFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 0x20000000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::OnTriggerLeaveFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(static_cast<TESForm *>(pValue), 0x40000000))
        afReturnValue = 1.0f;
    return true;
}

bool Script::GetHeadingAngleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (apRefObject && pValue) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetHeadingAngleConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::IsWeaponMagicOutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsWeaponMagicOutConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::IsWeaponInListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsWeaponInListConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::IsTorchOutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsTorchOutConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::IsShieldOutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsShieldOutConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::IsFacingUpFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsFacingUpConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::IsLeftUpFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsLeftUpConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::GetKnockedStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetKnockedStateConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::GetKnockStateEnumFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetKnockStateEnumConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::GetAttackStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetAttackStateConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::GetWeaponAnimTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetWeaponAnimTypeConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::GetCurrentAIPackageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetCurrentAIPackageConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::IsWaitingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsWaitingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::IsIdlePlayingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsIdlePlayingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::IsGuard(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                     unsigned int &auiOffset) {
    if (!apRefObject)
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsGuardConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsTalkingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    if (!apRefObject)
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsTalkingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetCurrentAIProcedureFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetCurrentAIProcedureConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::GetTrespassWarningLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetTrespassWarningLevelConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::IsTrespassingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsTrespassingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::IsInMyOwnedCellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsInMyOwnedCellConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::IsContinuingPackagePCNearFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsContinuingPackagePCNearConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::CanHaveFlamesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return CanHaveFlamesConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::HasFlamesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return HasFlamesConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::GetOpenStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetOpenStateConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return true;
}

bool Script::GetIsCurrentPackageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (apRefObject && pValue) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetIsCurrentPackageConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::AddFaceAnimNoteFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    ConsoleLog::QInstance().PrintLine("Add Face Anim Note no longer supported");
    return true;
}

bool Script::GetDayOfWeekFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams;
    return GetDayOfWeekConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsPCSleepingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams;
    return IsPCSleepingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsPCAMurdererFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams;
    return IsPCAMurdererConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::SetCombatStyleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (apRefObject) {
        Actor *pActor = dynamic_cast<Actor *>(apRefObject);
        if (pActor) {
            pActor->SetCombatStyle(static_cast<TESCombatStyle *>(pValue));
            if (pActor->IsPlayerTeammate())
                pActor->ReDressIfNeeded(false);
        }
    }
    return true;
}

bool Script::EffectWasDualCastFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                       unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return EffectWasDualCastConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
}

bool Script::IsSwimming(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset) {
    if (!apRefObject)
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsSwimmingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::SetPlayerSleepHours(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    pPlayer->Sleep(iValue);
    return true;
}

bool Script::GetAmountStolenSoldFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetAmountStolenSoldConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    return true;
}

bool Script::GetPCExpelledFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetPCExpelledConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    return true;
}

bool Script::GetPCFactionMurderFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetPCFactionMurderConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    return true;
}

bool Script::GetPlayerEnemyofFactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetPlayerEnemyofFactionConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    return true;
}

bool Script::SetPlayerEnemyofFactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &iValue))
        return false;
    if (pValue) {
        if (iValue != 0)
            static_cast<TESFaction *>(pValue)->SetPCAnEnemy(true, true);
        else
            static_cast<TESFaction *>(pValue)->SetPCAnEnemy(false, true);
    }
    return true;
}

bool Script::GetPCFactionAttackFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetPCFactionAttackConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    return true;
}

bool Script::GetDestroyedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetDestroyedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    return true;
}

bool Script::HasLinkedRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasLinkedRefConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::AdvanceLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    if (pPlayer)
        pPlayer->SetLevel(pPlayer->GetLevel() + 1);
    return true;
}

bool Script::HasMagicEffectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasMagicEffectConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::IsSpellTargetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsSpellTargetConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetSpellUsageNumberFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetSpellUsageNumberConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSModeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSModeConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetVATSQueuedTargetCountUniqueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                    ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSQueuedTargetCountUniqueConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetVATSTargetHeightFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSTargetHeightConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::ShowClassMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    return true;
}

bool Script::ShowNameMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    return true;
}

bool Script::ShowSpellmakingMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::AutoDisplayObjectives(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    return true;
}

bool Script::GetPersuasionNumberFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetPersuasionNumberConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetTotalPersuasionNumberFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetTotalPersuasionNumberConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetVampireFeedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVampireFeedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetCannibalFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetCannibalConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::HasBeenEatenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasBeenEatenConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::HasBeenReadFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasBeenReadConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsClassDefaultFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    return true;
}

bool Script::GetIsMyClassDefaultFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    return true;
}

bool Script::GetGhostFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetGhostConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

GatherDataFunctor::GatherDataFunctor(TESBoundObject *apObj) : pObj(apObj), bHasObject(false), bObjectIsEquipped(false), usCount(0) {}

BSContainer::ForEachResult GatherDataFunctor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject() == pObj) {
        bHasObject = true;
        bObjectIsEquipped = arItem.IsEquipped(0);
        usCount = static_cast<unsigned short>(arItem.SumStackCounts());
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

bool GatherDataFunctor::QHasObject() const {
    return bHasObject;
}

bool GatherDataFunctor::QObjectIsEquipped() const {
    return bObjectIsEquipped;
}

unsigned short GatherDataFunctor::QItemCount() const {
    return usCount;
}

bool Script::UnequipAllFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    if (apRefObject) {
        Actor *pActor = dynamic_cast<Actor *>(apRefObject);
        if (pActor)
            pActor->UnequipAll();
    }
    return true;
}

bool Script::UnEquipItemSlotFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    int iValue;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    if (apRefObject)
        apRefObject->UnequipArmorFromSlot(static_cast<BIPED_OBJECT>(iValue), false);
    return true;
}

bool Script::GetUnconsciousFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetUnconsciousConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::SetRestrainedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    if (apRefObject) {
        Actor *pActor = dynamic_cast<Actor *>(apRefObject);
        if (pActor) {
            if (iValue != 0) {
                pActor->SetRestrained(true);
                pActor->ClearPath();
            } else {
                pActor->SetRestrained(false);
            }
        }
    }
    return true;
}

bool Script::GetRestrainedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetRestrainedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetOffersServiceNowFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetOffersServiceConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsXBoxFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsXboxConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsPS3Function(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsPS3ConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsPCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsPCConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsActorUsingATorchFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsActorUsingATorchConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsTimePassingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsTimePassingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::TrapUpdateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    return true;
}

bool Script::IncrementSkillFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    pPlayer->IncrementSkill(static_cast<const ActorValueInfo *>(pValue), 1);
    return true;
}

bool Script::IsHorseStolenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsHorseStolenConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    return true;
}

bool Script::IsSneakingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsSneakingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    return true;
}

bool Script::IsRunningFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsRunningConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    return true;
}

bool Script::IsSprintingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsSprintingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    return true;
}

bool Script::GetWantBlockingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetWantBlockingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    return true;
}

bool Script::IsBlockingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsBlockingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    return true;
}

bool Script::GetFriendHitFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetFriendHitConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    return true;
}

bool Script::ResetCellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (pValue)
        static_cast<TESObjectCELL *>(pValue)->SetDetachTime(0xFFFFFFFF, false);
    return true;
}

bool Script::EnableLinkedPathPointsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

bool Script::DisableLinkedPathPointsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

bool Script::IsInInteriorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsInInteriorConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    return true;
}

bool Script::GetPairedAnimationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetPairedAnimationConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    return true;
}

bool Script::IsActorVictimFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsActorVictimConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIdleDoneOnceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIdleDoneOnceConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::AddAchievement(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    return true;
}

bool Script::BeginTrace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset) {
    return true;
}

bool Script::SetIgnoreFriendlyHitsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    int iValue = -1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    if (iValue != -1) {
        apRefObject->SetIgnoreFriendlyHits(iValue != 0);
        apRefObject->AddChange(1);
    }
    return true;
}

bool Script::SendCrimeAlarmFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    Actor *pActor = dynamic_cast<Actor *>(apRefObject);
    if (pValue && pActor)
        static_cast<Actor *>(pValue)->TrespassAlarm(pActor, pActor->GetObjectReference(), -1);
    return true;
}

bool Script::StartMasterFileSeekData(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    return true;
}

bool Script::DumpMasterFileSeekData(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

void Script::DamageObjectBase(TESObjectREFR *apRef, float afValue) {
    apRef->DamageObject(afValue, true);
}

bool Script::GetLastPlayerActionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetLastPlayerActionConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::SetTalkingActivatorActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue);
    if (apRefObject && apRefObject->GetObjectReference()->GetFormTypeAsChar() == 28)
        static_cast<BGSTalkingActivator *>(apRefObject->GetObjectReference())->SetTempRef(static_cast<TESObjectREFR *>(pValue));
    return true;
}

bool Script::GetTalkingActivatorActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetTalkingActivatorActorConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::HasPerkFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasPerkConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::SendSherlockDebugPage(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    return true;
}

bool Script::ShowRepairMenuFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::AddNoteFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (pValue)
        pPlayer->AddNote(static_cast<TESForm *>(pValue));
    return true;
}

DisplayInventoryFunctor::DisplayInventoryFunctor(Actor *apActor, int aiFlags) : pActor(apActor), iFlags(aiFlags) {}

bool Script::ShowCharGenMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    return true;
}

bool Script::ShowLockpickMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    int iValue = 3;
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue);
    return true;
}

bool Script::ShowLockpickMenuDebug(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    int iValue = 3;
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue);
    return true;
}

bool Script::GetKillerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetKillerConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetKillerObjectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetKillerObjectConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetFactionCombatReactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetFactionCombatReactionConditionFunction(kConditionCheckParams, pValue, pValue2, afReturnValue);
}

bool Script::EvaluateSpellConditionsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    MagicTarget *pMagicTarget = apRefObject->GetMagicTarget();
    if (pMagicTarget)
        pMagicTarget->EvaluateSpellConditions();
    return true;
}

bool Script::ExistsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return ExistsConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::DoesNotExistFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return DoesNotExistConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetGroupMemberCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetGroupMemberCountConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetGroupTargetCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetGroupTargetCountConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetBroadcastState(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    return true;
}

bool Script::ForceRadioStationUpdateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

bool Script::SetAudioMultiThreading(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    int iValue;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    if (iValue != 0)
        BSAudioManager::QInstance().ResumeAudioThread();
    else
        BSAudioManager::QInstance().SuspendAudioThread();
    return true;
}

bool Script::ClearLocationMarkersFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    if (pPlayer->GetParentCell())
        pPlayer->GetParentCell()->ClearLocationMarkers();
    return true;
}

bool Script::IsWaterObjectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsWaterObjectConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::TriggerScreenBlood(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    ScreenSplatter::Activate(iValue, 0.0f, SCREENSPLATTER_BLOOD);
    return true;
}

bool Script::ExitGame(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                      unsigned int &auiOffset) {
    pPlayCredits->SetValue(1.0f);
    return true;
}

bool Script::ShowWarningFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::GetFactionRelationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (apRefObject && pValue) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetFactionRelationConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::IsLastPlayedIdleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (apRefObject && pValue) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsLastPlayedIdleConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::SetPlayerTeammateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    if (apRefObject) {
        TESObjectREFR *pREFR = apRefObject->GetFormTypeAsChar() == 65 ? apRefObject : 0;
        if (pREFR)
            static_cast<Actor *>(pREFR)->SetPlayerTeammate(iValue != 0, true, false);
    }
    return true;
}

bool Script::GetPlayerTeammateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetPlayerTeammateConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetPlayerTeammateCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetPlayerTeammateCountConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::ClearFactionPlayerEnemyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (pValue)
        static_cast<TESFaction *>(pValue)->SetPCAnEnemy(false, true);
    return true;
}

bool Script::ClearActorsFactionsPlayerEnemyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                    ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    if (apRefObject) {
        TESObjectREFR *pREFR = apRefObject->GetFormTypeAsChar() == 65 ? apRefObject : 0;
        if (pREFR)
            static_cast<Actor *>(pREFR)->RemoveEnemyFlagFromAllFactions();
    }
    return true;
}

bool Script::GetActorCrimePlayerEnemyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetActorCrimePlayerEnemyConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsPlayerGrabbedRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsPlayerGrabbedRefConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetDestructionStageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetDestructionStageConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsUsedItemEquipTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsUsedItemEquipTypeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetThreatRatioFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetThreatRatioConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::ClearDestructionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    BGSDestructibleObjectForm::ClearDestruction(apRefObject);
    return true;
}

bool Script::GetAggroRadiusViolatedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetAggroRadiusViolatedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetPlayerName(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    return true;
}

bool Script::GetConcussedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetConcussedConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::IsCarryableFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsCarryableConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetMapMarkerVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetMapMarkerVisibleConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::ResetInventoryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    if (apRefObject) {
        apRefObject->ResetInventory(false);
        if ((apRefObject->GetFormTypeAsChar() == 65 ? apRefObject : 0) && tes->IsCellLoaded(apRefObject->GetParentCell(), false))
            ModelLoader::QInstance().QueueReference(apRefObject, IO_TASK_PRIORITY_HIGH, false);
    }
    return true;
}

bool Script::IsGreetingPlayerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsGreetingPlayerConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIgnoreCrimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIgnoreCrimeConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IgnoreCrimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::IsCombatTargetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsCombatTargetConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSRightAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSRightAreaFreeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSLeftAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSLeftAreaFreeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSBackAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSBackAreaFreeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSBackRightAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSBackRightAreaFreeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSBackLeftAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSBackLeftAreaFreeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSFrontAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSFrontAreaFreeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSRightMinusLeftAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                   TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                   ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetVATSRightMinusLeftAreaFreeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return false;
}

bool Script::GetVATSRightTargetVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSRightTargetVisibleConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSLeftTargetVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSLeftTargetVisibleConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSBackTargetVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSBackTargetVisibleConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSBackRightTargetVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                   TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                   ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSBackRightTargetVisibleConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSBackLeftTargetVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSBackLeftTargetVisibleConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSTargetLimbVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSTargetLimbVisibleConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetVATSFrontTargetVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVATSFrontTargetVisibleConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::SetCritStageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    if (apRefObject) {
        TESObjectREFR *pREFR = apRefObject->GetFormTypeAsChar() == 65 ? apRefObject : 0;
        if (pREFR) {
            static_cast<Actor *>(pREFR)->SetCriticalStage(static_cast<ACTOR_CRITICAL_STAGE>(iValue));
            TaskQueueInterface::GetInstance()->QueueActorApplyCriticalStage(static_cast<Actor *>(pREFR));
        }
    }
    return true;
}

bool Script::AbsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue))
        return false;
    afReturnValue = fabsf(fValue);
    return true;
}

bool Script::RadioShutOffFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    return true;
}

bool Script::IsGoreDisabledFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsGoreDisabledConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetActorsInHighFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetActorsInHighConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetFullyEnabledActorsInHighFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetFullyEnabledActorsInHighConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetActorStaggerDirectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetActorStaggerDirectionConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetActorStaggerMagnitudeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetActorStaggerMagnitudeConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetInventoryValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetInventoryValueConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::EvalActorTextures(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    return true;
}

bool Script::DisableAllMinesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    return true;
}

bool Script::KillQuestUpdates(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    return true;
}

namespace {

hkbVariableInfo::VariableType GraphVarTypeQuery::QType() const {
    return TypeInfo;
}

SetAnimationGraphVarFunctor::SetAnimationGraphVarFunctor(const char *apVarName, const char *apVarVal, const char *apVarValOpt1,
                                                         const char *apVarValOpt2) : VarName(apVarName), pVarVal(apVarVal),
                                                         pVarValOpt1(apVarValOpt1), pVarValOpt2(apVarValOpt2), bSuccessful(false) {}

}  // namespace

bool Script::HasKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasKeywordConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::AddKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    if (apRefObject) {
        apRefObject->AddKeyword(static_cast<const BGSKeyword *>(pValue));
        afReturnValue = 1.0f;
    }
    return true;
}

bool Script::HasMagicEffectKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasMagicEffectKeywordConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::WornHasKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return WornHasKeywordConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::WornApparelHasKeywordCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return WornApparelHasKeywordCountConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetItemHealthPercentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetItemHealthPercentConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::HasRefTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasRefTypeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::LocationHasKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return LocationHasKeywordConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::LocationHasRefTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return LocationHasRefTypeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::IsInSameSpaceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsInSameSpaceConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::LocationAllowsResetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return LocationAllowsResetConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetInLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetInLocationConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetInCurrentLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetInCurrentLocationConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetInCurrentLocFormListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetInCurrentLocFormListConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::IsInSameLocAsRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsInSameLocAsRefConditionFunction(kConditionCheckParams, pValue, pValue2, afReturnValue);
}

bool Script::IsInSameCurrLocAsRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsInSameCurrLocAsRefConditionFunction(kConditionCheckParams, pValue, pValue2, afReturnValue);
}

bool Script::GetHighestRelationshipRankFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetHighestRelationshipRankConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetLowestRelationshipRankFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetLowestRelationshipRankConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::HasFamilyRelationshipAnyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasFamilyRelationshipAnyConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::HasAssociationTypeAnyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasAssociationTypeAnyConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::IsLinkedToFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsLinkedToConditionFunction(kConditionCheckParams, pValue, pValue2, afReturnValue);
}

bool Script::GetKeywordDataForCurrentLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                      TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                      ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetKeywordDataForCurrentLocationConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetKeywordDataForLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetKeywordDataForLocationConditionFunction(kConditionCheckParams, pValue, pValue2, afReturnValue);
}

bool Script::SetKeywordDataForLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2,
        &fValue))
        return false;
    if (pValue && pValue2)
        static_cast<BGSLocation *>(pValue)->SetKeywordData(static_cast<BGSKeyword *>(pValue2), fValue);
    return true;
}

bool Script::SetKeywordDataForLocAliasFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    int iValue = 0;
    void *pValue = 0;
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue, &pValue,
        &fValue))
        return false;
    if (pScopeQuest) {
        BGSLocation *pAliasedLoc = pScopeQuest->GetAliasedLoc(iValue);
        if (pAliasedLoc && pValue)
            pAliasedLoc->SetKeywordData(static_cast<BGSKeyword *>(pValue), fValue);
    }
    return true;
}

bool Script::GetEventDataFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetEventDataConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsBleedingOutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsBleedingOutConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetNoBleedoutRecoveryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetNoBleedoutRecoveryConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetRelationshipRankFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetRelationshipRankConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return false;
}

bool Script::GetIsInSceneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetIsInSceneConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return false;
}

bool Script::GetMovementDirectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetMovementDirectionConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetRefTypeDeadCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetRefTypeDeadCountConditionFunction(kConditionCheckParams, pValue, pValue2, afReturnValue);
    }
    return false;
}

bool Script::GetRefTypeAliveCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetRefTypeAliveCountConditionFunction(kConditionCheckParams, pValue, pValue2, afReturnValue);
    }
    return false;
}

bool Script::GetInContainerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetInContainerConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return false;
}

bool Script::IsLocationLoadedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsLocationLoadedConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return false;
}

bool Script::GetLocationClearedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetLocationClearedConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return false;
}

bool Script::SetLocationClearedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    void *pValue = 0;
    int iValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &iValue)) {
        if (pValue)
            static_cast<BGSLocation *>(pValue)->SetLocationCleared(iValue != 0);
        return true;
    }
    return false;
}

bool Script::SetLocAliasClearedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    int iValue = -1;
    int iValue2 = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue, &iValue2)) {
        if (pScopeQuest) {
            BGSLocation *pAliasedLoc = pScopeQuest->GetAliasedLoc(iValue);
            if (pAliasedLoc)
                pAliasedLoc->SetLocationCleared(iValue2 != 0);
        }
        return true;
    }
    return false;
}

bool Script::InDialogueWithPlayerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return InDialogueWithPlayerConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsPlayerInConversationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsPlayerInConversationConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsInDialogueCameraFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsInDialogueCameraConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::UseLeftSideCameraFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return UseLeftSideCameraConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsTryingEventCameraFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsTryingEventCameraConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsFlying(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsFlyingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetFlyingState(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetFlyingStateConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsInjured(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsInjuredConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsCrashLandRequest(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsCrashLandRequestConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetIsHastyLandRequest(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsHastyLandRequestConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::HasAssociationTypeIdFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return HasAssociationTypeIdConditionFunction(kConditionCheckParams, pValue, pValue2, afReturnValue);
    }
    return false;
}

bool Script::HasFamilyRelationshipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return HasFamilyRelationshipConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return false;
}

bool Script::HasParentRelationshipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return HasParentRelationshipConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return false;
}

bool Script::GetCrimeGoldFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    if (apRefObject) {
        void *pValue = 0;
        ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue);
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetCrimeGoldConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::GetCrimeGoldViolentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    if (apRefObject) {
        void *pValue = 0;
        ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue);
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetCrimeGoldViolentConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::GetCrimeGoldNonViolentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    if (apRefObject) {
        void *pValue = 0;
        ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue);
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetCrimeGoldNonViolentConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::ServeTimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    pPlayer->ServePrisonTime();
    return true;
}

bool Script::GetCanPayCrimeGoldFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    if (apRefObject && (apRefObject->GetFormTypeAsChar() == 65 ? apRefObject : 0)) {
        void *pValue = 0;
        if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
            ConditionCheckParams kConditionCheckParams(apRefObject);
            return CanPayCrimeGoldConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
        }
        return true;
    }
    return true;
}

bool Script::GetMovementSpeedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetMovementSpeedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return false;
}

bool Script::GetPathingTargetSpeedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetPathingTargetSpeedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return false;
}

bool Script::GetPathingCurrentSpeedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetPathingCurrentSpeedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return false;
}

bool Script::GetPlayerActionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetPlayerActionConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::SetCrimeFactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    TESObjectREFR *pREFR = apRefObject->GetFormTypeAsChar() == 65 ? apRefObject : 0;
    if (pREFR) {
        void *pValue = 0;
        if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
            if (pValue)
                static_cast<Actor *>(pREFR)->SetCrimeTrackingFaction(static_cast<TESFaction *>(pValue));
            return true;
        }
        return false;
    }
    return true;
}

bool Script::GetIsCrimeFactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetIsCrimeFactionConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::GetDaysInJailFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetDaysInJailConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::SetResistingArrestFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    if (apRefObject) {
        TESObjectREFR *pREFR = apRefObject->GetFormTypeAsChar() == 65 ? apRefObject : 0;
        if (pREFR)
            static_cast<Actor *>(pREFR)->SetPlayerResistingArrest(true, static_cast<Actor *>(pREFR)->GetCrimeTrackingFaction());
    }
    return true;
}

bool Script::SetCommandStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    TESObjectREFR *pREFR = apRefObject->GetFormTypeAsChar() == 65 ? apRefObject : 0;
    if (pREFR) {
        int iValue = 0;
        if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
            static_cast<Actor *>(pREFR)->SetCommandState(iValue < 0 || iValue > 0, false);
    }
    return true;
}

bool Script::IsInFavorStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                    unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsInFavorStateConditionFunction(kConditionCheckParams, apScriptLocals, 0, arReturnValue);
}

bool Script::HasTwoHandedWeaponEquippedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &arReturnValue, unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasTwoHandedWeaponEquippedConditionFunction(kConditionCheckParams, apScriptLocals, 0, arReturnValue);
}

bool Script::GetLastBumpDirectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetLastBumpDirectionConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetInfamyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                               unsigned int &arOffset) {
    void *pValue = 0;
    ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue);
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetInfamyConditionFunction(kConditionCheckParams, pValue, 0, arReturnValue);
}

bool Script::GetViolentInfamyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                      unsigned int &arOffset) {
    void *pValue = 0;
    ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue);
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetViolentInfamyConditionFunction(kConditionCheckParams, pValue, 0, arReturnValue);
}

bool Script::GetNonViolentInfamyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                         unsigned int &arOffset) {
    void *pValue = 0;
    ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue);
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetNonViolentInfamyConditionFunction(kConditionCheckParams, pValue, 0, arReturnValue);
}

bool Script::GetInSharedCrimeFactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &arReturnValue, unsigned int &arOffset) {
    void *pValue = 0;
    ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue);
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetInSharedCrimeFactionConditionFunction(kConditionCheckParams, pValue, 0, arReturnValue);
}

bool Script::GetBribeSuccessFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                     unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetBribeSuccessConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
}

bool Script::GetIntimidateSuccessFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                          unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIntimidateSuccessConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
}

bool Script::GetArrestedStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                      unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetArrestedStateConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
}

bool Script::GetArrestingActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                       unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetArrestingActorConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
}

bool Script::IsFleeingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    if (apRefObject) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return IsFleeingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return false;
}

bool Script::GetStolenItemValueNoCrimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetStolenItemValueNoCrimeConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return false;
}

bool Script::GetStolenItemValueCrimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetStolenItemValueCrimeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return false;
}

bool Script::GetIsWarningAboutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetIsWarningAboutConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    }
    return false;
}

bool Script::GetIsWeaponOutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetIsWeaponOutConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::HasSpellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return HasSpellConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return false;
}

bool Script::PlayerKnowsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return PlayerKnowsConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return false;
}

bool Script::GetAllowFlyingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetAllowFlyingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsScenePackageRunningFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsScenePackageRunningConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsCommandedActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsCommandedActorConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsStaggeredFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsStaggeredConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsRecoilingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsRecoilingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsPathingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsPathingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

namespace {

ModifyMapMarkerFunctor::ModifyMapMarkerFunctor() : iShowAll(0), iTurnOn(0), iEnableTravel(0) {}

}  // namespace

bool Script::ToggleMotionBlur(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    if (apRefObject) {
        NiAVObject *pGet3D = apRefObject->Get3D();
        if (pGet3D)
            BSShaderProperty::ToggleMotionBlurRecurse(pGet3D);
    }
    return true;
}

bool Script::ToggleDialogSubtitle(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    ProcessLists::QInstance().bShowSubtitle = iValue != 0;
    return true;
}

bool Script::HasScopeWeaponEquippedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &arReturnValue, unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasScopeWeaponEquippedConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
}

bool Script::GetAllowWorldInteractions(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetAllowWorldInteractionsConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetCombatTargetHasKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetCombatTargetHasKeywordConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetCombatGroupMemberCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetCombatGroupMemberCountConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsInFriendStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsInFriendStateConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsBribedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsBribedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsIntimidatedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsIntimidatedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsPlayerInRegion(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsPlayerInRegionConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::IsIgnoringCombatFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsIgnoringCombatConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::SetPlayerAIDrivenFuncton(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    if (iValue == 0)
        pPlayer->SetAIControlledPackage(false);
    else
        pPlayer->SetAIControlledPackage(true);
    return true;
}

bool Script::GetLightLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetLightLevelConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetRealHoursPassedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetRealHoursPassedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsUnlockedDoorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsUnlockedDoorConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetCanFlyHereFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetCanFlyHereConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetPlayerDialogueInPutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetPlayerDialogueInPutConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetPlayerWalkawayFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetPlayerWalkawayConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetActorStanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetActorStanceConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetActorGunStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetActorGunStateConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetVoiceLineLengthFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetVoiceLineLengthConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetActorActivatedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetActorActivatedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetMovementIdleMatchesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetMovementIdleMatchesConditionFunction(kConditionCheckParams, &pValue, &pValue2, afReturnValue);
    }
    return false;
}

bool Script::GetLastCrippledActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetLastCrippledActorValueConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::GetAngryWithPlayerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetAngryWithPlayerConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetCommandDistanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetCommandDistanceConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetCommandLocationDistanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetCommandLocationDistanceConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetTypeofCommandPerformFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetTypeofCommandPerformConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsTimeSpanSunriseFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsTimeSpanSunriseConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsTimeSpanMorningFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsTimeSpanMorningConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsTimeSpanAfternoonFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsTimeSpanAfternoonConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsTimeSpanEveningFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsTimeSpanEveningConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsTimeSpanSunsetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsTimeSpanSunsetConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsTimeSpanNightFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsTimeSpanNightConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsTimeSpanMidnightFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsTimeSpanMidnightConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsTimeSpanDayAnyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsTimeSpanDayAnyConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsTimeSpanNightAnyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsTimeSpanNightAnyConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetSpeechChallengeSuccessFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetSpeechChallengeSuccessConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetLoadedAmmoCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetLoadedAmmoCountConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetInfoChallengeSuccessFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetInfoChallengeSuccessConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::HasValidRumorTopicFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasValidRumorTopicConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetWeaponEquipIndexFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetWeaponEquipIndexConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsMyDialogueTargetPlayerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsMyDialogueTargetPlayerConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsMyDialogueTargetActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsMyDialogueTargetActorConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetDialogueTargetDistanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetDialogueTargetDistanceConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsSeatOccupiedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsSeatOccupiedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsPlayerRidingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsPlayerRidingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetPlayerVisualDetectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetPlayerVisualDetectionConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetPlayerAudioDetectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetPlayerAudioDetectionConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetCombatAudioDetectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetCombatAudioDetectionConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetCombatVisualDetectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetCombatVisualDetectionConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::WouldBeStealingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return WouldBeStealingConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::WouldRefuseCommandFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return WouldRefuseCommandConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::GetNoteTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetNoteTypeConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::CanProduceForWorkshopFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return CanProduceForWorkshopConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetWorkshopObjectCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return GetWorkshopObjectCountConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return false;
}

bool Script::IsStartingActionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsStartingActionConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::IsMidActionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsMidActionConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetWorkshopResourceDamageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetWorkshopResourceDamageConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::IsPoweredFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsPoweredConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::HasKeyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    void *pValue = 0;
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue);
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return HasKeyConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
}

bool Script::GetReanimatingFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                    TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                    unsigned int &arValue2) {
    ConditionCheckParams kConditionCheckParams(apREFR);
    return GetReanimatingConditionFunction(kConditionCheckParams, 0, 0, arValue);
}
