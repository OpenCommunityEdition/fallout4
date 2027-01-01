#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendpoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nipoint3interpcontroller.h"
#include "gamebryo/corelibs/nianimation/nipoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiPoint3InterpController::NiPoint3InterpController() {
}

void NiPoint3InterpController::SynchronizePoseInterpolator(NiInterpolator *pkInterp, unsigned short usIndex) {
    NiPoint3Interpolator *pkPoint3Interp = static_cast<NiPoint3Interpolator *>(DynamicCast(&NiPoint3Interpolator::ms_RTTI, pkInterp));
    NiPoint3 kValue;
    GetTargetPoint3Value(kValue);
    pkPoint3Interp->SetPoseValue(kValue);
}

NiBlendInterpolator *NiPoint3InterpController::CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled,
                                                                       bool bAccumulateAnimations, float fWeightThreshold,
                                                                       unsigned char ucArraySize) const {
    return new NiBlendPoint3Interpolator(bManagerControlled, fWeightThreshold, ucArraySize);
}

bool NiPoint3InterpController::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const {
    return pkInterpolator->IsPoint3ValueSupported();
}

void NiPoint3InterpController::CopyMembers(NiPoint3InterpController *pkDest, NiCloningProcess &kCloning) {
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
}

void NiPoint3InterpController::LoadBinary(NiStream &kStream) {
    NiSingleInterpController::LoadBinary(kStream);
}

void NiPoint3InterpController::LinkObject(NiStream &kStream) {
    NiSingleInterpController::LinkObject(kStream);
}

bool NiPoint3InterpController::RegisterStreamables(NiStream &kStream) {
    return NiSingleInterpController::RegisterStreamables(kStream);
}

void NiPoint3InterpController::SaveBinary(NiStream &kStream) {
    NiSingleInterpController::SaveBinary(kStream);
}

bool NiPoint3InterpController::IsEqual(NiObject *pkObject) {
    return NiSingleInterpController::IsEqual(pkObject);
}
