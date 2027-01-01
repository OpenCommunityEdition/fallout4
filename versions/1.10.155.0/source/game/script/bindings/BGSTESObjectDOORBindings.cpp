#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/tesobjectdoor.h"

namespace GameScript {

void BindTESObjectDOORTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESObjectDOOR::uiTypeID, "Door");
}

}  // namespace GameScript
