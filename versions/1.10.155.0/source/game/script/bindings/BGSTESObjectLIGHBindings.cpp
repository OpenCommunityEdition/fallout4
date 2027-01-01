#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/teslight.h"

namespace GameScript {

void BindTESObjectLIGHTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESObjectLIGH::uiTypeID, "Light");
}

}  // namespace GameScript
