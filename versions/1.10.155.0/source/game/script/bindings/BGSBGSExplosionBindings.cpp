#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/objects/bgsexplosion.h"

namespace GameScript {

void BindBGSExplosionTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSExplosion::uiTypeID, "Explosion");
}

}  // namespace GameScript
