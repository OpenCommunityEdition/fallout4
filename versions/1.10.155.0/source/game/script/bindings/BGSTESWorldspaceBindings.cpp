#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace GameScript {

void BindTESWorldSpaceTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESWorldSpace::uiTypeID, "WorldSpace");
}

}  // namespace GameScript
