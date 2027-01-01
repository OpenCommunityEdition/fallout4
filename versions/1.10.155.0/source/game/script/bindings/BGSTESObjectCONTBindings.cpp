#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/tesobjectcont.h"

namespace GameScript {

void BindTESObjectCONTTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESObjectCONT::uiTypeID, "Container");
}

}  // namespace GameScript
