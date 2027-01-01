#include <math.h>
#include <string.h>
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundcategoryhandle.h"
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoremessage.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/usereventdefines.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/audio/tesaudio.h"
#include "game/gameenums.h"
#include "game/interface/helpmessagemanager.h"
#include "game/interface/menus/bartermenu.h"
#include "game/interface/menus/console.h"
#include "game/interface/menus/consolelog.h"
#include "game/magic/magictarget.h"
#include "game/magic/modelreferenceeffect.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/shaderreferenceeffect.h"
#include "game/misc/bgsimpactmanager.h"
#include "game/misc/main.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/script/bgsgamevm.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/serialize/data/util/hkdataobjectutil.local.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/packagedefs.h"
#include "shared/ai/tescondition.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/screensplatter.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/sharedenums.h"
#include "shared/sky/sky.h"
#include "shared/tempeffects/bstempeffectspg.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/bgsinstancedquestobjective.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsquestinstancetext.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesclass.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptfunctions.local.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/bgstalkingactivator.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/teseffectshader.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/bgsreferenceeffect.h"
#include "shared/tesforms/world/bgsshaderparticlegeometrydata.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#include "shared/tesforms/world/tesweather.h"

extern BGSSaveLoadManager *pSaveLoadManager;
namespace ScriptUtil { extern BSTSmartPointer<BSInputEnableLayer> pEnableLayer; }
void ShakeCamera(float afMult, const NiPoint3 &arPos, float afDuration, float afDistanceMult);
namespace MiscStatManager { int ModVal(const BSFixedString &astrID, int aiVal, bool abShouldSendStatUpdateEvent); }
namespace TESTrackedEvents { extern BSFixedString strGameDifficulty; }
namespace TESTrackedEvents { extern BSFixedString strSurvivalDenied; }
void SetRBMass(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Gameplay\\TESScriptFunctions.cpp"
extern NiPointer<PlayerCharacter> pPlayer;
extern TESGlobal *pPlayCredits;
extern TES *tes;
extern SettingT<INISettingCollection> bAllowScriptedAutosave;
extern SettingT<INISettingCollection> bAllowScriptedForceSave;
extern BSTimer appTimer;

namespace ScriptUtil {

BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> LastCreatedReferenceArray;

}  // namespace ScriptUtil

bool Script::UnimplementedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    return false;
}

void Script::HandleMessageMenu(char acButtonPressed) {
    m_cButtonValue = acButtonPressed;
}

bool Script::ShowHelpMessageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    const BGSMessage *pmessage;
    char cevent[512];
    memset(cevent, 0, 512);
    float finterval = 0.0f;
    float fduration = 0.0f;
    int imaxTimes = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pmessage,
        cevent, &finterval, &fduration, &imaxTimes))
        return false;
    if (!pmessage)
        return false;
    BSFixedString strevent(cevent);
    HelpMessageManager *mgr = &HelpMessageManager::QInstance();
    mgr->ResetHelpMessage(strevent);
    mgr = &HelpMessageManager::QInstance();
    const BSFixedString &empty = BSFixedString::QEmptyString();
    mgr->AddHelpMessage(pmessage, strevent, finterval, fduration, imaxTimes, empty, 0);
    return true;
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

BSContainer::ForEachResult AddToRemoveAFunctor::operator()(TESForm *apForm) {
    if (apForm->IsBoundObject())
        rRemoveA.Add(apForm);
    return BSContainer::Continue;
}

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

bool Script::SetOwnershipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    TESBoundObject *pBoundObject = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pBoundObject))
        return false;
    if (!pBoundObject)
        pBoundObject = pPlayer->GetObjectReference();
    if (apRefObject) {
        apRefObject->QExtra().SetOwnership(pBoundObject, false);
        apRefObject->AddChange(64);
    }
    return true;
}

bool Script::GetActorRefOwnerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    Actor *pownerRef = apRefObject->QExtra().GetOwnerAsRef();
    if (pownerRef) {
        afReturnValue = 1.0f;
        const char *name = pownerRef->GetFormEditorIDLength() ? pownerRef->GetFormEditorID() : pownerRef->GetBaseFullName();
        ConsoleLog::QInstance().PrintLine("%s (%08x) is the owner.", name, pownerRef->GetFormID());
    } else {
        ConsoleLog::QInstance().PrintLine("Not owned by a ref.");
    }
    return true;
}

bool Script::SetActorRefOwnerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    PlayerCharacter *pPlayerCharacter = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pPlayerCharacter))
        return false;
    if (!pPlayerCharacter)
        pPlayerCharacter = pPlayer;
    if (apRefObject) {
        apRefObject->QExtra().SetOwnership(pPlayerCharacter, false);
        apRefObject->AddChange(64);
    }
    return true;
}

bool Script::HasActorRefOwnerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    if (apRefObject->QExtra().HasOwnerRef())
        afReturnValue = 1.0f;
    return true;
}

bool Script::IsActionRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (apRefObject && pValue && pValue == apRefObject->GetActionRef())
        afReturnValue = 1.0f;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsActionRef >> %0.2f", afReturnValue);
    return true;
}

bool Script::PurgeCellBuffers(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    tes->PurgeBufferedCells();
    return true;
}

bool Script::SetActiveWeather(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    void *pValue = 0;
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &iValue))
        return false;
    Sky::GetInstance()->SetWeatherExternal(static_cast<TESWeather *>(pValue), iValue != 0, !m_bSystemOutput);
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

bool Script::IsActorsAIOff(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    Actor *pActor = dynamic_cast<Actor *>(apRefObject);
    if (pActor) {
        if (!pActor->GetProcessMe())
            afReturnValue = 1.0f;
        else
            afReturnValue = 0.0f;
        if (m_bSystemOutput)
            ConsoleLog::QInstance().PrintLine("%s processing is  %s", pActor->GetBaseFullName(), pActor->GetProcessMe() ? "On" : "Off");
    }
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

bool Script::ResurrectActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    Actor *pActor = dynamic_cast<Actor *>(apRefObject);
    int iGetupResurect = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iGetupResurect))
        return false;
    if (pActor) {
        bool bhas3d = pActor->TESObjectREFR::Get3D() != 0;
        pActor->Resurrect(true, bhas3d);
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

bool Script::SetPosFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    char cAxis;
    float fPos = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis, &fPos))
        return false;
    TaskQueueInterface::GetInstance()->QueueScriptFunctionCall(4103, apRefObject, static_cast<int>(cAxis), fPos);
    return true;
}

