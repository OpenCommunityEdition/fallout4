#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"

namespace CreateNS_NiPointLight {

NiObject *Create() {
    return NiPointLight::CreateObject();
}

}  // namespace CreateNS_NiPointLight
