#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/audio/tesaudio.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSMusicTypeBindings.cpp"

namespace GameScript { namespace {

void mem_MusicType_Add(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSMusicType *apSelf) {
    TESAudio::ScriptedMusicState::QInstance().Add(apSelf);
}

void mem_MusicType_Remove(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSMusicType *apSelf) {
    TESAudio::ScriptedMusicState::QInstance().Remove(apSelf);
}

}}  // namespace GameScript

namespace GameScript {

void BindBGSMusicTypeTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSMusicType::uiTypeID, "MusicType");
}

void BindBGSMusicTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 54);

    BIND_MEM(0, BGSMusicType, MusicType, Add, void);
    BIND_MEM(0, BGSMusicType, MusicType, Remove, void);
}

}  // namespace GameScript