bool Script::SetAngleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    char cAxis;
    float fDegrees = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis, &fDegrees))
        return false;
    TaskQueueInterface::GetInstance()->QueueScriptFunctionCall(4105, apRefObject, static_cast<int>(cAxis), fDegrees);
    return true;
}

void Script::SetAngleBase(TESObjectREFR *apRefObject, char acAxis, float afValue) {
    if (!apRefObject)
        return;
    float fAngle = afValue * DEG_TO_RAD;
    switch (acAxis) {
    case 'X':
        apRefObject->SetAngleOnReferenceX(fAngle);
        break;
    case 'Y':
        apRefObject->SetAngleOnReferenceY(fAngle);
        break;
    case 'Z':
        apRefObject->SetAngleOnReferenceZ(fAngle);
        break;
    }
    NiAVObject *obj3D = apRefObject->Get3D();
    if (obj3D) {
        NiMatrix3 rot;
        obj3D->SetRotate(apRefObject->GetOrientation(rot));
        bhkNPCollisionObject::ResetSim(obj3D, true);
        NiUpdateData UpdateData;
        obj3D->Update(UpdateData);
    }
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

bool Script::StopCombatFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    if (apRefObject) {
        Actor *pactor = static_cast<Actor *>(apRefObject->IsActor());
        if (pactor) {
            if (pactor->QCombatController())
                pactor->QCombatController()->ForceStopCombat();
            else if (pactor->QIsPlayer())
                pactor->StopCombat();
            pactor->QExtra().RemovePlayerCrimeListExtra(pactor);
            pactor->SetAngryAtPlayer(false);
        }
    }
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

bool Script::SetScaleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fScale = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fScale))
        return false;
    TaskQueueInterface::GetInstance()->QueueScriptFunctionCall(4412, apRefObject, fScale);
    return true;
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

bool Script::RemoveSpellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    SpellItem *pSpellItem = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pSpellItem))
        return false;
    if (apRefObject && pSpellItem) {
        Actor *pActor = dynamic_cast<Actor *>(apRefObject);
        if (pActor) {
            if (pActor->RemoveSpell(pSpellItem)) {
                afReturnValue = 1.0f;
                SpellItem *removedSpell = pSpellItem;
                ConsoleLog *log = &ConsoleLog::QInstance();
                const char *actorName = pActor->GetBaseFullName();
                log->PrintLine("Spell '%s' removed from %s", removedSpell->GetFullName(), actorName);
            } else {
                SpellItem *missingSpell = pSpellItem;
                ConsoleLog *pConsoleLog = &ConsoleLog::QInstance();
                const char *pcString = pActor->GetBaseFullName();
                pConsoleLog->PrintLine("Spell '%s' not found in %s", missingSpell->GetFullName(), pcString);
            }
        }
    }
    return true;
}

bool Script::DispelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    MagicItem *pSpell = 0;
    TESObjectREFR *pTarget = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pSpell, &pTarget))
        return false;
    if (apRefObject && pSpell) {
        Actor *pact = dynamic_cast<Actor *>(apRefObject);
        if (pact) {
            BSUntypedPointerHandle<> casterHandle = BSUntypedPointerHandle<>::hNull;
            pact->Dispel(pSpell, *reinterpret_cast<BSPointerHandle<Actor> *>(&casterHandle), 0);
            if (pSpell->HasScript(apScript))
                return false;
        }
    }
    return true;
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

bool Script::RemoveMusicFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    BGSMusicType *pmusic;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pmusic))
        TESAudio::ScriptedMusicState::QInstance().Remove(pmusic);
    return true;
}

bool Script::AddMusicFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    BGSMusicType *pmusic;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pmusic))
        TESAudio::ScriptedMusicState::QInstance().Add(pmusic);
    return true;
}

bool Script::FadeSFXFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fseconds = 1.0f;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fseconds)) {
        BGSSoundCategory *pmasterSoundCategory = static_cast<BGSSoundCategory *>(BGSDefaultObjectManager::GetDefaultObject(DO_MASTER_SOUND_CAT));
        if (pmasterSoundCategory) {
            if (fseconds > 60.0f) {
                fseconds = 60.0f;
            } else if (fseconds < 0.0f)
                fseconds = 0.0f;
            BSSoundCategoryHandle pcatHandle(pmasterSoundCategory);
            pcatHandle.Pause(false, static_cast<__int64>(fseconds * 1000.0f));
        }
    }
    return true;
}

bool Script::CalcPathToPointFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    return true;
}

bool Script::GameModeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    UI *obj = &UI::QInstance();
    if (obj && obj->QMenuMode()) {
        afReturnValue = 0.0f;
        return true;
    }
    afReturnValue = 1.0f;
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

bool Script::CopySaveGames(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    char parg[512];
    char *dst = parg;
    const char *src = "";
    char c;
    do {
        c = *src++;
        *dst++ = c;
    } while (c);
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, parg))
        return false;
    if (pSaveLoadManager) {
        if (!BSstricmp(parg, "ms")) {
            pSaveLoadManager->CopySaveGames(true);
            return true;
        }
        pSaveLoadManager->CopySaveGames(false);
    }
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

bool Script::SetShowQuestItemsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    int icount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &icount))
        return false;

    if (icount > 0)
        pPlayer->SetShowQuestItems(true);
    else
        pPlayer->SetShowQuestItems(false);
    return true;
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

bool Script::SetStageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    TESQuest *pquest = nullptr;
    afReturnValue = 0.0f;
    unsigned int stageIndex = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, &stageIndex))
        return false;

    if (!pquest || pquest->QEnabled() || pquest->QScopeEvent() == 0xFFFFFFFF) {
        if (!Main::QGameSystemsShouldUpdate()) {
            pquest = nullptr;
            if (m_bSystemOutput)
                ConsoleLog::QInstance().PrintLine("SetStage ignored - please start the game or go into a cell first");
        }

        if (pquest) {
            GameVM::QInstance().SetQuestStage(pquest, static_cast<unsigned short>(stageIndex), nullptr,
                                              [](BSFixedString &aSource) { aSource << "console"; });
        }
    }

    return true;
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

bool Script::SetFactionRank(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    TESFaction *pFaction = 0;
    int iRank = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pFaction, &iRank))
        return false;
    afReturnValue = 0.0f;
    Actor *pact = dynamic_cast<Actor *>(apRefObject);
    if (pact && pFaction)
        pact->SetFactionRank(pFaction, iRank);
    return true;
}

bool Script::ModFactionRank(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    TESFaction *pFaction = 0;
    int iModify = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pFaction,
        &iModify))
        return false;
    afReturnValue = 0.0f;
    Actor *pact = dynamic_cast<Actor *>(apRefObject);
    if (pact && pFaction)
        pact->ModFactionRank(pFaction, iModify, pact == pPlayer);
    return true;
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

