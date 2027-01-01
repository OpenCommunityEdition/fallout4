#include "gamebryo/corelibs/nianimation/nisequencestreamhelper.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_NiSequenceStreamHelper {

NiObject * Create() {
    return NiSequenceStreamHelper::CreateObject();
}

}  // namespace CreateNS_NiSequenceStreamHelper

void NiSequenceStreamHelper::LoadBinary(NiStream &stream) {
    NiObjectNET::LoadBinary(stream);
}

void NiSequenceStreamHelper::LinkObject(NiStream &stream) {
    NiObjectNET::LinkObject(stream);
}

bool NiSequenceStreamHelper::RegisterStreamables(NiStream &stream) {
    return NiObjectNET::RegisterStreamables(stream);
}

void NiSequenceStreamHelper::SaveBinary(NiStream &stream) {
    NiObjectNET::SaveBinary(stream);
}

bool NiSequenceStreamHelper::IsEqual(NiObject *pObject) {
    return NiObjectNET::IsEqual(pObject);
}
