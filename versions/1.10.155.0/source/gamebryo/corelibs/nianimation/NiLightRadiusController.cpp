#include "gamebryo/corelibs/nianimation/nilightradiuscontroller.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"

namespace CreateNS_NiLightRadiusController {

NiObject * Create() {
    return NiLightRadiusController::CreateObject();
}

}  // namespace CreateNS_NiLightRadiusController

bool NiLightRadiusController::InterpTargetIsCorrectType(NiObjectNET *apTarget) const {
    if (apTarget) {
        const NiRTTI * pkTmp = apTarget->GetRTTI();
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