bool Script::SetAllyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    TESFaction *pFaction = 0;
    TESFaction *pFactionTarget = 0;
    unsigned int firstState = 0;
    unsigned int secondState = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pFaction,
        &pFactionTarget, &firstState, &secondState))
        return false;
    afReturnValue = 0.0f;
    if (pFactionTarget && pFaction) {
        if (!firstState)
            pFaction->SetFactionFightReaction(pFactionTarget, 2);
        else
            pFaction->SetFactionFightReaction(pFactionTarget, 3);
        if (!secondState)
            pFactionTarget->SetFactionFightReaction(pFaction, 2);
        else
            pFactionTarget->SetFactionFightReaction(pFaction, 3);
        ProcessLists::QInstance().ClearCachedFactionFightReactions();
    }
    return true;
}

bool Script::SetEnemyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    TESFaction *pFaction = 0;
    TESFaction *pFactionTarget = 0;
    unsigned int firstMode = 0;
    unsigned int secondMode = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pFaction,
        &pFactionTarget, &firstMode, &secondMode))
        return false;
    afReturnValue = 0.0f;
    if (pFactionTarget && pFaction) {
        if (!firstMode)
            pFaction->SetFactionFightReaction(pFactionTarget, 1);
        else
            pFaction->SetFactionFightReaction(pFactionTarget, 0);
        if (!secondMode)
            pFactionTarget->SetFactionFightReaction(pFaction, 1);
        else
            pFactionTarget->SetFactionFightReaction(pFaction, 0);
        ProcessLists::QInstance().ClearCachedFactionFightReactions();
    }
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

bool Script::AddTopicFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    TESTopic *ptopic = nullptr;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ptopic))
        return false;

    if (ptopic)
        ptopic->QOwnerBranch()->SetFlag(BGSDialogueBranch::TopLevel, true);
    return true;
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

bool Script::EnablePlayerControlsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
    unsigned int &auiOffset) {
    unsigned int uiuserFlags = 1;
    unsigned int uiotherFlags = 1;
    unsigned int fighting = 1;
    unsigned int camSwitch = 1;
    unsigned int looking = 1;
    unsigned int sneaking = 1;
    unsigned int menu = 1;
    unsigned int journalTabs = 1;
    unsigned int vats = 1;
    unsigned int favorites = 1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uiuserFlags,
        &fighting, &camSwitch, &looking, &sneaking, &menu, &uiotherFlags, &journalTabs, &vats, &favorites))
        return false;
    unsigned int userEvents = 0;
    unsigned int otherEvents = 0;
    if (uiuserFlags)
        userEvents |= 0x401;
    if (fighting)
        userEvents |= 0x40;
    if (looking)
        userEvents |= 2;
    if (sneaking)
        userEvents |= 0x80;
    if (menu)
        userEvents |= 0x100;
    if (camSwitch)
        otherEvents |= 8;
    if (journalTabs)
        otherEvents |= 1;
    if (uiotherFlags)
        otherEvents |= 2;
    if (vats)
        otherEvents |= 0x10;
    if (favorites)
        otherEvents |= 0x20;
    if (!ScriptUtil::pEnableLayer.GetPtr())
        BSInputEnableManager::QInstance().AllocateNewLayer(ScriptUtil::pEnableLayer, "Console/old script system");
    if (ScriptUtil::pEnableLayer.GetPtr()) {
        if (userEvents)
            ScriptUtil::pEnableLayer->EnableUserEvent(userEvents, true, UserEvents::SENDER_SCRIPT);
        if (otherEvents)
            ScriptUtil::pEnableLayer->EnableOtherEvent(otherEvents, true, UserEvents::SENDER_SCRIPT);
    }
    return true;
}

bool Script::DisablePlayerControlsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
    unsigned int &auiOffset) {
    int isneaking = 1;
    int iactivate = 1;
    int ipov = 1;
    int ifavorites = 0;
    int ivats = 0;
    int imenu = 0;
    int imovement = 0;
    int ilooking = 0;
    int ijournal = 1;
    int ifighting = 1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &isneaking,
        &ipov, &ifavorites, &ivats, &imenu, &imovement, &iactivate, &ilooking, &ijournal, &ifighting))
        return false;
    unsigned int uiuserFlags = 0;
    if (isneaking)
        uiuserFlags = 1025;
    if (ipov)
        uiuserFlags |= 0x40;
    if (ivats)
        uiuserFlags |= 2;
    if (imenu)
        uiuserFlags |= 0x80;
    if (imovement)
        uiuserFlags |= 0x100;
    unsigned int uiotherFlags = 0;
    if (ifavorites)
        uiotherFlags = 8;
    if (ilooking)
        uiotherFlags |= 1;
    if (iactivate)
        uiotherFlags |= 2;
    if (ijournal)
        uiotherFlags |= 0x10;
    if (ifighting)
        uiotherFlags |= 0x20;
    if (!ScriptUtil::pEnableLayer.GetPtr())
        BSInputEnableManager::QInstance().AllocateNewLayer(ScriptUtil::pEnableLayer, "Console/old script system");
    if (ScriptUtil::pEnableLayer.GetPtr()) {
        if (uiuserFlags)
            ScriptUtil::pEnableLayer->EnableUserEvent(uiuserFlags, false, UserEvents::SENDER_SCRIPT);
        if (uiotherFlags)
            ScriptUtil::pEnableLayer->EnableOtherEvent(uiotherFlags, false, UserEvents::SENDER_SCRIPT);
    }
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

bool Script::PlayIdleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    TESObjectREFR *pOptRef = 0;
    if (apRefObject && apRefObject->GetFormTypeAsChar() == ACHR_ID)
        pOptRef = apRefObject;
    void *extra = 0;
    if (pOptRef && static_cast<Actor *>(pOptRef)->GetCurrentAIProcess()) {
        char pidleFormName[512];
        if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
            pidleFormName, &extra)) {
            TESIdleForm *pidle = dynamic_cast<TESIdleForm *>(GetFormByEditorID(pidleFormName));
            if (pidle) {
                AIProcess *manager = static_cast<Actor *>(pOptRef)->GetCurrentAIProcess();
                return manager->SetupSpecialIdle(*static_cast<Actor *>(pOptRef), DO_ACTION_IDLE, pidle, true,
                    static_cast<TESObjectREFR *>(extra));
            }
        }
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

