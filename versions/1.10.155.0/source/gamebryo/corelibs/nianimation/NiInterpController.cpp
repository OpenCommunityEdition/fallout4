#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

const char * NiInterpController::GetCtlrID() {
    return 0;
}

void NiInterpController::LoadBinary(NiStream &kStream) {
    NiTimeController::LoadBinary(kStream);
}

void NiInterpController::LinkObject(NiStream &kStream) {
    NiTimeController::LinkObject(kStream);
}

bool NiInterpController::RegisterStreamables(NiStream &kStream) {
    return NiTimeController::RegisterStreamables(kStream);
}

void NiInterpController::SaveBinary(NiStream &kStream) {
    NiTimeController::SaveBinary(kStream);
}

bool NiInterpController::IsEqual(NiObject *pkObject) {
    return NiTimeController::IsEqual(pkObject);
}
