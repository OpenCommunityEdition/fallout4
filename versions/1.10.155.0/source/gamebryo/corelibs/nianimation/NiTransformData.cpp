#include "gamebryo/corelibs/nianimation/nitransformdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_NiTransformData {

NiObject * Create() {
    return NiTransformData::CreateObject();
}

}  // namespace CreateNS_NiTransformData

void NiTransformData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiTransformData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}
