#include "gamebryo/corelibs/nianimation/nilightcolorcontroller.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"

bool NiLightColorController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (pkTarget) {
        const NiRTTI * pkTmp = pkTarget->GetRTTI();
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

namespace CreateNS_NiLightColorController {

NiObject * Create() {
    return NiLightColorController::CreateObject();
}

}  // namespace CreateNS_NiLightColorController
