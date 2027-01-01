#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niblendboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niboolinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiBoolInterpController::NiBoolInterpController() {
}

NiInterpolator *NiBoolInterpController::CreatePoseInterpolator(unsigned short usIndex) {
    bool bResult;
    GetTargetBoolValue(bResult);
    return new NiBoolInterpolator(bResult);
}

void NiBoolInterpController::SynchronizePoseInterpolator(NiInterpolator *pkInterp, unsigned short usIndex) {
    NiInterpolator *pInterpolator;
    bool auStackX_8[8];
    if (!pkInterp) {
        pInterpolator = 0;
    } else {
        bool bValue;
        for (const NiRTTI *pkTmp = pkInterp->GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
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

NiBlendInterpolator *NiBoolInterpController::CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled,
    bool bAccumulateAnimations, float fWeightThreshold, unsigned char ucArraySize) const {
    return new NiBlendBoolInterpolator(bManagerControlled, fWeightThreshold, ucArraySize);
}

bool NiBoolInterpController::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const {
    return pkInterpolator->IsBoolValueSupported();
}

void NiBoolInterpController::CopyMembers(NiBoolInterpController *pkDest, NiCloningProcess &kCloning) {
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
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
