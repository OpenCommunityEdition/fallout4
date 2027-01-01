#include "gamebryo/corelibs/nianimation/niboolinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiBoolInterpController::NiBoolInterpController() {
}

void NiBoolInterpController::SynchronizePoseInterpolator(NiInterpolator *pkInterp, unsigned short usIndex) {
    NiInterpolator * pInterpolator;
    bool auStackX_8[8];
    if (!pkInterp) {
        pInterpolator = 0;
    } else {
        bool bValue;
        for (const NiRTTI * pkTmp = pkInterp->GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
            if (pkTmp == &NiBoolInterpolator::ms_RTTI) {
                bValue = true;
                goto finish;
            }
        }
        bValue = false;
    finish:
        pInterpolator = 0;
        if (bValue)
            pInterpolator = pkInterp;
    }
    GetTargetBoolValue(auStackX_8[0]);
    static_cast<NiBoolInterpolator *>(pInterpolator)->SetPoseValue(auStackX_8[0]);
}

void NiBoolInterpController::LoadBinary(NiStream &kStream) {
    NiSingleInterpController::LoadBinary(kStream);
}

void NiBoolInterpController::LinkObject(NiStream &kStream) {
    NiSingleInterpController::LinkObject(kStream);
}

bool NiBoolInterpController::RegisterStreamables(NiStream &kStream) {
    return NiSingleInterpController::RegisterStreamables(kStream);
}

void NiBoolInterpController::SaveBinary(NiStream &kStream) {
    NiSingleInterpController::SaveBinary(kStream);
}

bool NiBoolInterpController::IsEqual(NiObject *pkObject) {
    return NiSingleInterpController::IsEqual(pkObject);
}
