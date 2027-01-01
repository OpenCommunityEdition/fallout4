#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/gameplay/tesglobal.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESGlobalBindings.cpp"

namespace GameScript { namespace {

void mem_GlobalVariable_SetValue(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESGlobal *apSelf, float afValue) {
    if (!apSelf->GetGlobalConstant())
        apSelf->SetValue(afValue);
    else
        apVM->PostErrorToLogger("Cannot set the value of a constant GlobalVariable", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

}}  // namespace GameScript

namespace GameScript {

void BindTESGlobalTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESGlobal::uiTypeID, "GlobalVariable");
}

void BindTESGlobalToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 44);

    BIND_INLINE_MEM_0(TESGlobal, GlobalVariable, GetValue, float, return apSelf->GetValue());
    apVM->SetCallableFromTasklets("GlobalVariable", "GetValue", true);
    BIND_MEM(1, TESGlobal, GlobalVariable, SetValue, void, float);
    apVM->SetCallableFromTasklets("GlobalVariable", "SetValue", true);
}

}  // namespace GameScript
