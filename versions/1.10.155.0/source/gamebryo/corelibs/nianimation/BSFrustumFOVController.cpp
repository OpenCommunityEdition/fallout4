#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/bsfrustumfovcontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "BSFrustumFOVController.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

BSFrustumFOVController::BSFrustumFOVController() {
}

bool BSFrustumFOVController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (!pkTarget)
        return false;
    const NiRTTI *pkTmp = pkTarget->GetRTTI();
    while (pkTmp) {
        if (pkTmp == &NiCamera::ms_RTTI)
            return true;
        pkTmp = pkTmp->GetBaseRTTI();
    }
    return false;
}

NiObject *BSFrustumFOVController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    BSFrustumFOVController *pFrustumFOVController = new BSFrustumFOVController;
    NiFloatInterpController::CopyMembers(pFrustumFOVController, kCloning);
    return pFrustumFOVController;
}

void BSFrustumFOVController::CopyMembers(BSFrustumFOVController *pkDest, NiCloningProcess &kCloning) {
    NiFloatInterpController::CopyMembers(pkDest, kCloning);
}

NiObject *BSFrustumFOVController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 82);
    return new BSFrustumFOVController;
}

namespace CreateNS_BSFrustumFOVController {

NiObject *Create() {
    return BSFrustumFOVController::CreateObject();
}

}  // namespace CreateNS_BSFrustumFOVController

void BSFrustumFOVController::LoadBinary(NiStream &kStream) {
    NiFloatInterpController::LoadBinary(kStream);
}

void BSFrustumFOVController::LinkObject(NiStream &kStream) {
    NiFloatInterpController::LinkObject(kStream);
}

bool BSFrustumFOVController::RegisterStreamables(NiStream &kStream) {
    return NiFloatInterpController::RegisterStreamables(kStream);
}

void BSFrustumFOVController::SaveBinary(NiStream &kStream) {
    NiFloatInterpController::SaveBinary(kStream);
}

bool BSFrustumFOVController::IsEqual(NiObject *pkObject) {
    return NiFloatInterpController::IsEqual(pkObject);
}
