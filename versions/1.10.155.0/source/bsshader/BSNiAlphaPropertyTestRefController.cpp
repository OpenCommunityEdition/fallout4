#include "bsshader/bsnialphapropertytestrefcontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_BSNiAlphaPropertyTestRefController {

NiObject *Create() {
    return BSNiAlphaPropertyTestRefController::CreateObject();
}

}  // namespace CreateNS_BSNiAlphaPropertyTestRefController

void BSNiAlphaPropertyTestRefController::CopyMembers(BSNiAlphaPropertyTestRefController *apDest, NiCloningProcess &arCloning) {
    NiFloatInterpController::CopyMembers(apDest, arCloning);
}

void BSNiAlphaPropertyTestRefController::LoadBinary(NiStream &arStream) {
    NiFloatInterpController::LoadBinary(arStream);
}

void BSNiAlphaPropertyTestRefController::LinkObject(NiStream &arStream) {
    NiFloatInterpController::LinkObject(arStream);
}

bool BSNiAlphaPropertyTestRefController::RegisterStreamables(NiStream &arStream) {
    return NiFloatInterpController::RegisterStreamables(arStream);
}

void BSNiAlphaPropertyTestRefController::SaveBinary(NiStream &arStream) {
    NiFloatInterpController::SaveBinary(arStream);
}

bool BSNiAlphaPropertyTestRefController::IsEqual(NiObject *apObject) {
    return NiFloatInterpController::IsEqual(apObject);
}

bool BSNiAlphaPropertyTestRefController::InterpTargetIsCorrectType(NiObjectNET *apTarget) const {
    if (apTarget) {
        const NiRTTI *pRTTI = apTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &NiAlphaProperty::ms_RTTI)
                return true;
        }
    }
    return false;
}
