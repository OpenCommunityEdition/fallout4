#include "bscore/bscoretypes.h"
#include "bsmain/xinisetting.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/examinemenu.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/ai/tesparameters.h"
#include "shared/events/bgsstoryeventscriptfunctions.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesconditionfunctions.local.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;
namespace { bool FindPapyrusObjectOnRef(TESObjectREFR *, const TESQuest *, const BSFixedString &, const BSFixedString &, float &); }
extern TESFaction *pFaction;
extern TESObjectREFR *pInFactionRef;
extern float fInFaction;
extern TESBoundObject *pOPTidobj;
extern TESObjectREFR *pOPTidref;
extern BGSVoiceType *pOPTvoice;
extern TESObjectREFR *pOPTvoiceref;
extern TESObjectREFR *pIsPlayableRaceRef;
extern float fIsPlayableRace;

namespace {

FindAliasWithScript::FindAliasWithScript(const TESQuest *apScopeQuest,
                                         const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &apScriptType,
                                         const BSFixedString &asVarName,
                                         const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &apVM) :
                                         pScopeQuest(apScopeQuest), pScriptType(apScriptType), sVarName(asVarName), pVM(apVM),
                                         fFoundValue(0.0f), bFoundAlias(false) {}

bool FindAliasWithScript::GetFound(float &arfFoundValue) const {
    arfFoundValue = fFoundValue;
    return bFoundAlias;
}

}  // namespace

bool Script::SameFactionAsPCConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    return SameFactionConditionFunction(arData, pPlayer, 0, afReturnValue);
}

bool Script::SameRaceAsPCConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    return SameRaceConditionFunction(arData, pPlayer, 0, afReturnValue);
}

bool Script::SameSexAsPCConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    return SameSexConditionFunction(arData, pPlayer, 0, afReturnValue);
}

namespace {

unsigned int GetItemCountFunctor::QCount() const {
    return uiCount;
}

CheckIfItemIsEquippedFunctor::CheckIfItemIsEquippedFunctor(TESObjectREFR &arRef) : fReturn(0.0f), rRef(arRef) {}

BSContainer::ForEachResult CheckIfItemIsEquippedFunctor::operator()(TESForm *apForm) {
    if (apForm->IsBoundObject() && rRef.WearingObject(static_cast<TESBoundObject *>(apForm), 0)) {
        fReturn = 1.0f;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

}  // namespace

bool Script::GetVMScriptVariableConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    if (arData.pActionRef && apParam1 && apParam2)
        FindPapyrusObjectOnRef(arData.pActionRef, arData.pScopeQuest, *static_cast<const BSFixedString *>(apParam1),
            *static_cast<const BSFixedString *>(apParam2), afReturnValue);
    return true;
}

bool Script::GetDefaultOpenConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    if (!arData.pActionRef)
        return false;
    afReturnValue = 0.0f;
    if (arData.pActionRef->GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT))
        afReturnValue = 1.0f;
    return true;
}

bool Script::GetPersuasionNumberConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    return true;
}

bool Script::GetTotalPersuasionNumberConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    return true;
}

bool Script::GetIsMyClassDefaultConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    return true;
}

bool Script::IsActorUsingATorchConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    return true;
}

bool Script::IsHorseStolenConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    return true;
}

void Script::ClearCachedValues() {
    pFaction = 0;
    pInFactionRef = 0;
    fInFaction = 0.0f;
    pOPTidobj = 0;
    pOPTidref = 0;
    pOPTvoice = 0;
    pOPTvoiceref = 0;
    pIsPlayableRaceRef = 0;
    fIsPlayableRace = 0.0f;
}

bool Script::GetLastPlayerActionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    afReturnValue = static_cast<float>(pPlayer->GetRecentAction());
    return true;
}

bool Script::GetIsAlignmentConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    return true;
}

bool Script::GetConcussedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    return true;
}

bool Script::GetXPForNextLevelConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    return true;
}

bool Script::GetIgnoreCrimeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    return true;
}

namespace {

IsRefAtLocationFunctor::IsRefAtLocationFunctor(TESObjectREFR *apActionRef) : pRefObject(apActionRef), fReturn(0.0f) {}

BSContainer::ForEachResult IsRefAtLocationFunctor::operator()(TESForm *apForm) {
    if (apForm->GetFormTypeAsChar() == 107 && static_cast<BGSLocation *>(apForm)->IsRefAtLocation(pRefObject, false)) {
        fReturn = 1.0f;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

}  // namespace

bool Script::GetEventDataConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    unsigned short usValue = 0;
    unsigned short usValue2 = 0;
    TESParameters::SplitParameter(apParam1, usValue, usValue2);
    afReturnValue = static_cast<float>(BGSStoryEventScriptFunctions::GetEventData(pScopeEvent,
        static_cast<BGSStoryEventScriptFunctions::FUNCTION>(usValue), usValue2, apParam2));
    return true;
}

SettingT<INISettingCollection> bTestLeftSideCameras("bTestLeftSideCameras:Camera", false);

bool Script::EPMagic_SpellHasSkillConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    if (arData.pActionRef && arData.pActionRef->GetObjectReference()->IsMagicItem() && apParam1)
        afReturnValue = static_cast<MagicItem *>(arData.pActionRef->GetObjectReference())->GetCostliestEffect(MagicSystem::DELIVERY_COUNT,
            false)->QEffectSetting()->QAssociatedSkill() == apParam1 ? 1.0f : 0;
    return true;
}

bool Script::ObjectTemplateItemHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue) {
    afReturnValue = 0.0f;
    if (apParam1 && arData.pObjectTemplateItem && arData.pObjectTemplateItem->QKeywordCount() != 0 &&
        arData.pObjectTemplateItem->HasNameKeyword(static_cast<const BGSKeyword *>(apParam1)))
        afReturnValue = 1.0f;
    return true;
}

bool Script::ObjectTemplateItemCheckNameConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue) {
    afReturnValue = 0.0f;
    if (apParam1 && arData.pObjectTemplateItem && arData.pObjectTemplateItem->HasNameKeyword(static_cast<const BGSKeyword *>(apParam1)))
        afReturnValue = 1.0f;
    return true;
}

bool Script::ObjectTemplateItemGetLevelConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue) {
    afReturnValue = 0.0f;
    if (arData.pObjectTemplateItem)
        afReturnValue = static_cast<float>(arData.pObjectTemplateItem->QLevelMin());
    return true;
}

bool Script::GetModdedItemHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    if (apParam1 && ExamineMenu::ModdedItemHasKeyword(static_cast<BGSKeyword *>(apParam1)))
        afReturnValue = 1.0f;
    return true;
}

bool Script::DeprecatedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    return true;
}
