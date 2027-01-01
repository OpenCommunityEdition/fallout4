#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/character/bgsidlemarker.h"

namespace GameScript {

void BindBGSIdleMarkerTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSIdleMarker::uiTypeID, "IdleMarker");
}

}  // namespace GameScript