bool Script::GetCrimeKnownFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    PackageNS::CRIME_TYPE crimeType = PackageNS::CRIME_TYPE_STEAL;
    Actor *pCriminal = 0;
    Actor *pVictim = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &crimeType,
        &pCriminal, &pVictim))
        return false;
    if (ProcessLists::QInstance().IsCrimeinGlobalCrimeList(pVictim, pCriminal, dynamic_cast<Actor *>(apRefObject), crimeType, 0, 0))
        afReturnValue = 1.0f;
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

bool Script::RemoveFlamesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    if (apRefObject && apRefObject->Get3D()) {
        NiAVObject *pGet3D = apRefObject->Get3D();
        if (pGet3D)
            afReturnValue = static_cast<float>(TESObjectREFR::RemoveAddonNodes(pGet3D->IsNode()));
        if (m_bSystemOutput)
            ConsoleLog::QInstance().PrintLine("RemoveFlames >> %0.2f", afReturnValue);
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

bool Script::MoveToFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    TESObjectREFR *pTargRef = 0;
    float fZ = 0.0f;
    float fY = 0.0f;
    float fX = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTargRef, &fZ,
        &fY, &fX))
        return false;
    if (pTargRef)
        TaskQueueInterface::GetInstance()->QueueScriptFunctionCall(4254, apRefObject, pTargRef, fZ, fY, fX);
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

bool Script::SelectPlayerSpellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    void *pValue = 0;
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &iValue))
        return false;
    if (pValue && iValue >= 0 && iValue <= 3) {
        SpellItem *pSpellItem = dynamic_cast<SpellItem *>(static_cast<TESForm *>(pValue));
        if (pSpellItem)
            ActorEquipManager::QInstance().EquipSpell(pPlayer, pSpellItem, static_cast<MagicSystem::CastingSource>(iValue));
        if (m_bSystemOutput)
            ConsoleLog::QInstance().PrintLine("Player %s Spell set to %s", iValue == 0 ? "Left" : "Right",
                !pSpellItem ? "NONE" : pSpellItem->GetFullName());
    }
    return true;
}

bool Script::IsDualCastingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                   unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bDualCastingConditionFunction = IsDualCastingConditionFunction(kConditionCheckParams, apScriptLocals, 0, arReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Actor %s dual casting.", bDualCastingConditionFunction ? "is" : "is not");
    return bDualCastingConditionFunction;
}

bool Script::EffectWasDualCastFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                       unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return EffectWasDualCastConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
}

bool Script::SetEssentialFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    TESNPC *npc = 0;
    int iIsEssential = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &npc,
        &iIsEssential))
        return false;
    if (npc) {
        bool isEssential = iIsEssential > 0;
        TESActorBaseData *data = npc;
        if (isEssential)
            data->SetFlagBit(0x800, false, true);
        data->SetFlagBit(2, isEssential, true);
    }
    return true;
}

bool Script::IsSwimming(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset) {
    if (!apRefObject)
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    return IsSwimmingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
}

bool Script::GetPlayerSleepHours(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    afReturnValue = static_cast<float>(pPlayer->GetSleepingHours());
    return true;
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

bool Script::ModAmountStolenSoldFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    int inumber = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &inumber))
        return false;

    pPlayer->ModAmountStolenSold(inumber);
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

bool Script::SetPCExpelledFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    TESFaction *pfaction = 0;
    int ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction, &ivalue))
        return false;
    if (pfaction) {
        if (ivalue) {
            pfaction->SetPCExpelled(true);
            TESObjectCELL *pcell = pPlayer->GetParentCell();
            if (pcell) {
                pcell->GetOwner();
                return true;
            }
        } else {
            pfaction->SetPCExpelled(false);
        }
    }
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

bool Script::SetPCFactionMurderFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    TESFaction *pfaction = 0;
    int ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction, &ivalue))
        return false;
    if (pfaction) {
        if (ivalue)
            pfaction->SetPCMurder(true);
        else
            pfaction->SetPCMurder(false);
    }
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

bool Script::SetPCFactionAttackFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    TESFaction *pfaction = 0;
    unsigned int enabled = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction,
        &enabled))
        return false;
    if (pfaction) {
        if (enabled)
            pfaction->SetPCAttack(true);
        else
            pfaction->SetPCAttack(false);
    }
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

bool Script::GetForceRun(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    Actor *pactor = dynamic_cast<Actor *>(apRefObject);
    if (pactor && pactor->GetForceRun())
        afReturnValue = 1.0f;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("GetForceRun >> %0.2f", afReturnValue);
    return true;
}

bool Script::GetForceSneak(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    Actor *pactor = dynamic_cast<Actor *>(apRefObject);
    if (pactor && pactor->GetForceSneak())
        afReturnValue = 1.0f;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("GetForceSneak >> %0.2f", afReturnValue);
    return true;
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

bool Script::GetTargetHeightFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetTargetHeightConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Target Height >> %0.2f", afReturnValue);
    return true;
}

bool Script::GetDefaultOpenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    if (!GetDefaultOpenConditionFunction(kConditionCheckParams, 0, 0, afReturnValue))
        return false;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("GetDefaultOpen >> %0.2f", afReturnValue);
    return true;
}

bool Script::SetOpenStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    unsigned int open = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &open))
        return false;
    if (apRefObject) {
        const char *eventName;
        if (open) {
            if (BGSOpenCloseForm::GetOpenState(apRefObject) > BGSOpenCloseForm::OBJECT_OPENING)
                apRefObject->ActivateRef(0, 0, 1, false, false, false);
            eventName = "Open";
        } else {
            if (BGSOpenCloseForm::GetOpenState(apRefObject) < BGSOpenCloseForm::OBJECT_CLOSED)
                apRefObject->ActivateRef(0, 0, 1, false, false, false);
            eventName = "Close";
        }
        apRefObject->SetLastFinishedSequence(eventName);
        apRefObject->QExtra().RemoveSavedAnimation();
    }
    return true;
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

bool Script::ShowBarterMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    unsigned int uiValue = 0;
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uiValue);
    if (apRefObject && apRefObject != pPlayer) {
        TESObjectREFR *actor = apRefObject->GetFormTypeAsChar() == ACHR_ID ? apRefObject : 0;
        if (!actor) {
            BGSTalkingActivator *ptalkActi = dynamic_cast<BGSTalkingActivator *>(apRefObject->GetObjectReference());
            if (ptalkActi)
                actor = ptalkActi->GetTempRef();
        }
        if (actor)
            BarterMenu::OpenBarterMenu(*static_cast<Actor *>(actor));
    }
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

bool Script::SetGhostFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    Actor *pActor = dynamic_cast<Actor *>(apRefObject);
    if (pActor)
        pActor->SetGhost(iValue > 0);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("SetGhost >> %d", iValue);
    return true;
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

