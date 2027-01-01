#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/bgsprojectile.h"

namespace GameScript {

void BindBGSProjectileTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSProjectile::uiTypeID, "Projectile");
}

}  // namespace GameScript
