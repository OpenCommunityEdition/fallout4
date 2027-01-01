#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/bgsmod_object.h"

namespace GameScript {

void BindObjectModTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSMod::Attachment::Mod::uiTypeID, "ObjectMod");
}

}  // namespace GameScript
