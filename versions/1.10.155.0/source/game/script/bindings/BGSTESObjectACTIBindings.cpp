#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/objects/tesobjectacti.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESObjectACTIBindings.cpp"

namespace GameScript {

void BindTESObjectACTITypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESObjectACTI::uiTypeID, "Activator");
}

void BindTESObjectACTIToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 28);

    BIND_INLINE_MEM_0(TESObjectACTI, Activator, IsRadio, bool, return apSelf->QIsRadio());
    apVM->SetCallableFromTasklets("Activator", "IsRadio", true);
}

}  // namespace GameScript
