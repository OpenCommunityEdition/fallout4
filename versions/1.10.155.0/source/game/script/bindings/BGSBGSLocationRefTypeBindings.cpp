#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/world/bgslocationreftype.h"

namespace GameScript {

void BindBGSLocationRefTypeTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSLocationRefType::uiTypeID, "LocationRefType");
}

}  // namespace GameScript
