#include "bsmain/bsnonuniformscaleextradata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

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

namespace CreateNS_BSNonUniformScaleExtraData {

NiObject *Create() {
    return BSNonUniformScaleExtraData::CreateObject();
}

}  // namespace CreateNS_BSNonUniformScaleExtraData

void BSNonUniformScaleExtraData::Init() {
    SetName(TagS);
}
