#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_NiAlphaProperty {

NiObject * Create() {
    return NiAlphaProperty::CreateObject();
}

}  // namespace CreateNS_NiAlphaProperty

void NiAlphaProperty::LinkObject(NiStream &kStream) {
    NiProperty::LinkObject(kStream);
}

bool NiAlphaProperty::RegisterStreamables(NiStream &kStream) {
    return NiProperty::RegisterStreamables(kStream);
}
