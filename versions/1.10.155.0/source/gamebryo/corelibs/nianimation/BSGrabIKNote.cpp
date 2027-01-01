#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nianimation/bsgrabiknote.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "BSGrabIKNote.cpp"

BSGrabIKNote::BSGrabIKNote(float afTime, BSGrabIKNote::GRABIK_ARM aeArm, float afGain, BSGrabIKNote::GRABIK_STATE aeState) {
    fTime = afTime;
    fGain = afGain;
    eArm = aeArm;
    eState = aeState;
    eType = BSAnimNote::BS_ANT_GRABIK;
}

BSGrabIKNote::BSGrabIKNote(float afTime) {
    eType = BSAnimNote::BS_ANT_GRABIK;
    fTime = afTime;
    eArm = BS_GIK_LEFT_ARM;
    fGain = 0.0f;
    eState = BS_GIK_NONE;
}

BSGrabIKNote::BSGrabIKNote() : BSAnimNote(BS_ANT_GRABIK, 0.0f), eArm(BS_GIK_LEFT_ARM), fGain(0.0f), eState(BS_GIK_NONE) {
}

NiObject *BSGrabIKNote::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 51);
    return new BSGrabIKNote;
}

namespace CreateNS_BSGrabIKNote {

NiObject *Create() {
    return BSGrabIKNote::CreateObject();
}

}  // namespace CreateNS_BSGrabIKNote

NiObject *BSGrabIKNote::CreateClone(NiCloningProcess &arCloneData) {
    BSGrabIKNote *pkCtlr = new BSGrabIKNote;
    CopyMembers(pkCtlr, arCloneData);
    return pkCtlr;
}

void BSGrabIKNote::CopyMembers(BSGrabIKNote *pDest, NiCloningProcess &arCloneData) {
    BSAnimNote::CopyMembers(pDest, arCloneData);
    pDest->eArm = eArm;
    pDest->fGain = fGain;
    pDest->eState = eState;
}

void BSGrabIKNote::LoadBinary(NiStream &arStream) {
    BSAnimNote::LoadBinary(arStream);
    NiStreamLoadBinary(arStream, eArm);
    NiStreamLoadBinary(arStream, fGain);
    NiStreamLoadBinary(arStream, eState);
}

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
    NiObject *pOther = apObject;
    return BSAnimNote::IsEqual(apObject) && eArm == static_cast<BSGrabIKNote *>(pOther)->eArm
        && fGain == static_cast<BSGrabIKNote *>(pOther)->fGain && eState == static_cast<BSGrabIKNote *>(pOther)->eState;
}
