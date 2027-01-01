#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptvariable.h"
#include "game/ai/actor.h"
#include "game/script/bgsgamescriptargumenthelpers.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptfragmenteventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptfragmenteventhandler.local.h"
#include "shared/ai/package.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptFragmentEventHandler.cpp"

namespace {

const BSFixedString OnActionEventC("OnAction");
const BSFixedString OnBeginEventC("OnBegin");
const BSFixedString OnChangeEventC("OnChange");
const BSFixedString OnEndEventC("OnEnd");
const BSFixedString OnEntryRunEventC("OnEntryRun");
const BSFixedString OnMenuItemRunEventC("OnMenuItemRun");
const BSFixedString OnPhaseBeginEventC("OnPhaseBegin");
const BSFixedString OnPhaseEndEventC("OnPhaseEnd");
const BSFixedString OnStageSetEventC("OnStageSet");
const BSFixedString OnStartEventC("OnStart");

// The arguments of a fragment event: those of the event and after them those of the fragment.
template <class EventArgsFunctor, class FragmentArgsFunctor>
bool BuildFragmentEventArgs(const EventArgsFunctor &aEventArgs, const FragmentArgsFunctor &aFragmentArgs,
                            BSScrapArray<BSScript::Variable> &arArgs) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 51);
    BSScrapArray<BSScript::Variable> eventArgs;
    bool bRetVal = aEventArgs(eventArgs);
    if (bRetVal) {
        BSScrapArray<BSScript::Variable> fragmentArgs;
        bRetVal = aFragmentArgs(fragmentArgs);
        if (bRetVal) {
            const unsigned int uiEventArgCount = eventArgs.QSize();
            const unsigned int uiFragmentArgCount = fragmentArgs.QSize();
            arArgs.SetSize(uiEventArgCount + uiFragmentArgCount);
            for (unsigned int ui = 0; ui < eventArgs.QSize(); ++ui)
                arArgs[ui] = eventArgs[ui];
            for (unsigned int ui = 0; ui < uiFragmentArgCount; ++ui)
                arArgs[uiEventArgCount + ui] = fragmentArgs[ui];
        }
    }
    return bRetVal;
}

bool TopicInfoEventArguments::operator()(BSScrapArray<BSScript::Variable> &arArgs) const {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 120);
    arArgs.SetSize(2);
    arArgs[0] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(spSpeaker, rVM);
    arArgs[1] = BSScript::TypeTraits<bool>::CreateVarFromValue(HasBeenSaid, rVM);
    return true;
}

}  // namespace

namespace GameScript {

FragmentEventHandler::FragmentEventHandler(GameVM *apGameVM)
    : rGameVM(*apGameVM), rFragmentSystem(apGameVM->QFragmentSystem()), rHandlePolicy(apGameVM->QHandlePolicy()) {
    QGlobalScriptVM(spVM);
}

FragmentEventHandler::~FragmentEventHandler() {}

void FragmentEventHandler::RegisterForAllGameEvents() {
    TESObjectREFR_Events::RegisterForPackage(this);
    TESObjectREFR_Events::RegisterForPerkEntryRun(this);
    TESObjectREFR_Events::RegisterForQuestStage(this);
    TESObjectREFR_Events::RegisterForScene(this);
    TESObjectREFR_Events::RegisterForSceneAction(this);
    TESObjectREFR_Events::RegisterForScenePhase(this);
    TESObjectREFR_Events::RegisterForTerminalMenuItemRun(this);
    TESObjectREFR_Events::RegisterForTopicInfo(this);
}

void FragmentEventHandler::UnregisterForAllGameEvents() {
    TESObjectREFR_Events::UnregisterForPackage(this);
    TESObjectREFR_Events::UnregisterForPerkEntryRun(this);
    TESObjectREFR_Events::UnregisterForQuestStage(this);
    TESObjectREFR_Events::UnregisterForScene(this);
    TESObjectREFR_Events::UnregisterForSceneAction(this);
    TESObjectREFR_Events::UnregisterForScenePhase(this);
    TESObjectREFR_Events::UnregisterForTerminalMenuItemRun(this);
    TESObjectREFR_Events::UnregisterForTopicInfo(this);
}

BSEventNotifyControl FragmentEventHandler::ProcessEvent(const TerminalMenuItemRunEvent &aEvt, BSTEventSource<TerminalMenuItemRunEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 178);

