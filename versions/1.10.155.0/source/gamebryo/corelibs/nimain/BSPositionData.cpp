#include "gamebryo/corelibs/nimain/bspositiondata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiObject * BSPositionData::CreateClone(NiCloningProcess &__formal) {
    return this;
}

bool BSPositionData::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

bool BSPositionData::IsEqual(NiObject *apObject) {
    return NiExtraData::IsEqual(apObject);
}
