#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/character/bgsvoicetype.h"

namespace GameScript {

void BindBGSVoiceTypeTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSVoiceType::uiTypeID, "VoiceType");
}

}  // namespace GameScript