    BSFixedString objName, funcName;
    rFragmentSystem.GetTerminalMenuItemFragment(aEvt.uiTerminalFormID, aEvt.usMenuItemID, objName, funcName);

    auto fragmentArgs = [&aEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 186);
        arArgs.SetSize(1);

        arArgs[0] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(&aEvt.rTargetRef, *spVM);
        return true;
    };
    auto infoArgs = [&aEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 194);
        arArgs.SetSize(1);

        arArgs[0] = BSScript::TypeTraits<int>::CreateVarFromValue(aEvt.usMenuItemID, *spVM);
        return true;
    };
    rGameVM.DispatchFragment(
        aEvt.uiTerminalFormID, objName, funcName, fragmentArgs, OnMenuItemRunEventC,
        [&infoArgs, &fragmentArgs](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            return BuildFragmentEventArgs(infoArgs, fragmentArgs, arArgs);
        },
        0, TESQuestStage::usInvalidStageIndexC, aEvt.spCallback, nullptr);
    return Continue;
}

BSEventNotifyControl FragmentEventHandler::ProcessEvent(const TESPackageEvent &aEvt, BSTEventSource<TESPackageEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 214);

    BSFixedString objName, funcName, eventName;
    if (aEvt.eType == TESPackageEvent::PACKAGE_BEGIN) {
        eventName = OnStartEventC;
        rFragmentSystem.GetPackageBeginFragment(aEvt.uiPackageFormID, objName, funcName);
    } else if (aEvt.eType == TESPackageEvent::PACKAGE_END) {
        eventName = OnEndEventC;
        rFragmentSystem.GetPackageEndFragment(aEvt.uiPackageFormID, objName, funcName);
    } else {
        eventName = OnChangeEventC;
        rFragmentSystem.GetPackageChangeFragment(aEvt.uiPackageFormID, objName, funcName);
    }

    TESForm *const pPackageForm = TESForm::GetFormByNumericID(aEvt.uiPackageFormID);
    const TESPackage *const pPackage =
        pPackageForm && pPackageForm->GetFormType() == PACK_ID ? static_cast<const TESPackage *>(pPackageForm) : 0;

    rGameVM.DispatchFragment(aEvt.uiPackageFormID, objName, funcName, SingleActorArgument(aEvt.hActorRef, *spVM), eventName,
                             SingleActorArgument(aEvt.hActorRef, *spVM), 0, TESQuestStage::usInvalidStageIndexC,
                             BSTSmartPointer<REFREventCallbacks::IEventCallback>(), nullptr);

    const unsigned __int64 hEventTargetHandle = rHandlePolicy.GetHandleForObject(aEvt.hActorRef->GetFormType(), aEvt.hActorRef);
    rGameVM.SendEventToObjectAndRelated(
        hEventTargetHandle, eventName,
        [&pPackage, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 246);
            arArgs.SetSize(1);
            if (pPackage)
                arArgs[0] = BSScript::TypeTraits<const TESPackage *>::CreateVarFromValue(pPackage, *spVM);
            else
                arArgs[0] = BSScript::Variable::QNoneValue();
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl FragmentEventHandler::ProcessEvent(const TESPerkEntryRunEvent &aEvt, BSTEventSource<TESPerkEntryRunEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 263);

    BSFixedString objName, funcName;
    rFragmentSystem.GetPerkEntryFragment(aEvt.uiPerkFormID, aEvt.usPerkEntryID, objName, funcName);

    auto fragmentArgs = [&aEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 271);
        arArgs.SetSize(2);

        arArgs[0] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(aEvt.pTargetRef, *spVM);
        if (aEvt.pPerkOwner && aEvt.pPerkOwner->IsActor())
            arArgs[1] = BSScript::TypeTraits<Actor *>::CreateVarFromValue(aEvt.pPerkOwner->IsActor(), *spVM);
        else
            arArgs[1] = BSScript::Variable::QNoneValue();
        return true;
    };
    auto infoArgs = [&aEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 289);
        arArgs.SetSize(1);

        arArgs[0] = BSScript::TypeTraits<int>::CreateVarFromValue(aEvt.usPerkEntryID, *spVM);
        return true;
    };
    rGameVM.DispatchFragment(
        aEvt.uiPerkFormID, objName, funcName, fragmentArgs, OnEntryRunEventC,
        [&infoArgs, &fragmentArgs](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            return BuildFragmentEventArgs(infoArgs, fragmentArgs, arArgs);
        },
        0, TESQuestStage::usInvalidStageIndexC, BSTSmartPointer<REFREventCallbacks::IEventCallback>(), nullptr);
    return Continue;
}

