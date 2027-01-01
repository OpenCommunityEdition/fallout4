#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nispotlight.h"

namespace CreateNS_NiSpotLight {

NiObject *Create() {
    return NiSpotLight::CreateObject();
}

}  // namespace CreateNS_NiSpotLight
