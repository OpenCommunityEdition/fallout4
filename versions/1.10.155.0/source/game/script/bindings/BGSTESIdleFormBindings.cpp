#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/character/tesidleform.h"

namespace GameScript {

void BindTESIdleFormTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESIdleForm::uiTypeID, "Idle");
}

}  // namespace GameScript
