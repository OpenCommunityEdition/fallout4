#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nianimation/bslookiknote.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

BSLookIKNote::BSLookIKNote(float afTime, float afGain, BSLookIKNote::LOOKIK_STATE aeState) {
    fTime = afTime;
    fGain = afGain;
    eType = BSAnimNote::BS_ANT_LOOKIK;
    eState = aeState;
}

BSLookIKNote::BSLookIKNote(float afTime) {
    eType = BS_ANT_LOOKIK;
    fTime = afTime;
    fGain = 0.0f;
    eState = BS_LIK_NONE;
}

namespace CreateNS_BSLookIKNote {

NiObject *Create() {
    return BSLookIKNote::CreateObject();
}

}  // namespace CreateNS_BSLookIKNote

void BSLookIKNote::CopyMembers(BSLookIKNote *pDest, NiCloningProcess &arCloneData) {
    BSAnimNote::CopyMembers(pDest, arCloneData);
    pDest->fGain = fGain;
    pDest->eState = eState;
}

void BSLookIKNote::LoadBinary(NiStream &arStream) {
    BSAnimNote::LoadBinary(arStream);
    NiStreamLoadBinary(arStream, fGain);
    NiStreamLoadBinary(arStream, eState);
}

void BSLookIKNote::LinkObject(NiStream &arStream) {
    BSAnimNote::LinkObject(arStream);
}

bool BSLookIKNote::RegisterStreamables(NiStream &arStream) {
    bool bResult = BSAnimNote::RegisterStreamables(arStream);
    return bResult != false;
}

void BSLookIKNote::SaveBinary(NiStream &arStream) {
    BSAnimNote::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, fGain);
    NiStreamSaveBinary(arStream, eState);
}

bool BSLookIKNote::IsEqual(NiObject *apObject) {
    NiObject *pNote = apObject;
    return BSAnimNote::IsEqual(apObject) && fGain == static_cast<BSLookIKNote *>(pNote)->fGain
        && eState == static_cast<BSLookIKNote *>(pNote)->eState;
}
