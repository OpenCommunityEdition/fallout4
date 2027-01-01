#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/character/bgsperk.h"

namespace GameScript {

void BindBGSPerkTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSPerk::uiTypeID, "Perk");
}

void BindBGSPerkToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &) {}

}  // namespace GameScript
