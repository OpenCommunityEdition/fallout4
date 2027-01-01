#include <string.h>
#include "bscore/bstarrayalg.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/win32/bsmemoryutility_win32.inl"
#include "bsmain/xinisetting.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/consolelog.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/tescondition.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/tesconditionfunctions.local.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

bool FindAndConvertPapyrusVariableValue(unsigned __int64 ahObj, const BSTSmartPointer<BSScript::ObjectTypeInfo> &apObjType,
                                        const BSFixedString &asVarName, BSScript::IVirtualMachine &arkVM, float &arfValue) {
    bool bfound = false;
    arfValue = 0.0f;
    unsigned int uivarIndex = apObjType->GetVariableIndex(asVarName);
    if (uivarIndex != 0xFFFFFFFF) {
        bfound = true;
        BSScript::Variable vardata;
        if (arkVM.GetVariableValue(ahObj, apObjType->QName(), uivarIndex, vardata)) {
            switch (vardata.QType().GetRawType()) {
            case BSScript::TypeInfo::BOOL:
                if (vardata.AsBool())
                    arfValue = 1.0f;
                break;
            case BSScript::TypeInfo::INT:
                arfValue = static_cast<float>(vardata.AsInt());
                break;
            case BSScript::TypeInfo::FLOAT:
                arfValue = vardata.AsFloat();
                break;
            }
        }
    }
    return bfound;
}

bool FindAliasWithScript::GetFound(float &arfFoundValue) const {
    arfFoundValue = fFoundValue;
    return bFoundAlias;
}

float ExtractFloatFromCFParam(void *apParam) {
    float retval = 0.0f;
    BSmemcpy(&retval, 4, &apParam, 4);
    return retval;
}

unsigned int GetItemCountFunctor::QCount() const {
    return uiCount;
}

CheckIfItemIsEquippedFunctor::CheckIfItemIsEquippedFunctor(TESObjectREFR &arRef) : fReturn(0.0f), rRef(arRef) {}

}  // namespace

bool Script::GetSpecificVMScriptVariableConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;

    TESForm *pform = static_cast<TESForm *>(apParam1);
    BSFixedString *pstring = static_cast<BSFixedString *>(apParam2);
    if (pform && pstring) {
        BSTSmartPointer<BSScript::IVirtualMachine> pvm;
        QGlobalScriptVM(pvm);
        unsigned __int64 hobjHandle = pvm->GetObjectHandlePolicy().GetHandleForObject(pform->GetFormType(), pform);

        bool bfound = false;
        pvm->ForEachBoundObject(hobjHandle, [&](const BSScript::Object *apObj) -> BSContainer::ForEachResult {
            if (apObj) {
                BSTSmartPointer<BSScript::ObjectTypeInfo> pobjType;
                apObj->QObjectType(pobjType);
                if (pobjType->HasUserFlag(ScriptShared::sUserFlagConditional, true))
                    bfound = FindAndConvertPapyrusVariableValue(hobjHandle, pobjType, *pstring, *pvm, afReturnValue);
            }
            return bfound ? BSContainer::Stop : BSContainer::Continue;
        });

        if (!bfound)
            BSWARNING(WARN_SCRIPTS, "Unable to find variable '%s' in Papyrus data for form '%s' (%08X).", pstring->QString(),
                      pform->GetFormEditorID(), pform->GetFormID());
    }
    return true;
}

bool Script::GetIsCreatureConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("GetIsCreature >> %0.2f", 0.0);
    return true;
}

bool Script::GetIsCreatureTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("GetIsCreatureType >> %0.2f", 0.0);
    return true;
}

bool Script::IsIdlePlayingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Is Idle Playing >> %0.2f", 0.0);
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

bool Script::IsXboxConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsXBox >> %1.0f", 0.0);
    return true;
}

bool Script::IsPS3ConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsPS3 >> %1.0f", 0.0);
    return true;
}

bool Script::IsPCConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 1.0f;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("IsPC >> %1.0f", 1.0);
    return true;
}

bool Script::ExistsConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    if (arData.pActionRef && arData.pActionRef != apParam1)
        afReturnValue = 1.0f;
    else
        afReturnValue = 0.0f;
    return true;
}

bool Script::DoesNotExistConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    if (arData.pActionRef)
        afReturnValue = 0.0f;
    else
        afReturnValue = 1.0f;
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

bool Script::GetWeaponHealthPercConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("GetWeaponHealthPerc >> %0.2f", afReturnValue);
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

