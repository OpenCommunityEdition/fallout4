#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/character/bgsaction.h"

namespace GameScript {

void BindBGSActionTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSAction::uiTypeID, "Action");
}

}  // namespace GameScript
