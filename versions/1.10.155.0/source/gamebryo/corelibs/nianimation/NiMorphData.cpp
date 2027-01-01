#include "gamebryo/corelibs/nianimation/nimorphdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_NiMorphData {

NiObject * Create() {
    return NiMorphData::CreateObject();
}

}  // namespace CreateNS_NiMorphData

void NiMorphData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}
