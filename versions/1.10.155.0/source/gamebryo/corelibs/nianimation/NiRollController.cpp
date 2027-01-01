#include "gamebryo/corelibs/nianimation/nifloatcontroller.h"
#include "gamebryo/corelibs/nianimation/nirollcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiRollController::CopyMembers(NiRollController *pDest, NiCloningProcess &kCloning) {
    NiFloatController::CopyMembers(pDest, kCloning);
}

namespace CreateNS_NiRollController {

NiObject *Create() {
    return NiRollController::CreateObject();
}

}  // namespace CreateNS_NiRollController

void NiRollController::LoadBinary(NiStream &stream) {
    NiFloatController::LoadBinary(stream);
}

void NiRollController::LinkObject(NiStream &stream) {
    NiFloatController::LinkObject(stream);
}

bool NiRollController::RegisterStreamables(NiStream &stream) {
    return NiFloatController::RegisterStreamables(stream);
}

void NiRollController::SaveBinary(NiStream &stream) {
    NiFloatController::SaveBinary(stream);
}

bool NiRollController::IsEqual(NiObject *pObject) {
    return NiFloatController::IsEqual(pObject);
}
