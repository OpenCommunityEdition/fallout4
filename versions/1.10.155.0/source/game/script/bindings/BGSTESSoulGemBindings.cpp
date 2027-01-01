#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/tessoulgem.h"

namespace GameScript {

void BindTESSoulGemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESSoulGem::uiTypeID, "SoulGem");
}

}  // namespace GameScript
