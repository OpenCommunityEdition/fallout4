#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/teslevitem.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESLevItemBindings.cpp"
namespace GameScript { namespace { void mem_LeveledItem_AddForm(BSScript::IVirtualMachine *, unsigned int, TESLevItem *, TESForm *, unsigned int, unsigned int); }}

namespace GameScript {

void BindTESLevItemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESLevItem::uiTypeID, "LeveledItem");
}

void BindTESLevItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 52);

    BIND_MEM(3, TESLevItem, LeveledItem, AddForm, void, TESForm *, unsigned int, unsigned int);
    BIND_INLINE_MEM_0(TESLevItem, LeveledItem, Revert, void, apSelf->RemoveAllScriptAddedLeveledObjects());
}

}  // namespace GameScript