bool Script::SetClassFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (apRefObject) {
        Actor *pActor = dynamic_cast<Actor *>(apRefObject);
        if (pActor && pValue) {
            TESNPC *pObjectReference = dynamic_cast<TESNPC *>(pActor->GetObjectReference());
            if (pObjectReference) {
                pObjectReference->SetClass(static_cast<TESClass *>(pValue));
                pActor->InitValues();
            }
        }
    }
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

bool Script::SetLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    unsigned int iLevelToPlayer = 0;
    unsigned int iLevel = 0;
    int iMax = -1;
    int iMin = -1;
    Actor *pactor = dynamic_cast<Actor *>(apRefObject);
    if (pactor) {
        TESActorBase *pBase = pactor->GetActorBase();
        if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
            &iLevelToPlayer, &iLevel, &iMax, &iMin))
            return false;
        if (pactor->QIsPlayer()) {
            pPlayer->RaiseLevelTo(iLevelToPlayer);
        } else {
            pBase->SetLevel(iLevelToPlayer);
            if (iLevel)
                pBase->SetMatchesPCLevel(true);
            if (iMax != -1) {
                pBase->SetCalcLevelMin(iMax);
                pBase->SetMatchesPCLevel(true);
            }
            if (iMin != -1) {
                pBase->SetCalcLevelMax(iMin);
                pBase->SetMatchesPCLevel(true);
            }
            pactor->RemoveAllObjectsWorn();
            pactor->RemoveDefaultLeveledItems();
            pactor->InitLeveledItems();
            pactor->InitDefaultWorn(true, true);
            pactor->InitValues();
        }
    }
    return true;
}

bool Script::ResetFallDamageTimerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    Actor *pactor = dynamic_cast<Actor *>(apRefObject);
    if (pactor && pactor->GetCharController()) {
        bhkCharacterController *pcontroller = pactor->GetCharController();
        if (m_bSystemOutput)
            ConsoleLog::QInstance().PrintLine(" Actor's fall timer is %.02f ", pcontroller->QFallStartHeight());
    }
    return true;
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

bool Script::UpdateLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    unsigned short usLevel = pPlayer->GetLevel();
    pPlayer->UpdateLevel();
    unsigned short usLevel2 = pPlayer->GetLevel();
    if (usLevel2 > usLevel && m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Player Level advanced from %u to %u", usLevel, usLevel2);
    return true;
}

bool Script::SetCanPCFastTravelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    int enable = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &enable))
        return false;
    if (!ScriptUtil::pEnableLayer.GetPtr()) {
        BSInputEnableManager::QInstance().AllocateNewLayer(ScriptUtil::pEnableLayer, "Console/old script system");
        if (!ScriptUtil::pEnableLayer.GetPtr())
            return true;
    }
    ScriptUtil::pEnableLayer->EnableOtherEvent(4, enable != 0, UserEvents::SENDER_SCRIPT);
    return true;
}

bool Script::GetCellOwnershipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    void *reference = 0;
    TESBoundObject *owner = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &reference, &owner))
        return false;
    if (!owner)
        owner = pPlayer->GetObjectReference();
    ConditionCheckParams kdata(apRefObject);
    GetCellOwnershipConditionFunction(kdata, reference, owner, afReturnValue);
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

bool Script::PlayMagicShader(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float ftime = -1.0f;
    TESEffectShader *pshader = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pshader, &ftime))
        return false;
    if (!apRefObject)
        apRefObject = pPlayer;
    if (tes->IsCellLoaded(apRefObject->GetParentCell(), false) && apRefObject->Get3D()) {
        MEM_CONTEXT savedContext = etMemContextS;
        etMemContextS = MC_GAME_EFFECTS;
        ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader, ShaderReferenceEffect>(apRefObject, pshader, ftime, 0, false,
            false, 0, false);
        etMemContextS = savedContext;
    }
    return true;
}

bool Script::PlayReferenceEffect(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    BGSReferenceEffect *peffect = 0;
    float ftime = -1.0f;
    TESObjectREFR *pfacingTarget = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &peffect,
        &ftime, &pfacingTarget))
        return false;
    if (!apRefObject)
        apRefObject = pPlayer;
    if (tes->IsCellLoaded(apRefObject->GetParentCell(), false) && apRefObject->Get3D() && peffect) {
        AutoMemContext tempMemContext(MC_GAME_EFFECTS, true, BS_FILE, 12790);
        if (pfacingTarget && !peffect->IsFlagSet(BGSReferenceEffect::RFCT_FACE_TARGET))
            pfacingTarget = 0;
        BGSArtObject *part = peffect->QArtObject();
        TESEffectShader *pshader = peffect->QEffectShader();
        if (part)
            ReferenceEffect::InstantiateTransientHitEffect<BGSArtObject, ModelReferenceEffect>(apRefObject, part, ftime, pfacingTarget,
                peffect->IsFlagSet(BGSReferenceEffect::RFCT_ATTACH_TO_CAMERA),
                peffect->IsFlagSet(BGSReferenceEffect::RFCT_INHERIT_ROTATION), 0, false);
        if (pshader)
            ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader, ShaderReferenceEffect>(apRefObject, pshader, ftime,
                pfacingTarget, false, false, 0, false);
    }
    return true;
}

bool Script::StopMagicShader(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float ftime = -1.0f;
    TESEffectShader *pshader = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pshader, &ftime))
        return false;
    if (!apRefObject)
        apRefObject = pPlayer;
    ProcessLists::QInstance().FinishShaderEffect(apRefObject, pshader);
    if (apRefObject->GetBaseFullName()) {
        ConsoleLog::QInstance().PrintLine("Shader effect has been removed from %s", apRefObject->GetBaseFullName());
        return true;
    }
    ConsoleLog::QInstance().PrintLine("Shader effect has been removed from reference");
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

bool Script::ModPCMiscStat(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    int iamount = 0;
    char pstat[512];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pstat, &iamount))
        return false;
    BSFixedString valID(pstat);
    if (operator==(valID, TESTrackedEvents::strGameDifficulty) || operator==(valID, TESTrackedEvents::strSurvivalDenied))
        ConsoleLog::QInstance().PrintLine("Nice try.");
    else
        MiscStatManager::ModVal(valID, iamount, true);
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

bool Script::GetNoRumorsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bNoRumorsConditionFunction = GetNoRumorsConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("GetNoRumors >> %0.2f", afReturnValue);
    return bNoRumorsConditionFunction;
}

