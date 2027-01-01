#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niblendfloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiFloatInterpController::NiFloatInterpController() {
}

NiInterpolator *NiFloatInterpController::CreatePoseInterpolator(unsigned short usIndex) {
    float fValue;
    GetTargetFloatValue(fValue);
    return new NiFloatInterpolator(fValue);
}

NiBlendInterpolator *NiFloatInterpController::CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled,
    bool bAccumulateAnimations, float fWeightThreshold, unsigned char ucArraySize) const {
    return new NiBlendFloatInterpolator(bManagerControlled, fWeightThreshold, ucArraySize);
}

bool NiFloatInterpController::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const {
    return pkInterpolator->IsFloatValueSupported();
}

void NiFloatInterpController::CopyMembers(NiFloatInterpController *pkDest, NiCloningProcess &kCloning) {
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
}

void NiFloatInterpController::LoadBinary(NiStream &kStream) {
    NiSingleInterpController::LoadBinary(kStream);
}

void NiFloatInterpController::LinkObject(NiStream &kStream) {
    NiSingleInterpController::LinkObject(kStream);
}

bool NiFloatInterpController::RegisterStreamables(NiStream &kStream) {
    return NiSingleInterpController::RegisterStreamables(kStream);
}

void NiFloatInterpController::SaveBinary(NiStream &kStream) {
    NiSingleInterpController::SaveBinary(kStream);
}

bool NiFloatInterpController::IsEqual(NiObject *pkObject) {
    return NiSingleInterpController::IsEqual(pkObject);
}
