#include "bsaudio/bssoundcategoryhandle.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSSoundCategoryBindings.cpp"

namespace GameScript { namespace {

void mem_SoundCategory_Pause(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSSoundCategory *apSelf) {
    BSSoundCategoryHandle hSoundCategoryHandle(apSelf);
    hSoundCategoryHandle.Pause(false, 0);
}

void mem_SoundCategory_UnPause(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSSoundCategory *apSelf) {
    BSSoundCategoryHandle hSoundCategoryHandle(apSelf);
    hSoundCategoryHandle.Unpause(false, 0);
}

void mem_SoundCategory_Mute(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSSoundCategory *apSelf) {
    BSSoundCategoryHandle hSoundCategoryHandle(apSelf);
    hSoundCategoryHandle.Mute(false, 0);
}

void mem_SoundCategory_UnMute(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSSoundCategory *apSelf) {
    BSSoundCategoryHandle hSoundCategoryHandle(apSelf);
    hSoundCategoryHandle.Unmute(false, 0);
}

void mem_SoundCategory_SetVolume(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSSoundCategory *apSelf, float arg1) {
    BSSoundCategoryHandle hSoundCategoryHandle(apSelf);
    hSoundCategoryHandle.SetVolume(arg1);
}

void mem_SoundCategory_SetFrequency(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSSoundCategory *apSelf, float arg1) {
    BSSoundCategoryHandle hSoundCategoryHandle(apSelf);
    hSoundCategoryHandle.SetFrequency(arg1);
}

}}  // namespace GameScript

namespace GameScript {

void BindBGSSoundCategoryTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSSoundCategory::uiTypeID, "SoundCategory");
}

void BindBGSSoundCategoryToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 116);

    BIND_MEM(0, BGSSoundCategory, SoundCategory, Pause, void);
    BIND_MEM(0, BGSSoundCategory, SoundCategory, UnPause, void);
    BIND_MEM(0, BGSSoundCategory, SoundCategory, Mute, void);
    BIND_MEM(0, BGSSoundCategory, SoundCategory, UnMute, void);
    BIND_MEM(1, BGSSoundCategory, SoundCategory, SetVolume, void, float);
    BIND_MEM(1, BGSSoundCategory, SoundCategory, SetFrequency, void, float);
}

}  // namespace GameScript
