#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/bgsmovablestatic.h"

namespace GameScript {

void BindBGSMovableStaticTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSMovableStatic::uiTypeID, "MovableStatic");
}

}  // namespace GameScript
