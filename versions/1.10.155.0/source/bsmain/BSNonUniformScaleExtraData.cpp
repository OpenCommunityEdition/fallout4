#include "bsmain/bsnonuniformscaleextradata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

const BSFixedString BSNonUniformScaleExtraData::TagS("BSNUScale");

NiObject *BSNonUniformScaleExtraData::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSNonUniformScaleExtraData::CopyMembers(BSNonUniformScaleExtraData *pDest, NiCloningProcess &arCloneData) {
    NiExtraData::CopyMembers(pDest, arCloneData);
    pDest->Scale = Scale;
}

void BSNonUniformScaleExtraData::LoadBinary(NiStream &arStream) {
    NiExtraData::LoadBinary(arStream);
    Scale.LoadBinary(arStream);
}

void BSNonUniformScaleExtraData::LinkObject(NiStream &arStream) {
    NiExtraData::LinkObject(arStream);
}

bool BSNonUniformScaleExtraData::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

void BSNonUniformScaleExtraData::SaveBinary(NiStream &arStream) {
    NiExtraData::SaveBinary(arStream);
    Scale.SaveBinary(arStream);
}

bool BSNonUniformScaleExtraData::IsEqual(NiObject *apObject) {
    bool bres = NiExtraData::IsEqual(apObject);
    NiObject *scaleData = 0;
    if (apObject && apObject->IsExactKindOf(&ms_RTTI))
        scaleData = apObject;
    return bres && scaleData && static_cast<BSNonUniformScaleExtraData *>(scaleData)->Scale == Scale;
}

namespace CreateNS_BSNonUniformScaleExtraData {

NiObject *Create() {
    return BSNonUniformScaleExtraData::CreateObject();
}

}  // namespace CreateNS_BSNonUniformScaleExtraData

void BSNonUniformScaleExtraData::Init() {
    SetName(TagS);
}
