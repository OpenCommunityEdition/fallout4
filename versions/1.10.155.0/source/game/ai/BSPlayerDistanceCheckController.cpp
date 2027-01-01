#include "game/ai/bsplayerdistancecheckcontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

BSPlayerDistanceCheckController::~BSPlayerDistanceCheckController() {}

float BSPlayerDistanceCheckController::GetCheckDistance(unsigned int auiThresholdIndex) const {
    return fCheckDistance[auiThresholdIndex > 1 ? 1 : auiThresholdIndex];
}

void BSPlayerDistanceCheckController::SetCheckDistance(float afDist, unsigned int auiThresholdIndex) {
    fCheckDistance[auiThresholdIndex > 1 ? 1 : auiThresholdIndex] = afDist;
}

void (*BSPlayerDistanceCheckController::GetCallback())(NiAVObject *, unsigned int, bool) {
    return pfnCallback;
}

void BSPlayerDistanceCheckController::SetCallback(void (*apfnCallback)(NiAVObject *, unsigned int, bool)) {
    pfnCallback = apfnCallback;
}

bool BSPlayerDistanceCheckController::TargetIsRequiredType() const {
    if (m_pkTarget) {
        const NiRTTI *pRTTI = m_pkTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &NiAVObject::ms_RTTI)
                return true;
        }
    }
    return false;
}
