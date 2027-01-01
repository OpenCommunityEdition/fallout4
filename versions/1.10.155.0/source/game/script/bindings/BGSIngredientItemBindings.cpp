#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/magic/ingredientitem.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSIngredientItemBindings.cpp"

namespace GameScript {

void BindIngredientItemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(IngredientItem::uiTypeID, "Ingredient");
}

void BindIngredientItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 28);

    BIND_INLINE_MEM_0(IngredientItem, Ingredient, IsHostile, bool, return apSelf->IsHostile());
    BIND_INLINE_MEM_1(IngredientItem, Ingredient, LearnEffect, void, unsigned int, apSelf->SetIngredientEffectLearned(arg1));
    BIND_INLINE_MEM_0(IngredientItem, Ingredient, LearnNextEffect, unsigned int, return apSelf->LearnNextIngredientEffect());
    BIND_INLINE_MEM_0(IngredientItem, Ingredient, LearnAllEffects, void, apSelf->LearnAllIngredientEffects());
}

}  // namespace GameScript
