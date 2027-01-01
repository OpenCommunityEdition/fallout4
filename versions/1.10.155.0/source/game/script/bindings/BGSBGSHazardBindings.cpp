#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/bgshazard.h"

namespace GameScript {

void BindBGSHazardTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSHazard::uiTypeID, "Hazard");
}

}  // namespace GameScript
