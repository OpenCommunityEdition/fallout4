#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/misc/bsattachrefcontroller.h"
#include "shared/tesforms/world/tesobjectrefr.h"

const NiRTTI BSAttachRefController::ms_RTTI("BSAttachRefController", &NiTimeController::ms_RTTI);
SettingT<INISettingCollection> bUseAttachRefController("bUseAttachRefController:Animation", true);

void BSAttachRefController::SetParent(TESObjectREFR &arParentRef, NiAVObject *apParentNode) {
    spParentNode = apParentNode;
    spParentRef = &arParentRef;
}

bool BSAttachRefController::TargetIsRequiredType() const {
    if (m_pkTarget) {
        const NiRTTI *pRTTI = m_pkTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &NiAVObject::ms_RTTI)
                return true;
        }
    }
    return false;
}
