#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/character/tesclass.h"

namespace GameScript {

void BindTESClassTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESClass::uiTypeID, "Class");
}

}  // namespace GameScript
