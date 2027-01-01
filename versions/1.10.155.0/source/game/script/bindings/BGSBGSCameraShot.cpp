#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"

namespace GameScript {

void BindBGSCameraShotTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSCameraShot::uiTypeID, "CameraShot");
}

}  // namespace GameScript
