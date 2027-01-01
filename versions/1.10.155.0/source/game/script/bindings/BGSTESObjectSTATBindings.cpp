#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/tesobjectstat.h"

namespace GameScript {

void BindTESObjectSTATTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESObjectSTAT::uiTypeID, "Static");
}

}  // namespace GameScript
