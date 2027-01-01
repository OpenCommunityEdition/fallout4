#include "gamebryo/corelibs/nianimation/niuvdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_NiUVData {

NiObject * Create() {
    return NiUVData::CreateObject();
}

}  // namespace CreateNS_NiUVData

void NiUVData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiUVData::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}
