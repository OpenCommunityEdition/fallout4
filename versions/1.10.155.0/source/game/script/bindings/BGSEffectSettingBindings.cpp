#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/magic/effectsetting.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSEffectSettingBindings.cpp"
namespace GameScript { namespace { bool latentMem_MagicEffect_GetAssociatedSkill(BSScript::IVirtualMachine *, unsigned int, EffectSetting *); }}

namespace GameScript {

void BindEffectSettingTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(EffectSetting::uiTypeID, "MagicEffect");
}

void BindEffectSettingToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 46);

    BIND_LATENT_MEM(0, EffectSetting, MagicEffect, GetAssociatedSkill, const BSFixedString &);
}

}  // namespace GameScript
