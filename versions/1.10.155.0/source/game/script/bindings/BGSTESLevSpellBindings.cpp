#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/teslevspell.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESLevSpellBindings.cpp"
namespace GameScript { namespace { void mem_LeveledSpell_AddForm(BSScript::IVirtualMachine *, unsigned int, TESLevSpell *, TESForm *, unsigned int); }}

namespace GameScript {

void BindTESLevSpellTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESLevSpell::uiTypeID, "LeveledSpell");
}

void BindTESLevSpellToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 52);

    BIND_MEM(2, TESLevSpell, LeveledSpell, AddForm, void, TESForm *, unsigned int);
    BIND_INLINE_MEM_0(TESLevSpell, LeveledSpell, Revert, void, apSelf->RemoveAllScriptAddedLeveledObjects());
}

}  // namespace GameScript
