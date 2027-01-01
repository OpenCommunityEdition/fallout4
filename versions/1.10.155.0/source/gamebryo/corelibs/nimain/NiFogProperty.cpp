#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_NiFogProperty {

NiObject * Create() {
    return NiFogProperty::CreateObject();
}

}  // namespace CreateNS_NiFogProperty

void NiFogProperty::LinkObject(NiStream &kStream) {
    NiProperty::LinkObject(kStream);
}

bool NiFogProperty::RegisterStreamables(NiStream &kStream) {
    return NiProperty::RegisterStreamables(kStream);
}
