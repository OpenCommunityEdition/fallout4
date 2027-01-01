#include <intrin.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nilightdimmercontroller.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "NiLightDimmerController.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiLightDimmerController::NiLightDimmerController() {
}

NiLightDimmerController::~NiLightDimmerController() {
}

bool NiLightDimmerController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (pkTarget) {
        const NiRTTI *pkTmp = pkTarget->GetRTTI();
        if (pkTmp) {
            do {
                if (pkTmp == &NiLight::ms_RTTI)
                    return true;
                pkTmp = pkTmp->GetBaseRTTI();
            } while (pkTmp);
        }
    }
    return false;
}

void NiLightDimmerController::GetTargetFloatValue(float &fValue) {
    if (m_pkTarget)
        fValue = static_cast<NiLight *>(m_pkTarget)->GetDimmer();
}

NiObject *NiLightDimmerController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    NiLightDimmerController *pLightDimmerController = new NiLightDimmerController;
    NiFloatInterpController::CopyMembers(pLightDimmerController, kCloning);
    return pLightDimmerController;
}

void NiLightDimmerController::CopyMembers(NiLightDimmerController *pkDest, NiCloningProcess &kCloning) {
    NiFloatInterpController::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiLightDimmerController {

NiObject *Create() {
    return NiLightDimmerController::CreateObject();
}

}  // namespace CreateNS_NiLightDimmerController

NiObject *NiLightDimmerController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 93);
    return new NiLightDimmerController;
}

void NiLightDimmerController::LoadBinary(NiStream &kStream) {
    NiFloatInterpController::LoadBinary(kStream);
}

void NiLightDimmerController::LinkObject(NiStream &kStream) {
    NiFloatInterpController::LinkObject(kStream);
}

bool NiLightDimmerController::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiFloatInterpController::RegisterStreamables(kStream);
    return bResult != false;
}

void NiLightDimmerController::SaveBinary(NiStream &kStream) {
    NiFloatInterpController::SaveBinary(kStream);
}

bool NiLightDimmerController::IsEqual(NiObject *pkObject) {
    bool bResult = NiFloatInterpController::IsEqual(pkObject);
    return bResult != false;
}
