#include "bsshader/bseyecenterextradata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nifloatsextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiObject *BSEyeCenterExtraData::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSEyeCenterExtraData::CopyMembers(BSEyeCenterExtraData *pDest, NiCloningProcess &arCloneData) {
    NiFloatsExtraData::CopyMembers(pDest, arCloneData);
}

namespace CreateNS_BSEyeCenterExtraData {

NiObject *Create() {
    return BSEyeCenterExtraData::CreateObject();
}

}  // namespace CreateNS_BSEyeCenterExtraData

void BSEyeCenterExtraData::LoadBinary(NiStream &kStream) {
    NiFloatsExtraData::LoadBinary(kStream);
}

void BSEyeCenterExtraData::LinkObject(NiStream &kStream) {
    NiFloatsExtraData::LinkObject(kStream);
}

bool BSEyeCenterExtraData::RegisterStreamables(NiStream &kStream) {
    return NiFloatsExtraData::RegisterStreamables(kStream);
}

void BSEyeCenterExtraData::SaveBinary(NiStream &kStream) {
    NiFloatsExtraData::SaveBinary(kStream);
}

bool BSEyeCenterExtraData::IsEqual(NiObject *pkObject) {
    return NiFloatsExtraData::IsEqual(pkObject);
}

BSFixedString BSEyeCenterExtraData::Key("ECED");
