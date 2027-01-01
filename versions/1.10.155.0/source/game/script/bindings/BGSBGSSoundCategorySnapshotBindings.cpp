#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"

namespace TESAudio { void PushCategorySnapshot(const BGSSoundCategorySnapshot *, float); }
namespace TESAudio { void RemoveCategorySnapshot(const BGSSoundCategorySnapshot *); }
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSSoundCategorySnapshotBindings.cpp"

namespace GameScript { namespace {

void mem_SoundCategorySnapshot_Push(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSSoundCategorySnapshot *apSelf,
                                    float arg1) {
    TESAudio::PushCategorySnapshot(apSelf, arg1);
}

void mem_SoundCategorySnapshot_Remove(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSSoundCategorySnapshot *apSelf) {
    TESAudio::RemoveCategorySnapshot(apSelf);
}

}}  // namespace GameScript

namespace GameScript {

void BindBGSSoundCategorySnapshotTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSSoundCategorySnapshot::uiTypeID, "SoundCategorySnapshot");
}

void BindBGSSoundCategorySnapshotToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 55);

    BIND_MEM(1, BGSSoundCategorySnapshot, SoundCategorySnapshot, Push, void, float);
    BIND_MEM(0, BGSSoundCategorySnapshot, SoundCategorySnapshot, Remove, void);
}

}  // namespace GameScript
