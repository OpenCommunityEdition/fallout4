#include "bsmain/bsbonelodextradata.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void BSBoneLODExtraData::Init() {
    SetName(TagS);
}

bool BSBoneLODTuple::RegisterStreamables(NiStream &arStream) const {
    return arStream.RegisterFixedString(BoneName);
}
