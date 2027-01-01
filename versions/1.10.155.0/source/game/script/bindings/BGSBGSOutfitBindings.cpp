#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/bgsoutfit.h"

namespace GameScript {

void BindBGSOutfitTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSOutfit::uiTypeID, "Outfit");
}

}  // namespace GameScript
