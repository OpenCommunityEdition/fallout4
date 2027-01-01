#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/tesobjectarmo.h"

namespace GameScript {

void BindTESObjectARMOTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESObjectARMO::uiTypeID, "Armor");
}

}  // namespace GameScript
