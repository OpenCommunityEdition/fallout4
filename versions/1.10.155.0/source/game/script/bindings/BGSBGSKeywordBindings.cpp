#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/script/eventhandlers/bgsgamescriptquestcallbackmgr.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSKeywordBindings.cpp"

namespace GameScript { namespace {

void mem_Keyword_SendStoryEvent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSKeyword *apSelf, BGSLocation *apLocation,
                                TESObjectREFR *apRef1, TESObjectREFR *apRef2, unsigned int auiValue1, unsigned int auiValue2) {
    if (BGSStoryTeller::QInstance().QStartUpQuestsInitted()) {
        BGSScriptEvent scriptEvent(apSelf, apLocation, apRef1, apRef2, auiValue1, auiValue2);
        BGSStoryEventManager::QInstance().AddEvent(scriptEvent);
    } else {
        apVM->PostErrorToLogger("Cannot SendStoryEvent before start up quests have been initialized.", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
    }
}

bool latentMem_Keyword_SendStoryEventAndWait(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSKeyword *apSelf,
                                             BGSLocation *apLocation, TESObjectREFR *apRef1, TESObjectREFR *apRef2, unsigned int auiValue1,
                                             unsigned int auiValue2) {
    if (!BGSStoryTeller::QInstance().QStartUpQuestsInitted()) {
        apVM->PostErrorToLogger("Cannot SendStoryEvent before start up quests have been initialized.", auiStackID,
                                BSScript::ErrorLogger::ERR_ERROR);
        apVM->ReturnFromLatent(auiStackID, BSScript::TypeTraits<bool>::CreateVarFromValue(false, *apVM));
    } else {
        BGSScriptEvent scriptEvent(apSelf, apLocation, apRef1, apRef2, auiValue1, auiValue2);
        unsigned int uiEventID = BGSStoryEventManager::QInstance().AddEvent(scriptEvent);
        QuestCallbackMgr::QInstance().WaitForProcessEvent(uiEventID, auiStackID, apVM);
    }
    return true;
}

}}  // namespace GameScript

namespace GameScript {

void BindBGSKeywordTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSKeyword::uiTypeID, "Keyword");
}

void BindBGSKeywordToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 88);

    BIND_MEM(5, BGSKeyword, Keyword, SendStoryEvent, void, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int);
    BIND_LATENT_MEM(5, BGSKeyword, Keyword, SendStoryEventAndWait, bool, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int,
                    unsigned int);
}

}  // namespace GameScript
