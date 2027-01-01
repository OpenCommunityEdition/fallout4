#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nistream.h"

const char * NiExtraDataController::GetCtlrID() {
    return m_kExtraDataName.QString();
}

void NiExtraDataController::LoadBinary(NiStream &kStream) {
    NiSingleInterpController::LoadBinary(kStream);
    kStream.LoadFixedString(m_kExtraDataName);
}
