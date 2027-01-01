#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"

namespace GameScript {

void BindBGSConstructibleObjectTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSConstructibleObject::uiTypeID, "ConstructibleObject");
}

}  // namespace GameScript
