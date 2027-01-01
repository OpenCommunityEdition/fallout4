#include <intrin.h>
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nilightdimmercontroller.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

NiLightDimmerController::NiLightDimmerController() {
}

NiLightDimmerController::~NiLightDimmerController() {
}

bool NiLightDimmerController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (pkTarget) {
        const NiRTTI *pkTmp = pkTarget->GetRTTI();
        if (pkTmp) {
            do {
                if (pkTmp == &NiLight::ms_RTTI)
                    return true;
                pkTmp = pkTmp->GetBaseRTTI();
            } while (pkTmp);
        }
    }
    return false;
}

void NiLightDimmerController::GetTargetFloatValue(float &fValue) {
    if (m_pkTarget)
        fValue = static_cast<NiLight *>(m_pkTarget)->GetDimmer();
}

void NiLightDimmerController::CopyMembers(NiLightDimmerController *pkDest, NiCloningProcess &kCloning) {
    NiFloatInterpController::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiLightDimmerController {

NiObject *Create() {
    return NiLightDimmerController::CreateObject();
}

}  // namespace CreateNS_NiLightDimmerController

void NiLightDimmerController::LoadBinary(NiStream &kStream) {
    NiFloatInterpController::LoadBinary(kStream);
}

void NiLightDimmerController::LinkObject(NiStream &kStream) {
    NiFloatInterpController::LinkObject(kStream);
}

bool NiLightDimmerController::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiFloatInterpController::RegisterStreamables(kStream);
    return bResult != false;
}

void NiLightDimmerController::SaveBinary(NiStream &kStream) {
    NiFloatInterpController::SaveBinary(kStream);
}

bool NiLightDimmerController::IsEqual(NiObject *pkObject) {
    bool bResult = NiFloatInterpController::IsEqual(pkObject);
    return bResult != false;
}
