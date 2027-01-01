#include "bsmain/bsbonelodextradata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSBoneLODExtraData::BSBoneLODExtraData() {
    SetName(TagS);
}

BSBoneLODExtraData::~BSBoneLODExtraData() {}

NiObject *BSBoneLODExtraData::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSBoneLODExtraData::LinkObject(NiStream &arStream) {
    NiExtraData::LinkObject(arStream);
}

bool BSBoneLODExtraData::IsEqual(NiObject *apObject) {
    return NiExtraData::IsEqual(apObject);
}

namespace CreateNS_BSBoneLODExtraData {

NiObject *Create() {
    return BSBoneLODExtraData::CreateObject();
}

}  // namespace CreateNS_BSBoneLODExtraData

void BSBoneLODExtraData::Init() {
    SetName(TagS);
}

bool BSBoneLODTuple::RegisterStreamables(NiStream &arStream) const {
    return arStream.RegisterFixedString(BoneName);
}
