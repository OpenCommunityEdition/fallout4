#include "gamebryo/corelibs/nianimation/bsfrustumfovcontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSFrustumFOVController::BSFrustumFOVController() {
}

bool BSFrustumFOVController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (!pkTarget)
        return false;
    const NiRTTI * pkTmp = pkTarget->GetRTTI();
    while (pkTmp) {
        if (pkTmp == &NiCamera::ms_RTTI)
            return true;
        pkTmp = pkTmp->GetBaseRTTI();
    }
    return false;
}

namespace CreateNS_BSFrustumFOVController {

NiObject * Create() {
    return BSFrustumFOVController::CreateObject();
}

}  // namespace CreateNS_BSFrustumFOVController

void BSFrustumFOVController::LoadBinary(NiStream &kStream) {
    NiFloatInterpController::LoadBinary(kStream);
}

void BSFrustumFOVController::LinkObject(NiStream &kStream) {
    NiFloatInterpController::LinkObject(kStream);
}

bool BSFrustumFOVController::RegisterStreamables(NiStream &kStream) {
    return NiFloatInterpController::RegisterStreamables(kStream);
}

void BSFrustumFOVController::SaveBinary(NiStream &kStream) {
    NiFloatInterpController::SaveBinary(kStream);
}

bool BSFrustumFOVController::IsEqual(NiObject *pkObject) {
    return NiFloatInterpController::IsEqual(pkObject);
}
