#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"

namespace GameScript {

void BindBGSSoundOutputTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSSoundOutput::uiTypeID, "OutputModel");
}

}  // namespace GameScript
