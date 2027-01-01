#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/magic/enchantmentitem.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSEnchantmentItemBindings.cpp"

namespace GameScript {

void BindEnchantmentItemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(EnchantmentItem::uiTypeID, "Enchantment");
}

void BindEnchantmentItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 28);

    BIND_INLINE_MEM_0(EnchantmentItem, Enchantment, IsHostile, bool, return apSelf->IsHostile());
}

}  // namespace GameScript
