#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niskindata.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiSkinData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiSkinData::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiObject::RegisterStreamables(kStream);
    return bResult != false;
}
