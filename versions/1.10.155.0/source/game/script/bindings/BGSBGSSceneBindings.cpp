#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesquest.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSSceneBindings.cpp"

namespace GameScript { namespace {

void mem_Scene_ForceStart(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSScene *apSelf) {
    if (apSelf->QParentQuest() && apSelf->QParentQuest()->QRunning())
        apSelf->ForceSceneStart();
    else
        LogFormError(apSelf, "cannot force start scene because its parent quest was not running", apVM, auiStackID,
                     BSScript::ErrorLogger::ERR_ERROR);
}

void mem_Scene_Start(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSScene *apSelf) {
    if (apSelf->QParentQuest() && apSelf->QParentQuest()->QRunning())
        apSelf->SetSceneActive(true);
    else
        LogFormError(apSelf, "cannot start scene because its parent quest was not running", apVM, auiStackID,
                     BSScript::ErrorLogger::ERR_ERROR);
}

void mem_Scene_Stop(BSScript::IVirtualMachine *, unsigned int, BGSScene *apSelf) {
    apSelf->EndAllSceneDialogue();
    apSelf->SetQueueSceneInactive(true);
}

}}  // namespace GameScript

namespace GameScript {

void BindBGSSceneTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSScene::uiTypeID, "Scene");
}

void BindBGSSceneToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 70);

    BIND_MEM(0, BGSScene, Scene, ForceStart, void);
    BIND_INLINE_MEM_0(BGSScene, Scene, GetOwningQuest, TESQuest *, return apSelf->QParentQuest());
    BIND_INLINE_MEM_1(BGSScene, Scene, IsActionComplete, bool, unsigned int, return apSelf->GetSceneActionComplete(arg1));
    BIND_INLINE_MEM_0(BGSScene, Scene, IsPlaying, bool, return apSelf->QSceneActive());
    BIND_INLINE_MEM_1(BGSScene, Scene, Pause, void, bool, apSelf->SetScenePaused(arg1));
    BIND_MEM(0, BGSScene, Scene, Start, void);
    BIND_MEM(0, BGSScene, Scene, Stop, void);
}

}  // namespace GameScript