bool Script::SetNoRumorsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    unsigned int uiValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uiValue))
        return false;
    Actor *pactor = dynamic_cast<Actor *>(apRefObject);
    if (pactor) {
        bool bnorumors = false;
        if (uiValue)
            bnorumors = true;
        if (bnorumors == pactor->GetActorBase()->GetFlagBit(0x2000))
            pactor->QExtra().ClearRumorsExtra();
        else
            pactor->QExtra().SetNoRumors(bnorumors);
        pactor->AddChange(-2147483648);
    }
    return true;
}

bool Script::IsActorRidingMountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bActorRidingMountConditionFunction = IsActorRidingMountConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Is actor riding mount >> %0.2f", afReturnValue);
    return bActorRidingMountConditionFunction;
}

bool Script::IsActorBeingRiddenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bActorBeingRiddenConditionFunction = IsActorBeingRiddenConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Is actor being ridden >> %0.2f", afReturnValue);
    return bActorBeingRiddenConditionFunction;
}

bool Script::IsPlayersLastRiddenMountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bPlayersLastRiddenMountConditionFunction = IsPlayersLastRiddenMountConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Actor players last ridden horse >> %0.2f", afReturnValue);
    return bPlayersLastRiddenMountConditionFunction;
}

bool Script::IsInDangerousWaterFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bInDangerousWaterConditionFunction = IsInDangerousWaterConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Actor is in lava >> %0.2f", afReturnValue);
    return bInDangerousWaterConditionFunction;
}

bool Script::Reset3DStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    if (apRefObject) {
        apRefObject->ResetAnimation();
        apRefObject->QExtra().RemoveSavedAnimation();
        apRefObject->QExtra().RemoveSavedHavokData();
    }
    return true;
}

bool Script::AddAchievement(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    return true;
}

bool Script::SetRigidBodyMass(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fMass;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fMass))
        return false;
    if (!apRefObject)
        return false;
    TaskQueueInterface::GetInstance()->QueueScriptFunctionCall(4438, apRefObject, fMass);
    return true;
}

void Script::SetRigidBodyMassBase(TESObjectREFR *apRefObject, float afValue) {
    bhkWorldNS::ObjectRecData recData;
    recData.uDataA[0].f = afValue;
    recData.pWorld = 0;
    recData.eAction = bhkWorldNS::OA_TOTAL;
    recData.bRecurse = true;
    bhkWorld::DoObjects(apRefObject->Get3D(), recData, SetRBMass);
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

bool Script::SetSceneIsComplex(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    int iComplex;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iComplex))
        return false;

    if (m_bSystemOutput) {
        if (iComplex)
            Main::SetSceneIsComplex(true);
        else
            Main::SetSceneIsComplex(false);
        ConsoleLog::QInstance().PrintLine("SceneComplex count >> %i", Main::GetComplexSceneCount());
    }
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

bool Script::IsEssentialFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsEssentialConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsEssential >> %0.2f", afReturnValue);
    return true;
}

bool Script::IsActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsActorConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsActor >> %0.2f", afReturnValue);
    return true;
}

bool Script::IsPlayerMovingIntoNewSpaceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsPlayerMovingIntoNewSpaceConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Player is moving to new area >> %0.2f", afReturnValue);
    return true;
}

bool Script::GetTimeDeadFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetTimeDeadConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("time dead >> %0.2f", afReturnValue);
    return true;
}

bool Script::DamageObjectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fdamage = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fdamage))
        return false;
    if (!apRefObject)
        return false;
    TaskQueueInterface::GetInstance()->QueueScriptFunctionCall(4460, apRefObject, fdamage);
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

bool Script::SetGlobalTimeMultiplierFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fValue = 1.0f;
    float fValue2 = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue, &fValue2))
        return false;
    appTimer.SetGlobalTimeMultiplier(fValue, true);
    bhkWorld::SetDeltaTime(appTimer.QDeltaSeconds(), false, false);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Global Time Multiplier >> '%0.2f'", fValue);
    return true;
}

bool Script::GetHitLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetHitLocationConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("GetHitLocation >> %0.2f", afReturnValue);
    return true;
}

bool Script::GetLastHitCriticalFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetLastHitCriticalConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("GetLastHitCritical >> %0.2f", afReturnValue);
    return true;
}

bool Script::IsPC1stPersonFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsPC1stPersonConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsPC1stPerson >> %0.2f", afReturnValue);
    return true;
}

bool Script::IsCameraUnderWaterFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsCameraUnderWaterConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsCameraUnderWater >> %0.2f", afReturnValue);
    return true;
}

bool Script::PushActorAwayFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    TESObjectREFR *preftarget = 0;
    int ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &preftarget,
        &ivalue))
        return false;
    Actor *ptarget = static_cast<Actor *>(preftarget ? preftarget->GetFormTypeAsChar() == ACHR_ID ? preftarget : 0 : 0);
    if (ptarget) {
        AIProcess *pbp = ptarget->GetCurrentAIProcess();
        if (pbp && !ptarget->GetProcessLevel())
            pbp->KnockExplosion(ptarget, apRefObject->GetLocationOnReference(), ivalue);
    }
    return true;
}

bool Script::ClearOwnershipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    if (apRefObject) {
        apRefObject->QExtra().RemoveOwnership();
        apRefObject->AddChange(64);
    }
    return true;
}

DisplayInventoryFunctor::DisplayInventoryFunctor(Actor *apActor, int aiFlags) : pActor(apActor), iFlags(aiFlags) {}

BSContainer::ForEachResult DisplayInventoryFunctor::operator()(const ExtraDataList &arExtra) {
    ExtraOutfitItem *pextraOutfit = arExtra.GetOutfitItem();
    const char *empty = BSFixedString::QEmptyString().QString();
    OutfitString.Set(empty, 0);
    if (pextraOutfit) {
        TESForm *outfit = TESForm::GetFormByNumericID(pextraOutfit->iID);
        if (outfit) {
            unsigned int id = outfit->GetFormID();
            const char *name = outfit->GetFormEditorID();
            OutfitString.SPrintF(" - Outfit '%s (%08X)'", name, id);
            return BSContainer::Continue;
        }
        OutfitString.SPrintF(" - Outfit 'MISSING (%08X)'", pextraOutfit->iID);
    }
    return BSContainer::Continue;
}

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

bool Script::GetIsMovingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetIsMovingConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsMoving >> %0.0f", afReturnValue);
    return true;
}

bool Script::GetIsTurningFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    GetIsTurningConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsTurning >> %0.0f", afReturnValue);
    return true;
}

bool Script::IsOverEncumberedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsOverEncumberedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsOverEncumbered >> %0.0f", afReturnValue);
    return true;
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

