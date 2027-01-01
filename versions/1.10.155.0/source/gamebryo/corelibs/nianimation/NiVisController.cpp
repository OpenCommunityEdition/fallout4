#include "gamebryo/corelibs/nianimation/niboolinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niviscontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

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

void NiVisController::CopyMembers(NiVisController *pDest, NiCloningProcess &kCloning) {
    NiBoolInterpController::CopyMembers(pDest, kCloning);
}

namespace CreateNS_NiVisController {

NiObject *Create() {
    return NiVisController::CreateObject();
}

}  // namespace CreateNS_NiVisController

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
