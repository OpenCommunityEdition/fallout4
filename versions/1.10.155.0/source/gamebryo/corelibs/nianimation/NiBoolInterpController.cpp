#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niblendboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niboolinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiBoolInterpController::NiBoolInterpController() {
}

NiInterpolator *NiBoolInterpController::CreatePoseInterpolator(unsigned short usIndex) {
    bool bResult;
    GetTargetBoolValue(bResult);
    return new NiBoolInterpolator(bResult);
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
