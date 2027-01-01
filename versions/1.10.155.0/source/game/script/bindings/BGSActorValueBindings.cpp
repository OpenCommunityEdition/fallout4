#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/ai/actorvalue.h"

namespace GameScript {

void BindActorValueTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(ActorValueInfo::uiTypeID, "ActorValue");
}

void BindActorValueToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &) {}

}  // namespace GameScript
