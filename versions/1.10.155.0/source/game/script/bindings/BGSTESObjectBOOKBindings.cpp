#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/tesobjectbook.h"

namespace GameScript {

void BindTESObjectBOOKTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESObjectBOOK::uiTypeID, "Book");
}

}  // namespace GameScript
