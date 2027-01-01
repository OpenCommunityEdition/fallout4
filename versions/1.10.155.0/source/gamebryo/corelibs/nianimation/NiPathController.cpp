#include "gamebryo/corelibs/nianimation/nipathcontroller.h"
#include "gamebryo/corelibs/nimain/niobject.h"

namespace CreateNS_NiPathController {

NiObject * Create() {
    return NiPathController::CreateObject();
}

}  // namespace CreateNS_NiPathController
