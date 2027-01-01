#include "bsanimation/bshknontransformcontroller.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/ai/animation/bgshkmatfadecontroller.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

BGShkMatFadeController::BGShkMatFadeController() : fLastFade(3.40282e+38f) {}

void BGShkMatFadeController::Reset() {
    fLastFade = 3.40282e+38f;
}

NiAVObject *BGShkMatFadeController::QAVObjectTarget() const {
    return static_cast<NiAVObject *>(spTarget.getPtr());
}

static AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32> > registerFadeController("hkFade");
