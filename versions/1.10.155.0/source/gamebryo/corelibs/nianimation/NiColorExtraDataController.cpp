#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niblendcolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/nicolorextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/niextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "NiColorExtraDataController.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiColorExtraDataController::NiColorExtraDataController(const BSFixedString &kColorExtraDataName) : NiExtraDataController(kColorExtraDataName) {
}

NiColorExtraDataController::NiColorExtraDataController() {
}

NiBlendInterpolator *NiColorExtraDataController::CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled,
                                                                         bool bAccumulateAnimations, float fWeightThreshold,
                                                                         unsigned char ucArraySize) const {
    return new NiBlendColorInterpolator(bManagerControlled, fWeightThreshold, ucArraySize);
}

bool NiColorExtraDataController::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const {
    return pkInterpolator->IsColorAValueSupported();
}

NiObject *NiColorExtraDataController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    NiColorExtraDataController *pColorExtraDataController = new NiColorExtraDataController;
    NiExtraDataController::CopyMembers(pColorExtraDataController, kCloning);
    return pColorExtraDataController;
}

void NiColorExtraDataController::CopyMembers(NiColorExtraDataController *pkDest, NiCloningProcess &kCloning) {
    NiExtraDataController::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiColorExtraDataController {

NiObject *Create() {
    return NiColorExtraDataController::CreateObject();
}

}  // namespace CreateNS_NiColorExtraDataController

NiObject *NiColorExtraDataController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 122);
    return new NiColorExtraDataController;
}

void NiColorExtraDataController::LoadBinary(NiStream &kStream) {
    NiExtraDataController::LoadBinary(kStream);
}

void NiColorExtraDataController::LinkObject(NiStream &kStream) {
    NiExtraDataController::LinkObject(kStream);
}

bool NiColorExtraDataController::RegisterStreamables(NiStream &kStream) {
    return NiExtraDataController::RegisterStreamables(kStream);
}

void NiColorExtraDataController::SaveBinary(NiStream &kStream) {
    NiExtraDataController::SaveBinary(kStream);
}

bool NiColorExtraDataController::IsEqual(NiObject *pkObject) {
    return NiExtraDataController::IsEqual(pkObject);
}
