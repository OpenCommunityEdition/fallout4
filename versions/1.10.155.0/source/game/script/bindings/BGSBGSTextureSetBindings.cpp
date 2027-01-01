#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/gameplay/bgstextureset.h"

namespace GameScript {

void BindBGSTextureSetTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSTextureSet::uiTypeID, "TextureSet");
}

}  // namespace GameScript
