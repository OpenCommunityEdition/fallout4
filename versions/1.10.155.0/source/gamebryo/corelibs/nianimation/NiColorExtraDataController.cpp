#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nicolorextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/niextradatacontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiColorExtraDataController::NiColorExtraDataController(const BSFixedString &kColorExtraDataName) : NiExtraDataController(kColorExtraDataName) {
}

NiColorExtraDataController::NiColorExtraDataController() {
}

void NiColorExtraDataController::CopyMembers(NiColorExtraDataController *pkDest, NiCloningProcess &kCloning) {
    NiExtraDataController::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiColorExtraDataController {

NiObject * Create() {
    return NiColorExtraDataController::CreateObject();
}

}  // namespace CreateNS_NiColorExtraDataController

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
