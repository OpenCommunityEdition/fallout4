#include "bsanimation/bshknontransformcontroller.h"
#include "bsanimation/bshkvisibilitycontroller.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

NiAVObject *BShkVisibilityController::QAVObjectTarget() const {
    return static_cast<NiAVObject *>(spTarget.getPtr());
}

void BShkVisibilityControllerForceRef() {}
