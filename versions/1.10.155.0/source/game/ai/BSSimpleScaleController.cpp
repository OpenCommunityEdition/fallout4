#include <math.h>
#include "game/ai/bssimplescalecontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

extern float fCellAppTime;

BSSimpleScaleController::~BSSimpleScaleController() {}

void BSSimpleScaleController::Update(NiUpdateData &) {
    NiAVObject *ptarget = static_cast<NiAVObject *>(m_pkTarget);
    m_fLastTime = fCellAppTime;
    if (!ptarget)
        return;
    float fscale = fCellAppTime;
    if (fscale > fEndTime)
        return;
    if (fEndTime == m_fStartTime) {
        ptarget->SetScale(fEndScale);
    } else {
        float t = (fscale - m_fStartTime) / (fEndTime - m_fStartTime);
        ptarget->SetScale(t * (fEndScale - fStartScale) + fStartScale);
    }
}

bool BSSimpleScaleController::TargetIsRequiredType() const {
    if (m_pkTarget) {
        const NiRTTI *pRTTI = m_pkTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &NiAVObject::ms_RTTI)
                return true;
        }
    }
    return false;
}

void BSSimpleScaleController::CopyMembers(BSSimpleScaleController *pkDest, NiCloningProcess &kCloning) {
    pkDest->fStartScale = fStartScale;
    pkDest->fEndScale = fEndScale;
    NiTimeController::CopyMembers(pkDest, kCloning);
}
