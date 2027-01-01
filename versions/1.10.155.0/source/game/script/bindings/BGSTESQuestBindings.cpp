#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/formcomponents/tesform.h"
#include "shared/radiant_story/bgsstorymanagertreeform.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/tesforms/character/tesquest.h"

namespace GameScript { unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine &); }
namespace GameScript { void LogFormError(const TESForm *, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }

namespace GameScript { namespace {

void mem_Quest_CompleteQuest(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESQuest *apSelf) {
    apSelf->SetCompleted(true);
    if (GetQuestFormIDToTrack(*apVM) == apSelf->GetFormID())
        LogFormError(apSelf, "Quest completed", apVM, auiStackID, BSScript::ErrorLogger::ERR_INFO);
}

bool mem_Quest_HasObjective(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESQuest *apSelf, unsigned int arg1) {
    return apSelf->GetObjective(arg1) != 0;
}

void mem_Quest_Reset(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESQuest *apSelf) {
    apSelf->ResetQuest();
    if (apSelf->QEnabled() != apSelf->GetStartsEnabled()) {
        if (apSelf->GetStartsEnabled())
            BGSStoryTeller::QInstance().BeginStartUpQuest(apSelf);
        else
            BGSStoryTeller::QInstance().BeginShutDownQuest(apSelf);
    }
    if (GetQuestFormIDToTrack(*apVM) == apSelf->GetFormID())
        LogFormError(apSelf, "Quest reset", apVM, auiStackID, BSScript::ErrorLogger::ERR_INFO);
}

void mem_Quest_Stop(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESQuest *apSelf) {
    if (apSelf->QEnabled())
        apSelf->SetEnabled(false);
    if (GetQuestFormIDToTrack(*apVM) == apSelf->GetFormID())
        LogFormError(apSelf, "Quest stopped", apVM, auiStackID, BSScript::ErrorLogger::ERR_INFO);
}

}}  // namespace GameScript

namespace GameScript {

void BindTESQuestTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESQuest::uiTypeID, "Quest");
}

}  // namespace GameScript
