#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/magic/alchemyitem.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSAlchemyItemBindings.cpp"

namespace GameScript {

void BindAlchemyItemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(AlchemyItem::uiTypeID, "Potion");
}

void BindAlchemyItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 28);

    BIND_INLINE_MEM_0(AlchemyItem, Potion, IsHostile, bool, return apSelf->IsHostile());
}

}  // namespace GameScript
