#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/character/bgsnote.h"

namespace GameScript {

void BindBGSNoteTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSNote::uiTypeID, "Holotape");
}

}  // namespace GameScript
