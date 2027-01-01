#include "bsmain/bsbound.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

const BSFixedString BSBound::TagS("BBX");

NiObject *BSBound::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSBound::CopyMembers(BSBound *pDest, NiCloningProcess &arCloneData) {
    NiExtraData::CopyMembers(pDest, arCloneData);
    pDest->Center = Center;
    pDest->Extents = Extents;
}

void BSBound::LoadBinary(NiStream &arStream) {
    NiExtraData::LoadBinary(arStream);
    Center.LoadBinary(arStream);
    Extents.LoadBinary(arStream);
}

void BSBound::LinkObject(NiStream &arStream) {
    NiExtraData::LinkObject(arStream);
}

bool BSBound::RegisterStreamables(NiStream &arStream) {
    return !NiExtraData::RegisterStreamables(arStream);
}

void BSBound::SaveBinary(NiStream &arStream) {
    NiExtraData::SaveBinary(arStream);
    Center.SaveBinary(arStream);
    Extents.SaveBinary(arStream);
}

bool BSBound::IsEqual(NiObject *apObject) {
    bool bres = NiExtraData::IsEqual(apObject);
    if (bres) {
        bres = Center == static_cast<BSBound *>(apObject)->Center;
        bres &= Extents == static_cast<BSBound *>(apObject)->Extents;
    }
    return bres;
}

namespace CreateNS_BSBound {

NiObject *Create() {
    return BSBound::CreateObject();
}

}  // namespace CreateNS_BSBound
