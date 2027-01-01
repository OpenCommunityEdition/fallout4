#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/character/tesrace.h"

namespace GameScript {

void BindTESRaceTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESRace::uiTypeID, "Race");
}

}  // namespace GameScript
