#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/gameplay/tesshout.h"

namespace GameScript {

void BindTESShoutTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESShout::uiTypeID, "Shout");
}

}  // namespace GameScript
