#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsshader/bsshaderproperty.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/gameenums.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/serialize/data/util/hkdataobjectutil.local.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptfunctions.local.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;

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

bool Script::GetAlertFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return GetAlertConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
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

bool Script::GetDayOfWeekFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams;
    return GetDayOfWeekConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::EffectWasDualCastFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                       unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return EffectWasDualCastConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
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

bool Script::GetPairedAnimationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetPairedAnimationConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    return true;
}

DisplayInventoryFunctor::DisplayInventoryFunctor(Actor *apActor, int aiFlags) : pActor(apActor), iFlags(aiFlags) {}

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

namespace {

hkbVariableInfo::VariableType GraphVarTypeQuery::QType() const {
    return TypeInfo;
}

SetAnimationGraphVarFunctor::SetAnimationGraphVarFunctor(const char *apVarName, const char *apVarVal, const char *apVarValOpt1,
                                                         const char *apVarValOpt2) : VarName(apVarName), pVarVal(apVarVal),
                                                         pVarValOpt1(apVarValOpt1), pVarValOpt2(apVarValOpt2), bSuccessful(false) {}

}  // namespace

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
