#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/character/bgsheadpart.h"

namespace GameScript {

void BindBGSHeadPartTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSHeadPart::uiTypeID, "HeadPart");
}

}  // namespace GameScript
