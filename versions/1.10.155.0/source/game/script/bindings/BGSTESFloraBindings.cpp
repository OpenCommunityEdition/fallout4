#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/tesflora.h"

namespace GameScript {

void BindTESFloraTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESFlora::uiTypeID, "Flora");
}

}  // namespace GameScript
