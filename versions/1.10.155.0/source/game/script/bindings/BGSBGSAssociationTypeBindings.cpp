#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/character/bgsassociationtype.h"

namespace GameScript {

void BindBGSAssociationTypeTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSAssociationType::uiTypeID, "AssociationType");
}

}  // namespace GameScript