bool Script::SetObjectiveCompletedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset) {
    TESQuest *pquest;
    int iindex;
    int ival;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, &iindex, &ival))
        return false;

    if (pquest) {
        BGSQuestObjective *pobjective = pquest->GetObjective(iindex);
        if (pobjective && !pquest->GetCompleted()) {
            if (ival) {
                if (!pobjective->GetCompleted() && !pobjective->GetFailed())
                    pobjective->SetState(pobjective->GetDisplayed() ? QOS_COMPLETED_DISPLAYED : QOS_COMPLETED);
            } else {
                if (pobjective->GetCompleted() || pobjective->GetFailed())
                    pobjective->SetState(pobjective->GetDisplayed() ? QOS_DISPLAYED : QOS_DORMANT);
            }
        }
    }
    return true;
}

bool Script::SetObjectiveDisplayedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
    unsigned int &auiOffset) {
    TESQuest *pquest;
    unsigned int index;
    int ival;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, &index,
        &ival))
        return false;
    if (pquest) {
        BGSQuestObjective *pobjective = pquest->GetObjective(index);
        if (pobjective && !pquest->GetCompleted()) {
            if (ival) {
                if (!pobjective->GetDisplayed())
                    pobjective->SetState(QOS_DISPLAYED);
            } else {
                pobjective->SetState(QOS_DORMANT);
            }
        }
    }
    return true;
}

bool Script::SetObjectiveFailedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    TESQuest *pquest;
    int iindex;
    int ival;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, &iindex, &ival))
        return false;

    if (pquest) {
        BGSQuestObjective *pobjective = pquest->GetObjective(iindex);
        if (pobjective && !pquest->GetCompleted()) {
            if (ival) {
                if (!pobjective->GetCompleted() && !pobjective->GetFailed())
                    pobjective->SetState(pobjective->GetDisplayed() ? QOS_FAILED_DISPLAYED : QOS_FAILED);
            } else {
                pobjective->SetState(QOS_DORMANT);
            }
        }
    }
    return true;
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

bool Script::ResetQuestFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    TESQuest *pquest = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest))
        return false;
    if (pquest) {
        pquest->ResetQuest();
        bool wanted = pquest->GetStartsEnabled();
        bool current = pquest->QEnabled();
        if (current != wanted) {
            if (wanted)
                BGSStoryTeller::QInstance().BeginStartUpQuest(pquest);
            else
                BGSStoryTeller::QInstance().BeginShutDownQuest(pquest);
        }
    }
    return true;
}

bool Script::SetQuestDelayFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    TESQuest *pquest = nullptr;
    float fval = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, &fval))
        return false;

    if (pquest) {
        pquest->SetScriptProcessingDelay(fval);
        pquest->AddChange(CHANGE_QUEST_SCRIPT_DELAY);
    }
    return true;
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

bool Script::SetZoneRespawnsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    BGSEncounterZone *pzone = nullptr;
    int irespawn = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pzone, &irespawn))
        return false;

    if (pzone) {
        pzone->SetNeverReset(irespawn == 0);
        pzone->AddChange(CHANGE_ENCOUNTER_ZONE_FLAGS);
    }
    return true;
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

bool Script::SinFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float farg = 0.0f;
    int barc = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &farg, &barc))
        return false;
    if (barc) {
        float clamped = farg;
        if (clamped < -1.0f) {
            clamped = -1.0f;
        } else if (clamped > 1.0f)
            clamped = 1.0f;
        afReturnValue = asinf(clamped) * RAD_TO_DEG;
        return true;
    }
    afReturnValue = sinf(farg * DEG_TO_RAD);
    return true;
}

bool Script::CosFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float farg = 0.0f;
    int barc = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &farg, &barc))
        return false;
    if (barc) {
        float clamped = farg;
        if (clamped < -1.0f) {
            clamped = -1.0f;
        } else if (clamped > 1.0f)
            clamped = 1.0f;
        afReturnValue = acosf(clamped) * RAD_TO_DEG;
    } else {
        afReturnValue = cosf(DEG_TO_RAD * farg);
    }
    return true;
}

bool Script::TanFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    int barc = 0;
    float farg = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &farg, &barc))
        return false;
    if (barc)
        afReturnValue = atanf(farg) * RAD_TO_DEG;
    else
        afReturnValue = tanf(DEG_TO_RAD * farg);
    return true;
}

bool Script::SqrtFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float farg = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &farg))
        return false;
    afReturnValue = sqrtf(farg);
    return true;
}

bool Script::LogFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fbase = 0.0f;
    float farg = 2.7182817f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fbase, &farg))
        return false;
    if (farg == 1.0f)
        afReturnValue = 0.0f;
    else
        afReturnValue = logf(fbase) / logf(farg);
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

bool Script::SetMinimalUseFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    int iflag = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iflag))
        return false;

    if (apRefObject && apRefObject->GetObjectReference() && apRefObject->GetObjectReference()->GetFormType() == DOOR_ID) {
        static_cast<TESObjectDOOR *>(apRefObject->GetObjectReference())->SetMinimalUse(iflag != 0);
        pPlayer->CheckForQuestTargetUpdate(pPlayer);
    }
    return true;
}

bool Script::ShowQuestStagesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    TESQuest *pquest = nullptr;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest))
        return false;

    char buf[260];
    BSString line;
    if (m_bSystemOutput && pquest) {
        if (pquest->QRunning())
            line.SPrintF("Quest: %s - Running - Current Stage: %u", pquest->GetFormEditorID(), pquest->GetCurrentStage());
        else
            line.SPrintF("Quest: %s - Stopped", pquest->GetFormEditorID());
        ConsoleLog::QInstance().PrintLine(line);

        pquest->ForEachStage([&line, &buf, pquest](const TESQuestStage *apStage) -> BSContainer::ForEachResult {
            TESQuestStageItem *pitem = apStage->GetStageItemAt(0);
            unsigned int uiitem = 0;
            do {
                line = "";
                if (apStage->GetDone())
                    line = "(done)\t";
                else if (pquest->GetCurrentStage() == apStage->GetIndex())
                    line = "(current)\t";
                else
                    line = "(not set)\t";

                BSsprintf(buf, sizeof(buf), "%u", apStage->GetIndex());
                line += buf;
                ConsoleLog::QInstance().PrintLine(line);
                pitem = apStage->GetStageItemAt(++uiitem);
            } while (pitem);
            return BSContainer::Continue;
        });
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

bool Script::SetNoBleedoutRecoveryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
    unsigned int &auiOffset) {
    Actor *pactor = static_cast<Actor *>(apRefObject ? apRefObject->GetFormTypeAsChar() == ACHR_ID ? apRefObject : 0 : 0);
    int iflag = 0;
    if (pactor && ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iflag)) {
        pactor->SetNoBleedoutRecovery(iflag != 0);
        return true;
    }
    return false;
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
        } else {
            BSWARNING(WARN_QUESTS, "No scope quest trying to evaluate SetLocAliasClearedFunction for alias %u.", iValue);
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

bool Script::IsCastingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                               unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bCastingConditionFunction = IsCastingConditionFunction(kConditionCheckParams, apScriptLocals, 0, arReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Actor %s casting.", bCastingConditionFunction ? "is" : "is not");
    return bCastingConditionFunction;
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

bool Script::CameraShakeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fstrength = 0.5f;
    float fduration = 0.0f;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fstrength,
        &fduration)) {
        if (fstrength < 0.0f) {
            fstrength = 0.0f;
        } else if (fstrength > 1.0f)
            fstrength = 1.0f;
        NiPoint3 shakepos;
        if (apRefObject)
            shakepos = apRefObject->GetLocationOnReference();
        else
            shakepos = pPlayer->GetLocationOnReference();
        ShakeCamera(fstrength, shakepos, fduration, 1.0f);
        return true;
    }
    return false;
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