BSEventNotifyControl FragmentEventHandler::ProcessEvent(const TESQuestStageEvent &aEvt, BSTEventSource<TESQuestStageEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 309);
    BSFixedString objName, funcName;
    rFragmentSystem.GetQuestFragment(aEvt.uiQuestFormID, aEvt.usStageID, aEvt.ucItemID, objName, funcName);

    auto eventArgs = [&aEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 315);
        arArgs.SetSize(2);

        arArgs[0] = BSScript::TypeTraits<int>::CreateVarFromValue(aEvt.usStageID, *spVM);
        arArgs[1] = BSScript::TypeTraits<int>::CreateVarFromValue(aEvt.ucItemID, *spVM);
        return true;
    };
    rGameVM.DispatchFragment(aEvt.uiQuestFormID, objName, funcName, BSScript::ZeroFunctionArguments, OnStageSetEventC, eventArgs, 0,
                             TESQuestStage::usInvalidStageIndexC, aEvt.pCallback, nullptr);
    return Continue;
}

BSEventNotifyControl FragmentEventHandler::ProcessEvent(const TESSceneActionEvent &aEvt, BSTEventSource<TESSceneActionEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 337);

    TESQuest *pQuest = 0;
    if (aEvt.usQuestStageID != TESQuestStage::usInvalidStageIndexC) {
        TESForm *const pSceneForm = TESForm::GetFormByNumericID(aEvt.uiSceneFormID);
        if (pSceneForm && pSceneForm->GetFormType() == SCEN_ID)
            pQuest = static_cast<BGSScene *>(pSceneForm)->QParentQuest();
    }

    BSFixedString objName, funcName;
    rFragmentSystem.GetSceneActionFragment(aEvt.uiSceneFormID, aEvt.uiActionID, objName, funcName);

    auto fragmentArgs = [&aEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 354);
        arArgs.SetSize(1);
        TESForm *const pQuestForm = TESForm::GetFormByNumericID(aEvt.uiQuestFormID);
        if (pQuestForm && pQuestForm->GetFormType() == QUST_ID) {
            BGSRefAlias *const pAlias = BGSRefAlias::IsRefAlias(static_cast<TESQuest *>(pQuestForm)->GetAlias(aEvt.uiRefAliasID));
            arArgs[0] = BSScript::TypeTraits<BGSRefAlias *>::CreateVarFromValue(pAlias, *spVM);
        } else {
            arArgs[0] = BSScript::Variable::QNoneValue();
        }
        return true;
    };
    auto infoArgs = [&aEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 371);

        arArgs.SetSize(1);
        arArgs[0] = BSScript::TypeTraits<int>::CreateVarFromValue(aEvt.uiActionID, *spVM);
        return true;
    };
    rGameVM.DispatchFragment(
        aEvt.uiSceneFormID, objName, funcName, fragmentArgs, OnActionEventC,
        [&infoArgs, &fragmentArgs](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            return BuildFragmentEventArgs(infoArgs, fragmentArgs, arArgs);
        },
        pQuest, aEvt.usQuestStageID, aEvt.pCallback,
        [&aEvt](BSFixedString &aSourceName) {
            TESForm *const pScene = TESForm::GetFormByNumericID(aEvt.uiSceneFormID);
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("scene %s (%08X) action %u", pScene ? pScene->GetFormEditorID() : "<null>",
                           aEvt.uiSceneFormID, aEvt.uiActionID);
            aSourceName << buffer.QString();
        });
    return Continue;
}

