#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "shared/magic/effectsetting.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSActiveEffectBindings.cpp"
namespace GameScript { namespace { Actor *mem_ActiveMagicEffect_GetCasterActor(BSScript::IVirtualMachine *, unsigned int, ActiveEffect *); }}
namespace GameScript { namespace { Actor *mem_ActiveMagicEffect_GetTargetActor(BSScript::IVirtualMachine *, unsigned int, ActiveEffect *); }}
namespace GameScript { namespace { void mem_ActiveMagicEffect_StartObjectProfiling(BSScript::IVirtualMachine *, unsigned int, ActiveEffect *); }}
namespace GameScript { namespace { void mem_ActiveMagicEffect_StopObjectProfiling(BSScript::IVirtualMachine *, unsigned int, ActiveEffect *); }}

namespace GameScript { namespace {

Actor *mem_ActiveMagicEffect_GetTargetActor(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, ActiveEffect *apSelf) {
    if (apSelf->QTarget())
        return apSelf->QTarget()->GetTargetAsActor();
    return 0;
}

}}  // namespace GameScript

namespace GameScript {

void BindActiveEffectTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(ActiveEffect::uiTypeID, "ActiveMagicEffect");
}

void BindActiveEffectToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 102);

    BIND_INLINE_MEM_0(ActiveEffect, ActiveMagicEffect, Dispel, void, apSelf->Dispel(false));
    BIND_INLINE_MEM_0(ActiveEffect, ActiveMagicEffect, GetBaseObject, EffectSetting *, return apSelf->QEffectSetting());
    BIND_MEM(0, ActiveEffect, ActiveMagicEffect, GetCasterActor, Actor *);
    BIND_MEM(0, ActiveEffect, ActiveMagicEffect, GetTargetActor, Actor *);
    BIND_MEM(0, ActiveEffect, ActiveMagicEffect, StartObjectProfiling, void);
    apVM->SetCallableFromTasklets("ActiveMagicEffect", "StartObjectProfiling", true);
    BIND_MEM(0, ActiveEffect, ActiveMagicEffect, StopObjectProfiling, void);
    apVM->SetCallableFromTasklets("ActiveMagicEffect", "StopObjectProfiling", true);
}

}  // namespace GameScript
