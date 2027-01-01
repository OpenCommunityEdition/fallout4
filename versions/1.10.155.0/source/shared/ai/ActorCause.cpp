#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/actorcause.h"

void ActorCause::Invalidate() {
    hActor = BSUntypedPointerHandle<21, 5>::hNull;
    kOrigin = NiPoint3::ZERO;
}