bool CompareRefFilteredEditorLocations(TESObjectREFR *apRef, TESObjectREFR *apCompRef, BGSKeyword *apFilter) {
    bool bretval = false;
    if (apRef && apCompRef) {
        BGSLocation *prefloc = apRef->GetEditorLocation();
        if (prefloc) {
            BGSLocation *pcomploc = prefloc->FindLocationWithKeyword(apFilter);
            if (pcomploc) {
                BGSLocation *compLocation = apCompRef->GetEditorLocation();
                if (compLocation) {
                    BGSLocation *compFound = compLocation->FindLocationWithKeyword(apFilter);
                    bretval = pcomploc == compFound;
                }
            }
        }
    }
    return bretval;
}

bool CompareRefFilteredCurrentLocations(TESObjectREFR *apRef, TESObjectREFR *apCompRef, BGSKeyword *apFilter) {
    if (apRef && apCompRef) {
        BGSLocation *prefloc = apRef->GetCurrentLocation();
        if (prefloc) {
            BGSLocation *pcomploc = prefloc->FindLocationWithKeyword(apFilter);
            if (pcomploc) {
                BGSLocation *secondData = apCompRef->GetCurrentLocation();
                if (secondData)
                    return pcomploc == secondData->FindLocationWithKeyword(apFilter);
            }
            return false;
        }
    }
    return false;
}

}  // namespace

SettingT<INISettingCollection> bTestLeftSideCameras("bTestLeftSideCameras:Camera", false);

bool Script::HasTwoHandedWeaponEquippedConditionFunction(ConditionCheckParams &arData, void *, void *, float &arReturnValue) {
    arReturnValue = 0.0f;

    if (arData.pActionRef) {
        const Actor *pactor = static_cast<const Actor *>(arData.pActionRef->IsActor());
        if (pactor && pactor->GetCurrentAIProcess()) {
            pactor->GetCurrentAIProcess()->ForEachEquippedWeapon([&](const EquippedWeapon &arEquippedWeapon) -> BSContainer::ForEachResult {
                arReturnValue = arEquippedWeapon.QWeapon()->IsTwoHandedWeapon() ? 1.0f : 0.0f;
                return arReturnValue > 0.0f ? BSContainer::Stop : BSContainer::Continue;
            });
        }
    }

    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Has Two-Handed Weapon Equipped >> %0.2f", arReturnValue);
    return true;
}

bool Script::ShouldAttackKillConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    Actor *ptarget = static_cast<Actor *>(arData.pActionRef ? arData.pActionRef->GetFormTypeAsChar() == ACHR_ID ? arData.pActionRef : 0 : 0);
    Actor *pactor = static_cast<Actor *>(apParam1 ? static_cast<Script *>(apParam1)->GetFormTypeAsChar() == ACHR_ID ? apParam1 : 0 : 0);
    if (ptarget && pactor && ptarget->ShouldAttackKillActor(pactor))
        afReturnValue = 1.0f;
    return true;
}

bool Script::GetGraphVariableIntConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    bool bResult = arData.pActionRef && apParam1;
    if (bResult) {
        int ival = 0;
        if (arData.pActionRef->GetGraphVariable(*static_cast<const BSFixedString *>(apParam1), ival)) {
            afReturnValue = ival;
            return true;
        }
        return false;
    }
    return false;
}

bool Script::GetGraphVariableFloatConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    bool bResult = arData.pActionRef && apParam1;
    if (bResult) {
        float fval = 0.0f;
        if (arData.pActionRef->GetGraphVariable(*static_cast<const BSFixedString *>(apParam1), fval)) {
            afReturnValue = fval;
            return true;
        }
    }
    return false;
}

bool Script::IsPoisonConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    TESBoundObject *pitem = arData.pActionRef ? arData.pActionRef->GetObjectReference() : 0;
    if (pitem) {
        MagicItem *pspell = static_cast<MagicItem *>(pitem->IsMagicItem() ? pitem : 0);
        afReturnValue = pspell && pspell->IsPoison() ? 1.0f : 0.0f;
    }
    return true;
}

bool Script::DeprecatedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue) {
    afReturnValue = 0.0f;
    return true;
}

bool Script::IsWeaponChargingHoldAttackConditionFunction(ConditionCheckParams &arData, void *, void *, float &afReturnValue) {
    if (arData.pActionRef) {
        const Actor *pactor = static_cast<const Actor *>(arData.pActionRef->IsActor());
        if (pactor) {
            BGSObjectInstanceT<TESObjectWEAP> weapon = pactor->GetCurrentWeapon(BGSEquipIndex::DEFAULT);
            afReturnValue = weapon.QObject() && weapon->QHoldInputToPower(weapon.QInstanceData()) ? 1.0f : 0.0f;
        }
    }
    return true;
}

bool Script::IsInWaterConditionFunction(ConditionCheckParams &arData, void *, void *, float &afReturnValue) {
    TESObjectREFR *obj = arData.pActionRef;
    float v;
    if (obj && obj->IsInWater())
        v = 1.0f;
    else
        v = 0.0f;
    afReturnValue = v;
    return true;
}
