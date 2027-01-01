#include "bscore/memorycontexttracker.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/eventhandlers/bgsgamescriptquestcallbackmgr.h"
#include "shared/formcomponents/tesform.h"
#include "shared/radiant_story/bgsstorymanagertreeform.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesglobal.h"

namespace GameScript { unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine &); }
namespace GameScript { void LogFormError(const TESForm *, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESQuestBindings.cpp"
namespace GameScript { namespace { bool mem_Quest_IsObjectiveCompleted(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int); }}
namespace GameScript { namespace { bool mem_Quest_IsObjectiveDisplayed(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int); }}
namespace GameScript { namespace { bool mem_Quest_IsObjectiveFailed(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int); }}
namespace GameScript { namespace { bool mem_Quest_IsStageDone(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int); }}
namespace GameScript { namespace { bool latentMem_Quest_SetCurrentStageID(BSScript::IVirtualMachine *, unsigned int, TESQuest *, int); }}
namespace GameScript { namespace { void mem_Quest_SetObjectiveCompleted(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int, bool); }}
namespace GameScript { namespace { void mem_Quest_SetObjectiveDisplayed(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int, bool, bool); }}
namespace GameScript { namespace { void mem_Quest_SetObjectiveFailed(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int, bool); }}
namespace GameScript { namespace { bool latentMem_Quest_Start(BSScript::IVirtualMachine *, unsigned int, TESQuest *); }}

namespace GameScript { namespace {

void mem_Quest_CompleteQuest(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESQuest *apSelf) {
    apSelf->SetCompleted(true);
    if (GetQuestFormIDToTrack(*apVM) == apSelf->GetFormID())
        LogFormError(apSelf, "Quest completed", apVM, auiStackID, BSScript::ErrorLogger::ERR_INFO);
}

bool mem_Quest_HasObjective(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESQuest *apSelf, unsigned int arg1) {
    return apSelf->GetObjective(arg1) != 0;
}

bool mem_Quest_IsStageDone(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESQuest *apSelf, unsigned int arg1) {
    if (arg1 <= 65535)
        return apSelf->IsStageDone(arg1);
    char serrorBuffer[260];
    BSsprintf(serrorBuffer, 260, "stage index %u is out of range", arg1);
    GameScript::LogFormError(apSelf, serrorBuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return false;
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

void BindTESQuestToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 426);

    QuestCallbackMgr::InitSDM();
    BIND_INLINE_MEM_0(TESQuest, Quest, CompleteAllObjectives, void, apSelf->SetAllObjectivesComplete());
    BIND_MEM(0, TESQuest, Quest, CompleteQuest, void);
    BIND_INLINE_MEM_0(TESQuest, Quest, FailAllObjectives, void, apSelf->SetAllObjectivesFailed());
    BIND_INLINE_MEM_1(TESQuest, Quest, GetAlias, BGSBaseAlias *, unsigned int, return apSelf->GetAlias(arg1));
    BIND_INLINE_MEM_0(TESQuest, Quest, GetCurrentStageID, unsigned int, return apSelf->GetCurrentStage());
    BIND_MEM(1, TESQuest, Quest, HasObjective, bool, unsigned int);
    BIND_INLINE_MEM_0(TESQuest, Quest, IsActive, bool, return apSelf->GetActive());
    BIND_INLINE_MEM_0(TESQuest, Quest, IsCompleted, bool, return apSelf->GetCompleted());
    BIND_MEM(1, TESQuest, Quest, IsObjectiveCompleted, bool, unsigned int);
    BIND_MEM(1, TESQuest, Quest, IsObjectiveDisplayed, bool, unsigned int);
    BIND_MEM(1, TESQuest, Quest, IsObjectiveFailed, bool, unsigned int);
    BIND_INLINE_MEM_0(TESQuest, Quest, IsRunning, bool, return apSelf->QRunning());
    BIND_MEM(1, TESQuest, Quest, IsStageDone, bool, unsigned int);
    BIND_INLINE_MEM_0(TESQuest, Quest, IsStarting, bool, return apSelf->QIsStarting());
    BIND_INLINE_MEM_0(TESQuest, Quest, IsStopping, bool, return apSelf->QIsStopping());
    BIND_INLINE_MEM_0(TESQuest, Quest, IsStopped, bool, return apSelf->QIsStopped());
    BIND_MEM(0, TESQuest, Quest, Reset, void);
    BIND_INLINE_MEM_0(TESQuest, Quest, ResetSpeechChallenges, void, apSelf->ResetAllSpeechChallenges());
    BIND_INLINE_MEM_1(TESQuest, Quest, SetActive, void, bool, apSelf->SetActive(arg1));
    BIND_LATENT_MEM(1, TESQuest, Quest, SetCurrentStageID, bool, int);
    BIND_MEM(2, TESQuest, Quest, SetObjectiveCompleted, void, unsigned int, bool);
    BIND_MEM(3, TESQuest, Quest, SetObjectiveDisplayed, void, unsigned int, bool, bool);
    BIND_MEM(2, TESQuest, Quest, SetObjectiveFailed, void, unsigned int, bool);
    BIND_LATENT_MEM(0, TESQuest, Quest, Start, bool);
    BIND_MEM(0, TESQuest, Quest, Stop, void);
    BIND_INLINE_MEM_1(TESQuest, Quest, UpdateCurrentInstanceGlobal, bool, TESGlobal *, return apSelf->UpdateCurrentInstanceGlobal(arg1));
}

}  // namespace GameScript
