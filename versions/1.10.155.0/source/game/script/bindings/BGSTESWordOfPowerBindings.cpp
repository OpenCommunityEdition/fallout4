#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/gameplay/teswordofpower.h"

namespace GameScript {

void BindTESWordOfPowerTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESWordOfPower::uiTypeID, "WordOfPower");
}

}  // namespace GameScript
