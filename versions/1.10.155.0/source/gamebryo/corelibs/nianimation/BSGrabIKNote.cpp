#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nianimation/bsgrabiknote.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

namespace CreateNS_BSGrabIKNote {

NiObject *Create() {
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

void BSGrabIKNote::SaveBinary(NiStream &arStream) {
    BSAnimNote::SaveBinary(arStream);
    NiBinaryStream *input = &arStream.Ostr();
    input->Write(&eArm, 4);
    input = &arStream.Ostr();
    input->Write(&fGain, 4);
    input = &arStream.Ostr();
    input->Write(&eState, 4);
}

bool BSGrabIKNote::IsEqual(NiObject *apObject) {
    NiObject * pOther = apObject;
    return BSAnimNote::IsEqual(apObject) && eArm == static_cast<BSGrabIKNote *>(pOther)->eArm
        && fGain == static_cast<BSGrabIKNote *>(pOther)->fGain && eState == static_cast<BSGrabIKNote *>(pOther)->eState;
}