bool Script::SetActorHorseFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue, unsigned int &arOffset) {
    TESObjectREFR *phorse = 0;
    ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript, apScriptLocals, &phorse);
    if (apRefObject) {
        TESObjectREFR *actor = apRefObject->GetFormTypeAsChar() == ACHR_ID ? apRefObject : 0;
        if (actor && phorse) {
            if (phorse->GetFormTypeAsChar() == ACHR_ID ? phorse : 0) {
                actor->QExtra().SetHorse(BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(phorse));
                return true;
            }
        }
        return true;
    }
    return true;
}

bool Script::PlayShaderParticleGeometry(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue, unsigned int &arOffset) {
    TESForm *pform = 0;
    float ffadetime = 0.0f;
    ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript, apScriptLocals, &pform, &ffadetime);
    if (pform && pform->GetFormTypeAsChar() == SPGD_ID)
        BSTempEffectSPG::FadeInSPG(static_cast<BGSShaderParticleGeometryData *>(pform), ffadetime);
    return true;
}

bool Script::StopShaderParticleGeometry(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue, unsigned int &arOffset) {
    TESForm *pform = 0;
    float ffadetime = 0.0f;
    ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript, apScriptLocals, &pform, &ffadetime);
    if (pform && pform->GetFormTypeAsChar() == SPGD_ID)
        BSTempEffectSPG::FadeOutSPG(static_cast<BGSShaderParticleGeometryData *>(pform), ffadetime);
    return true;
}

bool Script::GetCombatStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                    unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bCombatStateConditionFunction = GetCombatStateConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("The actor's combat state: %0.2f", arReturnValue);
    return bCombatStateConditionFunction;
}

bool Script::IsAttackingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                 unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bAttackingConditionFunction = IsAttackingConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsAttacking >> %0.2f", arReturnValue);
    return bAttackingConditionFunction;
}

bool Script::IsPowerAttackingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                      unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bPowerAttackingConditionFunction = IsPowerAttackingConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsPowerAttacking >> %0.2f", arReturnValue);
    return bPowerAttackingConditionFunction;
}

bool Script::IsMeleeAttackingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                      unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bMeleeAttackingConditionFunction = IsMeleeAttackingConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsMeleeAttacking >> %0.2f", arReturnValue);
    return bMeleeAttackingConditionFunction;
}

bool Script::IsLastHostileActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                        unsigned int &arOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bLastHostileActorConditionFunction = IsLastHostileActorConditionFunction(kConditionCheckParams, 0, 0, arReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsLastHostileActor >> %0.2f", arReturnValue);
    return bLastHostileActorConditionFunction;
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

bool Script::IsCloserToAThanBFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    void *first;
    void *second;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &first, &second)) {
        ConditionCheckParams kdata(apRefObject);
        return IsCloserToAThanBConditionFunction(kdata, first, second, afReturnValue);
    }
    return false;
}

bool Script::LevelMinusPCLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                                       unsigned int &aOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    bool bLevelMinusPCLevelConditionFunction = LevelMinusPCLevelConditionFunction(kConditionCheckParams, 0, 0, aReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("LevelMinusPCLevel >> %0.2f", aReturnValue);
    return bLevelMinusPCLevelConditionFunction;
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

bool Script::IsProtectedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ConditionCheckParams kConditionCheckParams(apRefObject);
    IsProtectedConditionFunction(kConditionCheckParams, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsProtected >> %0.2f", afReturnValue);
    return true;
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

bool Script::ShowQuestObjectives(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    TESQuest *pquest = nullptr;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest))
        return false;

    if (pquest) {
        pquest->ForEachObjective([](const BGSQuestObjective *apObj) -> BSContainer::ForEachResult {
            const char *pstate = apObj->GetCompleted() ? "COMPLETED" : (apObj->GetDisplayed() ? "DISPLAYED" : "DORMANT");
            ConsoleLog::QInstance().PrintLine("%u %s %s", apObj->QIndex(), apObj->GetDisplayText(), pstate);
            return BSContainer::Continue;
        });
    } else {
        const TESQuest *pcurrQuest = nullptr;
        for (const BGSInstancedQuestObjective &objective : pPlayer->QObjectiveList()) {
            BSString displayText;
            objective.GetDisplayText(displayText);

            // The quest is named before its first objective.
            if (objective.QOwner() != pcurrQuest || (pcurrQuest && objective.QInstanceID() != pcurrQuest->QCurrentInstanceID())) {
                if (pcurrQuest)
                    ConsoleLog::QInstance().PrintLine(" ");
                pcurrQuest = objective.QOwner();
                if (pcurrQuest) {
                    BSString questTitle(pcurrQuest->GetFullName());
                    BGSQuestInstanceText::ParseString(questTitle, pcurrQuest, objective.QInstanceID());
                    ConsoleLog::QInstance().PrintLine("== %s ==", questTitle.QString());
                    ConsoleLog::QInstance().PrintLine("( Instance: %u )", objective.QInstanceID());
                }
            }

            const char *pstate = objective.QCompleted() ? "COMPLETED" :
                                 (objective.CheckState(QOS_DISPLAYED) || objective.CheckState(QOS_FAILED_DISPLAYED) ? "DISPLAYED" : "DORMANT");
            ConsoleLog::QInstance().PrintLine("%u %s %s", objective.QIndex(), displayText.QString(), pstate);
        }
    }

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
