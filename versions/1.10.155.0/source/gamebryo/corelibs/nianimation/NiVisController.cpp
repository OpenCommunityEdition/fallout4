#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niboolinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/niviscontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "NiVisController.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiVisController::NiVisController() {
}

bool NiVisController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (!pkTarget)
        return false;
    const NiRTTI *pkTmp = pkTarget->GetRTTI();
    if (!pkTmp)
        return false;
    do {
        if (pkTmp == &NiAVObject::ms_RTTI)
            return true;
        pkTmp = pkTmp->GetBaseRTTI();
    } while (pkTmp);
    return false;
}

NiObject *NiVisController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    NiVisController *pVisController = new NiVisController;
    NiBoolInterpController::CopyMembers(pVisController, kCloning);
    return pVisController;
}

void NiVisController::CopyMembers(NiVisController *pDest, NiCloningProcess &kCloning) {
    NiBoolInterpController::CopyMembers(pDest, kCloning);
}

namespace CreateNS_NiVisController {

NiObject *Create() {
    return NiVisController::CreateObject();
}

}  // namespace CreateNS_NiVisController

NiObject *NiVisController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 82);
    return new NiVisController;
}

void NiVisController::LoadBinary(NiStream &kStream) {
    NiBoolInterpController::LoadBinary(kStream);
}

void NiVisController::LinkObject(NiStream &kStream) {
    NiBoolInterpController::LinkObject(kStream);
}

bool NiVisController::RegisterStreamables(NiStream &kStream) {
    return NiBoolInterpController::RegisterStreamables(kStream);
}

void NiVisController::SaveBinary(NiStream &kStream) {
    NiBoolInterpController::SaveBinary(kStream);
}

bool NiVisController::IsEqual(NiObject *pkObject) {
    return NiBoolInterpController::IsEqual(pkObject);
}
