#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nianimation/bslookiknote.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSLookIKNote::BSLookIKNote(float afTime) {
    eType = BS_ANT_LOOKIK;
    fTime = afTime;
    fGain = 0.0f;
    eState = BS_LIK_NONE;
}

namespace CreateNS_BSLookIKNote {

NiObject * Create() {
    return BSLookIKNote::CreateObject();
}

}  // namespace CreateNS_BSLookIKNote

void BSLookIKNote::LinkObject(NiStream &arStream) {
    BSAnimNote::LinkObject(arStream);
}

bool BSLookIKNote::RegisterStreamables(NiStream &arStream) {
    bool bResult = BSAnimNote::RegisterStreamables(arStream);
    return bResult != false;
}

bool BSLookIKNote::IsEqual(NiObject *apObject) {
    NiObject * pNote = apObject;
    return BSAnimNote::IsEqual(apObject) && fGain == static_cast<BSLookIKNote *>(pNote)->fGain
        && eState == static_cast<BSLookIKNote *>(pNote)->eState;
}
