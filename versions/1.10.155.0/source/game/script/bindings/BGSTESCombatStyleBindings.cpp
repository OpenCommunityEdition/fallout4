#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/tescombatstyle.h"

namespace GameScript {

void BindTESCombatStyleTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESCombatStyle::uiTypeID, "CombatStyle");
}

}  // namespace GameScript
