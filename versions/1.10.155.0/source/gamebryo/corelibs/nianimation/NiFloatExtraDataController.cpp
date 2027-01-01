#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niblendfloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiFloatExtraDataController::NiFloatExtraDataController(const BSFixedString &kFloatExtraDataName) : NiExtraDataController(kFloatExtraDataName) {
}

NiFloatExtraDataController::NiFloatExtraDataController() {
}

NiBlendInterpolator *NiFloatExtraDataController::CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled,
    bool bAccumulateAnimations, float fWeightThreshold, unsigned char ucArraySize) const {
    return new NiBlendFloatInterpolator(bManagerControlled, fWeightThreshold, ucArraySize);
}

bool NiFloatExtraDataController::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const {
    return pkInterpolator->IsFloatValueSupported();
}

void NiFloatExtraDataController::CopyMembers(NiFloatExtraDataController *pkDest, NiCloningProcess &kCloning) {
    NiExtraDataController::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiFloatExtraDataController {

NiObject *Create() {
    return NiFloatExtraDataController::CreateObject();
}

}  // namespace CreateNS_NiFloatExtraDataController

void NiFloatExtraDataController::LoadBinary(NiStream &kStream) {
    NiExtraDataController::LoadBinary(kStream);
}

void NiFloatExtraDataController::LinkObject(NiStream &kStream) {
    NiExtraDataController::LinkObject(kStream);
}

bool NiFloatExtraDataController::RegisterStreamables(NiStream &kStream) {
    return NiExtraDataController::RegisterStreamables(kStream);
}

void NiFloatExtraDataController::SaveBinary(NiStream &kStream) {
    NiExtraDataController::SaveBinary(kStream);
}

bool NiFloatExtraDataController::IsEqual(NiObject *pkObject) {
    return NiExtraDataController::IsEqual(pkObject);
}
