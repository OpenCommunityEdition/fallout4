#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitribasedgeom.h"
#include "gamebryo/corelibs/nimain/nitristrips.h"
#include "gamebryo/corelibs/nimain/nitristripsdata.h"

NiTriStrips::NiTriStrips(NiTriStripsData *pkModelData) : NiTriBasedGeom(pkModelData) {
}

NiTriStrips::NiTriStrips() {
}

void NiTriStrips::LoadBinary(NiStream &kStream) {
    NiTriBasedGeom::LoadBinary(kStream);
}

void NiTriStrips::LinkObject(NiStream &kStream) {
    NiTriBasedGeom::LinkObject(kStream);
}

bool NiTriStrips::RegisterStreamables(NiStream &kStream) {
    return NiTriBasedGeom::RegisterStreamables(kStream);
}

void NiTriStrips::SaveBinary(NiStream &kStream) {
    NiTriBasedGeom::SaveBinary(kStream);
}

bool NiTriStrips::IsEqual(NiObject *pObject) {
    return NiTriBasedGeom::IsEqual(pObject);
}
