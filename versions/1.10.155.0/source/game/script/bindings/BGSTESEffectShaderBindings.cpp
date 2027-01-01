#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/processlists.h"
#include "shared/tesforms/objects/teseffectshader.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESEffectShaderBindings.cpp"
namespace GameScript { namespace { void mem_EffectShader_Play(BSScript::IVirtualMachine *, unsigned int, TESEffectShader *, TESObjectREFR *, float); }}
namespace GameScript { namespace { void mem_EffectShader_Stop(BSScript::IVirtualMachine *, unsigned int, TESEffectShader *, TESObjectREFR *); }}

namespace GameScript { namespace {

void mem_EffectShader_Stop(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESEffectShader *apSelf, TESObjectREFR *arg1) {
    if (arg1) {
        ProcessLists::QInstance().FinishShaderEffect(arg1, apSelf);
        return;
    }
    apVM->PostErrorToLogger("Cannot stop an effect shader on a None object", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

}}  // namespace GameScript

namespace GameScript {

void BindTESEffectShaderTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESEffectShader::uiTypeID, "EffectShader");
}

void BindTESEffectShaderToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 77);

    BIND_MEM(2, TESEffectShader, EffectShader, Play, void, TESObjectREFR *, float);
    BIND_MEM(1, TESEffectShader, EffectShader, Stop, void, TESObjectREFR *);
}

}  // namespace GameScript
