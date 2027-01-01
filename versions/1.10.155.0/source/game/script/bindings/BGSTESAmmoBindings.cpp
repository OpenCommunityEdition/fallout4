#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/tesammo.h"

namespace GameScript {

void BindTESAmmoTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESAmmo::uiTypeID, "Ammo");
}

}  // namespace GameScript
