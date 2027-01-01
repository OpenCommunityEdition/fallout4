#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/formcomponents/bgsopencloseform.local.h"

extern SettingT<INISettingCollection> fAutoCloseDelay;

SettingT<INISettingCollection> bAnimateDoorPhysics("bAnimateDoorPhysics:General", false);
SettingT<INISettingCollection> fAutoCloseDelay("fAutoCloseDelay:General", 0.5f);

namespace {

const NiRTTI *BSAutoCloseController::GetRTTI() const {
    return &ms_RTTI;
}

void BSAutoCloseController::ResetTime() {
    fTimer = fAutoCloseDelay.Float();
}

bool BSAutoCloseController::TargetIsRequiredType() const {
    if (m_pkTarget) {
        const NiRTTI *pRTTI = m_pkTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &NiNode::ms_RTTI)
                return true;
        }
    }
    return false;
}

}  // namespace
