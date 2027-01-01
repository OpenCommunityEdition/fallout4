#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nianimation/bsgrabiknote.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_BSGrabIKNote {

NiObject * Create() {
    return BSGrabIKNote::CreateObject();
}

}  // namespace CreateNS_BSGrabIKNote

void BSGrabIKNote::LinkObject(NiStream &arStream) {
    BSAnimNote::LinkObject(arStream);
}

bool BSGrabIKNote::RegisterStreamables(NiStream &arStream) {
    bool bResult = BSAnimNote::RegisterStreamables(arStream);
    return bResult != false;
}

bool BSGrabIKNote::IsEqual(NiObject *apObject) {
    NiObject * pOther = apObject;
    return BSAnimNote::IsEqual(apObject) && eArm == static_cast<BSGrabIKNote *>(pOther)->eArm
        && fGain == static_cast<BSGrabIKNote *>(pOther)->fGain && eState == static_cast<BSGrabIKNote *>(pOther)->eState;
}
