#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/teslevcharacter.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESLevCharacterBindings.cpp"
namespace GameScript { namespace { void mem_LeveledActor_AddForm(BSScript::IVirtualMachine *, unsigned int, TESLevCharacter *, TESForm *, unsigned int); }}

namespace GameScript {

void BindTESLevCharacterTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESLevCharacter::uiTypeID, "LeveledActor");
}

void BindTESLevCharacterToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 51);

    BIND_MEM(2, TESLevCharacter, LeveledActor, AddForm, void, TESForm *, unsigned int);
    BIND_INLINE_MEM_0(TESLevCharacter, LeveledActor, Revert, void, apSelf->RemoveAllScriptAddedLeveledObjects());
}

}  // namespace GameScript
