#include "bscore/memorycontexttracker.h"
#include "bsmain/xinisetting.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/script/eventhandlers/bgsgamescriptsoundcallbackmgr.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSSoundDescriptorFormBindings.cpp"
namespace GameScript { namespace { unsigned int mem_Sound_Play(BSScript::IVirtualMachine *, unsigned int, BGSSoundDescriptorForm *, TESObjectREFR *); }}
namespace GameScript { namespace { bool latentMem_Sound_PlayAndWait(BSScript::IVirtualMachine *, unsigned int, BGSSoundDescriptorForm *, TESObjectREFR *); }}
namespace GameScript { namespace { void st_Sound_StopInstance(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int); }}
namespace GameScript { namespace { void st_Sound_SetInstanceVolume(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int, float); }}

namespace GameScript { namespace {

SettingT<INISettingCollection> bScriptSoundsEnabled("bScriptSoundsEnabled:Audio", true);

}}  // namespace GameScript

namespace GameScript {

void BindBGSSoundDescriptorFormTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSSoundDescriptorForm::uiTypeID, "Sound");
}

void BindBGSSoundDescriptorFormToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 149);

    SoundCallbackMgr::InitSDM();
    BIND_MEM(1, BGSSoundDescriptorForm, Sound, Play, unsigned int, TESObjectREFR *);
    BIND_LATENT_MEM(1, BGSSoundDescriptorForm, Sound, PlayAndWait, bool, TESObjectREFR *);
    BIND_STATIC(1, Sound, StopInstance, void, unsigned int);
    BIND_STATIC(2, Sound, SetInstanceVolume, void, unsigned int, float);
}

}  // namespace GameScript
