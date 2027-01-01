#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/bgstalkingactivator.h"

namespace GameScript {

void BindBGSTalkingActivatorTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSTalkingActivator::uiTypeID, "TalkingActivator");
}

}  // namespace GameScript