BSEventNotifyControl FragmentEventHandler::ProcessEvent(const TESSceneEvent &aEvt, BSTEventSource<TESSceneEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 403);

    TESQuest *pQuest = 0;
    if (aEvt.usQuestStageID != TESQuestStage::usInvalidStageIndexC) {
        TESForm *const pSceneForm = TESForm::GetFormByNumericID(aEvt.uiSceneFormID);
        if (pSceneForm && pSceneForm->GetFormType() == SCEN_ID)
            pQuest = static_cast<BGSScene *>(pSceneForm)->QParentQuest();
    }

    BSFixedString objName, funcName, eventName;
    if (aEvt.eType == TESSceneEvent::SCENE_BEGIN) {
        eventName = OnBeginEventC;
        rFragmentSystem.GetSceneBeginFragment(aEvt.uiSceneFormID, objName, funcName);
    } else {
        eventName = OnEndEventC;
        rFragmentSystem.GetSceneEndFragment(aEvt.uiSceneFormID, objName, funcName);
    }

    rGameVM.DispatchFragment(
        aEvt.uiSceneFormID, objName, funcName, BSScript::ZeroFunctionArguments, eventName, BSScript::ZeroFunctionArguments, pQuest,
        aEvt.usQuestStageID, aEvt.pCallback,
        [&aEvt](BSFixedString &aSourceName) {
            TESForm *const pScene = TESForm::GetFormByNumericID(aEvt.uiSceneFormID);
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("scene %s (%08X) %s", pScene ? pScene->GetFormEditorID() : "<null>",
                           aEvt.uiSceneFormID, aEvt.eType == TESSceneEvent::SCENE_BEGIN ? "begin" : "end");
            aSourceName << buffer.QString();
        });
    return Continue;
}

BSEventNotifyControl FragmentEventHandler::ProcessEvent(const TESScenePhaseEvent &aEvt, BSTEventSource<TESScenePhaseEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 452);

    TESQuest *pQuest = 0;
    if (aEvt.usQuestStageID != TESQuestStage::usInvalidStageIndexC) {
        TESForm *const pSceneForm = TESForm::GetFormByNumericID(aEvt.uiSceneFormID);
        if (pSceneForm && pSceneForm->GetFormType() == SCEN_ID)
            pQuest = static_cast<BGSScene *>(pSceneForm)->QParentQuest();
    }

    BSFixedString objName, funcName, eventName;
    if (aEvt.eType == TESScenePhaseEvent::PHASE_BEGIN) {
        eventName = OnPhaseBeginEventC;
        rFragmentSystem.GetScenePhaseBeginFragment(aEvt.uiSceneFormID, aEvt.uiPhaseIndex, objName, funcName);
    } else {
        eventName = OnPhaseEndEventC;
        rFragmentSystem.GetScenePhaseEndFragment(aEvt.uiSceneFormID, aEvt.uiPhaseIndex, objName, funcName);
    }

    // scripts count the phases from 1
    rGameVM.DispatchFragment(
        aEvt.uiSceneFormID, objName, funcName, BSScript::ZeroFunctionArguments, eventName,
        SingleSimpleArgument<unsigned int>(aEvt.uiPhaseIndex + 1, *spVM), pQuest, aEvt.usQuestStageID, aEvt.pCallback,
        [&aEvt](BSFixedString &aSourceName) {
            TESForm *const pScene = TESForm::GetFormByNumericID(aEvt.uiSceneFormID);
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("scene %s (%08X) phase %u", pScene ? pScene->GetFormEditorID() : "<null>",
                           aEvt.uiSceneFormID, aEvt.uiPhaseIndex + 1);
            aSourceName << buffer.QString();
        });
    return Continue;
}

}  // namespace GameScript
