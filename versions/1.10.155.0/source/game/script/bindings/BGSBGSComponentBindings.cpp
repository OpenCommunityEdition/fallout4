#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/gameplay/bgscomponent.h"

namespace GameScript {

void BindBGSComponentTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSComponent::uiTypeID, "Component");
}

}  // namespace GameScript
