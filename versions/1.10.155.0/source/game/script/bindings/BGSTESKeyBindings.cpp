#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/teskey.h"

namespace GameScript {

void BindTESKeyTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESKey::uiTypeID, "Key");
}

}  // namespace GameScript
